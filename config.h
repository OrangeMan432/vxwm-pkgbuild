#pragma once

/* See LICENSE file for copyright and license details. */

/* appearance */
static const unsigned int borderpx  = 2;        /* border pixel of windows */
static const unsigned int snap      = 0;        /* snap pixel */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 0;        /* 0 means bottom bar */
#if DUALSTATUS
static const int showbotbar         = 1;        /* 0 means no bottom bar */
#endif
static const char *fonts[]          = { "Jetbrains Mono Nerd Font:size=16" };
static const char dmenufont[]       = "Jetbrains Mono Nerd Font:size=16";
#define COORDINATES_STYLE "[x%d y%d]" /* The style of coordinates displayed in bar, do not remove %d. */

/* static unsigned int baralpha = OPAQUE; */
static unsigned int baralpha = 0xf2;
static unsigned int borderalpha = OPAQUE;

static MAYBE_CONST char normbgcolor[]           = "#111111";
static MAYBE_CONST char normbordercolor[]       = "#161616";
static MAYBE_CONST char normfgcolor[]           = "#ddc7a1";
static MAYBE_CONST char selfgcolor[]            = "#ddc7a1";
static MAYBE_CONST char selbordercolor[]        = "#282828";
static MAYBE_CONST char selbgcolor[]            = "#282828";
static MAYBE_CONST char *colors[][3] = {
       /*               fg           bg           border   */
       [SchemeNorm] = { normfgcolor, normbgcolor, normbordercolor },
       [SchemeSel]  = { selfgcolor,  selbgcolor,  selbordercolor  },
};

#define CENTER_NEW_FLOATING_WINDOWS 1 // so, basically, it does what it says. (make 0 to turn off)
#define NEW_FLOATING_WINDOWS_APPEAR_UNDER_CURSOR 0 // so, basically, it does what it says. (make 0 to turn off)
#define NIRI_ALWAYS_CENTER_SINGLE_COLUMN 1 // centers a single niri column on the screen, like niri's always-center-single-column

#if GAPS
static const unsigned int gappx = 10;
#endif

#if BAR_HEIGHT
static const int user_bh = 40;
#endif

#if BAR_PADDING
static const int top_vertpad = (topbar || DUALSTATUS) ? (gappx + (STATUSBARBORDER ? borderpx : 0)) : 0;        /* top vertical padding of bar */
static const int bottom_vertpad = (!topbar || DUALSTATUS) ? (gappx + (STATUSBARBORDER ? borderpx : 0)) : 0;    /* bottom vertical padding of bar */
static const int left_sidepad = gappx + (STATUSBARBORDER ? borderpx : 0);                                      /* left horizontal padding of bar */
static const int right_sidepad = gappx + (STATUSBARBORDER ? borderpx : 0);                                     /* right horizontal padding of bar */
#endif

#define BAR_ALWAYS_ON_TOP 1 /* Makes internal bar on top of other windows. */

#if EXTERNAL_BARS
#define EXTERNAL_BARS_ALWAYS_ON_TOP 1 /* Makes external bars on top of other windows. */
#endif

#if INFINITE_TAGS
#define PINNED_WINDOWS_ALWAYS_ON_TOP 1 /* Makes pinned windows on top of other windows */
#endif

/* tagging */
static const char *tags[] = { "one", "two", "three", "four" };

#if OCCUPIED_TAGS_DECORATION
static const char *occupiedtags[] = { "one+", "two+", "three+", "four+" };
#endif

#if INFINITE_TAGS
#define MOVE_CANVAS_STEP 120 /* Defines how many pixel will be jumped when using movecanvas function */
#endif

#if INFINITE_TAGS && IT_SHOW_COORDINATES_IN_BAR
#define COORDINATES_DIVISOR 10 /* Defines by what number coordinates on the bar will be divided, can be used for making numbers smaller which makes navigation easier */
#endif

#if MOVE_RESIZE_WITH_KEYBOARD
#define MOVE_WITH_KEYBOARD_STEP 50 /* Defines by how many pixels windows will be resized with keyboard */
#define RESIZE_WITH_KEYBOARD_STEP 50 /* Defines by how many pixels windows will be resized with keyboard */
#endif

