# Groundhog on Linux (experimental)

[Guide](README.md) · [Getting started](getting-started.md) · [Editing steps](steps.md) ·
[Smarter macros](smarter-macros.md) · [Options](options.md) · [Reference](reference.md) · **Linux**

> [!WARNING]
> The Linux version is tested on Ubuntu 24.04 in a virtual computer (GNOME and Xfce on X11, Sway on Wayland), but little
> on real ones. Expect problems, and please [report them](https://github.com/cincottash/Groundhog/issues) with your
> distribution, desktop, and whether you're on X11 or Wayland (`echo $XDG_SESSION_TYPE` prints it).

**For the best results, log in with an X11 session** ("Xorg" or "X11" on the login screen's settings button). Recording and
playback work in every program there, but the Linux version is still far less tested than the Windows one.

## Install

1. Download [Groundhog-x86_64.AppImage](https://github.com/cincottash/Groundhog/releases/latest/download/Groundhog-x86_64.AppImage).
2. Make it executable: `chmod +x Groundhog-x86_64.AppImage`
3. Run it.

**You need** a 64-bit x86 PC with a recent distribution (Ubuntu 22.04 or newer, or the same age).

- **If it says that it needs FUSE or can't find `fusermount`:** install FUSE (`sudo apt install fuse3`), or run it without:
  `./Groundhog-x86_64.AppImage --appimage-extract-and-run`.
- **For Find Text steps:** install Tesseract (`sudo apt install tesseract-ocr`).

## What works where

| Session | Recording | Playback |
|---|---|---|
| **X11** ("Xorg" at the login screen) | every program | every program |
| **Wayland**, with access to `/dev/uinput` | programs running through XWayland | every program |
| **Wayland**, without that access | programs running through XWayland | programs running through XWayland |

The app checks your session when it starts and uses the best method available; the Activity log says which one. On Wayland
the status at the top right reads **Ready (Wayland: Limited)**, with a **What's Limited?** link.

**Find Clicked Buttons by Picture** and blocking the keyboard during playback are Windows-only for now.

## Limits on Wayland

Wayland is the default on most current distributions, for example Ubuntu, Fedora, and KDE Plasma 6. It doesn't let one
program see or control others, so there:

- **Recording other programs doesn't work.** Clicks, moves and typing in most programs aren't recorded; only older programs
  that run through XWayland are.
- **The window you're working in isn't detected**, so Window Focus steps and positions relative to a window don't work.
- **Global hotkeys** (F9, F10, Esc) only work while an XWayland program is in front.
- **Window opacity** usually does nothing.
- **Find Image, Find Text and Save Screenshot** see only XWayland windows.
- **Playback** reaches every program only after the one-time setup below; otherwise only XWayland programs.

The app's own window runs through XWayland (it picks that by itself, also where Qt programs are set to use Wayland). If
XWayland is turned off, the app says so and doesn't start.

## Playing back into every program on Wayland

Give your user access to `/dev/uinput` once, then log out and back in:

```
echo 'KERNEL=="uinput", GROUP="input", MODE="0660", OPTIONS+="static_node=uinput"' | sudo tee /etc/udev/rules.d/60-groundhog-uinput.rules
sudo usermod -aG input "$USER"
sudo udevadm control --reload-rules && sudo udevadm trigger
```

The first line lets members of the `input` group use `/dev/uinput`; the second adds you to that group.

Playback through `/dev/uinput` types only the characters that your keyboard layout has (accents typed with two keys
included). "Window Focus", "Wait for Pixel Color", "Wait for Key" and positions relative to a window aren't available
(Wayland keeps that information private); the Activity log says when a step was skipped.
