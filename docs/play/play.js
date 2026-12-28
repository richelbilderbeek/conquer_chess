// The web page of the online version of Conquer Chess (R39).
// The game logic is the C++ code of the game, compiled to WebAssembly (R39.2, R39.3),
// which this script calls via the functions in web/web_api.cpp
'use strict';

const canvas = document.getElementById('board');
const context = canvas.getContext('2d');
const status_text = document.getElementById('status');
const files = 'abcdefgh';
const n = 8;
const piece_images = {};
let api = null;
let selected = null; // The square of the selected piece, e.g. 'e2'
let targets = []; // The squares the selected piece can go to

// The image of a piece, the same as on the 'Graphics' page
function get_piece_image(race, color, type) {
  const name = race === 'classic' ? `${race}_${color}_${type}_with_contour.png` : `${race}_${color}_${type}.png`;
  if (!(name in piece_images)) {
    const image = new Image();
    // R23.10: the images are next to the page, so that it needs no other files
    image.src = `images/${name}`;
    piece_images[name] = image;
  }
  return piece_images[name];
}

// The top-left corner of a square, e.g. 'a1' is at the bottom left, as white plays from below
function square_to_xy(square) {
  const size = canvas.width / n;
  const x = files.indexOf(square[0]);
  const y = n - Number(square[1]);
  return [x * size, y * size];
}

function xy_to_square(x, y) {
  const size = canvas.width / n;
  const file = Math.floor(x / size);
  const rank = n - Math.floor(y / size);
  if (file < 0 || file >= n || rank < 1 || rank > n) return null;
  return files[file] + rank;
}

function draw(state) {
  const size = canvas.width / n;
  // R39.5: the board
  for (let x = 0; x !== n; ++x) {
    for (let y = 0; y !== n; ++y) {
      context.fillStyle = (x + y) % 2 === 0 ? '#e8d0aa' : '#b08560';
      context.fillRect(x * size, y * size, size, size);
    }
  }
  // The squares the selected piece can go to
  context.fillStyle = 'rgba(80, 200, 80, 0.45)';
  for (const square of targets) {
    const [x, y] = square_to_xy(square);
    context.fillRect(x, y, size, size);
  }
  // R39.5: the pieces, with their health and the moves in progress
  for (const piece of state.pieces) {
    const [x, y] = square_to_xy(piece.square);
    let alpha = 1.0;
    if (piece.action === 'move') {
      // As in the game: a moving piece fades out, then fades in
      alpha = piece.progress < 0.5 ? 1.0 - piece.progress : piece.progress;
    }
    context.globalAlpha = alpha;
    const image = get_piece_image(piece.race, piece.color, piece.type);
    if (image.complete && image.naturalWidth > 0) {
      context.drawImage(image, x + size * 0.1, y + size * 0.15, size * 0.8, size * 0.8);
    } else {
      context.fillStyle = piece.color === 'white' ? '#fff' : '#000';
      context.fillText(piece.type, x + size * 0.2, y + size * 0.6);
    }
    context.globalAlpha = 1.0;
    // The health bar
    context.fillStyle = '#400';
    context.fillRect(x + size * 0.1, y + size * 0.04, size * 0.8, size * 0.07);
    context.fillStyle = '#2c2';
    context.fillRect(x + size * 0.1, y + size * 0.04, size * 0.8 * piece.health, size * 0.07);
    // The move or attack in progress
    if (piece.to) {
      const [tx, ty] = square_to_xy(piece.to);
      context.strokeStyle = piece.action.startsWith('attack') ? '#d22' : '#222';
      context.lineWidth = 3;
      context.beginPath();
      context.moveTo(x + size / 2, y + size / 2);
      context.lineTo(tx + size / 2, ty + size / 2);
      context.stroke();
    }
  }
  // The selected piece
  if (selected) {
    const [x, y] = square_to_xy(selected);
    context.strokeStyle = '#e22';
    context.lineWidth = 4;
    context.strokeRect(x + 2, y + 2, size - 4, size - 4);
  }
  // R39.5: the winner
  if (state.winner === 'white') status_text.textContent = 'You won!';
  else if (state.winner === 'black') status_text.textContent = 'The AI won';
  else if (state.winner === 'draw') status_text.textContent = 'A draw';
  else status_text.textContent = `Time: ${state.time.toFixed(1)} chess moves`;
}

function get_state() {
  return JSON.parse(api.get_state());
}

// R39.4: click a piece, then the square to move or attack it to
canvas.addEventListener('pointerdown', (event) => {
  if (!api) return;
  const rect = canvas.getBoundingClientRect();
  const x = (event.clientX - rect.left) * canvas.width / rect.width;
  const y = (event.clientY - rect.top) * canvas.height / rect.height;
  const square = xy_to_square(x, y);
  if (!square) return;
  if (selected && targets.includes(square)) {
    api.do_action(selected, square);
    selected = null;
    targets = [];
    return;
  }
  const new_targets = JSON.parse(api.get_targets(square));
  if (new_targets.length > 0) {
    selected = square;
    targets = new_targets;
  } else {
    selected = null;
    targets = [];
  }
});

document.getElementById('new_game').addEventListener('click', () => {
  if (!api) return;
  api.new_game();
  selected = null;
  targets = [];
});

let last_time = null;
function frame(time) {
  if (last_time !== null) {
    // At normal game speed, one chess move takes one second
    const dt = Math.min((time - last_time) / 1000.0, 0.25);
    api.tick(dt);
  }
  last_time = time;
  const state = get_state();
  // A piece that is gone, or busy, cannot stay selected
  if (selected && !state.pieces.some((p) => p.square === selected && p.color === 'white' && !p.action)) {
    selected = null;
    targets = [];
  }
  draw(state);
  requestAnimationFrame(frame);
}

createConquerChess().then((module) => {
  api = {
    new_game: module.cwrap('cc_new_game', null, []),
    tick: module.cwrap('cc_tick', null, ['number']),
    do_action: module.cwrap('cc_do_action', 'number', ['string', 'string']),
    get_state: module.cwrap('cc_get_state', 'string', []),
    get_targets: module.cwrap('cc_get_targets', 'string', ['string'])
  };
  requestAnimationFrame(frame);
}).catch((error) => {
  status_text.textContent = `Cannot start the game: ${error}`;
});