#if AUTOSTART
/* vxwm will execute this on startup (can be skipped with -ignoreautostart vxwm flag). */

	static const char *const autostart[] = {
	"pgrep -x dunst > /dev/null || dunst",
	"vcompmgr",
	"xclickroot -r bash /usr/bin/xmenu.sh",
	"pgrep -f 'statusbar.sh' > /dev/null || statusbar.sh",
	"unclutter --timeout 1",
	NULL /* must end with NULL */
};
#endif

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class      instance    title       tags mask     isfloating   monitor */
	{ "Gimp",     NULL,       NULL,       0,            1,           -1 },
	{ "Firefox",  NULL,       NULL,       1 << 8,       0,           -1 },
};

/* layout(s) */
static const float mfact     = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 0;    /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
#if LOCK_MOVE_RESIZE_REFRESH_RATE
static const int refreshrate = 360;  /* refresh rate (per second) for client move/resize, set it to your monitor refresh rate or double of that*/
#endif //LOCK_MOVE_RESIZE_REFRESH_RATE

#include "niri.c"

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ "[]=",      tile, .noanim = 1 },    /* first entry is default; no compositor animations */
	{ "[M]",      monocle },
	{ "[>]",      niri },    /* niri-like layout, scrolls columns and stacks */
};

/* key definitions */
#define MODKEY Mod1Mask
#define ALTERNATE_MODKEY Mod4Mask

#define SCROLL_UP Button4
#define SCROLL_DOWN Button5

#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* dmenu colorscheme shared with ~/scripts: keybinds pass it as argv
 * (-nb/-nf/-sb/-sf/-fn) so scripts stay in sync with norm-sel colors */
#define DMENU_THEME "-nb", normbgcolor, "-nf", normfgcolor, "-sb", selbgcolor, "-sf", selfgcolor, "-fn", dmenufont

/* commands */
static char dmenumon[2] = "0"; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = { "dmenu_run", DMENU_THEME, "-p", ">", "-c", "-bw", "2", "-vi", "-l", "10", NULL };

static const char *termcmd[]  = { "st", NULL };
static const char *scriptmenucmd[] = { "/usr/bin/scriptmenu.sh", DMENU_THEME, NULL };
static const char *lockcmd[]  = { "slock", NULL };

#if ZOOM
static const char *zoomin[] = { "vcompmgr", "-Z", "+0.15", NULL }; // zoom in
static const char *zoomout[] = { "vcompmgr", "-Z", "-0.15", NULL }; // zoom out
static const char *zoomreset[] = { "vcompmgr", "-Z", "1", NULL }; // set zoom to 1
static const char *zoomtoggle[] = { "vcompmgr", "-T", "0.55", NULL }; // toggle between 1x and three zoom steps out
#endif

#include <X11/XF86keysym.h>

