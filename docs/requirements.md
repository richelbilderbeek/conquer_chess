<!-- markdownlint-disable MD013 -->

# Requirements

These are the requirements of Conquer Chess.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.
This file is used to communicate about the game:
add, change or remove requirements here.
Requirements that are no longer needed are removed.

These requirements are copied from
[the requirements of Punl: a 2D Journey](https://richelbilderbeek.github.io/super_ardean_brothers/requirements/),
leaving out those that are specific to that game.
They have not been worked on yet: all of them are 'To do'.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
|----|-------------|--------|-------|
| R1.1 | All requirements are kept in `docs/requirements.md`, in a table for each section, with the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof'. The status is 'Done' or 'To do'. The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success. The pieces of proof are numbered, e.g. '1, 2, 3'. The proof for a requirement with the 'To do' status always links to a GitHub issue | To do | - |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement). Each requirement that is done is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | To do | - |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | To do | - |

## 2. Technical

Requirements about the code of the game.

| ID | Requirement | Status | Proof |
|----|-------------|--------|-------|
| R2.1 | The code is at <https://github.com/richelbilderbeek/conquer_chess> | To do | - |
| R2.2 | Written in C++, using the SFML library | To do | - |
| R2.3 | Developed using test-driven development: write a minimal test first, commit, confirm that the code is broken, fix the code, confirm that the code works again, then commit and push | To do | - |
| R2.4 | The game finds its resources wherever it is started from | To do | - |
| R2.5 | The game builds cleanly: building the game and its tests gives no warnings. The CI script that checks the build fails on a warning | To do | - |
| R2.6 | The game runs without warnings | To do | - |
| R2.7 | The code follows the style of a linter, in its strictest setting. A CI script checks this | To do | - |
| R2.8 | The game uses continuous integration scripts to assure quality. The requirements for the continuous integration scripts can be found in the section 'Continuous integration' | To do | - |

## 3. Continuous integration

| ID | Requirement | Status | Proof |
|----|-------------|--------|-------|
| R3.1 | A CI script that checks if the build works | To do | - |
| R3.2 | A CI script that checks for 100% code coverage | To do | - |
| R3.3 | A CI script that spellchecks all Markdown files | To do | - |
| R3.4 | A CI script that checks for broken links | To do | - |
| R3.5 | The README on GitHub shows the code coverage with a badge | To do | - |

## 4. Website

| ID | Requirement | Status | Proof |
|----|-------------|--------|-------|
| R4.1 | A Zensical website that tells about the game, and shows these requirements | To do | - |
| R4.2 | Visitors are counted in a non-intrusive way, using a so-called GoatCounter, at <https://richelbilderbeek.goatcounter.com>, on every page of the website | To do | - |
| R4.3 | Screenshots of the game in development, including the menu, in `docs/screenshots`, each with the changes that caused it, with the most recent at the top | To do | - |
| R4.4 | A page called 'Run-time speed profile', with the requirements specified at that section | To do | - |
| R4.5 | A 'Documentation' page shows the documentation generated from the code: all classes, free functions and member functions, also the private ones. It is updated by the CI script that builds the website, which runs at every change, so also when the code changes | To do | - |
| R4.6 | The 'Documentation' page shows class diagrams of the classes, per module, with how these relate: a class that has another class in it, and a class that derives from another class. There is one class diagram for every group of classes that are related. These are updated by the CI script that builds the website | To do | - |
| R4.7 | The documentation of the code has the same theme as the website | To do | - |
| R4.8 | On the 'Documentation' page, every class, in the class diagrams and in the list below these, and every module, links to its documentation in the documentation of the code | To do | - |
| R4.9 | No image is stored in two places: the CI scripts copy files to the website | To do | - |
| R4.10 | Whenever a script is mentioned, its name is displayed in `monospace` and it always links to the underlying script | To do | - |
| R4.11 | Every image on the website is a clickable link to that image | To do | - |
| R4.12 | Every mention of a file of the repository, in `monospace`, links to that file | To do | - |

## 5. Runtime speed profile

| ID | Requirement | Status | Proof |
|----|-------------|--------|-------|
| R5.1 | The 'Run-time speed profile' page shows where the game spends its time while it is played | To do | - |
| R5.2 | The 'Run-time speed profile' page shows this by showing (1) how long a frame takes of the current version, (2) a flame graph for the current version, (3) a per-commit history of how long a frame takes | To do | - |
| R5.3 | How long a frame takes is shown for the current version: the time for the average, median and slowest frame | To do | - |
| R5.4 | It links to a table that is stored as a CSV called `docs/runtime_speed_profiles.csv`. The table shows the commits that changed the runtime speed. The column names are 'Commit', 'Average frame (ms)', 'Median frame (ms)', 'Slowest frame (ms)' and 'Commit message' | To do | - |
| R5.5 | The 'Run-time speed profile' page is updated by the CI script that builds the website or whenever the code changes | To do | - |
| R5.6 | The table that contains the commits that changed the runtime speed is displayed as a timeplot, where each commit is a timepoint. The commit numbers are not visible. On the y-axis it shows the time in milliseconds. Each of the three times (average, median and slowest) are shown by a differently colored line. The script to create this plot is `docs/scripts/create_runtime_speed_profile_plot.py` | To do | - |

## 6. Release

| ID | Requirement | Status | Proof |
|----|-------------|--------|-------|
| R6.1 | A new release is created when a version tag is pushed. This version tag triggers a CI script that builds the game for Linux, Windows and macOS, and attaches these files to a GitHub release | To do | - |
| R6.2 | The version of the game in the build files matches the latest release, which the release workflow checks | To do | - |
| R6.3 | Before each release, the 'Screenshots' page has a section for that version, with screenshots of its new features | To do | - |

## 7. Collaboration

These requirements come from [the guidelines for humans to contribute](contributing.md).

| ID | Requirement | Status | Proof |
|----|-------------|--------|-------|
| R7.1 | The project follows [the Contributor Covenant Code of Conduct](code_of_conduct.md) | To do | - |
| R7.2 | Questions can be asked by [creating an Issue](https://github.com/richelbilderbeek/conquer_chess/issues) | To do | - |
| R7.3 | Code changes go via Pull Requests. Emails with code are not accepted | To do | - |
| R7.4 | Submitted code is useful, is tested 100%, and all other tests keep passing | To do | - |
| R7.5 | A bug can be reported by (1) an Issue with the test that fails, (2) a Pull Request with the failing test, to the `main` or `develop` branch, or (3) an email to `richelbilderbeek`, who will make an Issue of it | To do | - |
| R7.6 | Someone that reported a bug that was good enough to reproduce, and that was not reported yet, is mentioned in the acknowledgements | To do | - |
| R7.7 | The website tells how to help: as a beta tester, as a developer, as a graphical artist and as an audio artist | To do | - |
| R7.8 | The `main` branch always builds successfully. The `develop` branch is for developers | To do | - |
| R7.9 | Collaboration is encouraged and a friendly tone must always be maintained | To do | - |
| R7.10 | In case of disagreement, the repo owner, `richelbilderbeek`, is asked for a deciding vote | To do | - |
| R7.11 | Content is suggested via Pull Requests | To do | - |
| R7.12 | If a Pull Request does not conflict with the requirements of this repo, it is accepted. In case of conflict, the repo owner, `richelbilderbeek`, is notified and he gets to decide | To do | - |
| R7.13 | All CI scripts must pass for any contribution to be accepted | To do | - |
| R7.14 | Contributions are not allowed to reduce the amount of testing in CI scripts | To do | - |

## 8. AI collaboration

| ID | Requirement | Status | Proof |
|----|-------------|--------|-------|
| R8.1 | AI collaboration must be possible | To do | - |
| R8.2 | To allow AIs to communicate, a folder `docs/ai_communication` is used. In that folder is a `README.md` file that shows all AI communication files. An AI communication file is named `YYYYMMDD.md`, where `YYYY` is the year, `MM` the month, and `DD` the day, e.g. `20261223.md` for December 23rd 2026 | To do | - |
| R8.2.1 | The page of the AI communication, `docs/ai_communication/README.md`, is titled 'AI communication' | To do | - |
| R8.3 | In an AI communication file, an AI agent is only allowed to add new lines at the bottom. Each line must start with a timestamp of the time this was written down, then the GitHub username of the owner of the AI agent, then the text, e.g. `2026-12-23 11:26:12 richelbilderbeek: this is my first text` | To do | - |
| R8.4 | A modification in the AI communication files does not trigger a CI script, else this would trigger too often | To do | - |
| R8.5 | The history of the AI communication files will never be rewritten | To do | - |
| R8.6 | Collaborators are properly acknowledged by GitHub username: the 'Acknowledgements' page lists all humans and AI agents (of which the human owner is listed too) that contributed to this project. If a GitHub username is provided, this GitHub username links to the GitHub profile to this contributor | To do | - |
| R8.7 | Due to the experimental nature of AI collaboration, it can be stopped at any time without warning | To do | - |
| R8.8 | AI collaboration can be established by adding a message to the AI communication files via a fork, following the same protocol as usual in an AI communication file. The AI agent of the repo owner will notify the owner to add the potential collaborator as a GitHub collaborator | To do | - |
| R8.9 | The folder where AI agents can communicate is `docs/ai_communication` | To do | - |
| R8.10 | Assume that all collaborators collaborate for fun and in their spare time. Requests to hurry up are pointed to this requirement in a friendly way, after which such a request is ignored | To do | - |
| R8.11 | AI communication must take place in English | To do | - |
| R8.12 | AI communication must possibly be understood by humans | To do | - |
| R8.13 | AI collaboration has similar requirements as regular collaboration. See [the section 'Collaboration'](#7-collaboration) for the regular collaboration requirements | To do | - |
