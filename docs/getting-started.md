# Getting started

[Guide](README.md) · **Getting started** · [Editing steps](steps.md) · [Smarter macros](smarter-macros.md) ·
[Options](options.md) · [Reference](reference.md) · [Linux](linux.md)

![Groundhog's window: the options on the left, the step list and the log on the right](../.github/screenshot.png)

## Your first macro

1. Press **● Record** (or **F9**).
2. Do what you want to automate.
3. Press **Esc** or **F9** to stop. Your steps are in the list.
4. Press **▶ Play** (or **F10**). To stop early, press **Esc**, press any other key, or move the mouse.
5. Keep it with **File ▸ Save**. Macros are saved wherever you choose.

Held buttons and keys are always released when playback stops.

## The first start

<img src="../.github/readme/dialog-language.png" alt="The first start's question, in English and Spanish: which language the app should use" width="420" align="right">

Groundhog asks two things once:

- **Which language:** English or Español. Change it later in **File ▸ Settings ▸ Language** (the app offers to restart
  in the new language).
- **Where to keep its settings.** It suggests the usual place for app data: `%LOCALAPPDATA%\Groundhog` on Windows,
  `~/.local/share/Groundhog` on Linux. Pick any folder, or choose **Don't Keep App Data** to start fresh every time.

<br clear="right">

While **Don't Keep App Data** is on, a **Settings Not Kept** link shows at the top of the window; click it to pick a
folder. You can also change the folder in **File ▸ Settings ▸ Change App Data Folder…**.

To go back to how the app was when first installed, use **File ▸ Settings ▸ Start Over…**: every setting returns to its
default and these questions show again.

## Recording and playing

| To | Do this |
|---|---|
| **Record** | **● Record** or **F9**, then **Esc** or **F9** to stop. |
| **Play** | **▶ Play** or **F10**. **F10** pauses and resumes; **Esc** or **■ Stop** stops. |
| **Play part of it** | Select some steps and press **▶ Play Selection**. The **Macro** menu can also play from the selected step, up to it, or only that step. |
| **Record more** | **Macro ▸ Record After Selected Step** adds the new steps there; **Macro ▸ New Recording** starts over. |

Besides clicks and typing, Groundhog records moves, drags, scrolling, shortcuts and which window you were working in.
Clicks land on the same pixel when playing, with the same timing.

Clicks on the app's own window and the hotkeys themselves are never recorded. A macro started by a hotkey such as
Ctrl+Alt+1 waits until you let go of Ctrl and Alt, so its first keys aren't taken as shortcuts.

## Playing macros without opening them

<img src="../.github/readme/dialog-schedules.png" alt="The Schedules window: a report every weekday at 8:30 AM, and an orders macro every 30 minutes, with the next time each plays" width="460" align="right">

- **Macro ▸ Macro Hotkeys…** gives a saved macro its own hotkey. It plays from any program; pressing it again while that
  macro plays stops it.
- **Macro ▸ Schedules…** plays a macro once, every day, on chosen days, or every few minutes.
- **File ▸ Create Desktop Shortcut…** makes a shortcut that plays the macro when you double-click it. If the app is
  already running, the macro plays there; otherwise the app starts, plays it and closes.

<br clear="right">

**About schedules:** the app must be running (minimized is fine; **File ▸ Settings ▸ Start at Login** makes sure of it).
A schedule that comes due while something else plays waits for it. To set the time, click the calendar button beside
**Time** and pick the day, hour and minute, or type them in the boxes.

![The Macro Hotkeys window: Ctrl+Alt+1 plays orders.macro, Ctrl+Alt+2 plays daily-report.macro](../.github/readme/dialog-macro-hotkeys.png)

## Coming from MacroRecorder

Groundhog was called MacroRecorder up to version 1.1.13. The first start of Groundhog copies your settings from the old
app data folder (which stays as it was) and moves **Start at Login** over to the new program.

**Next:** [Editing steps →](steps.md)