static const Key keys[] = {
	/* modifier                     key        function        argument */
	{ MODKEY,                       XK_p,      spawn,          {.v = dmenucmd } },
	{ MODKEY|ShiftMask,             XK_Return, spawn,          {.v = termcmd } },
	{ 0,                            XF86XK_Launch1, spawn,     {.v = scriptmenucmd } },
	{ ALTERNATE_MODKEY,             XK_l,      spawn,          {.v = lockcmd } }, /* lock */
	{ MODKEY,                       XK_y,      spawn,          SHCMD("/usr/bin/dwm-tabs.sh attach") },
	{ MODKEY|ShiftMask,             XK_y,      spawn,          SHCMD("/usr/bin/dwm-tabs.sh detach") },
	{ MODKEY,                       XK_b,      togglebar,      {0} },
#if DUALSTATUS
	{ MODKEY|ShiftMask,             XK_b,      togglebotbar,   {0} },
#endif
	{ MODKEY,                       XK_h,      niri_focus,     {.i = 0 } }, /* left */
	{ MODKEY,                       XK_j,      niri_focus,     {.i = 3 } }, /* down */
	{ MODKEY,                       XK_k,      niri_focus,     {.i = 2 } }, /* up */
	{ MODKEY,                       XK_l,      niri_focus,     {.i = 1 } }, /* right */
	{ MODKEY,                       XK_i,      niri_incnmaster, {.i = +1 } },
	{ MODKEY,                       XK_d,      niri_incnmaster, {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_h,      niri_zoom,      {.i = +1 } }, /* narrower column */
	{ MODKEY|ShiftMask,             XK_l,      niri_zoom,      {.i = -1 } }, /* wider column */
	{ MODKEY|ShiftMask,             XK_k,      niri_vzoom,     {.i = +1 } }, /* shorter window */
	{ MODKEY|ShiftMask,             XK_j,      niri_vzoom,     {.i = -1 } }, /* taller window */
	{ MODKEY,                       XK_Return, swapmaster,     {0} }, /* vxwm has no zoom(); swapmaster is the equivalent of dwm's zoom */
	{ MODKEY,                       XK_Tab,    view,           {0} },
	{ MODKEY|ShiftMask,             XK_c,      killclient,     {0} },
	{ MODKEY,                       XK_t,      setlayout,      {.v = &layouts[1]} }, /* tile (layouts[1] in vxwm == layouts[0] in dwm) */
	{ MODKEY,                       XK_f,      setlayout,      {.v = &layouts[0]} }, /* floating (layouts[0] in vxwm == layouts[1] in dwm) */
	{ MODKEY,                       XK_m,      setlayout,      {.v = &layouts[2]} },
	{ MODKEY,                       XK_n,      setlayout,      {.v = &layouts[3]} },
#if ZOOM
	{ MODKEY,                       XK_space,  spawn,          {.v = zoomtoggle } }, /* toggle compositor zoom */
#else
	{ MODKEY,                       XK_space,  setlayout,      {0} },
#endif
	{ MODKEY|ShiftMask,             XK_space,  togglefloating, {0} }, //default toggle floating bind.
	{ MODKEY,                       XK_0,      view,           {.ui = ~0 } },
	{ MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } },
	{ MODKEY,                       XK_comma,  focusmon,       {.i = -1 } },
	{ MODKEY,                       XK_period, focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1 } },
	{ 0, XF86XK_AudioMute,                     spawn,          SHCMD("pamixer -t; notify-send volume \"muted: $(pamixer --get-mute)\" --replace-id 1000 --expire-time 1000; pkill -P $(cat /tmp/statusbar.pid) sleep") },
	{ 0, XF86XK_AudioRaiseVolume,              spawn,          SHCMD("pamixer -i 5; notify-send volume $(pamixer --get-volume) --replace-id 1000 --expire-time 1000; pkill -P $(cat /tmp/statusbar.pid) sleep") },
	{ 0, XF86XK_AudioLowerVolume,              spawn,          SHCMD("pamixer -d 5; notify-send volume $(pamixer --get-volume) --replace-id 1000 --expire-time 1000; pkill -P $(cat /tmp/statusbar.pid) sleep") },
	{ 0, XF86XK_AudioPlay,                     spawn,          SHCMD("playerctl play-pause") },
	{ 0, XF86XK_AudioPrev,                     spawn,          SHCMD("playerctl previous") },
	{ 0, XF86XK_AudioNext,                     spawn,          SHCMD("playerctl next") },
	{ 0, XF86XK_AudioStop,                     spawn,          SHCMD("playerctl stop") },
	{ 0, XF86XK_AudioMicMute,                  spawn,          SHCMD("pactl set-source-mute 0 toggle; pkill -P $(cat /tmp/statusbar.pid) sleep") },
	TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	TAGKEYS(                        XK_7,                      6)
	TAGKEYS(                        XK_8,                      7)
	TAGKEYS(                        XK_9,                      8)
	{ MODKEY|ShiftMask,             XK_q,      quit,           {0} },
#if XRDB
	{ MODKEY,                       XK_F5,     xrdb,           {.v = NULL } },
#endif
#if FULLSCREEN
	{ MODKEY|ShiftMask,             XK_f,      togglefullscr,  {0} },
#endif
#if ENHANCED_TOGGLE_FLOATING
	{ MODKEY,                       XK_q,      enhancedtogglefloating, {0} }, //enhanced toggle floating bind.
