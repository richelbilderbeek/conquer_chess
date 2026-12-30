---
tags:
  - FAQ
  - frequently asked questions
  - questions
  - answers
---

# Frequently Asked Questions

## General

### What is Conquer Chess?

Conquer Chess is a real-time strategy game
that is a mix between chess and some classic real-time strategy games.

There is a chess variant called
[Conquer](https://www.chessvariants.com/invention/conquertheopponentsarmy),
which has nothing to do with this game.

### Why the name 'Conquer Chess: Battle for Liberty'?

The name 'Conquer Chess: Battle for Liberty' is a mix
of classic real-time strategy games:

- Command and **Conquer**
- Dune 2: **Battle** for Arrakis
- Starcraft 2: Wings **of Liberty**

Mix those names and you'll get 'Conquer Chess: Battle for Liberty'.

### How did you get the idea for Conquer Chess?

As a Dutch Starcraft II fan, I regularly watch videos
from Simon 'Lowko' Heijnen (e.g. at [Lowko](https://lowko.tv/)).
He sometimes calls Starcraft II 'high-speed chess'.
Because I incompletely agree with him,
I pondered on what high-speed chess would look like.
Conquer Chess is the result of those thoughts.

## What are the four races in Conquer Chess?

These are the four races in Conquer Chess
(rule `F1.2.CC.3` of
[the requirements](requirements.md#f1-the-nature-and-objectives-of-the-game-of-chess)):

Race name     |Description
--------------|-------------------------
Classic       |Regular chess pieces
Kingdom       |A human-like species
Rooxx         |An advanced alien species
Spawn         |A primitive alien species

## Why did you not pick the classic Starcraft races?

To avoid problems in areas I am unfamiliar with,
i.e. copyright and intellectual property.

## Why did you not pick the races from the Starcraft 2 Scion mod?

Because the people from the Starcraft 2 Scion mod
[preferred me not to](https://github.com/richelbilderbeek/conquer_chess/issues/113).

## Game rules

### What are the rules of Conquer Chess compared to chess?

Conquer Chess follows the rules of chess
in such a way that regular games can be played with it.

All rules can be found [in the requirements](requirements.md#fide-requirements).

### Where did you get you example games from?

From [https://database.lichess.org/](https://database.lichess.org/).
There I took the earliest games played in January 2013
from (the now expired link)
`https://database.lichess.org/standard/lichess_db_standard_rated_2013-01.pgn.bz2`.

## Game settings

### What is the game speed?

In a game of Conquer Chess, time unit is measured in chess moves
([requirements](requirements.md#fide-requirements) article `F1.1.CC.0`).
For example, one can say that 'it takes 8 seconds per chess move'.

## Controls

Each player can control the game with a keyboard or a mouse,
with a maximum of 1 mouse user.
A keyboard player can also use a game controller.

### Game controller

A player that uses a keyboard can also use a game controller,
such as a gamepad, in a game:

- The D-pad or the left stick moves the cursor:
  one square each time it is pushed in a direction
- Buttons 0 to 3 do actions 1 to 4.
  On many game controllers, these are the A, B, X and Y buttons
- The left player uses the first game controller,
  the right player the second

The menus still need a keyboard or a mouse.

### Keyboard controls

The keyboard has 4 action keys.

The game shows what each key does in a certain context.

???- question "Are 4 action keys enough?"

    Almost always yes.

    [![Game screen v0.9](screenshots/20250703_1.jpg)](screenshots/20250703_1.jpg)

    > A keyboard player cannot promote to a knight if a piece is selected.

    It is possible to have 5 possible actions,
    for example, when the cursor is on a selected pawn
    that is ready to promote.
    The actions will be:

    - Unselect
    - Promote to queen
    - Promote to rook
    - Promote to bishop
    - Promote to rook

    The fifth action, hence, cannot be chosen.

### Mouse controls

The mouse has 2 action buttons.

The game shows what each button does in a certain context.

???- question "Are 2 action keys enough?"

    Almost always yes.

    [![Game screen v0.9](screenshots/20250703_2.jpg)](screenshots/20250703_2.jpg)

    > A mouse player cannot castle queenside if a piece is selected.

    It is possible to have 3 possible actions,
    for example, when the cursor is on a selected king
    that can castle both king- and queenside.
    The actions will be:

    - Unselect
    - Castle kingside
    - Castle queenside

    The third action, hence, cannot be chosen.
    This can be solved by moving the cursor to an empty square.

    Additionally, it is possible to have 5 possible actions,
    for example, when the cursor is on a selected pawn
    that is ready to promote. The actions will be:

    - Unselect
    - Promote to queen
    - Promote to rook
    - Promote to bishop
    - Promote to rook

    The fifth action, hence, cannot be chosen.

## Developers

### How can I build the game on my own computer?

This will be your folder structure:

```text
.
├── chess-library
├── conquer_chess
├── magic_enum
└── SFGraphing
```

Go to the place where you want these 4 folders to be created,
then do:

```bash
git clone https://github.com/richelbilderbeek/conquer_chess
cd conquer_chess
./scripts/download_dependencies.sh
```

The script downloads the libraries next to the `conquer_chess` folder,
each at a fixed commit.

Additionally, install CMake and SFML 3, as described in [Build and run](build_and_run.md).

Then open [`CMakeLists.txt`](https://github.com/richelbilderbeek/conquer_chess/blob/main/CMakeLists.txt)
in an IDE that supports CMake, such as Qt Creator or Visual Studio Code,
or build the game as described in [Build and run](build_and_run.md).

### How do you upload the Linux executable?

???- question "Prefer a video?"

    Watch the YouTube video
    [Conquer Chess: how to deploy the Linux Steam Runtime 3.0 (Sniper) build](https://youtu.be/cSTRn6L2lo4)

Using a GitHub Actions script that uploads the executable and
all required shared objects.

Then, download all these into the `steam_build/linux64` folder.

Then run
[`./scripts/run_steamcmd_to_upload.sh`](https://github.com/richelbilderbeek/conquer_chess/blob/main/scripts/run_steamcmd_to_upload.sh)
to upload these.

### How do you upload the Windows executable?

???- question "Prefer a video?"

    Watch the YouTube video
    [Conquer Chess: deploying the Windows version](https://youtu.be/N8ZTGgE661c)

Using an AppVeyor script that uploads the executable and
all required DLLs.

Then, download all these into the `windows_binary` folder.

Then run
[`./scripts/run_steamcmd_to_upload.sh`](https://github.com/richelbilderbeek/conquer_chess/blob/main/scripts/run_steamcmd_to_upload.sh)
to upload these.

### How did you set the AppVeyor script to SFML 2.6.1?

- Search for `vcpkg SFML`
- Find [`https://vcpkg.link/ports/sfml`](https://vcpkg.link/ports/sfml)
- Click on the 30+ versions tab

- Click on SFML 2.6.1

??? question "How does that look like?"

  [![Click on SFML 2.6.1](developer_guide/vcpkg_select_sfml_2_6_1.png)](developer_guide/vcpkg_select_sfml_2_6_1.png)

- Click on 'Subtree'

??? question "How does that look like?"

  [![Click on 'Subtree'](developer_guide/vcpkg_select_sfml_2_6_1_subtree.png)](developer_guide/vcpkg_select_sfml_2_6_1_subtree.png)

- Extract the full commit number from the GitHub URL,
  in this case `163b97d4625073093ae73585695cc4cfe4480998`

??? question "How does that look like?"

  [![Extract the full commit number from the GitHub URL](developer_guide/vcpkg_select_sfml_2_6_1_subtree_copy_commit.png)](developer_guide/vcpkg_select_sfml_2_6_1_subtree_copy_commit.png)

- In the root folder, the file
  [`vcpkg.json`](https://github.com/richelbilderbeek/conquer_chess/blob/main/vcpkg.json)
  must use that commit number
  as a `builtin-baseline`.

??? question "How does that look like?"

    Here is an example (and complete) [`vcpkg.json`](https://github.com/richelbilderbeek/conquer_chess/blob/main/vcpkg.json):

    ```bash
    {
      "name": "conquer-chess",
      "version": "0.13.0",
      "dependencies": [
        {
          "name": "sfml",
          "features": [
            "audio",
            "graphics",
            "network",
            "window"
          ]
        }
      ],
      "builtin-baseline": "163b97d4625073093ae73585695cc4cfe4480998"
    }
    ```

Due to this, `vcpkg` will look for SFML 2.6.1 and all its dependencies
at that point in its commit history.

### How did you generate the FEN strings?

I often used <https://www.365chess.com/analysis_board.php>.

### How is the user input handled?

See [architecture](developer_guide/architecture/README.md)

### Where is the code documentation?

See [the Documentation page](documentation.md),
which links to the Doxygen generated documentation.
