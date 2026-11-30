/* dwl 0.9 configuration (Sway-compatible patchset)
 * Patches included:
 *   dwl-ipc-unstable-v2 + pertag, movestack, simple_scratchpad,
 *   cursortheme, lockedkeys, modes + moveresizekb, autostart,
 *   Sway-style binary split tree (swaysplit) & window titlebars, XWayland.
 */

#define COLOR(hex)    { ((hex >> 24) & 0xFF) / 255.0f, \
                        ((hex >> 16) & 0xFF) / 255.0f, \
                        ((hex >> 8) & 0xFF) / 255.0f, \
                        (hex & 0xFF) / 255.0f }

/* appearance */
static const int sloppyfocus               = 1;  /* focus follows mouse */
static const int bypass_surface_visibility = 0;  /* 1 means idle inhibitors disable idle tracking even when hidden */
static const unsigned int borderpx         = 3;  /* window border thickness */
static const unsigned int snap             = 32; /* snap pixel */
static const unsigned int gappih           = 10; /* horizontal inner gap between windows */
static const unsigned int gappiv           = 10; /* vertical inner gap between windows */
static const unsigned int gappoh           = 5;  /* horizontal outer gap between windows and screen edge */
static const unsigned int gappov           = 5;  /* vertical outer gap between windows and screen edge */
static const float rootcolor[]             = COLOR(0x000000ff); /* background #000000 */
static const float bordercolor[]           = COLOR(0x000000ff); /* unfocused border #000000 */
static const float focuscolor[]            = COLOR(0x000000ff); /* focused border #000000 (use 0xff14ffff for magenta border) */
static const float urgentcolor[]           = COLOR(0xdb3279ff); /* urgent border #DB3279 */
static const float fullscreen_bg[]         = {0.0f, 0.0f, 0.0f, 1.0f};

/* Opacity & Blur (0.0f = transparent, 1.0f = opaque)
 * Use the #define switches (1 = enabled, 0 = disabled) and numbers below to manage
 * every opacity and blur rate. Background blur & rounded corners use scenefx-0.5
 * (auto-detected at build time; opacity works everywhere with standard wlroots).
 */
#define OPACITY_ON_TITLEBAR     1       /* 1 = apply titlebar_opacity to titlebars, 0 = opaque */
#define OPACITY_ON_BORDER       1       /* 1 = apply border_opacity to borders, 0 = opaque */
#define OPACITY_ON_FULLSCREEN   0       /* 0 = use fullscreen_opacity in fullscreen, 1 = keep window opacity */
#define OPACITY_ON_UNMANAGED    0       /* 1 = apply unmanaged_opacity to popups/tooltips, 0 = default */
#define OPACITY_ON_LAYERS       0       /* 1 = apply layer_opacity to bars/launchers (not wallpaper), 0 = off */
#define OPACITY_KEYBINDS        1       /* 1 = enable Super+o / Super+Shift+o / Super+Ctrl+o keys, 0 = off */
#define OPACITY_STEP            0.05f   /* step for runtime opacity +/- keybindings */

static const float default_opacity         = 0.7f;  /* focused/default window opacity (change this number) */
static const float unfocused_opacity       = 0.7f;  /* unfocused window opacity */
static const float fullscreen_opacity      = 1.0f;  /* fullscreen window opacity */
static const float titlebar_opacity        = 0.7f;  /* window titlebar opacity */
static const float border_opacity          = 0.7f;  /* window border opacity */
static const float unmanaged_opacity       = 1.0f;  /* unmanaged X11 popup/menu opacity */
static const float layer_opacity           = 1.0f;  /* layer-shell opacity (when OPACITY_ON_LAYERS = 1) */

#define BLUR_ENABLE             0       /* 1 = enable background blur (requires scenefx-0.5), 0 = off */
#define BLUR_XRAY               0       /* 1 = blur only bottom/wallpaper layer, 0 = blur stacked windows */
#define BLUR_IGNORE_FULLSCREEN  1       /* 1 = disable blur behind fullscreen windows */
#define BLUR_ON_LAYERS          0       /* 1 = enable blur behind layer-shell surfaces (waybar, wmenu, etc.) */

