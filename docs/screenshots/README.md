# Screenshots

## v0.31

[![The main menu](v0_31/main_menu.jpg)](v0_31/main_menu.jpg)

> The main menu: the icon at the top-right that switches the theme
> now has a thick outline, so it is clearly visible

[![The lobby](v0_31/lobby.jpg)](v0_31/lobby.jpg)

> The lobby: the names are in standard line edits,
> the title has a dark background, and the 'AI' player is always ready

Also new:

- Steam achievements, for the Linux build on Steam
- Watching the replay at the end of a game no longer freezes the game
- The AI attacks pieces of higher value
- Castling in Chess960
- Game controllers can be used by players that use the keyboard
- When started from a terminal, the game shows
  where the crash log and the replays are stored

## v0.30

[![The main menu in the Rooxx theme](v0_30/rooxx_theme.jpg)](v0_30/rooxx_theme.jpg)

> The main menu in the Rooxx theme.
> The icon at the top-right switches to the next theme

[![The lobby](v0_30/lobby.jpg)](v0_30/lobby.jpg)

> The lobby: the right player is 'AI' by default and both cursors start at 'Ready'

Also new:

- Four themes, as on the website: Classic, Kingdom, Rooxx and Spawn
- A quicker lobby: long names fit, the right player is 'AI',
  the cursors start at 'Ready', and choices are kept for a rematch
- Pieces show if they regenerate their health (a green plus)
  or their shield (a cyan plus)
- Chess960 is in the table of starting positions,
  and each new game gets a new random position
- The website shows where the error log is, for each operating system

## v0.29

[![Chess960](v0_29/chess960.jpg)](v0_29/chess960.jpg)

> A game of Chess960: the pieces on the back rank are shuffled

Also new:

- Chess960 can be picked as the starting position, in Options, Laws
- Each release is also uploaded to Steam
- The desktop versions are uploaded to itch.io again, instead of the online version

## v0.28

[![Transparent pieces](v0_28/transparent_pieces.jpg)](v0_28/transparent_pieces.jpg)

> The pieces have a transparent background

Also new:

- A demo of the game could be played online, in a web browser.
  It was removed again in the next version
- The pieces take much less space: 3 MB instead of 20 MB

## v0.27

[![The new piece sets](v0_27/piece_sets.jpg)](v0_27/piece_sets.jpg)

> The pieces of Kingdom, Rooxx and Spawn are redone:
> each piece shows its chess symbol, and a white piece looks like its black version

[![The new pieces in a game](v0_27/matching_pieces.jpg)](v0_27/matching_pieces.jpg)

> Kingdom against Spawn

Also new:

- CMake is the only build system
- Each release is also uploaded to itch.io

## v0.26

[![A crash report](v0_26/crash_report.jpg)](v0_26/crash_report.jpg)

> After a crash, the next start shows a crash report,
> that can be reported on GitHub with one click

Also new:

- The 'Error' screen is shown in the middle of the screen
- The game logic and its tests can be built with CMake

## v0.25

[![The 'Lobby' screen](v0_25/lobby.jpg)](v0_25/lobby.jpg)

> The lobby shows the logo of the race of each player

[![The new maps](v0_25/new_maps.jpg)](v0_25/new_maps.jpg)

> Each race has a second map: a game picks one of the two at random

[![A game on the second Kingdom map](v0_25/second_map.jpg)](v0_25/second_map.jpg)

> A game on the second Kingdom map

[![The new Kingdom rooks](v0_25/kingdom_rooks.jpg)](v0_25/kingdom_rooks.jpg)

> The Kingdom rooks are redone: they now look like rooks, and like each other

## v0.24

[![Red and blue selectors](v0_24/selector.jpg)](v0_24/selector.jpg)

> The selector of the left player is red, the selector of the right player is blue

[![Overlapping controls](v0_24/controls_overlap.jpg)](v0_24/controls_overlap.jpg)

