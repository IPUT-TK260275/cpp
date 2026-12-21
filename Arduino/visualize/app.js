const $ = id => document.getElementById(id)
const extra = []
for (let i=0; i<14; i++) if (i !== 6) extra.push('D'+i)
for (const n of [1,3,4,5,7]) extra.push('A'+n)
for (const key of extra) {
  const label = document.createElement('label')
  label.textContent = key
  const digital = key.startsWith('D')
  const el = document.createElement(digital ? 'select' : 'input')
  if (digital) {
    for (const [text, value] of [['Auto',-1],['LOW',0],['HIGH',1]])
      el.add(new Option(text, value))
  } else Object.assign(el, {type:'number', min:0, max:1023})
  el.id = key
  el.onchange = () => {
    if (!el.value || !el.checkValidity()) return el.reportValidity()
    post('input?' + key + '=' + el.value)
  }
  label.append(el)
  $('pins').append(label)
}
const sensors = [
  ['temp','Temperature (°C)',-40,85,0.1], ['humidity','Humidity (%)',0,100,0.1],
  ['pressure','Pressure (hPa)',300,1100,0.01],
  ...['x','y','z'].map(axis => [axis, 'Acceleration '+axis.toUpperCase()+' (g)',-16,16,0.01])
]
for (const [key, name, min, max, step] of sensors) {
  const label = document.createElement('label')
  label.textContent = name
  label.htmlFor = key
  for (const type of ['range','number']) {
    const el = document.createElement('input')
    Object.assign(el, {type, min, max, step, id:type === 'range' ? key : key+'n'})
    el.setAttribute('aria-label', name + ' ' + type)
    label.append(el)
  }
  $('sensors').append(label)
  bindRange($(key), $(key+'n'), key)
}
function bindRange(slider, number, key) {
  slider.oninput = () => {
    number.value = slider.value
    post('input?' + key + '=' + slider.value)
  }
  number.onchange = () => {
    slider.value = number.value || 0
    slider.oninput()
  }
}

$('screen').onclick = () => $('zoom').showModal()
$('close').onclick = () => $('zoom').close()
$('push').onpointerdown = e => {
  $('push').setPointerCapture(e.pointerId)
  post('input?D6=1')
}
$('push').onlostpointercapture = () => post('input?D6=0')
$('push').onkeydown = e => {
  if (!e.repeat && ['Enter',' '].includes(e.key)) post('input?D6=1')
}
$('push').onkeyup = () => post('input?D6=0')
let lastFrame
function drawOLED(frame) {
  const key = JSON.stringify(frame)
  if (lastFrame === key) return
  lastFrame = key
  const bytes = frame?.on ? atob(frame.pixels) : ''
  const ctx = $('oled').getContext('2d')
  ctx.fillStyle = '#0a1219'
  ctx.fillRect(0,0,128,64)
  ctx.fillStyle = '#abf7ff'
  if (bytes) {
    for (let i = 0; i < 8192; i++) {
      const x = i % 128, y = i >> 7
      const bit = bytes.charCodeAt((y >> 3)*128 + x) & (1 << (y % 8))
      if (!!(frame.all || bit) !== frame.inverse)
        ctx.fillRect(frame.mirror ? 127-x : x, frame.flip ? 63-y : y, 1, 1)
    }
  }
  $('large').getContext('2d').drawImage($('oled'),0,0)
}

