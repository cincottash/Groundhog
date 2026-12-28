# Reference

[Guide](README.md) · [Getting started](getting-started.md) · [Editing steps](steps.md) ·
[Smarter macros](smarter-macros.md) · [Options](options.md) · **Reference** · [Linux](linux.md)

[Menus](#menus) · [Command line](#command-line) · [Macro files](#macro-files)

## Menus

### File

New, Open, Open Recent, Save, Save As, Quit, and:

| Command | What it does |
|---|---|
| **Export to CSV** | A table of the steps, separated the way your region's spreadsheets expect: commas in the US, semicolons in most of Europe. |
| **Create Desktop Shortcut** | A shortcut that plays the macro. |
| **Copy Command Line** | The command that plays the saved macro and closes; for Windows Task Scheduler. |

**File ▸ Settings:**

| Setting | What it does |
|---|---|
| **Language** | English or Español; the app restarts in it. |
| **Change App Data Folder** | Where the settings are kept. |
| **Reset Settings to Defaults** | Every option back to its default. |
| **AI Server** | Which server answers Ask AI steps. |
| **Start Over** | Every setting back to its default, then the app restarts and asks for the language and the settings folder again. Your saved macros aren't touched. |
| **Confirm Before Deleting Steps**, **Start Minimized**, **Start at Login** | On or off. |
| **Send Keys as Scan Codes** (Windows) | For games that ignore normal key presses. |
| **Restart as Administrator** (Windows) | Needed to control programs running as administrator. |

### Macro

Record, Record After Selected Step, New Recording, Play, Play Selection, Play From Selected Step, Play Up to Selected Step,
Play This Step Only, Pause / Resume, Stop, Add Action, Clean Up (merges back-to-back waits and moves), Macro Hotkeys,
Schedules.

### Edit

Undo, Redo, Cut, Copy, Paste, Delete, Select All, Edit Step, Enable / Disable, Move Up / Down, Combine Into Click or Key
Press (a button down + up, or key down + up), Find and Replace, Group Selected Steps, Ungroup, Fold All Groups, Unfold All
Groups.

### View

Theme (including Import Theme, Export Current Theme and Remove Custom Theme), Show Activity Log, Detailed Activity Log
(also lists every step played), Always on Top, Window Opacity, Mark Selected Step on Screen, Preview Steps on Hover, Lock
Cards, Reset View Options (also puts the cards, their locks and the left column's width back).

### Help

Project Website, Open App Data Folder, Report a Problem, Check for Updates (asks GitHub for the latest release; nothing is
downloaded by itself), About.

## Command line

```
Groundhog.exe [file] [--play] [--repeat N] [--quit] [--minimized] [--data-folder FOLDER] [--language en|es]
```

| Option | What it does |
|---|---|
| `file` | Opens this macro. |
| `--play` | Plays it right away (no countdown). |
| `--repeat N` | Plays it N times (with `--play`). |
| `--quit` | Closes the app when playback ends (with `--play`). Handy for Windows Task Scheduler. |
| `--minimized` | Starts minimized. |
| `--record FILE` | Starts minimized and recording at once; when you stop (Stop hotkey, Esc by default), saves to FILE and quits. |
| `--data-folder FOLDER` | Keeps settings in FOLDER for this run, for example to run from a USB stick. |
| `--language en` or `es` | Shows the app in English or Spanish for this run only (the saved choice stays as it is). |
| `--screenshot FILE.png` | Saves a picture of the window and exits (used by the automatic build checks). |

Example: `Groundhog.exe "C:\path\to\daily-report.macro" --play --repeat 3 --quit`

Only one copy runs at a time (per settings folder): starting the app again hands its file to the copy that's running, which
opens it (or plays it, with `--play`), and the new start closes at once. `--record` always runs on its own.

## Macro files

Macros are saved as `.macro` files: plain JSON you can read, compare and fix in any text editor. Each step is one object
with a `type` (`mouse_click`, `text`, `wait`, …) and its values. Positions are screen pixels, or pixels from the window's
corner for steps recorded with **Positions Relative to Window** (those carry `"relative_to_window": true`).
