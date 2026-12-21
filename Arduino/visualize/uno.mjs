import { attachGrove, attachDHT11, defaults } from './grove.mjs'
import avr from '../.tools/avr8js/dist/cjs/index.js'
import { readFileSync } from 'node:fs'

const hz = 16_000_000
export const eeprom = new avr.EEPROMMemoryBackend(1024)

export function createUno(state, onText, firmware = readFileSync('.build/sketch.bin')) {
  const flash = new Uint16Array(16384)
  new Uint8Array(flash.buffer).set(firmware)
  const cpu = new avr.CPU(flash, 2048)
  const ports = [avr.portDConfig, avr.portBConfig, avr.portCConfig].map(config => new avr.AVRIOPort(cpu, config))
  for (const config of [avr.timer0Config, avr.timer1Config, avr.timer2Config])
    new avr.AVRTimer(cpu, config)
  new avr.AVREEPROM(cpu, eeprom)
  new avr.AVRSPI(cpu, avr.spiConfig, hz)
  for (const [key, value] of Object.entries(defaults)) state.inputs[key] ??= value
  attachGrove(new avr.AVRTWI(cpu, avr.twiConfig, hz), state)
  const dhtBusy = attachDHT11(cpu, ports[0], state.inputs)
  const adc = new avr.AVRADC(cpu, avr.adcConfig)
  const uart = new avr.AVRUSART(cpu, avr.usart0Config, hz)
  const decoder = new TextDecoder()
  const bytes = [], incoming = []
  uart.onByteTransmit = byte => bytes.push(byte)
  function receive() {
    if (incoming.length && uart.rxEnable && uart.writeByte(incoming[0])) incoming.shift()
  }
  uart.onRxComplete = receive

  // Integrate the high time across each display interval, including PWM and tone().
  const pins = Array.from({length:20}, (_, n) => ({
    port: ports[n < 8 ? 0 : n < 14 ? 1 : 2], bit: n < 8 ? n : n < 14 ? n-8 : n-14,
    last: 0, high: 0
  }))
  let sampleStart = 0
  let lastRise = 0, period = 0
  function drive(n) {
    if (n === 3 && dhtBusy()) return
    const {port, bit} = pins[n]
    const level = state.inputs['D'+n]
    port.setPin(bit, level === -1 ? port.pinState(bit) === avr.PinState.InputPullUp : !!level)
  }
  for (const port of ports) {
    const group = pins.filter(p => p.port === port)
    port.addListener((value, old) => {
      for (const p of group) {
        const mask = 1 << p.bit
        if (p.port !== ports[2] && p.port.pinState(p.bit) >= avr.PinState.Input)
          drive(p.bit + (port === ports[1] ? 8 : 0))
        if ((value ^ old) & mask) {
          if (p === pins[5] && (value & mask)) {
            period = cpu.cycles - lastRise
            lastRise = cpu.cycles
          }
          if (old & mask) p.high += cpu.cycles - p.last
          p.last = cpu.cycles
        }
      }
    })
  }
  function sample() {
    const elapsed = cpu.cycles - sampleStart
    pins.forEach((p, n) => {
      const mode = p.port.pinState(p.bit)
      if (mode === avr.PinState.High) p.high += cpu.cycles - p.last
      if (mode <= avr.PinState.High) state.pins[n] = Math.round(255 * p.high / elapsed)
      else delete state.pins[n]
      p.last = cpu.cycles
      p.high = 0
    })
    state.frequency = period > 0 && cpu.cycles - lastRise < 2 * period && state.pins[5] ? Math.round(hz / period) : 0
    sampleStart = cpu.cycles
  }

  let target = 0
  return {
    send(text) {
      const data = Buffer.from(text)
      if (incoming.length + data.length > 4096) return false
      incoming.push(...data)
      return true
    },
    tick(ms) {
      if (state.paused || state.stopped) return
      for (let n=0; n<14; n++) drive(n)
      for (let channel=0; channel<8; channel++) {
        const value = state.inputs['A' + channel]
        adc.channelValues[channel] = value * 5 / 1024
        if (channel < 6) ports[2].setPin(channel, value >= 512)
      }
      receive()
      target += ms * hz / 1000
      while (cpu.cycles < target) {
        avr.avrInstruction(cpu)
        cpu.tick()
      }
      if (cpu.cycles - sampleStart >= hz / 25) sample()
      if (uart.txEnable || uart.rxEnable) {
        const rate = uart.baudRate
        state.baud = [300,1200,2400,4800,9600,19200,38400,57600,115200,230400].find(
          nominal => Math.abs(nominal - rate) < nominal * .04) || rate
      } else state.baud = 0
      if (bytes.length) {
        onText(decoder.decode(Uint8Array.from(bytes), {stream:true}))
        bytes.length = 0
      }
    }
  }
}
