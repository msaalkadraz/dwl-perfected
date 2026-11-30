#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PREFIX="/usr/local"
INSTALL_CONFIGS=1
BUILD_AND_INSTALL=1
UNINSTALL=0
LAYOUT=""

usage() {
	cat <<'EOF'
Usage: ./install.sh [OPTIONS]

Build and install dwl (Sway-compat 0.9) and optional Waybar/autostart configs.

Options:
  --prefix DIR     Install prefix (default: /usr/local)
  --user           Install into ~/.local (no sudo required)
  --layout CODE    Set XKB keyboard layout in config.h before building (e.g. us, tr, de)
  --no-configs     Only build and install dwl (skip ~/.config files)
  --configs-only   Only install ~/.config files (skip building/installing dwl)
  --uninstall      Uninstall dwl binary, manpage, and desktop session file
  -h, --help       Show this help message
EOF
}

while [ $# -gt 0 ]; do
	case "$1" in
		--prefix)
			[ $# -ge 2 ] || { echo "Error: --prefix requires a directory" >&2; exit 1; }
			PREFIX="$2"
			shift 2
			;;
		--user)
			PREFIX="$HOME/.local"
			shift
			;;
		--layout)
			[ $# -ge 2 ] || { echo "Error: --layout requires a layout code" >&2; exit 1; }
			LAYOUT="$2"
			shift 2
			;;
		--no-configs)
			INSTALL_CONFIGS=0
			shift
			;;
		--configs-only)
			BUILD_AND_INSTALL=0
			shift
			;;
		--uninstall)
			UNINSTALL=1
			shift
			;;
		-h|--help)
			usage
			exit 0
			;;
		*)
			echo "Unknown option: $1" >&2
			usage >&2
			exit 1
			;;
	esac
done

run_priv() {
	if [ -w "$1" ] || [ "$(id -u)" -eq 0 ]; then
		shift
		"$@"
	else
		shift
		sudo "$@"
	fi
}