> Both players may use the same keys, or the same mouse:
> the 'Controls' screen shows a warning

Also new:

- Viewing a replay of a game with captures no longer crashes the game
- The 'Graphics' page of the website is in the 'Misc' section

## v0.23

[![Two AI opponents](v0_23/ai_vs_ai.jpg)](v0_23/ai_vs_ai.jpg)

> A player named 'AI' is played by the computer:
> play against 1 AI, or let 2 AIs play against each other

[![A playtest game](v0_23/playtest.jpg)](v0_23/playtest.jpg)

> At the main menu, F1 starts a game of Kingdom against an AI with Spawn

[![The 'Game' screen](v0_23/game_layout.jpg)](v0_23/game_layout.jpg)

> The 'Game' screen has a new layout, with the controls and the log at each side

[![The 'Lobby' screen](v0_23/lobby.jpg)](v0_23/lobby.jpg)

> In the lobby, the players can enter their names

[![The 'End of game' screen](v0_23/end_of_game_saved.jpg)](v0_23/end_of_game_saved.jpg)

> Each game is saved as a replay

[![The 'Replays' screen](v0_23/replay_overview.jpg)](v0_23/replay_overview.jpg)

> The 'Replays' screen lists the saved replays, newest first

[![The 'Replay' screen](v0_23/replay_info.jpg)](v0_23/replay_info.jpg)

> The 'Replay' screen shows who played and when

Also new:

- The 'Error' screen has buttons to copy the error message
  and to report the error on GitHub
- Pieces show a small icon when they are protected
- The 'claude' checkmate engine is fixed, tested with 64 public games

## v0.22

[![The 'End of game' screen](v0_22/end_of_game.jpg)](v0_22/end_of_game.jpg)

> The 'End of game' screen shows the statistics of the game

[![Saving a replay](v0_22/save_replay.jpg)](v0_22/save_replay.jpg)

> At the 'End of game' screen, 'S' saves the replay

[![The 'Replay overview' screen](v0_22/replay_overview.jpg)](v0_22/replay_overview.jpg)

> The 'Replay overview' screen lists the saved replays:
> press a number to view one

[![The 'Loading' screen](v0_22/loading.jpg)](v0_22/loading.jpg)

> The 'Loading' screen shows the Controls Bar

[![The 'Controls' screen](v0_22/controls.jpg)](v0_22/controls.jpg)

> Both players can set their controls at the same time,
> each with their own keys

Also new:

- The game log writes castling as 0-0 and 0-0-0, check as +, checkmate as #,
  and a draw offer as (=)
- Pushing a version tag creates a release with builds for Linux, Windows and macOS

## v0.21

[![The 'Controls' screen](v0_21/controls.jpg)](v0_21/controls.jpg)

> One 'Controls' screen for both players:
> the left player at the left, the right player at the right

[![Setting a key](v0_21/set_key.jpg)](v0_21/set_key.jpg)

> Each key and mouse button can be set:
> select it, press Enter, then press the new key

[![The 'End of game' screen after a finished game](v0_21/end_of_game.jpg)](v0_21/end_of_game.jpg)

> The 'End of game' screen shows who has won,
> and allows to view the replay or go back to the Lobby

[![The 'End of game' screen after an aborted game](v0_21/end_of_game_aborted.jpg)](v0_21/end_of_game_aborted.jpg)

> After an aborted game, the players go back to the main menu

## v0.20

[![The main menu with 'Replays'](v0_20/main.jpg)](v0_20/main.jpg)

> The main menu has a 'Replays' button, which leads to the 'Replay overview' screen

[![The 'Laws' screen](v0_20/laws.jpg)](v0_20/laws.jpg)

> The 'Laws' screen sets when to make a move, touch-move,
> the starting position and the game speed

[![The 'Audio and video' screen](v0_20/av.jpg)](v0_20/av.jpg)

> The 'Audio and video' screen sets the music and sound effects volume