let audio, oscillator, volume, audible = false
$('audio').onclick = async () => {
  if (!audio) {
    audio = new AudioContext()
    oscillator = audio.createOscillator()
    volume = audio.createGain()
    volume.gain.value = 0
    oscillator.connect(volume).connect(audio.destination)
    oscillator.start()
  }
  await audio.resume()
  audible = !audible
  $('audio').setAttribute('aria-pressed', audible)
  $('audio').textContent = audible ? 'Sound on' : 'Sound off'
  if (!audible) volume.gain.value = 0
}
function sound(hz) {
  if (!audio) return
  const enabled = audible && hz >= 20 && hz < 20000
  if (enabled) oscillator.frequency.value = hz
  volume.gain.setTargetAtTime(enabled ? 0.04 : 0, audio.currentTime, 0.01)
}
const controls = [
  ['A0','Rotary','Rotary Potentiometer (Analog)','M4 19a10 10 0 1 1 16 0M12 13l5-6M5 9l1 1M12 4v2M3 14h2m14 0h2'],
  ['A6','Light','Light Sensor (Analog)','M17 12a5 5 0 1 1-10 0 5 5 0 1 1 10 0M12 1v3m0 16v3M1 12h3m16 0h3M4 4l2 2m12 12 2 2M4 20l2-2M18 6l2-2'],
  ['A2','Sound','Sound Sensor (Analog)','M9 5a3 3 0 1 1 6 0v6a3 3 0 1 1-6 0ZM5 10v1a7 7 0 0 0 14 0v-1M12 18v4m-4 0h8'],
  ['D6','Button','Digital Button (0 / 1)','M6 9a6 6 0 1 1 12-1M10 15V6a2 2 0 0 1 4 0v5l6 2v5l-2 4h-8l-6-7q0-4 6 0']
]
let session = 0, since = 0, cleared = 0, paused, pending = Promise.resolve(), busy = 0
function post(path) {
  busy++
  pending = pending.then(async () => {
    const res = await fetch('/' + path, { method:'POST' })
    if (!res.ok) throw Error(res.status)
  }).catch(() => statusText('Offline')).finally(() => busy--)
}
for (const [pin, name, detail, icon] of controls) {
  const div = document.createElement('div')
  div.className = 'control'
  div.innerHTML = `<div class="entry"><svg viewBox="0 0 24 24"><path d="${icon}"/></svg>
    <div><h3>${pin} ${name}</h3><small>${detail}</small></div></div>`
  if (pin === 'D6') {
    div.innerHTML += '<div class="adjust" id="switch"><button>0</button><button>1</button></div>'
    div.querySelectorAll('button').forEach((button,i) => button.onclick = () => post('input?D6='+i))
  } else {
    div.innerHTML += `<div class="adjust"><input type="range" id="${pin}" aria-label="${name}" max="1023">
      <input type="number" id="${pin}n" aria-label="${name} value" min="0" max="1023"></div>
      <div class="scale"><span>0</span><span>1023</span></div>`
    const [slider, number] = div.querySelectorAll('input')
    bindRange(slider, number, pin)
  }
  $('controls').append(div)
}
function statusText(text) {
  if (text !== "Running") sound(0)
  $('status').textContent = text
  $('status').classList.toggle('live', text === 'Running')
}
function clearLog() {
  cleared = since
  $('log').replaceChildren()
}
$('clear').onclick = clearLog
$('serial').onsubmit = event => {
  event.preventDefault()
  post('serial?text=' + encodeURIComponent($('message').value + ({LF:"\n",CR:"\r",CRLF:"\r\n",None:""})[$('ending').value]))
  $('message').value = ''
}
$('pause').onclick = () => post('pause')
$('restart').onclick = () => { clearLog(); post('restart') }
$('expand').onclick = () => document.fullscreenElement ? document.exitFullscreen() : $('kit').requestFullscreen()

function render(s) {
  if (session !== s.session) {
    session = s.session
    since = 0
    clearLog()
  }
  statusText(s.stopped ? 'Stopped' : s.paused ? 'Paused' : 'Running')
  $('pause').disabled = s.stopped
  if (paused !== s.paused) {
    paused = s.paused
    $('pause').title = paused ? '再開' : '一時停止'
    $('pause').setAttribute('aria-label', $('pause').title)
    $('pause').querySelector('path').setAttribute('d', paused ? 'M7 5v14l11-7Z' : 'M8 5v14M16 5v14')
  }
  $('baud').textContent = s.baud ? s.baud + ' baud' : '—'
  drawOLED(s.oled)
  sound(s.paused || s.stopped ? 0 : s.frequency)
  $('led').style.opacity = (s.pins[4] || 0) / 255
  $('buzzer').style.opacity = s.pins[5] ? 1 : 0
  $('outputs').textContent = Object.entries(s.pins).map(([pin,v]) => (pin < 14 ? "D"+pin : "A"+(pin-14))+" "+(v === 255 ? 'HIGH' : v || 'LOW')).join(' · ')
  $('pressed').style.opacity = s.inputs.D6
  for (const pin of ['A0','A6','A2',...sensors.map(s=>s[0])]) {
    $(pin).value = s.inputs[pin]
    if (document.activeElement !== $(pin+'n')) $(pin+'n').value = s.inputs[pin]
  }
  for (const key of extra) if (document.activeElement !== $(key)) $(key).value = s.inputs[key]
  Array.from($('switch').children).forEach((b,i) => b.setAttribute('aria-pressed', s.inputs.D6 === i))
  const log = $('log')
  const follow = log.scrollHeight - log.clientHeight - log.scrollTop < 8
  for (const line of s.lines) {
    if (line.id <= cleared) continue
    if (line.id !== since) {
      const row = document.createElement('div')
      const time = document.createElement('time')
      const date = new Date(line.time)
      time.textContent = '[' + date.toTimeString().slice(0,8) + '.' + String(date.getMilliseconds()).padStart(3,'0') + ']'
      row.append(time,document.createElement('span'))
      log.append(row)
      if (log.childElementCount > 500) log.firstChild.remove()
      since = line.id
    }
    log.lastChild.lastChild.textContent = line.text
  }
  if (follow) log.scrollTop = log.scrollHeight
}
async function refresh() {
  const snapshot = pending
  try {
    const res = await fetch('/state?since=' + since + '&session=' + session)
    const state = await res.json()
    if (!busy && snapshot === pending) render(state)
  } catch { statusText('Offline') }
  setTimeout(refresh, 100)
}
refresh()