check_deps() {
	local missing_tools=()
	local missing_pkgs=()

	for cmd in make pkg-config wayland-scanner; do
		command -v "$cmd" >/dev/null 2>&1 || missing_tools+=("$cmd")
	done
	if ! command -v "${CC:-cc}" >/dev/null 2>&1; then
		missing_tools+=("${CC:-cc}")
	fi

	if command -v pkg-config >/dev/null 2>&1; then
		local pkgs=(wlroots-0.20 wayland-server wayland-protocols xkbcommon libinput pangocairo)
		if grep -qE '^XWAYLAND[[:space:]]*=[[:space:]]*-DXWAYLAND' "$SCRIPT_DIR/config.mk"; then
			pkgs+=(xcb xcb-icccm)
		fi
		for pkg in "${pkgs[@]}"; do
			pkg-config --exists "$pkg" 2>/dev/null || missing_pkgs+=("$pkg")
		done
		if pkg-config --exists scenefx-0.5 2>/dev/null; then
			echo "[info] scenefx-0.5 detected (blur & rounded corners support enabled)"
		else
			echo "[info] scenefx-0.5 not found (building with standard wlroots; opacity enabled, blur disabled)"
		fi
	fi

	if [ ${#missing_tools[@]} -gt 0 ] || [ ${#missing_pkgs[@]} -gt 0 ]; then
		echo "Missing build dependencies detected:" >&2
		[ ${#missing_tools[@]} -gt 0 ] && echo "  Tools: ${missing_tools[*]}" >&2
		[ ${#missing_pkgs[@]} -gt 0 ] && echo "  pkg-config libraries: ${missing_pkgs[*]}" >&2
		cat >&2 <<'EOF'

Install build dependencies first, for example:
  Arch Linux:
    sudo pacman -S --needed base-devel wlroots0.20 wayland wayland-protocols libxkbcommon libinput pango cairo libxcb xcb-util-wm
  Fedora:
    sudo dnf install gcc make pkgconf-pkg-config wlroots-devel wayland-devel wayland-protocols-devel libxkbcommon-devel libinput-devel pango-devel cairo-devel libxcb-devel xcb-util-wm-devel
  Debian / Ubuntu (requires wlroots 0.20):
    sudo apt install build-essential pkg-config libwlroots-0.20-dev libwayland-dev wayland-protocols libxkbcommon-dev libinput-dev libpango1.0-dev libcairo2-dev libxcb1-dev libxcb-icccm4-dev
EOF
		exit 1
	fi
}

install_file_with_backup() {
	local src="$1"
	local dst="$2"
	local mode="$3"

	mkdir -p "$(dirname "$dst")"
	if [ -f "$dst" ]; then
		if cmp -s "$src" "$dst"; then
			echo "  [unchanged] $dst"
			return 0
		fi
		local bak="${dst}.bak.$(date +%Y%m%d-%H%M%S)"
		cp -a "$dst" "$bak"
		echo "  [backup]    $bak"
	fi
	cp -f "$src" "$dst"
	chmod "$mode" "$dst"
	echo "  [installed] $dst"
}

if [ "$UNINSTALL" -eq 1 ]; then
	echo "Uninstalling dwl from $PREFIX..."
	target_check="$PREFIX"
	[ -d "$target_check" ] || target_check="$(dirname "$PREFIX")"
	run_priv "$target_check" make -C "$SCRIPT_DIR" PREFIX="$PREFIX" uninstall
	if [ "$PREFIX" = "/usr/local" ] && [ -f /usr/share/wayland-sessions/dwl.desktop ]; then
		run_priv /usr/share/wayland-sessions rm -f /usr/share/wayland-sessions/dwl.desktop
	fi
	echo "Uninstall complete."
	exit 0
fi

if [ "$BUILD_AND_INSTALL" -eq 1 ]; then
	check_deps

	if [ -n "$LAYOUT" ]; then
		if [[ ! "$LAYOUT" =~ ^[a-zA-Z0-9_,+-]+$ ]]; then
			echo "Error: invalid XKB layout '$LAYOUT'" >&2
			exit 1
		fi
		echo "Setting XKB layout to '$LAYOUT' in config.h..."
		[ -f "$SCRIPT_DIR/config.h" ] || cp "$SCRIPT_DIR/config.def.h" "$SCRIPT_DIR/config.h"
		sed -i "s/\.layout = \"[^\"]*\"/\.layout = \"$LAYOUT\"/" "$SCRIPT_DIR/config.h"
	fi

	echo "Building dwl..."
	make -C "$SCRIPT_DIR" clean >/dev/null
	make -C "$SCRIPT_DIR" -j"$(nproc 2>/dev/null || echo 1)"

	echo "Installing dwl to $PREFIX..."
	target_check="$PREFIX"
	while [ ! -d "$target_check" ] && [ "$target_check" != "/" ]; do
		target_check="$(dirname "$target_check")"
	done
	run_priv "$target_check" make -C "$SCRIPT_DIR" PREFIX="$PREFIX" install

	# Ensure Display Managers (GDM/SDDM/LightDM) can find dwl.desktop when installed to /usr/local
	if [ "$PREFIX" = "/usr/local" ]; then
		run_priv /usr/share mkdir -p /usr/share/wayland-sessions
		run_priv /usr/share/wayland-sessions cp -f "$SCRIPT_DIR/dwl.desktop" /usr/share/wayland-sessions/dwl.desktop
		run_priv /usr/share/wayland-sessions chmod 644 /usr/share/wayland-sessions/dwl.desktop
	fi
fi

if [ "$INSTALL_CONFIGS" -eq 1 ]; then
	cfg_home="${XDG_CONFIG_HOME:-$HOME/.config}"
	echo "Installing Waybar & dwl user configurations into $cfg_home..."
	install_file_with_backup "$SCRIPT_DIR/config/waybar/config-dwl" "$cfg_home/waybar/config-dwl" 644
	install_file_with_backup "$SCRIPT_DIR/config/waybar/style-dwl.css" "$cfg_home/waybar/style-dwl.css" 644
	install_file_with_backup "$SCRIPT_DIR/config/dwl/autostart.sh" "$cfg_home/dwl/autostart.sh" 755
fi

cat <<EOF

Done!
- Binary: $PREFIX/bin/dwl
- Start from a TTY:        dwl
- Display manager entry:   dwl (Wayland session)
- Custom wallpaper:        place ~/.config/dwl/wallpaper.jpg (or .png)
- Customize dwl:           edit $SCRIPT_DIR/config.h and re-run ./install.sh --no-configs
EOF
if [[ ":$PATH:" != *":$PREFIX/bin:"* ]]; then
	echo "Note: $PREFIX/bin is not in your current PATH. Add it to your shell profile."
fi
