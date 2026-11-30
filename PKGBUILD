# Maintainer: msaalkadraz
pkgname=dwl
pkgver=0.9
pkgrel=1
pkgdesc="Simple, hackable dynamic tiling Wayland compositor (dwl 0.9 with Sway-compat patchset)"
arch=('x86_64' 'aarch64')
url="https://github.com/msaalkadraz/dwl-perfected"
license=('GPL-3.0-or-later')
depends=('wlroots0.20' 'wayland' 'pango' 'cairo' 'libinput' 'libxkbcommon' 'libxcb' 'xcb-util-wm')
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
source=("https://codeberg.org/dwl/dwl/releases/download/v$pkgver/$pkgname-v$pkgver.tar.gz")
sha256sums=('51ed5da49942ca3272b6f2c4f1d7641b0b947a6eb1c264dce8a65b4d245596af')

prepare() {
	cd "$srcdir/$pkgname-v$pkgver"
	if ! grep -q "autostartexec" dwl.c; then
		rm -f protocols/dwl-ipc-unstable-v2.xml simple_scratchpad.h
		patch -p1 -i "$startdir/patches/dwl-0.9-sway-compat.patch"
	fi
	if [ -s "$startdir/config.h" ] && ! cmp -s "$startdir/config.h" config.h; then
		cp -f "$startdir/config.h" config.h
	fi
}

build() {
	cd "$srcdir/$pkgname-v$pkgver"
	if [ -s "$startdir/config.h" ] && ! cmp -s "$startdir/config.h" config.h; then
		cp -f "$startdir/config.h" config.h
	fi
	make
}

package() {
	cd "$srcdir/$pkgname-v$pkgver"
	make PREFIX=/usr DESTDIR="$pkgdir" install
	install -Dm644 "$startdir/config/waybar/config-dwl" "$pkgdir/usr/share/doc/$pkgname/waybar/config-dwl"
	install -Dm644 "$startdir/config/waybar/style-dwl.css" "$pkgdir/usr/share/doc/$pkgname/waybar/style-dwl.css"
	install -Dm755 "$startdir/config/dwl/autostart.sh" "$pkgdir/usr/share/doc/$pkgname/autostart.sh"
}