[![The 'Controls' screen](v0_20/controls.jpg)](v0_20/controls.jpg)

> The 'Controls' screen leads to the controls of each player

[![The 'About' screen](v0_20/about.jpg)](v0_20/about.jpg)

> The 'About' screen shows the years of development, the licence
> and links to the website and the Discord server, which can be clicked

[![A player resigned](v0_20/resign.jpg)](v0_20/resign.jpg)

> A player can resign (F9, F10) or offer a draw (F11, F12).
> The result is shown as 1-0, 1/2-1/2 or 0-1

[![The 'End of game' screen](v0_20/end.jpg)](v0_20/end.jpg)

> After the game ends, the 'End of game' screen is shown (a stub for now)

Also new:

- Stalemate is a draw
- The 'White first' law: White and Black take turns, as in classical chess
- The Controls Bar uses the controls chosen by the players

## v0.19

[![The 'Controls of a player' screen](screens/controls_of_a_player.jpg)](screens/controls_of_a_player.jpg)

> The 'Controls of a player' screen now has its own section in the requirements,
> as do all other screens

[![The 'Error' screen](screens/error.jpg)](screens/error.jpg)

> The 'Error' screen, shown when the game has an error,
> such as when an image cannot be found

The code now passes the strict linter clang-tidy,
which a CI script checks for every change

## v0.18

[![The new Classic portraits in the Lobby](20261226_5.jpg)](20261226_5.jpg)

> The portraits of the Classic pieces now fit the style of the game,
> while resembling the original portraits

[![A new Classic portrait in the game](20261226_6.jpg)](20261226_6.jpg)

> The new Classic portraits are shown in the game too, here the white pawn

[![The code of a function in the Doxygen documentation](20261226_7.jpg)](20261226_7.jpg)

> The Doxygen documentation shows the code of each function

## v0.17

[![The Clock screen](screens/clock.jpg)](screens/clock.jpg)

> The new 'Clock' screen, reached from the 'Options' screen,
> sets up the chess clock: whether to use it,
> the time on the clock and the increment per move

[![A game with a chess clock](20261226_1.jpg)](20261226_1.jpg)

> When a chess clock is used, it is shown above the board.
> The log at the bottom shows the moves in chess notation, here `e5`

[![A paused game](20261226_2.jpg)](20261226_2.jpg)

> A game can be paused, also pausing the chess clock

[![The Lobby screen](20261226_3.jpg)](20261226_3.jpg)

> The 'Lobby' screen shows its title, as all menu screens do,
> and tells the players what to do

[![The About screen](screens/about.jpg)](screens/about.jpg)

> The 'About' screen shows the URL of the Discord server

[![The Doxygen documentation in the Classic theme](20261226_4.jpg)](20261226_4.jpg)

> The Doxygen documentation has the Classic theme of the website,
> and shows a screenshot of each screen at the class of that screen

## v0.16

[![The Options screen](20261225_11.jpg)](20261225_11.jpg)

> The new 'Options' screen, reached from the main menu,
> leads to the 'Clock', 'Laws', 'Controls' and 'Audio and video' screens

[![The Laws screen](20261225_12.jpg)](20261225_12.jpg)

> In the 'Laws' screen, the player chooses if selecting a piece
> means touching a piece (touch-move),
> which is 'No' by default, to accommodate beginners

[![A screen section of the Requirements page](20261225_13.jpg)](20261225_13.jpg)

> The 'Requirements' page has a section per screen, with a screenshot of that screen

[![The starting positions on the Requirements page](20261225_14.jpg)](20261225_14.jpg)

> The 'Requirements' page shows all starting positions

[![The Requirements page of the Doxygen documentation](20261225_15.jpg)](20261225_15.jpg)

> The Doxygen documentation shows which requirements each test makes come true

[![The Pieces section of the Gameplay page](20261225_16.jpg)](20261225_16.jpg)

