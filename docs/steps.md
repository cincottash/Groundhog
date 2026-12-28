# Editing steps

[Guide](README.md) · [Getting started](getting-started.md) · **Editing steps** · [Smarter macros](smarter-macros.md) ·
[Options](options.md) · [Reference](reference.md) · [Linux](linux.md)

## Selecting

![A selection box dragged up from the empty space under the steps, with five steps selected](../.github/readme/select.png)

Click a step, Ctrl+click to add one, Shift+click for a range. Or press anywhere in the list, including the empty space
below the steps, and drag a box over the steps you want, as in File Explorer. Hold Ctrl to add to the selection; drag
past the top or bottom edge to scroll. Clicking empty space clears the selection.

Right-click a step for its commands: edit, play from it, cut, copy, group and more.

## Previewing

Point at a mouse step, anywhere on its row. A small animated picture appears beside the list: a move's path at its
recorded speed, or the spot where it clicks or scrolls, with a map of your screens in the corner. Turn it off with
**View ▸ Preview Steps on Hover**.

![Pointing at steps in the list: a mouse move's path is drawn, then a double-click's spot, then a scroll](../.github/readme/hover.gif)

The selected step's position is also marked on the screen with a red ring (**View ▸ Mark Selected Step on Screen**).

## Changing a step

<img src="../.github/readme/dialog-mouse_click.png" alt="The editor for a click: position, button, single or double click, label, comment and pause" width="420" align="right">

Double-click a step, or press **F2**. Double-click the **Label** or **Comment** column to type there.

**Use Mouse Position…** fills in the position from the screen. While an editor is open, **F8** captures the spot under
the pointer (and its color, for Wait for Pixel Color).

<br clear="right">

## Adding steps by hand

**+ Add** inserts a step after the selected one.

![The Add menu, with its Mouse submenu open](../.github/readme/menu-add-mouse.png)

| Group | Steps |
|---|---|
| Mouse | Click, Click Image, Click Text, Move, Scroll, Button Down / Up (drags) |
| Keyboard | Key Press / Shortcut, Text, Key Down / Up |
| Wait | Wait (a fixed or a random time), Wait for Image, Wait for Text, Wait for Pixel Color, Wait for Key, Wait for File, Ask for Text |
| Flow | Repeat, Go To (with an optional condition), Run Another Macro, Group |
| Variables and Conditions | Set Variable, If, Else, End If, Read Text From Screen, Ask AI |
| Programs and Windows | Window Focus, Move / Resize Window, Run Program, Notification, Message Box, Beep, Find Image, Save Screenshot, Set Clipboard |

## Repeating part of a macro

<img src="../.github/readme/dialog-repeat.png" alt="The Repeat step's editor: jump to the label 'start', 3 times in total" width="400" align="right">

Give the first step of the part a **Label** (for example `start`), then add **Flow ▸ Repeat** after the part and pick
that label. "3 times" plays the part three times in total.

<br clear="right">

## Showing only some steps

<img src="../.github/readme/menu-show.png" alt="The Show drop-down with Moves and Waits unticked: Show: 3 of 5" width="155" align="right">

The **Show** drop-down above the list hides kinds of steps: moves, clicks, keys, waits, windows. Its menu stays open
while you tick several. Hidden steps still play.

<br clear="right">

## Keyboard shortcuts

| Keys | What they do |
|---|---|
| **F2** (or double-click) | Edit the selected step |
| **Delete** | Delete the selected steps |
| **Ctrl+E** | Enable or disable the selected steps |
| **Alt+↑** / **Alt+↓** | Move the selected steps up or down |
| **Ctrl+X** / **Ctrl+C** / **Ctrl+V** | Cut, copy, paste |
| **Ctrl+A** | Select all steps |
| **Ctrl+Z** / **Ctrl+Y** | Undo, redo |
| **Ctrl+H** | Find and Replace |
| **Ctrl+G** / **Ctrl+Shift+G** | Group the selected steps; ungroup |
| **←** / **→** on a group | Fold it; show its steps |

**Next:** [Smarter macros →](smarter-macros.md)
