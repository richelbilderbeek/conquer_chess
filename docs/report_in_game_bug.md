---
tags:
  - bug
  - error
  - report
  - submit
  - game does not start
---

# Reporting an in-game bug
  
Conquer Chess has bugs that happen when the game is running.

If the game crashes, it writes an error log, called `conquer_chess_error.txt`.
Please attach this error log to your bug report.

The error log is in the folder of the game.
Where that folder is depends on your operating system
and on how you installed the game, as shown below.
When more paths are possible, the most likely one is shown first.

<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

## Linux

How the game was installed            |Conquer Chess error log path
--------------------------------------|----------------------------------------------------------------------------------------------
Via Steam, with Steam installed by `apt` or from the Steam website|`~/.local/share/Steam/steamapps/common/conquer_chess/conquer_chess_error.txt`
Via Steam, with Steam installed by `snap`|`~/snap/steam/common/.local/share/Steam/steamapps/common/conquer_chess/conquer_chess_error.txt`
Via Steam, with Steam installed by Flatpak|`~/.var/app/com.valvesoftware.Steam/.local/share/Steam/steamapps/common/conquer_chess/conquer_chess_error.txt`
Downloaded from itch.io or GitHub     |In the folder where you unzipped the game, next to the `resources` folder

## Windows

How the game was installed            |Conquer Chess error log path
--------------------------------------|----------------------------------------------------------------------------------------------
Via Steam                             |`C:\Program Files (x86)\Steam\steamapps\common\conquer_chess\conquer_chess_error.txt`
Via Steam, in another Steam library folder|`[Steam library folder]\steamapps\common\conquer_chess\conquer_chess_error.txt`
Downloaded from itch.io or GitHub     |In the folder where you unzipped the game, next to the `resources` folder

## macOS

How the game was installed            |Conquer Chess error log path
--------------------------------------|----------------------------------------------------------------------------------------------
Downloaded from itch.io or GitHub     |In the folder where you unzipped the game, next to the `resources` folder
Started outside of that folder        |In the folder from which the game was started, such as your home folder `~/conquer_chess_error.txt`

<!-- markdownlint-enable MD013 -->

To find the folder of a Steam game, you can also
right-click the game in your Steam library,
then pick 'Manage' and 'Browse local files'.

To report an error, please
[create an issue](https://github.com/richelbilderbeek/conquer_chess/issues).

Users that submit a proper bug report will be
[acknowledged](acknowledgements.md).