#endif
#if GAPS
	{ MODKEY,                       XK_minus,  setgaps,        {.i = -1 } },
	{ MODKEY,                       XK_equal,  setgaps,        {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_equal,  setgaps,        {.i = 0  } },
#endif
#if MOVE_RESIZE_WITH_KEYBOARD
	{ MODKEY,                       XK_Down,   moveresize,     {.v = (int []){ 0, MOVE_WITH_KEYBOARD_STEP, 0, 0 }}}, // Move window to down
	{ MODKEY,                       XK_Up,     moveresize,     {.v = (int []){ 0, -MOVE_WITH_KEYBOARD_STEP, 0, 0 }}}, // Move window to up
	{ MODKEY,                       XK_Right,  moveresize,     {.v = (int []){ MOVE_WITH_KEYBOARD_STEP, 0, 0, 0 }}}, // Move window to right
	{ MODKEY,                       XK_Left,   moveresize,     {.v = (int []){ -MOVE_WITH_KEYBOARD_STEP, 0, 0, 0 }}}, // Move window to left
	{ MODKEY|ControlMask,           XK_Down,   moveresize,     {.v = (int []){ 0, 0, 0, RESIZE_WITH_KEYBOARD_STEP }}}, // Resize window
	{ MODKEY|ControlMask,           XK_Up,     moveresize,     {.v = (int []){ 0, 0, 0, -RESIZE_WITH_KEYBOARD_STEP }}}, // Resize window
	{ MODKEY|ControlMask,           XK_Right,  moveresize,     {.v = (int []){ 0, 0, RESIZE_WITH_KEYBOARD_STEP, 0 }}}, // Resize window
	{ MODKEY|ControlMask,           XK_Left,   moveresize,     {.v = (int []){ 0, 0, -RESIZE_WITH_KEYBOARD_STEP, 0 }}}, // Resize window
#endif
#if INFINITE_TAGS
	{ MODKEY,                       XK_r,      niri_home,      {0} }, // Return to x:0, y:0 position
	{ MODKEY|ShiftMask,             XK_Left,   niri_scroll,    {.i = 0} }, // Move your position to left
	{ MODKEY|ShiftMask,             XK_Right,  niri_scroll,    {.i = 1} }, // Move your position to right
	{ MODKEY|ShiftMask,             XK_Up,     niri_scroll,    {.i = 2} }, // Move your position up
	{ MODKEY|ShiftMask,             XK_Down,   niri_scroll,    {.i = 3} }, // Move your position down
	{ MODKEY|ShiftMask,             XK_d,      centerwindow,   {0} },
	{ MODKEY|ControlMask,           XK_z,      pinwindow,      {0} },
#endif
#if DIRECTIONAL_FOCUS
	{ ALTERNATE_MODKEY,             XK_Left,   focusdir,       {.i = 0 } }, // left
	{ ALTERNATE_MODKEY,             XK_Right,  focusdir,       {.i = 1 } }, // right
	{ ALTERNATE_MODKEY,             XK_Up,     focusdir,       {.i = 2 } }, // up
	{ ALTERNATE_MODKEY,             XK_Down,   focusdir,       {.i = 3 } }, // down
#endif
#if ZOOM
	{ ALTERNATE_MODKEY,             XK_r,      spawn,          {.v = zoomreset } },
	{ MODKEY,                       XK_equal,  spawn,          {.v = zoomin } },
	{ MODKEY,                       XK_minus,  spawn,          {.v = zoomout } },
#endif
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
#if INFINITE_TAGS
	{ ClkRootWin,           MODKEY|ShiftMask,         Button1,        movecanvasmouse,     {.f = 1.5 } },
	{ ClkClientWin,         MODKEY|ShiftMask,         Button1,        movecanvasmouse,     {.f = 1.5 } },
	{ ClkRootWin,           0,                        Button1,        movecanvasmouse,     {.f = 1.5 } },
	/* .f = 1 is moving multiplier, for example if set to 0.5, canvas will move 2 times slower, if set to 2, canvas will move 2 times faster.
     If you want inverted canvas move then set the value to a negative value. */
#endif
#if ZOOM
	{ ClkRootWin,           MODKEY,         SCROLL_UP,      spawn,          {.v = zoomin } },
	{ ClkRootWin,           MODKEY,         SCROLL_DOWN,    spawn,          {.v = zoomout } },

	{ ClkClientWin,         MODKEY,         SCROLL_UP,      spawn,          {.v = zoomin } },
	{ ClkClientWin,         MODKEY,         SCROLL_DOWN,    spawn,          {.v = zoomout } },
#endif
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button2,        swapmaster,     {0} },
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};

