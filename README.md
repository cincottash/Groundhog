<p align="center">
  <img src=".github/readme/banner.png" alt="A groundhog looking out of its burrow on a sunny day" width="100%">
</p>

<h1 align="center">Groundhog</h1>

<p align="center">
  <b>Do it once. Let Groundhog repeat it.</b><br>
  Records your clicks and typing, and plays them back as often as you like.
</p>

<p align="center">
  <a href="https://github.com/cincottash/Groundhog/releases/latest/download/Groundhog.exe"><img src="https://img.shields.io/badge/Download_for_Windows-3B82F6?style=for-the-badge" alt="Download for Windows" height="40"></a>
</p>

<p align="center">
  <a href="docs/README.md"><b>Guide</b></a> ·
  <a href="docs/getting-started.md"><b>Getting started</b></a> ·
  <a href="#linux-experimental"><b>Linux</b></a>
</p>

<p align="center">
  <img src=".github/readme/film.gif" alt="An order form is filled in once while Groundhog lists each step: mouse moves, clicks and typing. Then Play is pressed, and the form fills itself in and is saved again, twice" width="100%">
</p>

## How it works

1. **Record.** Press <kbd>F9</kbd> and do the job once. Every click, key and mouse move becomes a step in a list.
2. **Edit.** Change, reorder, add or switch off any step. No code.
3. **Play.** Press <kbd>F10</kbd>. Once, a hundred times, or until you press <kbd>Esc</kbd>.

## One day in the life of a macro

<p>
  <picture>
    <source media="(max-width: 600px)" srcset=".github/readme/phone-find.png">
    <img src=".github/readme/row-find.png" alt="It looks before it clicks. Show it a picture of a button, or a word. It waits until it appears, then clicks it, wherever it is." width="100%">
  </picture>
</p>

<p>
  <picture>
    <source media="(max-width: 600px)" srcset=".github/readme/phone-logic.png">
    <img src=".github/readme/row-logic.png" alt="It makes decisions. If the screen says Paid, do this, else do that. With variables, loops, and a local AI model if you like." width="100%">
  </picture>
</p>

<p>
  <picture>
    <source media="(max-width: 600px)" srcset=".github/readme/phone-hover.png">
    <img src=".github/readme/row-hover.png" alt="It shows its work. Point at any step to see its mouse path, or the spot where it clicks." width="100%">
  </picture>
</p>

<p>
  <picture>
    <source media="(max-width: 600px)" srcset=".github/readme/phone-schedule.png">
    <img src=".github/readme/row-schedule.png" alt="It runs without you. Start a macro with a hotkey, a desktop shortcut or a schedule. Every day, if you want." width="100%">
  </picture>
</p>

**Also in the box:** easy stopping (press a key or move the mouse) · playback at any speed · 38 color themes, or import
your own · English and Spanish · cards you can drag, resize and lock

## Download

**[Groundhog.exe](https://github.com/cincottash/Groundhog/releases/latest/download/Groundhog.exe)** for Windows 10 and 11.
One file, nothing to install.

> [!NOTE]
> Windows may warn about an unknown publisher, because the app isn't code-signed. Choose **More info → Run anyway**.
> Some antivirus tools flag any program that records the keyboard and mouse.

### Linux (experimental)

**[Groundhog-x86_64.AppImage](https://github.com/cincottash/Groundhog/releases/latest/download/Groundhog-x86_64.AppImage)**
has had little testing on real computers.

- **Use an X11 session.** Recording and playback work in every program there.
- **On Wayland**, the default on most current distributions, recording other programs doesn't work, and playing back
  into every program needs a one-time setup.

What works where, setup and requirements: **[Groundhog on Linux](docs/linux.md)**.

## Guide

**[Getting started](docs/getting-started.md)** · **[Editing steps](docs/steps.md)** ·
**[Smarter macros](docs/smarter-macros.md)** · **[Options](docs/options.md)** · **[Reference](docs/reference.md)** ·
**[Building from source](docs/development.md)**

Found a bug or have an idea? [Open an issue](https://github.com/cincottash/Groundhog/issues).

## License

Copyright © 2026 cincottash. [GNU General Public License v3.0](LICENSE). Built with [Qt](https://www.qt.io)
(LGPL-3.0). The color schemes behind the themes are [credited here](docs/options.md#theme-credits).

<sub>Groundhog was called MacroRecorder up to version 1.1.13. Your old settings
[carry over by themselves](docs/getting-started.md#coming-from-macrorecorder).</sub>