static const int   blur_passes             = 3;     /* blur passes (higher = smoother, heavier GPU) */
static const int   blur_radius             = 4;     /* blur radius in pixels */
static const float blur_noise              = 0.02f; /* blur grain/noise (0.0f - 1.0f) */
static const float blur_brightness         = 1.0f;  /* blur brightness (1.0f = normal) */
static const float blur_contrast           = 1.0f;  /* blur contrast (1.0f = normal) */
static const float blur_saturation         = 1.0f;  /* blur saturation (1.0f = normal) */
static const float blur_strength           = 1.0f;  /* per-window blur strength (0.0f - 1.0f) */
static const float blur_alpha              = 1.0f;  /* per-window blur alpha (0.0f - 1.0f) */
static const int   corner_radius           = 0;     /* rounded corner radius in px (0 = square, scenefx-0.5) */

/* Sway-style window titlebar (for 1080p scale 1, consider height 28 & "JetBrains Mono 14px") */
static const unsigned int titlebar_height  = 42;
static const char *titlebar_font           = "JetBrains Mono 28px";
static const float titlebar_bg[]           = COLOR(0x000000ff);
static const float titlebar_fg_focus[]     = COLOR(0xff14ffff); /* #FF14FF */
static const float titlebar_fg_unfocus[]   = COLOR(0x00f000ff); /* #00F000 */
static const float titlebar_bg_urgent[]    = COLOR(0xdb3279ff); /* #DB3279 */
static const float titlebar_fg_urgent[]    = COLOR(0xffffffff); /* #FFFFFF */

/* Cursor theme (NULL uses the system default Xcursor theme) */
static const char *cursor_theme            = NULL;
static const char cursor_size[]            = "24";

/* modes (Sway: mode "resize") */
enum {
	RESIZE,
};
static const char *modes_labels[] = {
	"resize",
};

#define SCRATCHPAD_COUNT 3
/* tagging - 10 workspaces (1..9, 0) */
#define TAGCOUNT (10)

/* logging */
static int log_level = WLR_ERROR;

/* Autostart (started automatically when dwl starts, killed cleanly on exit) */
static const char *const autostart[] = {
	/* Wallpaper: checks ~/.config/dwl/wallpaper.* and ~/Pictures/wallpaper.*, falls back to #000000 */
	"/bin/sh", "-c",
	"command -v swaybg >/dev/null 2>&1 || exit 0; "
	"cfg=\"${XDG_CONFIG_HOME:-$HOME/.config}/dwl\"; wp=\"\"; "
	"for f in \"$cfg/wallpaper.jpg\" \"$cfg/wallpaper.jpeg\" \"$cfg/wallpaper.png\" "
	"\"$HOME/Pictures/wallpaper.jpg\" \"$HOME/Pictures/wallpaper.jpeg\" \"$HOME/Pictures/wallpaper.png\"; do "
	"[ -f \"$f\" ] && wp=\"$f\" && break; done; "
	"if [ -n \"$wp\" ]; then exec swaybg -i \"$wp\" -m fill; "
	"else exec swaybg -c '#000000'; fi",
	NULL,
	/* Status bar: uses waybar config-dwl/style-dwl.css if installed, otherwise default waybar */
	"/bin/sh", "-c",
	"command -v waybar >/dev/null 2>&1 || exit 0; "
	"cfg=\"${XDG_CONFIG_HOME:-$HOME/.config}/waybar\"; "
	"if [ -f \"$cfg/config-dwl\" ] && [ -f \"$cfg/style-dwl.css\" ]; then "
	"exec waybar -c \"$cfg/config-dwl\" -s \"$cfg/style-dwl.css\"; "
	"else exec waybar; fi",
	NULL,
	/* Idle daemon (only started if hypridle is installed) */
	"/bin/sh", "-c",
	"command -v hypridle >/dev/null 2>&1 && exec hypridle",
	NULL,
	/* D-Bus / systemd / XWayland environment sync */
	"/bin/sh", "-c",
	"export XDG_CURRENT_DESKTOP=\"${XDG_CURRENT_DESKTOP:-wlroots}\"; "
	"dbus-update-activation-environment --systemd WAYLAND_DISPLAY XDG_CURRENT_DESKTOP XCURSOR_THEME XCURSOR_SIZE 2>/dev/null || true; "
	"systemctl --user import-environment WAYLAND_DISPLAY XDG_CURRENT_DESKTOP XCURSOR_THEME XCURSOR_SIZE 2>/dev/null || true; "
	"if command -v xsettingsd >/dev/null 2>&1; then pkill -x xsettingsd 2>/dev/null || true; xsettingsd & fi; "
	"if command -v xprop >/dev/null 2>&1 && [ -f \"$HOME/.Xresources\" ]; then "
	"sleep 0.4; DISPLAY=\"${DISPLAY:-:0}\" xprop -root -f RESOURCE_MANAGER 8s -set RESOURCE_MANAGER \"$(cat \"$HOME/.Xresources\")\" 2>/dev/null || true; fi; "
	"sleep 0.6; systemctl --user restart xdg-desktop-portal 2>/dev/null || true",
	NULL,
	NULL /* terminate */
};

