import { readFileSync } from 'node:fs'
import { createUno } from '../visualize/uno.mjs'
import assert from 'node:assert/strict'
const state = {inputs:{x:0.5,y:-0.25,z:1},pins:{}}
let result = ''
const uno = createUno(state, text => result += text, readFileSync('.build/grove.bin'))
for (let i=0;i<40;i++) uno.tick(100)
assert.equal(result, [
  'xyz 0.50 -0.25 1.00', 'bmp 24.00 101325', 'spl 24.00 101325.00',
  'dht20 24.00 55.00', 'dht11 24.00 55.00', ''
].join('\r\n'))
assert.equal(state.oled.on, true)
const ram = Buffer.from(state.oled.pixels, 'base64')
assert.equal(ram.length,1024)
assert.deepEqual([...ram.subarray(0,8)], [0,60,66,66,82,82,52,0])
console.log('Grove sensor and OLED checks passed')
