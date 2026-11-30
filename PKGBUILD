# Maintainer: msaalkadraz
pkgname=dwl
pkgver=0.9
pkgrel=1
pkgdesc="Simple, hackable dynamic tiling Wayland compositor (dwl 0.9 with Sway-compat patchset)"
arch=('x86_64' 'aarch64')
url="https://codeberg.org/dwl/dwl"
license=('GPL-3.0-or-later')
depends=('wlroots0.20' 'pango' 'cairo' 'libinput' 'libxkbcommon' 'libxcb' 'xcb-util-wm')
provides=('wayland-compositor')
conflicts=('dwl')
makedepends=('wayland-protocols' 'pkgconf')
optdepends=(
	'scenefx: optional background blur and rounded corners'
	'xorg-xwayland: X11 application support'
	'waybar: status bar with dwl/tags support'
	'wmenu: Wayland application launcher'
	'swaybg: wallpaper daemon'
	'swaylock: screen locker'
	'swaynag: exit confirmation dialog'
	'hypridle: idle management daemon'
	'kitty: default terminal emulator'
	'foot: alternative terminal emulator'
	'flameshot: screenshot tool'
	'grim: Wayland screenshot utility'
	'playerctl: media key controls'
	'brightnessctl: backlight controls'
	'ttf-jetbrains-mono: default titlebar and Waybar font'
	'xsettingsd: XWayland DPI and cursor sync'
)
source=("https://codeberg.org/dwl/dwl/releases/download/v$pkgver/$pkgname-v$pkgver.tar.gz"
        "patches/dwl-0.9-sway-compat.patch"
        "config.h"
        "config/waybar/config-dwl"
        "config/waybar/style-dwl.css"
        "config/dwl/autostart.sh")
sha256sums=('51ed5da49942ca3272b6f2c4f1d7641b0b947a6eb1c264dce8a65b4d245596af'
            'SKIP'
            'SKIP'
            'SKIP'
            'SKIP'
            'SKIP')

prepare() {
	cd "$srcdir/$pkgname-v$pkgver"
	if ! grep -q "autostartexec" dwl.c; then
		rm -f protocols/dwl-ipc-unstable-v2.xml simple_scratchpad.h
		patch -p1 -i "$srcdir/dwl-0.9-sway-compat.patch"
	fi
	if [ -s "$srcdir/config.h" ] && ! cmp -s "$srcdir/config.h" config.h; then
		cp -f "$srcdir/config.h" config.h
	fi
}

build() {
	cd "$srcdir/$pkgname-v$pkgver"
	if [ -s "$srcdir/config.h" ] && ! cmp -s "$srcdir/config.h" config.h; then
		cp -f "$srcdir/config.h" config.h
	fi
	make
}

package() {
	cd "$srcdir/$pkgname-v$pkgver"
	make PREFIX="$pkgdir/usr" install
	install -Dm644 "$srcdir/config-dwl" "$pkgdir/usr/share/doc/$pkgname/waybar/config-dwl"
	install -Dm644 "$srcdir/style-dwl.css" "$pkgdir/usr/share/doc/$pkgname/waybar/style-dwl.css"
	install -Dm755 "$srcdir/autostart.sh" "$pkgdir/usr/share/doc/$pkgname/autostart.sh"
}
