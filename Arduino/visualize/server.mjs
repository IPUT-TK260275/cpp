import { limits, defaults } from './grove.mjs'
import { createServer } from 'node:http'
import { spawn } from 'node:child_process'
import { existsSync, readFileSync, writeFileSync } from 'node:fs'
import { createUno, eeprom } from './uno.mjs'

const storage = '.build/eeprom.bin'
if (existsSync(storage)) eeprom.memory.set(readFileSync(storage))
process.on('exit', () => {
  if (origin && existsSync('.build')) writeFileSync(storage, eeprom.memory)
})
for (const signal of ['SIGTERM','SIGINT']) process.on(signal, () => process.exit())

const assets = new Map([
  ['/', 'text/html; charset=utf-8'], ['/app.js', 'text/javascript'],
  ['/style.css', 'text/css'], ['/board.png', 'image/png']
])
const inputs = {...defaults}
let uno, state, origin, lineId = 0
function restart() {
  state = { session: Date.now(), inputs, paused: false, stopped: false, baud: 0, pins: {}, lines: [] }
  uno = createUno(state, chunk => {
    const time = Date.now()
    const parts = chunk.replaceAll('\r','').split('\n')
    for (let i = 0; i < parts.length; i++) {
      if (i === parts.length - 1 && !parts[i]) break
      let last = state.lines.at(-1)
      if (!last || last.done) {
        last = { id: ++lineId, time, text: '' }
        state.lines.push(last)
        if (state.lines.length > 500) state.lines.shift()
      }
      last.text = (last.text + parts[i]).slice(-2048)
      last.done = i < parts.length - 1
    }
  })
}

const server = createServer((req, res) => {
  const url = new URL(req.url, origin)
  const path = url.pathname
  res.setHeader('Cache-Control', 'no-store')
  if (req.headers.host !== new URL(origin).host) return res.writeHead(403).end()
  if (assets.has(path)) {
    res.setHeader('Content-Type', assets.get(path))
    return res.end(readFileSync(new URL('.' + (path === '/' ? '/index.html' : path), import.meta.url)))
  }
  if (req.method === 'POST' && req.headers.origin === origin) {
    if (path === '/restart') restart()
    if (path === '/pause') state.paused = !state.paused
    if (path === '/input') {
      for (const key of Object.keys(inputs)) {
        const n = Number(url.searchParams.get(key))
        const [min,max] = limits[key]
        if (url.searchParams.has(key) && Number.isFinite(n) && n >= min && n <= max &&
            (!'AD'.includes(key[0]) || Number.isInteger(n)))
          inputs[key] = n
      }
    }
    if (path === '/serial' && !uno.send(url.searchParams.get('text') || ''))
      return res.writeHead(429).end()
    return res.writeHead(204).end()
  }
  if (path !== '/state') return res.writeHead(404).end()
  const since = Number(url.searchParams.get("session")) === state.session ? Number(url.searchParams.get("since")) : 0
  res.setHeader('Content-Type','application/json')
  res.end(JSON.stringify({ ...state, lines: state.lines.filter(line => line.id >= since) }))
})
server.on('error', err => {
  console.error(err.code === 'EADDRINUSE' ? 'Port busy. Try make run PORT=8081' : err)
  process.exitCode = 1
})
server.listen(Number(process.env.PORT || 8080), '127.0.0.1', () => {
  origin = 'http://127.0.0.1:' + server.address().port
  console.log('Grove Visualizer  ' + origin + '  (Ctrl+C to stop)')
  restart()
  let previous = performance.now()
  setInterval(() => {
    const now = performance.now()
    try { uno.tick(Math.min(20, now - previous)) }
    catch (err) { state.stopped = true; console.error(err) }
    previous = now
  }, 4)
  if (process.env.OPEN !== '0') {
    const opener = process.platform === 'darwin' ? 'open' :
      process.env.WSL_DISTRO_NAME ? 'explorer.exe' : 'xdg-open'
    spawn(opener, [origin], { stdio: 'ignore' }).on('error', () => {}).unref()
  }
})