> The 'Gameplay' page shows each piece and its portrait, per race

## v0.15

[![A Spawn pawn arrives before a Rooxx pawn](20261225_8.jpg)](20261225_8.jpg)

> The races move at different speeds: both pawns started
> moving at the same time, the Spawn pawn has already arrived on e4,
> while the slower Rooxx pawn is still on its way to e5

[![The Pieces section of the Gameplay page](20261225_9.jpg)](20261225_9.jpg)

> The 'Gameplay' page shows the pieces of each race,
> here in the Rooxx theme of the website

[![The flame graph on the Run-time speed profile page](20261225_10.jpg)](20261225_10.jpg)

> The 'Run-time speed profile' page has a flame graph,
> here in the Spawn theme of the website

## v0.14

[![The Requirements page](20261225_7.jpg)](20261225_7.jpg)

> The 'Requirements' page first shows the Conquer Chess requirements,
> then the FIDE requirements, and links to the sections it mentions

[![The lobby](20261225_6.jpg)](20261225_6.jpg)

> The lobby shows the keys the right player uses: O, L and I

## v0.13

[![The Documentation page](20261225_3.jpg)](20261225_3.jpg)

> The new 'Documentation' page shows the class diagram of the code,
> and links to the documentation created by Doxygen

[![The Doxygen documentation of the piece class](20261225_4.jpg)](20261225_4.jpg)

> The Doxygen documentation has the colors and font of the website

[![The Run-time speed profile page](20261225_5.jpg)](20261225_5.jpg)

> The new 'Run-time speed profile' page shows how long a frame takes,
> and where the game spends its time

[![A Spawn pawn captured a Rooxx pawn](20261225_2.jpg)](20261225_2.jpg)

> The Spawn pawn has captured the Rooxx pawn on d5

[![A Spawn pawn attacks a Rooxx pawn](20261225_1.jpg)](20261225_1.jpg)

> The races have their own effects: Spawn pieces attack slower
> and regenerate their health, Rooxx pieces attack faster
> and regenerate their shield.
> Here, a Spawn pawn attacks a Rooxx pawn

## v0.11

[![The menu screen](20250903.png)](20250903.png)

> The menu screen

## v0.9

[![The launch options you will need](20250731_launch_options_needed.png)](20250731_launch_options_needed.png)

> The launch options you will need

[![The 2025-07-31 Steam page](20250731_steam_page.png)](20250731_steam_page.png)

> The 2025-07-31 Steam page

[![Conquer Chess v0.9 in the Steam store](20250715.jpg)](20250715.jpg)

> Conquer Chess in the Steam store

[![Replay screen v0.9](20250704_1.jpg)](20250704_1.jpg)

> The replays screen shows the game statistics widget too

[![Replay screen v0.9](20250703_3.jpg)](20250703_3.jpg)

> The replays screen shows both statistics and board

[![Game screen v0.9](20250703_2.jpg)](20250703_2.jpg)

> A mouse player cannot castle queenside if a piece is selected.

[![Game screen v0.9](20250703_1.jpg)](20250703_1.jpg)

> A keyboard player cannot promote to a knight if a piece is selected.

[![Game screen v0.9](20250630_3.jpg)](20250630_3.jpg)

> Second mock of the statistics screen

[![Game screen v0.9](20250630_2.jpg)](20250630_2.jpg)

> First mock of the statistics screen

[![Game screen v0.9](20250630_1.jpg)](20250630_1.jpg)

> A player can use the mouse

[![Game screen v0.9](20250629_2.jpg)](20250629_2.jpg)

> Rooxx pieces have a shield next to a health bar

[![Game screen v0.9](20250629_1.jpg)](20250629_1.jpg)

> During the first chess move, black cannot do anything

## v0.8

[![Game screen v0.8](20250622_3.jpg)](20250622_3.jpg)

> The game screen shows a colored symbol behind the game info bars

[![Game screen v0.8](20250622_2.jpg)](20250622_2.jpg)

