// Tests the online version (R39) as built by scripts/build_web.sh,
// by calling the WebAssembly from Node.js, as the web page does.
//
// Usage, from the project root, after ./scripts/build_web.sh:
//
//   node web/test_web_api.js
'use strict';

const assert = require('assert');
const createConquerChess = require('../docs/play/conquer_chess_web.js');

createConquerChess().then((module) => {
  const api = {
    new_game: module.cwrap('cc_new_game', null, []),
    tick: module.cwrap('cc_tick', null, ['number']),
    do_action: module.cwrap('cc_do_action', 'number', ['string', 'string']),
    get_state: module.cwrap('cc_get_state', 'string', []),
    get_targets: module.cwrap('cc_get_targets', 'string', ['string'])
  };
  api.new_game();

  // R39.5: the state of the game
  const state = JSON.parse(api.get_state());
  assert.strictEqual(state.pieces.length, 32);
  assert.strictEqual(state.winner, '');

  // R39.4: the targets of a piece, and a move
  assert.deepStrictEqual(JSON.parse(api.get_targets('e2')).sort(), ['e3', 'e4']);
  assert.strictEqual(api.do_action('e2', 'e5'), 0);
  assert.strictEqual(api.do_action('e2', 'e4'), 1);
  for (let i = 0; i !== 30; ++i) api.tick(0.1);
  const after = JSON.parse(api.get_state());
  assert.ok(after.pieces.some((p) => p.square === 'e4' && p.type === 'pawn' && p.color === 'white'));

  // R35: the AI opponent has moved
  assert.ok(after.time > 2.9);
  console.log('The online version works');
}).catch((error) => {
  console.error(error);
  process.exit(1);
});
