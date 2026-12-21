import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { createUno } from '../visualize/uno.mjs'

const state = {inputs: {A0:1023, A6:768, A2:256, D6:1}, pins:{}}
let output = ''
const uno = createUno(state, text => output += text, readFileSync('.build/test.bin'))
uno.send('hello\n')
uno.tick(70)
uno.tick(70)
console.log(output)
assert.equal(state.baud, 115200)
assert.equal(output, 'flags=80\r\nARDUINO1\r\n42\r\nhello:768,256,255\r\n')
assert.equal(state.pins[4], 255)
assert.ok(state.pins[5] > 100 && state.pins[5] < 155)
assert.equal(state.pins[13], 0)
assert.equal(state.frequency,440)
state.inputs.D2 = 1
state.inputs.D6 = 0
uno.tick(150)
uno.tick(60)
assert.equal(state.pins[4], 0)
assert.equal(state.pins[5], 0)
assert.equal(state.pins[13], 255)
console.log('Uno compatibility checks passed')
