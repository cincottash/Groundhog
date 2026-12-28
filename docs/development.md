# Development

[Guide](README.md) · [Building](#building) · [Releases](#releases) · [Code layout](#code-layout)

Groundhog is C++20 with Qt 6 (6.5 or newer) and CMake.

## Building

**Windows**, with [MSYS2](https://www.msys2.org), UCRT64 environment:

```
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja ^
          mingw-w64-ucrt-x86_64-pkgconf mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-qt6-svg
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

For the single self-contained exe, also install `mingw-w64-ucrt-x86_64-qt6-static`, plus the libraries it links (`libtiff
libwebp harfbuzz freetype libpng zlib pcre2 openssl libb2 brotli bzip2`, each with the `mingw-w64-ucrt-x86_64-` prefix), and
configure with `-DSTATIC_BUILD=ON -DCMAKE_PREFIX_PATH=/ucrt64/qt6-static`.

**Linux:** install Qt 6 (with the SVG module), CMake, Ninja and the X11 development files (`libx11-dev libxtst-dev libxi-dev` on
Debian and Ubuntu), then run the same two `cmake` commands.

**Changing the icon:** it's drawn three times, so it stays clear when small: `resources/icon.svg` (64 pixels and up),
`icon_medium.svg` (25 to 48) and `icon_small.svg` (up to 24). Edit all three, then rebuild `packaging/icon.ico` with the
small tool in `packaging/make_icon.cpp` (build it against Qt Gui and Qt Svg, then run
`make_icon resources/icon.svg packaging/icon.ico`).

## Releases

GitHub Actions (`.github/workflows/build-apps.yml`) builds the Windows exe and the Linux AppImage and checks that both start.
On Linux it also records and plays back for real on a virtual X11 display (`.github/ci/x11_check.sh`).

- **Pull requests:** the built files are kept with the run for 14 days (open the run, then **Artifacts**).
- **Every merge into `main`:** a new release is published with both files, numbered automatically (v1.0.1 → v1.0.2). Put
  `[minor]` or `[major]` in the pull request's **title** for v1.1.0 or v2.0.0.
- **The exe's version** (its Properties in File Explorer) is the release's own: CMake fills it into `packaging/app.rc.in`.

## Code layout

| Folder | What's there |
|---|---|
| `src/core` | Macro steps and file format (`Action`), recording logic (`Recorder`), playback (`Player`), mouse paths (`Paths`), variables and expressions (`Expr`), finding pictures and phrases on the screen (`ImageFind`). No operating-system code. |
| `src/platform` | The operating-system layer: `win/` (hooks, input, hotkeys, windows, screen pictures, text recognition in `WinOcr`), `linux/` (X11 with XRecord and XTest, `/dev/uinput` for Wayland, and the choice between them). |
| `src/app` | The window, cards (`Cards`; dragged by `CardMover`; the column edge, `PanelEdge`), menus, step editor, themes, settings and app data folder; Macro Hotkeys and Schedules (`AutoRunDialogs`); the screen-area picker (`ScreenPicker`); the language choice (`Language`). |
| `src/app/i18n` | The translations: `es.json` holds every English text the app shows with its Spanish. Text in the code goes through `T("…")` (`src/core/Tr.h`); text without an entry shows in English. |
| `resources` | Icon and small images used by the themes. |
| `packaging` | Windows icon and version info (`app.rc.in`), the icon tool, the Linux desktop entry. |