> The game screen shows a symbol behind the game info bars

[![Game screen v0.8](20250622_1.jpg)](20250622_1.jpg)

> The game screen shows a shield symbol on the protected pieces.

[![Game screen v0.8](20250621_4.jpg)](20250621_4.jpg)

> The game screen shows the piece values (red), activity (green) and
> protectedness (blue) of the players.
> The upper bar shows the ration between the player,
> the middle bar the value of the left player,
> the lower bar the value of the right player.

[![Game screen v0.8](20250621_3.jpg)](20250621_3.jpg)

> The game screen shows the relative strengths of the players,
> the percentage of pieces being active
> and the percentage of pieces being protected.

[![Game screen v0.8](20250621_2.jpg)](20250621_2.jpg)

> The game screen shows the relative strengths of the players

[![Game screen v0.8](20250621_1.jpg)](20250621_1.jpg)

> The game screen shows the time

[![Game screen v0.8](20250619_4.jpg)](20250619_4.jpg)

> The game screen, now for rooxx (left) versus kingdom (right)

[![Game screen v0.8](20250619_3.jpg)](20250619_3.jpg)

> The game screen for the classic pieces

[![Main menu screen v0.8](20250619_1.jpg)](20250619_1.jpg)

> The menu screen

[![Lobby screen v0.8](20250619_2.jpg)](20250619_2.jpg)

> The lobby screen

## v0.7

???- question "Version v0.7"

    [![Lobby screen v0.7](20250618_5.jpg)](20250618_5.jpg)

    > The Lobby screen in dog mode

    [![Main menu screen v0.7](20250618_4.jpg)](20250618_4.jpg)

    > The Main menu screen shows the controls

    [![Controls screen v0.7](20250618_3.jpg)](20250618_3.jpg)

    > The Controls screen shows the mouse buttons too

    [![Controls screen v0.7](20250618_2.jpg)](20250618_2.jpg)

    > The Controls screen looks prettier

    [![Lobby screen v0.7](20250618_1.jpg)](20250618_1.jpg)

    > The Lobby screen uses symbols to indicate the controls

    [![Lobby screen v0.7](20250617_3.jpg)](20250617_3.jpg)

    > The Lobby screen looks prettier

    [![About screen v0.7](20250617_2.jpg)](20250617_2.jpg)

    > The Options screen looks prettier

    [![About screen v0.7](20250617_1.jpg)](20250617_1.jpg)

    > The About screen looks prettier

    [![About screen v0.7](20250616.jpg)](20250616.jpg)

    > The About screen shows names that are spelled correctly

    [![Title v0.7](title.png)](title.png)

    > The game title

    [![Main menu v0.7](20250611.jpg)](20250611.jpg)

    > There are multiple background images in the main menu

    [![New main menu screen](20250610_2.jpg)](20250610_2.jpg)

    > The main menu's background image fills the entire screen

    [![New main menu screen](20250610_1.jpg)](20250610_1.jpg)

    > The main menu screen is now full screen

    [![Conquer Chess v0.7 screenshot](20230109_4.png)](20230109_4.png)

    > Added symbols for the actions

    [![Conquer Chess v0.7 screenshot](20230109_3.png)](20230109_3.png)

    > Added symbols for the actions

    [![Conquer Chess v0.7 screenshot](20230109_2.png)](20230109_2.png)

    > Portraits are bigger

    [![Conquer Chess v0.7 screenshot](20230109_1.png)](20230109_1.png)

    > Show where pieces can go

## v0.6

???- question "Version v0.6"

    [![Conquer Chess screenshot](20230108_2.png)](20230108_2.png)

    > The game screen shows the race portraits of the selected pieces

    [![Conquer Chess screenshot](20230108_1.png)](20230108_1.png)

    > All pieces use race-specific artwork

## v0.5

