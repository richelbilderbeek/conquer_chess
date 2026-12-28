# Play online

You can play Conquer Chess in your web browser:

- [Play Conquer Chess online](play/index.html)

In the online version, you play white against the AI opponent,
in real time: there are no turns.
Click one of your pieces, then click the square to move or attack it to.

The online version uses the same game logic as the game you can download
(R39.3): the C++ code of the game is compiled to WebAssembly by
[Emscripten](https://emscripten.org/).
This is done by a CI script, as the repository holds no WebAssembly code (R39.2).

The online version is a demo of the game (R39.6):
it only has the 'Game' screen, and you always play against the AI.
There are no menus and no sound.
To play against a friend, download the game from
[the releases](https://github.com/richelbilderbeek/conquer_chess/releases).
