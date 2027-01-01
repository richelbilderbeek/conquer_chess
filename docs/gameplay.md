---
tags:
  - gameplay
  - tutorial
---

# Gameplay

This page describes how to play Conquer Chess.

## Main menu

[![Main menu screen v0.8](screenshots/20250619_1.jpg)](screenshots/20250619_1.jpg)

The main menu is where you start. Here you can go to the game lobby,
change the settings of the game or view information about the game.

We need to go through the lobby to start the game.

To go to the lobby:

- Press 'S'
- Navigate to the Start button with the arrow keys and press Enter
- Click on the Start button

## Lobby

[![Lobby screen v0.8](screenshots/20250619_2.jpg)](screenshots/20250619_2.jpg)

The lobby is where the match is set up.
Here the two players pick who plays which side
and which races they use.

The effect of each side is simple: white, like in regular chess, can start,
where black has to wait one chess move.

Side |Waiting time before first move
-----|-------------------------------
White|None
Black|One chess move

There are multiple differences between the races.
Here is a general overview of the races:

Logo                                        |Race    |Description
--------------------------------------------|--------|--------------------
[![Classic logo](classic_logo_128_x_128.jpg)](classic_logo_128_x_128.jpg) |Classic |Regular chess pieces
[![Kingdom logo](kingdom_logo_128_x_128.jpg)](kingdom_logo_128_x_128.jpg) |Kingdom |Human-like race
[![Rooxx logo](rooxx_logo_128_x_128.jpg)](rooxx_logo_128_x_128.jpg)     |Rooxx   |Advanced alien race
[![Spawn logo](spawn_logo_128_x_128.jpg)](spawn_logo_128_x_128.jpg)     |Spawn   |Primitive alien race

The first difference between the races is the ability to withstand
damage:

<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

Race    |Maximum health [1] |Maximum shield [2]|Other features
--------|-------------------|------------------|------------------
Classic |1.0                |0.0               |None
Kingdom |1.0                |0.0               |None
Rooxx   |0.4                |0.4               |Regenerates 0.1 shield per chess move `[4]`
Spawn   |0.5                |0.0               |Regenerates 0.25 health per chess move `[3]`

<!-- markdownlint-enable MD013 -->