???- question "Version v0.5"

    [![Conquer Chess screenshot](20230106_2.png)](20230106_2.png)

    > The sidebars show the actions of each player with their keys

    [![About screen v0.5](20230106_1.png)](20230106_1.png)

    > The About screen does not show names yet that are spelled correctly

    [![Conquer Chess screenshot](20230105_4.png)](20230105_4.png)

    > The options screen uses artwork for its items

    [![Conquer Chess screenshot](20230105_3.png)](20230105_3.png)

    > The options screen shows the controls as a keyboard and a mouse

    [![Conquer Chess screenshot](20230105_2.png)](20230105_2.png)

    > The options screen shows which player uses which controls

    [![Lobby countdown v0.5](20230105_1.png)](20230105_1.png)

    > The lobby counts down before the game starts

    [![Conquer Chess screenshot](20230104_1.png)](20230104_1.png)

    > The loading screen shows what it has loaded

## v0.4

???- question "Version v0.4"

    [![Lobby v0.4](20230103_4.png)](20230103_4.png)

    > In the lobby, players pick a color and a race, and say they are ready

    [![Conquer Chess screenshot](20230103_3.png)](20230103_3.png)

    > The lobby shows a portrait per race

    [![Conquer Chess screenshot](20230103_2.png)](20230103_2.png)

    > First version of the lobby

    [![Conquer Chess screenshot](20230103_1.png)](20230103_1.png)

    > The main menu shows artwork below the title

    [![Conquer Chess screenshot](20230101_1.png)](20230101_1.png)

    > Possible moves of the selected piece are shown

    [![Conquer Chess screenshot](20221231_1.png)](20221231_1.png)

    > A pawn that reaches the other side can be promoted

    [![Conquer Chess screenshot](20221224_1.png)](20221224_1.png)

    > First version of promotion: the sidebars show the pieces to promote to

    [![Conquer Chess screenshot](20220816_1.png)](20220816_1.png)

    > The played game screen shows the moves of a game

    [![Conquer Chess screenshot](20220812_1.png)](20220812_1.png)

    > The options screen shows the starting position and the controls of each player

    [![Conquer Chess screenshot](20220811_4.png)](20220811_4.png)

    > First version of the About screen

    [![Conquer Chess screenshot](20220811_3.png)](20220811_3.png)

    > The options screen shows the starting position as a small board

    [![Conquer Chess screenshot](20220811_2.png)](20220811_2.png)

    > The main menu is a smaller window

    [![Conquer Chess screenshot](20220811_1.png)](20220811_1.png)

    > First version of the options screen

    [![Conquer Chess screenshot](20220808_1.png)](20220808_1.png)

    > The sidebars show the actions of the selected piece

    [![Conquer Chess screenshot](20220807_1.png)](20220807_1.png)

    > Possible attacks of the selected piece are shown

    [![Conquer Chess screenshot](20220804_1.png)](20220804_1.png)

    > Moving pieces show their path

    [![Controls screen v0.4](20220802_1.png)](20220802_1.png)

    > First version of the controls screen

    [![Conquer Chess screenshot](20220801_4.png)](20220801_4.png)

    > Pawns move forward, showing their paths

    [![Conquer Chess screenshot](20220801_3.png)](20220801_3.png)

    > A piece can be selected with the keyboard

    [![Conquer Chess screenshot](20220801_2.png)](20220801_2.png)

    > The sidebars show the action keys of each player

    [![Conquer Chess screenshot](20220801_1.png)](20220801_1.png)

    > The sidebars show the debug info of each player

## v0.3

