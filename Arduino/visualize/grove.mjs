// [minimum, maximum, initial value] in the units used by the controls.
export const limits = {
  A0:[0,1023,512], A6:[0,1023,768], A2:[0,1023,256], D6:[0,1,0],
  temp:[-40,85,24], humidity:[0,100,55], pressure:[300,1100,1013.25],
  x:[-16,16,0], y:[-16,16,0], z:[-16,16,1]
}
for (let n=0; n<14; n++) limits['D'+n] ??= [-1,1,-1]
for (let n=0; n<8; n++) limits['A'+n] ??= [0,1023,0]
export const defaults = Object.fromEntries(Object.entries(limits).map(([key, spec]) => [key, spec[2]]))

function climate({temp, humidity}) {
  const h = Math.min(0xfffff, Math.round(humidity * 0x100000 / 100))
  const t = Math.round((temp + 50) * 0x100000 / 200)
  const data = Uint8Array.of(0x18, h >> 12, h >> 4, h << 4 | t >> 16, t >> 8, t, 0)
  let crc = 255
  for (const b of data.subarray(0, 6)) {
    crc ^= b
    for (let i = 0; i < 8; i++) crc = (crc << 1 ^ (crc & 128 ? 0x31 : 0)) & 255
  }
  data[6] = crc
  return data
}

function acceleration(r, inputs) {
  r[0x0f] = 0x33
  r[0x27] = 0x0f
  const scale = [16000,7282,3968,1280][r[0x23] >> 4 & 3]
  const view = new DataView(r.buffer)
  for (const [i, key] of ['x','y','z'].entries()) {
    const raw = Math.round(inputs[key] * scale)
    view.setInt16(0x28 + 2*i, Math.max(-32768, Math.min(32767, raw)), true)
  }
}

function pressure(r, {temp, pressure}) {
  const pa = pressure * 100
  function write24(address, value) {
    const n = Math.round(value)
    r.set([n >> 16, n >> 8, n], address)
  }
  // Both kit revisions use 0x77. Their ID, calibration and data registers
  // are disjoint. Choose linear calibration coefficients for each chip.
  r[0xd0] = 0x58
  r[0x89] = 64 // BMP280 T1 = 16384
  r[0x8b] = 64 // T2 = 16384
  r[0x8f] = 128 // P1 = 32768
  write24(0xfa, Math.round(262144 + temp * 5120) * 16)
  write24(0xf7, Math.floor(1048576 - pa * 65536 / 12500) * 16)

  r[0x0d] = 0x11
  r[0x08] |= 0xf0
  // SPL07 c1=100, c00=100000, c10=100000, remaining terms zero.
  r.set([0,0,100,0x18,0x6a,1,0x86,0xa0],0x10)
  const k = [524288,1572864,3670016,7864320,253952,516096,1040384,2088960]
  write24(0, (pa - 100000) / 100000 * k[r[6] & 7])
  write24(3, temp / 100 * k[r[7] & 7])
}

function oled(state) {
  const ram = Buffer.alloc(1024)
  let x = 0, y = 0, x0 = 0, x1 = 127, y0 = 0, y1 = 7, mode = 2
  let on = false, inverse = false, mirror = false, flip = false, all = false
  let cmd, args = [], count = 0
  const one = new Set([0x20,0x81,0x8d,0xa8,0xd3,0xd5,0xd9,0xda,0xdb])
  function command(b) {
    if (count) {
      args.push(b)
      if (--count) return
      if (cmd === 0x20) mode = b & 3
      if (cmd === 0x21) { x = x0 = args[0] & 127; x1 = b & 127 }
      if (cmd === 0x22) { y = y0 = args[0] & 7; y1 = b & 7 }
      return
    }
    cmd = b
    args = []
    if (one.has(b)) count = 1
    else if (b === 0x21 || b === 0x22) count = 2
    else if (b < 16) x = (x & 112) | b
    else if (b < 32) x = (x & 15) | ((b & 7) << 4)
    else if ((b & 248) === 0xb0) y = b & 7
    else if (b === 0xaf || b === 0xae) on = !!(b & 1)
    else if (b === 0xa6 || b === 0xa7) inverse = !!(b & 1)
    else if (b === 0xa4 || b === 0xa5) all = !!(b & 1)
    else if (b === 0xa0 || b === 0xa1) mirror = b === 0xa0
    else if (b === 0xc0 || b === 0xc8) flip = b === 0xc0
  }
  return data => {
    let control
    for (const b of data) {
      if (control === undefined) { control = b; continue }
      if (control & 64) {
        ram[y*128 + x] = b
        if (mode === 2) x = (x + 1) & 127
        else if (mode === 1) {
          if (++y > y1) { y = y0; if (++x > x1) x = x0 }
        } else if (++x > x1) { x = x0; if (++y > y1) y = y0 }
      } else command(b)
      if (control & 128) control = undefined
    }
    state.oled = {pixels:ram.toString('base64'), on, inverse, mirror, flip, all}
  }
}

export function attachGrove(twi, state) {
  const display = oled(state)
  const sensors = new Map()
  for (const [addr, update] of [[0x19,acceleration],[0x77,pressure]]) {
    const r = new Uint8Array(256)
    let offset = 0
    sensors.set(addr, {
      write(data) {
        offset = addr === 0x19 ? data[0] & 127 : data[0]
        for (let i = 1; i < data.length; i++) r[offset++ & 255] = data[i]
      },
      read() {
        update(r, state.inputs)
        return () => r[offset++ & 255]
      }
    })
  }
  sensors.set(0x38, {read() {
    const data = climate(state.inputs)
    let index = 0
    return () => data[index++] ?? 255
  }})
  sensors.set(0x3c, {write:display})
  let device, read, data = []
  function finish() {
    if (data.length) device?.write?.(data)
    data = []
  }
  twi.eventHandler = {
    start() { finish(); twi.completeStart() },
    stop() { finish(); twi.completeStop() },
    connectToSlave(addr, write) {
      device = sensors.get(addr)
      read = write ? null : device?.read?.()
      twi.completeConnect(!!device)
    },
    writeByte(b) { data.push(b); twi.completeWrite(true) },
    readByte() { twi.completeRead(read?.() ?? 255) }
  }
}

// Legacy kits have a single-wire DHT11 on D3. Time each pulse in CPU cycles.
export function attachDHT11(cpu, port, inputs) {
  let lowStart = null
  let responding = false
  port.addListener((value, old) => {
    if (inputs.D3 !== -1 || responding) return
    if (!(value & 8) && port.pinState(3) === 0) {
      if (lowStart === null) lowStart = cpu.cycles
      return
    }
    if (!(value & 8) || (old & 8) || lowStart === null) return
    const duration = cpu.cycles - lowStart
    lowStart = null
    if (duration < 16000 * 18) return
    responding = true
    const t = Math.round(Math.abs(inputs.temp) * 10)
    const h = Math.round(inputs.humidity * 10)
    const data = [Math.floor(h/10), h%10, Math.floor(t/10), t%10 | (inputs.temp < 0 ? 128 : 0)]
    data.push(data.reduce((a,b) => a+b) & 255)
    const pulses = [40,80,80]
    for (const b of data) for (let mask=128; mask; mask>>=1) pulses.push(50, b & mask ? 75 : 25)
    pulses.push(50)
    let index = 0
    function next() {
      port.setPin(3, index % 2 === 0)
      if (index < pulses.length) cpu.addClockEvent(next, pulses[index++] * 16)
      else responding = false
    }
    next()
  })
  return () => responding
}