/* window rules (opacity <= 0.0f uses default/unfocused opacity; > 0.0f overrides per app) */
static const Rule rules[] = {
	/* app_id             title       tags mask     isfloating   monitor   opacity */
	/* { "firefox",       NULL,       0,            0,           -1,       1.0f }, */
	{ NULL,               NULL,       0,            0,           -1,       0.0f },
};

/* layout(s) */
static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      swaysplit },
	{ "><>",      NULL },    /* floating */
	{ "[M]",      monocle }, /* tabbed/stacking equivalent */
	{ "[T]",      tile },
};

/* monitors */
static const MonitorRule monrules[] = {
	/* name        mfact  nmaster scale layout       rotate/reflect                x    y */
	{ NULL,       0.55f, 1,      1,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL,   -1,  -1 },
};

/* keyboard (change .layout to your XKB layout, e.g. "us", "tr", "de", or "us,tr") */
static const struct xkb_rule_names xkb_rules = {
	.layout = "us",
	.options = NULL, /* e.g. "grp:alt_shift_toggle" for multiple layouts */
};

static const int repeat_rate = 25;
static const int repeat_delay = 600;

/* Trackpad */
static const int tap_to_click = 1;
static const int tap_and_drag = 1;
static const int drag_lock = 1;
static const int natural_scrolling = 0;
static const int disable_while_typing = 1;
static const int left_handed = 0;
static const int middle_button_emulation = 0;
static const enum libinput_config_scroll_method scroll_method = LIBINPUT_CONFIG_SCROLL_2FG;
static const enum libinput_config_click_method click_method = LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS;
static const uint32_t send_events_mode = LIBINPUT_CONFIG_SEND_EVENTS_ENABLED;
static const enum libinput_config_accel_profile accel_profile = LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE;
static const double accel_speed = 0.0;
static const enum libinput_config_tap_button_map button_map = LIBINPUT_CONFIG_TAP_MAP_LRM;

/* Super/Logo key */
#define MODKEY WLR_MODIFIER_LOGO

#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                    KEY,            view,            {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL,  KEY,            toggleview,      {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_SHIFT, KEY,            tag,             {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT,KEY,toggletag,  {.ui = 1 << TAG} }

#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static const char *termcmd[]      = { "kitty", NULL };
static const char *footcmd[]      = { "foot", NULL };
static const char *menucmd[]      = {
	"/bin/sh", "-c",
	"PATH=\"$HOME/.local/bin:$PATH\" exec wmenu-run "
	"-N 000000 -n 00f000 -S 000000 -s cba6f7 -f 'monospace 22'",
	NULL
};
static const char *flameshotcmd[] = { "flameshot", "gui", NULL };
static const char *firefoxcmd[]   = {
	"/bin/sh", "-c",
	"PATH=\"$HOME/.local/bin:$PATH\" exec firefox",
	NULL
};
static const char *thunarcmd[]    = { "thunar", NULL };
static const char *lockcmd[]      = { "swaylock", NULL };
static const char *exitcmd[]      = {
	"swaynag", "-t", "warning",
	"-m", "You pressed the exit shortcut. Do you really want to exit dwl? This will end your Wayland session.",
	"-B", "Yes, exit dwl", "pkill -x dwl",
	NULL
};

