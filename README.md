<div align="center">

<img src="resources/icon.svg" alt="" width="96">

# Groundhog

**Do it once. Let Groundhog repeat it.**

Records your clicks and typing, and plays them back as often as you like.<br>
Free, open source, and a single file with nothing to install.

[![Download for Windows](https://img.shields.io/badge/Download_for_Windows-3B82F6?style=for-the-badge)](https://github.com/cincottash/Groundhog/releases/latest/download/Groundhog.exe)

[![Latest version](https://img.shields.io/github/v/release/cincottash/Groundhog?label=version&color=3B82F6)](https://github.com/cincottash/Groundhog/releases/latest)
[![License: GPL-3.0](https://img.shields.io/badge/license-GPL--3.0-3B82F6)](LICENSE)
[Linux (experimental)](#linux-experimental) · [Guide](docs/README.md)

<img src=".github/readme/film.gif" alt="An order form is filled in once while Groundhog lists each step: mouse moves, clicks and typing. Then Play is pressed, and the form fills itself in and is saved again, twice" width="880">

</div>

## How it works

1. **Record.** Press **F9** and do the job once. Every click, key and mouse move becomes a step in a list.
2. **Edit.** Change, reorder, add or switch off any step. No code.
3. **Play.** Press **F10**. Once, a hundred times, or until you press **Esc**.

## More than a recorder

<img src=".github/readme/feature-find.png" alt="The Click Image step: a picture of a Save button to look for, on every screen" width="440" align="right">

### It looks before it clicks

Show it a picture of a button, or a word to look for. It waits until that appears, then clicks it, wherever it has
moved to.

<br clear="both"><br>

<img src=".github/readme/feature-logic.png" alt="A macro that signs in, reads the order's status from the screen, and does one thing if it says Paid and another if it doesn't" width="440" align="left">

### It makes decisions

Read text off the screen and act on it: if it says "Paid", do this, else do that. There are variables, loops and
random waits too, and an **Ask AI** step for a model on your own PC.

<br clear="both"><br>

<img src=".github/readme/feature-schedule.png" alt="Picking the day, hour and minute for a schedule on a calendar" width="440" align="right">

### It runs without you

Give a macro its own hotkey, a desktop shortcut or a schedule: once, every day, or every few minutes.

<br clear="both"><br>

<img src=".github/readme/hover.gif" alt="Pointing at steps in the list: a mouse move's path is drawn, then a double-click's spot, then a scroll" width="440" align="left">

### It shows you what each step does

Point at a step to watch its mouse path, or see the spot where it clicks.

<br clear="both"><br>

**Also in the box:** easy stopping (press a key or move the mouse) · playback at any speed · 38 color themes, or import
your own · English and Spanish · cards you can drag, resize and lock

## Download

| System | File |
|---|---|
| **Windows 10 or 11** | **[Groundhog.exe](https://github.com/cincottash/Groundhog/releases/latest/download/Groundhog.exe)**: download and double-click. |
| **Linux**, experimental | [Groundhog-x86_64.AppImage](https://github.com/cincottash/Groundhog/releases/latest/download/Groundhog-x86_64.AppImage): read the notes below first. |

**Windows may show a warning** about an unknown publisher, because the app isn't code-signed. Choose **More info → Run
anyway**. Some antivirus tools flag any program that records the keyboard and mouse.

### Linux (experimental)

The Windows version is tested in depth. The Linux version has had little testing on real computers.

- **Use an X11 session.** Recording and playback work in every program there.
- **On Wayland**, the default on most current distributions, recording other programs doesn't work, and playing back
  into every program needs a one-time setup.

What works where, setup and requirements: **[Groundhog on Linux](docs/linux.md)**.

## Guide

- **[Getting started](docs/getting-started.md):** first run, recording, playing, hotkeys and schedules
- **[Editing steps](docs/steps.md):** the step list, adding steps, repeating part of a macro, keyboard shortcuts
- **[Smarter macros](docs/smarter-macros.md):** variables, If / Else, finding things on the screen, Ask AI
- **[Options](docs/options.md):** playback and recording settings, hotkeys, arranging the window, themes
- **[Reference](docs/reference.md):** every menu, the command line, the macro file format
- **[Development](docs/development.md):** building from source, releases, code layout

Found a bug or have an idea? [Open an issue](https://github.com/cincottash/Groundhog/issues).

## License

Copyright © 2026 cincottash. [GNU General Public License v3.0](LICENSE). Built with [Qt](https://www.qt.io)
(LGPL-3.0). The color schemes behind the themes are [credited here](docs/options.md#theme-credits).

<sub>Groundhog was called MacroRecorder up to version 1.1.13. Your old settings
[carry over by themselves](docs/getting-started.md#coming-from-macrorecorder).</sub>
