# dwl (Sway-Compat Edition)

A customized, Sway-compatible build of **[dwl 0.9](https://codeberg.org/dwl/dwl)** (dwm for Wayland) packaged for easy deployment and installation.

## Features

- **Sway-style container split tiling (`swaysplit`)** with `Super+b` (horizontal split), `Super+v` (vertical split), and `Super+e` (toggle split), plus `Super+h/j/k/l` (or Arrow keys) directional focus (`focusdir`) and window movement (`movedir`)
- **Sway-style window titlebars** rendered with PangoCairo (black background, `#FF14FF` focused, `#00F000` unfocused, `#DB3279` urgent)
- **Vanity gaps** (`gappih/gappiv = 10`, `gappoh/gappov = 5`) & 3px borders
- **Configurable window opacity & optional blur** (`0.7` default opacity, per-element & per-app opacity controls, plus optional `scenefx-0.5` background blur and rounded corners)
- **10 workspaces/tags (`1..9, 0`)** with `pertag` layout memory
- **Waybar integration** via `dwl-ipc-unstable-v2` (`dwl/tags` module) + included neon-on-black Waybar config and stylesheet
- **Resize mode (`Super+r`)** with keyboard-driven resize (`moveresizekb`) via `h/j/k/l` or arrow keys
- **Scratchpad** (`simple_scratchpad`: `Super+Shift+-` add, `Super+-` toggle, `Super+Ctrl+-` remove)
- **Locked-screen media/brightness keys** (`lockedkeys` — volume, media playback, and brightness work even while `swaylock` is active)
- **Built-in `autostart`** (launches `swaybg`, `waybar`, `hypridle`, and syncs D-Bus/systemd/XWayland environment automatically, and cleans up on exit)
- **XWayland enabled** by default in `config.mk`

## Dependencies

### Build Dependencies
- C compiler (`gcc` or `clang`), `make`, `pkg-config`
- `wlroots 0.20` (`wlroots0.20` on Arch)
- `wayland-server`, `wayland-protocols`, `wayland-scanner`
- `xkbcommon`, `libinput`, `pango`, `cairo`
- `libxcb`, `xcb-icccm` (for XWayland; disable `XWAYLAND` in `config.mk` if unwanted)

### Recommended Runtime Tools
- **Bar & Launcher:** `waybar`, `wmenu` (`wmenu-run`)
- **Wallpaper & Idle/Lock:** `swaybg`, `swaylock`, `swaynag`, `hypridle`
- **Terminals & Apps:** `kitty` (primary), `foot` (secondary), `firefox`, `thunar`
- **Utilities:** `flameshot`, `grim`, `pactl` (PipeWire/PulseAudio), `playerctl`, `brightnessctl`, `xsettingsd`, `xprop`
- **Font:** `JetBrains Mono` (`ttf-jetbrains-mono` on Arch)

## Installation

### Option 1: Universal Installer (`install.sh`)

```sh
git clone https://github.com/msaalkadraz/dwl-perfected.git
cd dwl-perfected
./install.sh
```

Useful flags:
- `./install.sh --layout tr` — set your XKB keyboard layout (default: `us`) before building
- `./install.sh --user` — install binary to `~/.local/bin` without `sudo`
- `./install.sh --no-configs` — build and install only `dwl`, skipping `~/.config` files
- `./install.sh --configs-only` — only install Waybar & autostart configs
- `./install.sh --uninstall` — remove installed `dwl` binary, manpage, and desktop entry

### Option 2: Arch Linux (`PKGBUILD`)

```sh
git clone https://github.com/msaalkadraz/dwl-perfected.git
cd dwl-perfected
makepkg -si
```

Then copy the reference Waybar configs if desired:
```sh
./install.sh --configs-only
```

### Option 3: Manual `make`

```sh
make
sudo make install
mkdir -p ~/.config/waybar
cp config/waybar/config-dwl config/waybar/style-dwl.css ~/.config/waybar/
```

Note: `sudo make install` installs to `/usr/local` by default. If your display manager only scans `/usr/share/wayland-sessions`, use `sudo make PREFIX=/usr install` or copy `dwl.desktop` to `/usr/share/wayland-sessions/`.

## Customization

Edit [`config.h`](config.h) and rebuild (`./install.sh --no-configs` or `make && sudo make install`):

- **Keyboard layout:** Change `.layout = "us"` in `xkb_rules` (e.g., `"tr"`, `"de"`, or `"us,tr"` with `.options = "grp:alt_shift_toggle"`).
- **Wallpaper:** Place an image at `~/.config/dwl/wallpaper.jpg` (or `.png`, or `~/Pictures/wallpaper.jpg`). If none is found, `swaybg` uses a solid `#000000` background.
- **Display scaling / 1080p vs HiDPI:** The default `titlebar_height = 42`, `titlebar_font = "JetBrains Mono 28px"`, and Waybar `font-size: 24px` are tuned for HiDPI screens (e.g., 2880x1800 at scale `1`). On a standard 1080p screen, consider lowering `titlebar_height` to `28`, `titlebar_font` to `"JetBrains Mono 14px"`, `menucmd` `-f` to `'monospace 12'`, and `config/waybar/style-dwl.css` `font-size` to `14px` (with Waybar `"height": 30`).
- **Cursor theme:** Set `cursor_theme` in `config.h` (default `NULL` uses your system cursor theme) and `cursor_size`.
- **Opacity & Blur:** All opacity and blur rates live near the top of [`config.h`](config.h) (`default_opacity = 0.7f`, `unfocused_opacity`, `fullscreen_opacity`, `titlebar_opacity`, `border_opacity`, `layer_opacity`, `blur_passes`, `blur_radius`, `blur_noise`, `blur_brightness`, `blur_contrast`, `blur_saturation`, `blur_strength`, `blur_alpha`, `corner_radius`), with `#define` switches (`BLUR_ENABLE`, `BLUR_XRAY`, `BLUR_ON_LAYERS`, `OPACITY_ON_*`, `OPACITY_KEYBINDS`) so unused abilities stay off until you flip `0` to `1`. Background blur and rounded corners are enabled automatically when `scenefx-0.5` is installed.
- **Hardware temperature sensor:** Waybar auto-detects the thermal zone by default. If it picks the wrong sensor, add `"hwmon-path": "/sys/class/hwmon/hwmonX/temp1_input"` to `"temperature"` in `~/.config/waybar/config-dwl`.

## Default Keybindings (`Super` = `Mod4` / Windows Key)

| Keybinding | Action |
|---|---|
| `Super + Return` | Launch `kitty` |
| `Super + Ctrl + Return` | Launch `foot` |
| `Super + d` | Launch `wmenu-run` |
| `Super + Shift + q` | Close focused window |
| `Super + Shift + f / d / a` | Launch Firefox / Thunar / Flameshot |
| `Super + Ctrl + l` | Lock screen (`swaylock`) |
| `Super + Shift + e` | Exit prompt (`swaynag`) |
| `Super + h/j/k/l` or Arrows | Focus window in direction |
| `Super + Shift + h/j/k/l` or Arrows | Move window in direction |
| `Super + b` / `Super + v` / `Super + e` | Split horizontal / vertical / toggle split |
| `Super + i` / `Super + ş` | Increase / decrease master count (`incnmaster`) |
| `Super + s` / `Super + w` / `Super + m` | Monocle layout |
| `Super + t` / `Super + Shift + t` | `swaysplit` / floating layout |
| `Super + Shift + Space` | Toggle floating |
| `Super + Space` | Switch focus between tiled and floating |
| `Super + f` | Toggle fullscreen |
| `Super + o` / `Super + Shift + o` / `Super + Ctrl + o` | Toggle / increase / decrease focused window opacity |
| `Super + r` | Enter resize mode (`h/j/k/l` or arrows to resize, `Esc`/`Enter`/`Super+r` to exit) |
| `Super + Shift + -` / `Super + -` / `Super + Ctrl + -` | Add / toggle / remove scratchpad |
| `Super + 1..9, 0` | Switch workspace / tag `1..10` |
| `Super + Shift + 1..9, 0` | Move window to workspace `1..10` |
| `Super + ,` / `Super + .` | Focus previous / next monitor |
| `Print` | Screenshot (`grim`) |
| `XF86Audio*` / `XF86MonBrightness*` | Volume, media, brightness (works when locked) |

## Repository Layout

- `dwl.c`, `client.h`, `ime.h`, `util.h`, `simple_scratchpad.h`, `protocols/` — patched `dwl` 0.9 source
- `patches/dwl-0.9-sway-compat.patch` — unified Sway-compatibility patch against upstream `dwl` 0.9
- `config.h` / `config.def.h` — portable compositor configuration
- `config/waybar/` — `config-dwl` and `style-dwl.css`
- `config/dwl/autostart.sh` — optional standalone startup script (`dwl -s`)
- `install.sh` — cross-distro build & configuration installer
- `PKGBUILD` — Arch Linux package recipe

## Credits

- Upstream [dwl](https://codeberg.org/dwl/dwl) (GPL-3.0)
- Patch concepts adapted from the dwl community patches (`ipc`, `pertag`, `movestack`, `simple_scratchpad`, `cursortheme`, `lockedkeys`, `modes`, `moveresizekb`, `autostart`, `vanitygaps`, Sway split & titlebars)