static const Key keys[] = {
	/* modifier                               key                        function          argument */
	/* Basics & app launchers */
	{ MODKEY,                                 XKB_KEY_Return,            spawn,            {.v = termcmd} },
	{ MODKEY|WLR_MODIFIER_CTRL,               XKB_KEY_Return,            spawn,            {.v = footcmd} },
	{ MODKEY,                                 XKB_KEY_d,                 spawn,            {.v = menucmd} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_q,                 killclient,       {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_a,                 spawn,            {.v = flameshotcmd} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_f,                 spawn,            {.v = firefoxcmd} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_d,                 spawn,            {.v = thunarcmd} },
	{ MODKEY|WLR_MODIFIER_CTRL,               XKB_KEY_l,                 spawn,            {.v = lockcmd} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_e,                 spawn,            {.v = exitcmd} },

	/* Focus & move windows (Sway-style directional focus, move, and split) */
	{ MODKEY,                                 XKB_KEY_h,                 focusdir,         {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY,                                 XKB_KEY_j,                 focusdir,         {.i = WLR_DIRECTION_DOWN} },
	{ MODKEY,                                 XKB_KEY_k,                 focusdir,         {.i = WLR_DIRECTION_UP} },
	{ MODKEY,                                 XKB_KEY_l,                 focusdir,         {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY,                                 XKB_KEY_Left,              focusdir,         {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY,                                 XKB_KEY_Down,              focusdir,         {.i = WLR_DIRECTION_DOWN} },
	{ MODKEY,                                 XKB_KEY_Up,                focusdir,         {.i = WLR_DIRECTION_UP} },
	{ MODKEY,                                 XKB_KEY_Right,             focusdir,         {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_h,                 movedir,          {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_j,                 movedir,          {.i = WLR_DIRECTION_DOWN} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_k,                 movedir,          {.i = WLR_DIRECTION_UP} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_l,                 movedir,          {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_Left,              movedir,          {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_Down,              movedir,          {.i = WLR_DIRECTION_DOWN} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_Up,                movedir,          {.i = WLR_DIRECTION_UP} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_Right,             movedir,          {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_Return,            zoom,             {0} },

	/* Scratchpad */
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_minus,             addscratchpad,    {0} },
	{ MODKEY,                                 XKB_KEY_minus,             togglescratchpad, {0} },
	{ MODKEY|WLR_MODIFIER_CTRL,               XKB_KEY_minus,             removescratchpad, {0} },

	/* Resize mode */
	{ MODKEY,                                 XKB_KEY_r,                 entermode,        {.i = RESIZE} },

	/* Split & layouts */
	{ MODKEY,                                 XKB_KEY_b,                 splith,           {0} },
	{ MODKEY,                                 XKB_KEY_v,                 splitv,           {0} },
	{ MODKEY,                                 XKB_KEY_e,                 togglesplit,      {0} },
	{ MODKEY,                                 XKB_KEY_i,                 incnmaster,       {.i = +1} },
	{ MODKEY,                                 XKB_KEY_scedilla,          incnmaster,       {.i = -1} },
	{ MODKEY,                                 XKB_KEY_t,                 setlayout,        {.v = &layouts[0]} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_t,                 setlayout,        {.v = &layouts[1]} },
	{ MODKEY,                                 XKB_KEY_s,                 setlayout,        {.v = &layouts[2]} },
	{ MODKEY,                                 XKB_KEY_w,                 setlayout,        {.v = &layouts[2]} },
	{ MODKEY,                                 XKB_KEY_m,                 setlayout,        {.v = &layouts[2]} },
	{ MODKEY,                                 XKB_KEY_space,             focusmode,        {0} },
	{ MODKEY|WLR_MODIFIER_CTRL,               XKB_KEY_space,             setlayout,        {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_space,             togglefloating,   {0} },
	{ MODKEY,                                 XKB_KEY_f,                 togglefullscreen, {0} },
	{ MODKEY,                                 XKB_KEY_Tab,               view,             {0} },
#if OPACITY_KEYBINDS
	/* Per-window runtime opacity controls */
	{ MODKEY,                                 XKB_KEY_o,                 toggleopacity,    {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_o,                 changeopacity,    {.f = +OPACITY_STEP} },
	{ MODKEY|WLR_MODIFIER_CTRL,               XKB_KEY_o,                 changeopacity,    {.f = -OPACITY_STEP} },
#endif

	/* Multi-monitor navigation */
	{ MODKEY,                                 XKB_KEY_comma,             focusmon,         {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY,                                 XKB_KEY_period,            focusmon,         {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_comma,             tagmon,           {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_period,            tagmon,           {.i = WLR_DIRECTION_RIGHT} },

	/* Workspaces / Tags 1..10 (1..9, 0) */
	TAGKEYS(                                  XKB_KEY_1,                 0),
	TAGKEYS(                                  XKB_KEY_2,                 1),
	TAGKEYS(                                  XKB_KEY_3,                 2),
	TAGKEYS(                                  XKB_KEY_4,                 3),
	TAGKEYS(                                  XKB_KEY_5,                 4),
	TAGKEYS(                                  XKB_KEY_6,                 5),
	TAGKEYS(                                  XKB_KEY_7,                 6),
	TAGKEYS(                                  XKB_KEY_8,                 7),
	TAGKEYS(                                  XKB_KEY_9,                 8),
	TAGKEYS(                                  XKB_KEY_0,                 9),
	{ MODKEY,                                 XKB_KEY_grave,             view,             {.ui = ~0} },
	{ MODKEY|WLR_MODIFIER_SHIFT,              XKB_KEY_grave,             tag,              {.ui = ~0} },

	/* Volume & Mic (PulseAudio / PipeWire pactl) */
	{ 0,                                      XKB_KEY_XF86AudioMute,         spawn, SHCMD("pactl set-sink-mute @DEFAULT_SINK@ toggle") },
	{ 0,                                      XKB_KEY_XF86AudioLowerVolume,  spawn, SHCMD("pactl set-sink-volume @DEFAULT_SINK@ -5%") },
	{ 0,                                      XKB_KEY_XF86AudioRaiseVolume,  spawn, SHCMD("pactl set-sink-volume @DEFAULT_SINK@ +5%") },
	{ 0,                                      XKB_KEY_XF86AudioMicMute,      spawn, SHCMD("pactl set-source-mute @DEFAULT_SOURCE@ toggle") },

	/* Media controls (playerctl) */
	{ 0,                                      XKB_KEY_XF86AudioPlay,         spawn, SHCMD("playerctl play-pause") },
	{ 0,                                      XKB_KEY_XF86AudioPause,        spawn, SHCMD("playerctl play-pause") },
	{ 0,                                      XKB_KEY_XF86AudioPrev,         spawn, SHCMD("playerctl previous") },
	{ 0,                                      XKB_KEY_XF86AudioNext,         spawn, SHCMD("playerctl next") },
	{ 0,                                      XKB_KEY_XF86AudioStop,         spawn, SHCMD("playerctl stop") },

	/* Screen brightness (brightnessctl) */
	{ 0,                                      XKB_KEY_XF86MonBrightnessDown, spawn, SHCMD("brightnessctl set 5%-") },
	{ 0,                                      XKB_KEY_XF86MonBrightnessUp,   spawn, SHCMD("brightnessctl set 5%+") },

	/* Screenshot (grim) */
	{ 0,                                      XKB_KEY_Print,                 spawn, SHCMD("grim") },

	/* Emergency quit & VT switching */
	{ WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT,     XKB_KEY_BackSpace,         quit,             {0} },
#define CHVT(n) { WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT, XKB_KEY_F##n, chvt, {.ui = (n)} }
	CHVT(1), CHVT(2), CHVT(3), CHVT(4), CHVT(5), CHVT(6),
	CHVT(7), CHVT(8), CHVT(9), CHVT(10), CHVT(11), CHVT(12),
};

/* Mode keybindings (mode "resize") */
static const Modekey modekeys[] = {
	/* mode    { modifier, key, function, argument } */
	{ RESIZE, { 0, XKB_KEY_h,      moveresizekb, {.v = (int[]){  0, 0, -10,   0 }} } },
	{ RESIZE, { 0, XKB_KEY_j,      moveresizekb, {.v = (int[]){  0, 0,   0,  10 }} } },
	{ RESIZE, { 0, XKB_KEY_k,      moveresizekb, {.v = (int[]){  0, 0,   0, -10 }} } },
	{ RESIZE, { 0, XKB_KEY_l,      moveresizekb, {.v = (int[]){  0, 0,  10,   0 }} } },
	{ RESIZE, { 0, XKB_KEY_Left,   moveresizekb, {.v = (int[]){  0, 0, -10,   0 }} } },
	{ RESIZE, { 0, XKB_KEY_Down,   moveresizekb, {.v = (int[]){  0, 0,   0,  10 }} } },
	{ RESIZE, { 0, XKB_KEY_Up,     moveresizekb, {.v = (int[]){  0, 0,   0, -10 }} } },
	{ RESIZE, { 0, XKB_KEY_Right,  moveresizekb, {.v = (int[]){  0, 0,  10,   0 }} } },
	{ RESIZE, { 0, XKB_KEY_Return, entermode,    {.i = NORMAL} } },
	{ RESIZE, { 0, XKB_KEY_Escape, entermode,    {.i = NORMAL} } },
	{ RESIZE, { MODKEY, XKB_KEY_r, entermode,    {.i = NORMAL} } },
};

/* Locked-screen keybindings */
static const Key lockedkeys[] = {
	{ 0, XKB_KEY_XF86AudioMute,         spawn, SHCMD("pactl set-sink-mute @DEFAULT_SINK@ toggle") },
	{ 0, XKB_KEY_XF86AudioLowerVolume,  spawn, SHCMD("pactl set-sink-volume @DEFAULT_SINK@ -5%") },
	{ 0, XKB_KEY_XF86AudioRaiseVolume,  spawn, SHCMD("pactl set-sink-volume @DEFAULT_SINK@ +5%") },
	{ 0, XKB_KEY_XF86AudioMicMute,      spawn, SHCMD("pactl set-source-mute @DEFAULT_SOURCE@ toggle") },
	{ 0, XKB_KEY_XF86AudioPlay,         spawn, SHCMD("playerctl play-pause") },
	{ 0, XKB_KEY_XF86AudioPause,        spawn, SHCMD("playerctl play-pause") },
	{ 0, XKB_KEY_XF86AudioPrev,         spawn, SHCMD("playerctl previous") },
	{ 0, XKB_KEY_XF86AudioNext,         spawn, SHCMD("playerctl next") },
	{ 0, XKB_KEY_XF86AudioStop,         spawn, SHCMD("playerctl stop") },
	{ 0, XKB_KEY_XF86MonBrightnessDown, spawn, SHCMD("brightnessctl set 5%-") },
	{ 0, XKB_KEY_XF86MonBrightnessUp,   spawn, SHCMD("brightnessctl set 5%+") },
	{ WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT, XKB_KEY_BackSpace, quit, {0} },
	CHVT(1), CHVT(2), CHVT(3), CHVT(4), CHVT(5), CHVT(6),
	CHVT(7), CHVT(8), CHVT(9), CHVT(10), CHVT(11), CHVT(12),
};

/* Mouse bindings */
static const Button buttons[] = {
	{ MODKEY, BTN_LEFT,   moveresize,     {.ui = CurMove} },
	{ MODKEY, BTN_MIDDLE, togglefloating, {0} },
	{ MODKEY, BTN_RIGHT,  moveresize,     {.ui = CurResize} },
};

static const Axis axes[] = {
	{ 0, 0, NULL, {0} },
};
