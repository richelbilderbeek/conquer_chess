---
tags:
  - chess engines
  - checkmate
---

# Chess engines

Conquer Chess uses two chess engines to determine if a player is checkmated
([R9.18](requirements.md#r9-game)).
This page describes both engines
and documents the corner cases where they disagreed,
so that a human can check these (R4.21).

## The engines

Engine     |Code|Description
-----------|----|-----------
`claude`   |[`is_checkmate_claude`](https://github.com/richelbilderbeek/conquer_chess/blob/f84cd87651eadb2d910a4a65f5786f9da3ac9f17/src/pieces.cpp#L1268)|A hand-coded algorithm in this repository ([R9.21](requirements.md#r9-game)). It is used by default, as it is the fastest ([R9.20](requirements.md#r9-game))
`disservin`|[`is_checkmate_disservin`](https://github.com/richelbilderbeek/conquer_chess/blob/f84cd87651eadb2d910a4a65f5786f9da3ac9f17/src/pieces.cpp#L1330)|Uses [the chess library by Disservin](https://github.com/Disservin/chess-library) ([R9.19](requirements.md#r9-game)), which has been tested more extensively

The `claude` engine determines if a player is in check,
then tries every move of every piece of that player:
if no move gets the king out of check, it is checkmate.

The `disservin` engine converts the position to a FEN string,
then asks the chess library if the game is over by checkmate.

In debug mode, the game checks that both engines agree
([R9.22](requirements.md#r9-game)), in
[`is_checkmate`](https://github.com/richelbilderbeek/conquer_chess/blob/f84cd87651eadb2d910a4a65f5786f9da3ac9f17/src/pieces.cpp#L1161).
If they disagree, the `disservin` engine is assumed to be correct
and the game writes a test with that position
([R9.29](requirements.md#r9-game)).
The corner cases below were found this way.

## Corner cases

### A rook moves through a piece, a knight jumps twice

Found when replaying the games of Hans Berliner
([R2.12](requirements.md#r2-technical)): this is the final position of
the game Berliner versus Almgren, Pittsburgh 1946,
after white moved the rook from f6 to h6.
It is black to move.
The white rook on h6 gives check to the black king on h8:

[![The position, black to move](chess_engines/rook_through_piece_position.png)](chess_engines/rook_through_piece_position.png)

The FEN string of this position is
`5r1k/r4P2/3qb2R/1p1n3N/p2pB3/4p3/PP5P/6RK b - - 0 1`.

This is checkmate: the king cannot go to g7, g8 or h7,
and no black piece can capture the rook on h6
or block the check on h7.

The outcome of both engines:

Engine     |Before the fix|After the fix
-----------|--------------|-------------
`claude`   |Not checkmate |Checkmate
`disservin`|Checkmate     |Checkmate

Before the fix, the `claude` engine found two moves out of check,
which are illegal, shown as red arrows below:

- the black rook blocks on h7, by moving through the white pawn on f7
- the black knight blocks on h7, by jumping twice from d5

[![The illegal moves that the claude engine allowed](chess_engines/rook_through_piece_claude_before.png)](chess_engines/rook_through_piece_claude_before.png)

The fix is that a queen, rook or bishop cannot move over any piece,
and that a knight jumps only once, when finding a move out of check.

This position is tested in
[`test_pieces`, in `src/pieces.cpp`](https://github.com/richelbilderbeek/conquer_chess/blob/f84cd87651eadb2d910a4a65f5786f9da3ac9f17/src/pieces.cpp#L1596).
