# Options

[Guide](README.md) · [Getting started](getting-started.md) · [Editing steps](steps.md) ·
[Smarter macros](smarter-macros.md) · **Options** · [Reference](reference.md) · [Linux](linux.md)

[Playback](#playback) · [Recording](#recording) · [Hotkeys](#hotkeys) · [Arranging the window](#arranging-the-window) ·
[Themes](#themes) · [Window opacity](#window-opacity) · [Activity log](#activity-log)

## Playback

<img src="../.github/readme/card-playback.png" alt="The Playback card" width="300" align="right">

- **Speed:** 100 % is the recorded speed, 200 % twice as fast.
- **Repeat:** a number of times, for a number of seconds, or until stopped.
- **Mouse Path:** *As Recorded*, *Straight Line*, *Smooth Curve*, or *Human-Like* (wobbles and slows near the target, for
  programs that notice robotic movement).
- **Typing:** *As Recorded* keeps the rhythm (some programs miss keys typed too fast); *Instant* types everything at
  once.
- **When Finished:** close the app, lock, sleep, log off, restart or shut down. Only after the macro finishes on its own,
  and after a 30-second countdown you can cancel.
- **Countdown Before Playing:** a few seconds to switch to the right window.
- **Stop on Key Press**, **Stop on Mouse Move**.
- **Block Keyboard While Playing** (Windows): keys don't reach other programs; the Stop and Pause hotkeys still work.
- **Restore Mouse Position**, **Show Notifications**, **Minimize While Playing**.

<br clear="right">

## Recording

<img src="../.github/readme/card-recording.png" alt="The Recording card" width="300" align="right">

- **Mouse Moves** on or off, and the **Smallest** movement kept (in pixels).
- **Path Detail:** 100 % keeps every point; lower leaves out points that barely change a path's shape.
- **Keyboard** on or off; **Merge Typing Into Text** turns typed characters into one Text step.
- **Show Pauses From:** longer pauses become their own *Wait* steps. Shorter ones stay with the next step ("+120 ms
  before"), so timing stays exact.
- **Positions Relative to Window:** the macro still works when the window has moved.
- **Find Clicked Buttons by Picture:** each click also keeps a small picture of what it landed on; when playing, the click
  finds that picture first, so it still hits its button when a window has moved or a list has scrolled.
- **Minimize While Recording.**

<br clear="right">

## Hotkeys

<img src="../.github/readme/card-hotkeys.png" alt="The Hotkeys card" width="300" align="right">

Click a box and press the key you want, or clear it. Hotkeys work from any program.

If another program already uses a key, or two hotkeys share one, the card says so.

**Stop** is active only while recording or playing, and **Capture Position** only while a step's editor is open, so those
keys work normally the rest of the time.

<br clear="right">

## Arranging the window

![The Recording card being dragged into the right column: a see-through copy under the pointer, and the card itself faint where it will land](../.github/readme/cards-drag.png)

- **Move a card:** drag it by its title (or any empty part) to another place, in its column or the other one. The other
  cards slide aside. Let go outside the columns and everything goes back.
- **Fold a card** to its title with **Hide ▾** / **Show ▴**.
- **Lock a card** with its padlock: it stays in place and the others move around it. **Lock Cards**, at the top of the
  window or in **View**, keeps every card still.
- **Change the left column's width:** drag the edge between the columns; double-click it for the usual width.

The step list takes most of the spare height and the Activity log a part, wherever they are. A column with more than fits
scrolls, also while a card is held near its edge. Where the cards are, their locks and the width are kept.
**View ▸ Reset View Options** puts them all back.

## Themes

<img src="../.github/readme/menu-theme-dark.png" alt="View, Theme, Dark Themes: the list of 24 dark themes" width="360" align="right">

**View ▸ Theme** has 24 dark and 14 light themes, or **Match Operating System**. Hover over a theme to preview it; click
to keep it.

### Your own themes

**View ▸ Theme ▸ Import Theme…** adds a theme from a single `.json` file. It appears under **Custom Themes** and stays
there after the app closes. Importing a file with the same theme name again updates it. **Remove Custom Theme** takes an
imported theme off the list.

Two kinds of file work:

- **A VS Code color theme**, as it comes (comments and all). Its editor, sidebar and button colors are used.
- **A Groundhog theme.** **Export Current Theme…** saves the theme in use as one; change its colors and import it.

<br clear="right">

![View, Theme: Custom Themes with an imported theme, and Import Theme, Export Current Theme and Remove Custom Theme](../.github/readme/menu-theme-custom.png)

A Groundhog theme needs only `bg` (the background) and `text`; any color left out is worked out from those:

```json
{
  "name": "Ocean",
  "colors": { "bg": "#0B2030", "text": "#E0F0FF", "accent": "#20A0C0" }
}
```

<details>
<summary><b>Every color a theme can set</b></summary>

| Name | Used for |
|---|---|
| `bg` | The window's background |
| `card` | The cards, menus and the step list |
| `border` | Lines around cards, boxes and menus |
| `text`, `muted` | Text, and quieter text (hints, card titles) |
| `accent`, `accent_hover`, `accent_text` | Selected rows, the Play button and links; the button under the pointer; text on the accent |
| `input` | Text boxes and number boxes |
| `log_bg` | The Activity log |
| `track` | Disabled buttons, the status label while idle, and the menu bar item under the pointer |
| `ok`, `ok_bg` | "Playing" and other good news |
| `warn`, `warn_bg`, `warn_border` | Warnings |
| `err`, `err_bg` | "Recording", errors |

Colors are written `#RRGGBB`. A theme with the same name as a built-in one gets "(Imported)" added to its name. If the
text would be hard to read on the background, the Activity log says so.

</details>

### Theme credits

The Dark Themes and Light Themes use colors from these open-source editor color schemes, adjusted for readability as app
themes: Nord, Dracula, Solarized, Gruvbox, One Dark / One Light, Tokyo Night, Catppuccin (Mocha, Macchiato, Frappé,
Latte), Rosé Pine (main, Moon, Dawn), Everforest, Kanagawa (Wave, Lotus), Ayu (Dark, Mirage, Light), Palenight, Night Owl,
Cobalt2, Synthwave '84, Tomorrow (Night and Day), Monokai and Zenburn. Thanks to their authors.

## Window opacity

![View, Window Opacity: the Opacity slider](../.github/readme/menu-opacity.png)

**View ▸ Window Opacity** makes the whole window see-through, so a program behind it stays visible (handy with **Always on
Top**). Drag **Opacity** and the window changes as you go; it keeps that level until you change it. The whole app follows
it: menus, drop-down lists, dialogs, tooltips and the on-screen position marker.

While the window is see-through, opening and saving files uses the app's own file dialog instead of the Windows one, which
can't be see-through. On Linux, opacity depends on the desktop and often does nothing, especially on Wayland.

## Activity log

The log at the bottom right says what happened and when. **View ▸ Detailed Activity Log** also lists every step played.

**Next:** [Reference →](reference.md)