- `[1]` From [the requirements](requirements.md#fide-requirements) rule `F1.2.CC.4`
- `[2]` From [the requirements](requirements.md#fide-requirements) rule `F1.2.CC.5`
- `[3]` From [the requirements](requirements.md#fide-requirements) rule `F1.2.CC.6`
- `[4]` From [the requirements](requirements.md#fide-requirements) rule `F1.2.CC.7`


Why the races have these numbers is described on the
[Balance](balance.md) page.

The second difference between the races is the ability to move and attack:

Race    |Movement speed [1] |Attack speed [2]
--------|-------------------|------------------
Classic |1                  |1.0
Kingdom |1.0                |1.0
Rooxx   |0.9                |1.125
Spawn   |1.1                |1.5

- `[1]` From [the requirements](requirements.md#fide-requirements) rule `F1.2.CC.8`
- `[2]` From [the requirements](requirements.md#fide-requirements) rule `F1.2.CC.9`

The third difference between the races is the effect of a piece being
protected by another piece:

  Race    |Effect of being protected `[1]`
  --------|-------------------------------
  Classic |None
  Rooxx   |Increase movement speed by 20%
  Kingdom |Heal at a rate of 0.25 health per time unit
  Spawn   |Increase attack rate by 20%

- `[1]` From [the requirements](requirements.md#fide-requirements) rule `F1.2.CC.10`

When both players are ready, there is a countdown and the game starts.

## Game

[![Game screen v0.8](screenshots/20250622_3.jpg)](screenshots/20250622_3.jpg)

The goal of the game is to:

- put the king of the opponent into a checkmate (as per regular chess)
- kill the king of the opponent, by attacking it until its health reaches zero

The game is timed in chess moves.
This time is shown directly below the board.

The pieces move exactly the same as in regular chess.

In general, moving a piece takes one chess move (as per regular chess):
it takes just as long to move a pawn one square forward,
as to move a queen across the board.
However, the races differ in their movement speed,
see [the requirements](requirements.md#fide-requirements).

If two pieces attempt to move to the same square (due to realtime speed),
the earlier piece will arrive at that square,
where the later piece will go back to its original square.

Capturing a piece takes one chess move (as per regular chess):
when a piece starts attacking, it will take one time unit
to lower the health of the attacked piece to zero.
When the health of the attacked piece reaches zero,
the attacker instantaneously moves to the square of the
captured piece.

If multiple pieces attack the same square (due to realtime speed),
the attacked piece will lose health faster.
:construction: It is the first attacker that will move to the square.

Like regular chess, a move, once started, cannot be stopped or undone.
Think before you do a move!

Castling works the same as in regular chess: one cannot castle
when in check, going through check, when the king has moved
or when the partnering rook has moved.

Detailed rules can be found in [the requirements](requirements.md#fide-requirements).

### In-game statistics

[![The in-game statistics](screenshots/in_game_statistics.jpg)](screenshots/in_game_statistics.jpg)

Below the board, the game shows some statistics,
so that the players can see how the game is going:

- Time (hourglass): the in-game time, in chess moves
- Value (red, dollar sign): the total value of the pieces of a player,
  as a fraction of the value at the start of the game.
  A pawn is worth 1, a knight and a bishop 3, a rook 5, a queen 10
- Activity (green, flag): the fraction of the pieces of a player
  that are doing something, such as moving or attacking
- Protectedness (blue, shield): the fraction of the pieces of a player
  that are protected by another piece of the same player

Each statistic has three bars:

- The top bar compares the two players:
  the lighter part is the share of white,
  the darker part is the share of black
- The middle bar shows the value for white, from 0 to 1
- The bottom bar shows the value for black, from 0 to 1

The statistics are updated continuously during the game.
The 'Replay' screen shows how these statistics changed over time.

## Pieces

Each race has its own pieces.
The pieces of all races move as in regular chess.
Click on an image to see its file in the repository.

### Classic

White piece|White portrait|Black piece|Black portrait|Description
-----------|--------------|-----------|--------------|-----------
[![Classic white king](images/pieces/classic_white_king_with_contour.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/classic_white_king_with_contour.png)|[![Classic white king portrait](images/pieces/classic_white_king_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/classic_white_king_portrait.jpg)|[![Classic black king](images/pieces/classic_black_king_with_contour.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/classic_black_king_with_contour.png)|[![Classic black king portrait](images/pieces/classic_black_king_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/classic_black_king_portrait.jpg)|Classic king. Special powers: :construction: not implemented yet
[![Classic white queen](images/pieces/classic_white_queen_with_contour.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/classic_white_queen_with_contour.png)|[![Classic white queen portrait](images/pieces/classic_white_queen_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/classic_white_queen_portrait.jpg)|[![Classic black queen](images/pieces/classic_black_queen_with_contour.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/classic_black_queen_with_contour.png)|[![Classic black queen portrait](images/pieces/classic_black_queen_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/classic_black_queen_portrait.jpg)|Classic queen. Special powers: :construction: not implemented yet
[![Classic white rook](images/pieces/classic_white_rook_with_contour.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/classic_white_rook_with_contour.png)|[![Classic white rook portrait](images/pieces/classic_white_rook_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/classic_white_rook_portrait.jpg)|[![Classic black rook](images/pieces/classic_black_rook_with_contour.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/classic_black_rook_with_contour.png)|[![Classic black rook portrait](images/pieces/classic_black_rook_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/classic_black_rook_portrait.jpg)|Classic rook. Special powers: :construction: not implemented yet
[![Classic white bishop](images/pieces/classic_white_bishop_with_contour.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/classic_white_bishop_with_contour.png)|[![Classic white bishop portrait](images/pieces/classic_white_bishop_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/classic_white_bishop_portrait.jpg)|[![Classic black bishop](images/pieces/classic_black_bishop_with_contour.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/classic_black_bishop_with_contour.png)|[![Classic black bishop portrait](images/pieces/classic_black_bishop_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/classic_black_bishop_portrait.jpg)|Classic bishop. Special powers: :construction: not implemented yet
[![Classic white knight](images/pieces/classic_white_knight_with_contour.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/classic_white_knight_with_contour.png)|[![Classic white knight portrait](images/pieces/classic_white_knight_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/classic_white_knight_portrait.jpg)|[![Classic black knight](images/pieces/classic_black_knight_with_contour.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/classic_black_knight_with_contour.png)|[![Classic black knight portrait](images/pieces/classic_black_knight_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/classic_black_knight_portrait.jpg)|Classic knight. Special powers: :construction: not implemented yet
[![Classic white pawn](images/pieces/classic_white_pawn_with_contour.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/classic_white_pawn_with_contour.png)|[![Classic white pawn portrait](images/pieces/classic_white_pawn_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/classic_white_pawn_portrait.jpg)|[![Classic black pawn](images/pieces/classic_black_pawn_with_contour.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/classic_black_pawn_with_contour.png)|[![Classic black pawn portrait](images/pieces/classic_black_pawn_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/classic_black_pawn_portrait.jpg)|Classic pawn. Special powers: :construction: not implemented yet

### Kingdom

White piece|White portrait|Black piece|Black portrait|Description
-----------|--------------|-----------|--------------|-----------
[![Kingdom white king](images/pieces/kingdom_white_king.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/kingdom_white_king.png)|[![Kingdom white king portrait](images/pieces/kingdom_white_king_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/kingdom_white_king_portrait.jpg)|[![Kingdom black king](images/pieces/kingdom_black_king.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/kingdom_black_king.png)|[![Kingdom black king portrait](images/pieces/kingdom_black_king_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/kingdom_black_king_portrait.jpg)|Kingdom king. Special powers: :construction: not implemented yet
[![Kingdom white queen](images/pieces/kingdom_white_queen.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/kingdom_white_queen.png)|[![Kingdom white queen portrait](images/pieces/kingdom_white_queen_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/kingdom_white_queen_portrait.jpg)|[![Kingdom black queen](images/pieces/kingdom_black_queen.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/kingdom_black_queen.png)|[![Kingdom black queen portrait](images/pieces/kingdom_black_queen_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/kingdom_black_queen_portrait.jpg)|Kingdom queen. Special powers: :construction: not implemented yet
[![Kingdom white rook](images/pieces/kingdom_white_rook.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/kingdom_white_rook.png)|[![Kingdom white rook portrait](images/pieces/kingdom_white_rook_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/kingdom_white_rook_portrait.jpg)|[![Kingdom black rook](images/pieces/kingdom_black_rook.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/kingdom_black_rook.png)|[![Kingdom black rook portrait](images/pieces/kingdom_black_rook_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/kingdom_black_rook_portrait.jpg)|Kingdom rook. Special powers: :construction: not implemented yet
[![Kingdom white bishop](images/pieces/kingdom_white_bishop.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/kingdom_white_bishop.png)|[![Kingdom white bishop portrait](images/pieces/kingdom_white_bishop_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/kingdom_white_bishop_portrait.jpg)|[![Kingdom black bishop](images/pieces/kingdom_black_bishop.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/kingdom_black_bishop.png)|[![Kingdom black bishop portrait](images/pieces/kingdom_black_bishop_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/kingdom_black_bishop_portrait.jpg)|Kingdom bishop. Special powers: :construction: not implemented yet
[![Kingdom white knight](images/pieces/kingdom_white_knight.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/kingdom_white_knight.png)|[![Kingdom white knight portrait](images/pieces/kingdom_white_knight_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/kingdom_white_knight_portrait.jpg)|[![Kingdom black knight](images/pieces/kingdom_black_knight.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/kingdom_black_knight.png)|[![Kingdom black knight portrait](images/pieces/kingdom_black_knight_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/kingdom_black_knight_portrait.jpg)|Kingdom knight. Special powers: :construction: not implemented yet
[![Kingdom white pawn](images/pieces/kingdom_white_pawn.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/kingdom_white_pawn.png)|[![Kingdom white pawn portrait](images/pieces/kingdom_white_pawn_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/kingdom_white_pawn_portrait.jpg)|[![Kingdom black pawn](images/pieces/kingdom_black_pawn.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/kingdom_black_pawn.png)|[![Kingdom black pawn portrait](images/pieces/kingdom_black_pawn_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/kingdom_black_pawn_portrait.jpg)|Kingdom pawn. Special powers: :construction: not implemented yet

### Rooxx

White piece|White portrait|Black piece|Black portrait|Description
-----------|--------------|-----------|--------------|-----------
[![Rooxx white king](images/pieces/rooxx_white_king.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/rooxx_white_king.png)|[![Rooxx white king portrait](images/pieces/rooxx_white_king_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/rooxx_white_king_portrait.jpg)|[![Rooxx black king](images/pieces/rooxx_black_king.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/rooxx_black_king.png)|[![Rooxx black king portrait](images/pieces/rooxx_black_king_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/rooxx_black_king_portrait.jpg)|Rooxx king. Special powers: :construction: not implemented yet
[![Rooxx white queen](images/pieces/rooxx_white_queen.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/rooxx_white_queen.png)|[![Rooxx white queen portrait](images/pieces/rooxx_white_queen_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/rooxx_white_queen_portrait.jpg)|[![Rooxx black queen](images/pieces/rooxx_black_queen.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/rooxx_black_queen.png)|[![Rooxx black queen portrait](images/pieces/rooxx_black_queen_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/rooxx_black_queen_portrait.jpg)|Rooxx queen. Special powers: :construction: not implemented yet
[![Rooxx white rook](images/pieces/rooxx_white_rook.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/rooxx_white_rook.png)|[![Rooxx white rook portrait](images/pieces/rooxx_white_rook_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/rooxx_white_rook_portrait.jpg)|[![Rooxx black rook](images/pieces/rooxx_black_rook.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/rooxx_black_rook.png)|[![Rooxx black rook portrait](images/pieces/rooxx_black_rook_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/rooxx_black_rook_portrait.jpg)|Rooxx rook. Special powers: :construction: not implemented yet
[![Rooxx white bishop](images/pieces/rooxx_white_bishop.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/rooxx_white_bishop.png)|[![Rooxx white bishop portrait](images/pieces/rooxx_white_bishop_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/rooxx_white_bishop_portrait.jpg)|[![Rooxx black bishop](images/pieces/rooxx_black_bishop.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/rooxx_black_bishop.png)|[![Rooxx black bishop portrait](images/pieces/rooxx_black_bishop_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/rooxx_black_bishop_portrait.jpg)|Rooxx bishop. Special powers: :construction: not implemented yet
[![Rooxx white knight](images/pieces/rooxx_white_knight.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/rooxx_white_knight.png)|[![Rooxx white knight portrait](images/pieces/rooxx_white_knight_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/rooxx_white_knight_portrait.jpg)|[![Rooxx black knight](images/pieces/rooxx_black_knight.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/rooxx_black_knight.png)|[![Rooxx black knight portrait](images/pieces/rooxx_black_knight_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/rooxx_black_knight_portrait.jpg)|Rooxx knight. Special powers: :construction: not implemented yet
[![Rooxx white pawn](images/pieces/rooxx_white_pawn.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/rooxx_white_pawn.png)|[![Rooxx white pawn portrait](images/pieces/rooxx_white_pawn_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/rooxx_white_pawn_portrait.jpg)|[![Rooxx black pawn](images/pieces/rooxx_black_pawn.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/rooxx_black_pawn.png)|[![Rooxx black pawn portrait](images/pieces/rooxx_black_pawn_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/rooxx_black_pawn_portrait.jpg)|Rooxx pawn. Special powers: :construction: not implemented yet

### Spawn

White piece|White portrait|Black piece|Black portrait|Description
-----------|--------------|-----------|--------------|-----------
[![Spawn white king](images/pieces/spawn_white_king.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/spawn_white_king.png)|[![Spawn white king portrait](images/pieces/spawn_white_king_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/spawn_white_king_portrait.jpg)|[![Spawn black king](images/pieces/spawn_black_king.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/spawn_black_king.png)|[![Spawn black king portrait](images/pieces/spawn_black_king_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/spawn_black_king_portrait.jpg)|Spawn king. Special powers: :construction: not implemented yet
[![Spawn white queen](images/pieces/spawn_white_queen.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/spawn_white_queen.png)|[![Spawn white queen portrait](images/pieces/spawn_white_queen_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/spawn_white_queen_portrait.jpg)|[![Spawn black queen](images/pieces/spawn_black_queen.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/spawn_black_queen.png)|[![Spawn black queen portrait](images/pieces/spawn_black_queen_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/spawn_black_queen_portrait.jpg)|Spawn queen. Special powers: :construction: not implemented yet
[![Spawn white rook](images/pieces/spawn_white_rook.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/spawn_white_rook.png)|[![Spawn white rook portrait](images/pieces/spawn_white_rook_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/spawn_white_rook_portrait.jpg)|[![Spawn black rook](images/pieces/spawn_black_rook.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/spawn_black_rook.png)|[![Spawn black rook portrait](images/pieces/spawn_black_rook_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/spawn_black_rook_portrait.jpg)|Spawn rook. Special powers: :construction: not implemented yet
[![Spawn white bishop](images/pieces/spawn_white_bishop.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/spawn_white_bishop.png)|[![Spawn white bishop portrait](images/pieces/spawn_white_bishop_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/spawn_white_bishop_portrait.jpg)|[![Spawn black bishop](images/pieces/spawn_black_bishop.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/spawn_black_bishop.png)|[![Spawn black bishop portrait](images/pieces/spawn_black_bishop_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/spawn_black_bishop_portrait.jpg)|Spawn bishop. Special powers: :construction: not implemented yet
[![Spawn white knight](images/pieces/spawn_white_knight.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/spawn_white_knight.png)|[![Spawn white knight portrait](images/pieces/spawn_white_knight_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/spawn_white_knight_portrait.jpg)|[![Spawn black knight](images/pieces/spawn_black_knight.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/spawn_black_knight.png)|[![Spawn black knight portrait](images/pieces/spawn_black_knight_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/spawn_black_knight_portrait.jpg)|Spawn knight. Special powers: :construction: not implemented yet
[![Spawn white pawn](images/pieces/spawn_white_pawn.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/spawn_white_pawn.png)|[![Spawn white pawn portrait](images/pieces/spawn_white_pawn_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/spawn_white_pawn_portrait.jpg)|[![Spawn black pawn](images/pieces/spawn_black_pawn.png){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/pieces/spawn_black_pawn.png)|[![Spawn black pawn portrait](images/pieces/spawn_black_pawn_portrait.jpg){ width="64" height="64" }](https://github.com/richelbilderbeek/conquer_chess/blob/main/resources/textures/portraits/spawn_black_pawn_portrait.jpg)|Spawn pawn. Special powers: :construction: not implemented yet