???- question "Version v0.3"

    [![Conquer Chess screenshot](20220729_2.png)](20220729_2.png)

    > The board is placed between the sidebars

    [![Conquer Chess screenshot](20220729_1.png)](20220729_1.png)

    > The sidebars show a log of what happened

    [![Conquer Chess screenshot](20220728_2.png)](20220728_2.png)

    > A selected piece shows the squares it can move to

    [![Conquer Chess screenshot](20220728_1.png)](20220728_1.png)

    > The king can move

    [![Conquer Chess screenshot](20220727_3.png)](20220727_3.png)

    > The sidebars show the selected piece and the keys to use

    [![Conquer Chess screenshot](20220727_2.png)](20220727_2.png)

    > The sidebars log all moves

    [![Conquer Chess screenshot](20220727_1.png)](20220727_1.png)

    > Pieces show their health bar

    [![Conquer Chess screenshot](20220724_2.png)](20220724_2.png)

    > Pieces move along a path

    [![Conquer Chess screenshot](20220724_1.png)](20220724_1.png)

    > A knight jumps

## v0.2

???- question "Version v0.2"

    [![Conquer Chess screenshot](20220721_2.png)](20220721_2.png)

    > Pieces can attack

    [![Conquer Chess screenshot](20220721_1.png)](20220721_1.png)

    > Both players can select a piece, shown by a colored square

    [![Conquer Chess screenshot](20220720_1.png)](20220720_1.png)

    > The options screen lets each player choose a color and controls

    [![Conquer Chess screenshot](20220718_3.png)](20220718_3.png)

    > The main menu uses a different font

    [![Conquer Chess screenshot](20220718_2.png)](20220718_2.png)

    > The main menu uses a bold font

    [![Conquer Chess screenshot](20220718_1.png)](20220718_1.png)

    > First version of the main menu

    [![Conquer Chess screenshot](20220717_1.png)](20220717_1.png)

    > Two players can play on the same board,
    > one with the keyboard and one with the mouse

    [![Conquer Chess screenshot](20220716_1.png)](20220716_1.png)

    > Pieces show the path they will move along

    [![Conquer Chess screenshot](20220715_1.png)](20220715_1.png)

    > Multiple pieces can be selected and moved

    [![Conquer Chess screenshot](20220714_4.png)](20220714_4.png)

    > Two players can each select a piece

    [![Conquer Chess screenshot](20220714_3.png)](20220714_3.png)

    > A second player is added

    [![Conquer Chess screenshot](20220714_2.png)](20220714_2.png)

    > The standard starting position, with a sidebar showing the selected piece

    [![Conquer Chess screenshot](20220714_1.png)](20220714_1.png)

    > A piece can be selected with the mouse

## v0.1

???- question "Version v0.1"

    [![Conquer Chess screenshot](20220713_3.png)](20220713_3.png)

    > A selected piece is shown with a red square

    [![Conquer Chess screenshot](20220713_2.png)](20220713_2.png)

    > Pieces move to where the mouse clicked

    [![Conquer Chess screenshot](20220713_1.png)](20220713_1.png)

    > A king and a queen per color

    [![Conquer Chess screenshot](20220712_6.png)](20220712_6.png)

    > Pieces move along a series of squares

    [![Conquer Chess screenshot](20220712_5.png)](20220712_5.png)

    > A piece can be given multiple moves

    [![Conquer Chess screenshot](20220712_4.png)](20220712_4.png)

    > The sidebar shows the moves of a piece

    [![Conquer Chess screenshot](20220712_3.png)](20220712_3.png)

    > The sidebar shows a portrait of the piece

    [![Conquer Chess screenshot](20220712_2.png)](20220712_2.png)

    > The sidebar shows the health of each piece

    [![Conquer Chess screenshot](20220712_1.png)](20220712_1.png)

    > The mouse cursor is shown as a circle

    [![Conquer Chess screenshot](20220711_4.png)](20220711_4.png)

    > The board shows the game position of the mouse

    [![Conquer Chess screenshot](20220711_3.png)](20220711_3.png)

    > A white and a black king

    [![Conquer Chess screenshot](20220711_2.png)](20220711_2.png)

    > First chessboard, with two kings

    [![Conquer Chess screenshot](20220711_1.png)](20220711_1.png)

    > First screenshot: a square on a black background
