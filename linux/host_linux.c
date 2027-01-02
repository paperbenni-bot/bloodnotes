// Linux desktop host bridge for Bloodnotes.
//
// pkg/ui's Linux shell forwards mouse/keyboard and basic wheel events, but lacks touch,
// tablet, touchpad-gesture and client-side decoration handling. This file adds the platform
// pieces without requiring a patched UI shell:
//
// 1. Prefer the X11/XWayland backend on desktop sessions (unless
//    BLOODNOTES_LINUX_NATIVE_WAYLAND=1 is set), so the window manager draws native
//    minimize/maximize/close decorations and standard pointer events reach the app.
// 2. XInput 2.4 on a second XCB connection (no raw device permissions required):
//    - raw motion/button valuators for graphics-tablet pressure, tool type and barrel button;
//    - raw touch events for touchscreen single-finger panning (first finger keeps X11 pointer
//      emulation) and two-finger pan/pinch;
//    - XI 2.4 pinch gesture events for trackpad two-finger zoom;
//    - horizontal scroll valuators for trackpad/mouse horizontal scrolling (pkg/ui's X11
//      shell only forwards vertical wheel buttons 4/5).
// 3. Raw evdev fallback (when XInput 2 is unavailable: native Wayland or very old X servers)
//    for tablet pressure/tool/barrel, touchscreen two-finger pan/pinch and touchpad pinch.
//    Reads only readable /dev/input/event* devices and falls back gracefully otherwise.
// 4. Live viewport size for the shared PDF/ink camera.

#define _GNU_SOURCE
#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/input.h>
#include <linux/input-event-codes.h>
#include <math.h>
#include <poll.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>
#include <xcb/xcb.h>
#include <xcb/xinput.h>
#include <ft2build.h>
#include FT_FREETYPE_H
#include <hb.h>
#include <hb-ft.h>
#include <fontconfig/fontconfig.h>

#define BN_DEV_MAX 16
#define BN_MT_SLOTS 10
#define BN_XI_DEV_MAX 64
#define BN_XI_TOUCH_SLOTS 16
#define BN_TABLET_DEFAULT_Q12 2253   /* 0.55 * 4096 */
#define BN_SCAN_NS 2000000000ULL
#define BN_DEV_REFRESH_NS 3000000000ULL
#define BN_GEOM_REFRESH_NS 150000000ULL
#define BN_EV_SCROLL 6u
#define BN_MOD_CMD 1u
#define BN_ZOOM_K 0.002
#define BN_PINCH_THRESHOLD 0.010
#define BN_PAD_SCROLL_THRESHOLD 1.2
#define BN_TOUCH_LATCH_NS 200000000ULL
#define BN_TABLET_LATCH_NS 500000000ULL
#define BN_HSCROLL_LATCH_NS 250000000ULL
// XI2 event mask bits are (1 << event_type); event types 27..29 are XI 2.4 pinch gestures
// (libxcb 1.15's header exposes the event structs but not these mask constants).
#define BN_XI_GESTURE_PINCH_BEGIN_MASK (1u << 27)
#define BN_XI_GESTURE_PINCH_UPDATE_MASK (1u << 28)
#define BN_XI_GESTURE_PINCH_END_MASK (1u << 29)

extern uint64_t blood_ui_post_event(uint64_t host, uint64_t kind, uint64_t mods, int64_t a, int64_t b);

typedef enum { BN_DEV_TABLET = 0, BN_DEV_TOUCHPAD = 1, BN_DEV_TOUCHSCREEN = 2 } BnDevKind;

typedef struct {
    uint16_t id;
    int is_tablet;
    int is_eraser;
    int pressure_axis;
    double pressure_min;
    double pressure_max;
    int is_touchscreen;
    int touch_x_axis;
    int touch_y_axis;
    double touch_x_min;
    double touch_x_max;
    double touch_y_min;
    double touch_y_max;
    int hscroll_axis;
    double hscroll_increment;
    double hscroll_prev;
    int hscroll_prev_valid;
    /* Runtime tablet state preserved across device-list refreshes. */
    int tip_down;
    int barrel_down;
    int pressure_q12;
} BnXiDev;

typedef struct {
    int active;
    uint32_t id;
    double x; /* root-screen pixels */
    double y;
} BnXiTouchSlot;

typedef struct {
    xcb_connection_t *conn;
    xcb_window_t root;
    uint32_t root_w;
    uint32_t root_h;
    xcb_window_t win;
    xcb_window_t frame;
    int win_x;
    int win_y;
    int win_w;
    int win_h;
    uint64_t last_check_ns;
    xcb_atom_t pid_atom;
    /* XInput 2 state. */
    uint8_t xi_opcode;
    int xi_major;
    int xi_minor;
    int raw_motion_ok;
    int raw_touch_ok;
    int gesture_selected;
    int gesture_attempted;
    xcb_atom_t atom_abs_pressure;
    xcb_atom_t atom_abs_mt_x;
    xcb_atom_t atom_abs_mt_y;
    BnXiDev devs[BN_XI_DEV_MAX];
    int ndev;
    uint64_t last_dev_refresh_ns;
    /* XI raw-touch gesture state. */
    BnXiTouchSlot tslots[BN_XI_TOUCH_SLOTS];
    int touch_owned;
    int touch_ignored;
    int touch_two_active;
    int touch_synth;
    double touch_prev_cx;
    double touch_prev_cy;
    double touch_prev_dist;
    double touch_pinch_accum;
    /* XI 2.4 touchpad pinch gesture state. */
    int pinch_active;
    double pinch_last_scale;
    double pinch_accum;
    /* Horizontal scroll pointer gate (queried when a scroll gesture starts). */
    uint64_t hscroll_last_ns;
    int hscroll_in_window;
} BnX11;

typedef struct {
    BnDevKind kind;
    int fd;
    char path[64];
    int pressure_min;
    int pressure_max;
    int pressure_q12;
    int prox_pen;
    int prox_rubber;
    int contact;
    int stylus1;
    int stylus2;
    uint64_t last_ns;
    /* Multi-touch state (touchpads/touchscreens). */
    int xmin, xmax, ymin, ymax;
    int cur_slot;
    int slot_active[BN_MT_SLOTS];
    int slot_id[BN_MT_SLOTS];
    int slot_x[BN_MT_SLOTS];
    int slot_y[BN_MT_SLOTS];
    int two_active;
    double prev_dist;
    double prev_cx, prev_cy;
    double pinch_accum;
    int pad_axis;
    double pad_travel_x, pad_travel_y;
    double pad_dx_accum;
    int gesture_in_window;
} BnDev;

static atomic_int g_thread_started = 0;
static atomic_uint_fast64_t g_host = 0;
static atomic_int g_pressure_q12 = BN_TABLET_DEFAULT_Q12;
static atomic_int g_tool_kind = 0; /* 0 = none/mouse, 1 = stylus pen, 2 = stylus eraser */
static atomic_int g_barrel = 0;
static atomic_int g_touch_marked = 0;
static atomic_uint_fast64_t g_touch_last_ns = 0;
static atomic_uint_fast64_t g_tablet_last_ns = 0;
static atomic_int g_view_w_q4 = 0;
static atomic_int g_view_h_q4 = 0;
static int g_debug = 0;

static uint64_t mono_ns(void) {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) return 0uLL;
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

static int bit_set(const unsigned long *bits, unsigned code) {
    return (bits[code / (sizeof(unsigned long) * 8u)] >> (code % (sizeof(unsigned long) * 8u))) & 1ul;
}

static int clampi(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

static double clampd(double v, double lo, double hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

static double fp3232(const xcb_input_fp3232_t *v) {
    return (double)v->integral + (double)v->frac / 4294967296.0;
}

static double fp1616(int32_t v) {
    return (double)v / 65536.0;
}

static int name_has_ci(const char *name, const char *needle) {
    size_t nl = strlen(needle);
    if (nl == 0u) return 0;
    for (const char *p = name; *p; p++) {
        size_t i = 0u;
        while (i < nl && p[i] && tolower((unsigned char)p[i]) == tolower((unsigned char)needle[i])) i++;
        if (i == nl) return 1;
    }
    return 0;
}

static void mark_touch_active(uint64_t now) {
    atomic_store(&g_touch_marked, 1);
    atomic_store(&g_touch_last_ns, now);
}

static int touch_active_now(void) {
    if (!atomic_load(&g_touch_marked)) return 0;
    uint64_t last = (uint64_t)atomic_load(&g_touch_last_ns);
    uint64_t now = mono_ns();
    return last != 0uLL && now <= last + BN_TOUCH_LATCH_NS;
}

// --- Synthetic scroll/zoom events into the pkg/ui window ---------------------

static void post_wheel(int mods, double a_pts, double b_pts) {
    uint64_t host = (uint64_t)atomic_load(&g_host);
    if (!host) return;
    // HostEvent EV_SCROLL carries content-motion deltas in 1/16 pt: +a content right,
    // +b content down. The UI host negates these into Wheel dx/dy viewport-offset signs.
    int64_t a = (int64_t)llround(clampd(a_pts, -2000.0, 2000.0) * 16.0);
    int64_t b = (int64_t)llround(clampd(b_pts, -2000.0, 2000.0) * 16.0);
    if (a == 0 && b == 0) return;
    (void)blood_ui_post_event(host, BN_EV_SCROLL, (uint64_t)mods, a, b);
}

// --- X11 window discovery / geometry ----------------------------------------

static xcb_atom_t intern_atom(BnX11 *x, const char *name) {
    xcb_intern_atom_reply_t *ar = xcb_intern_atom_reply(
        x->conn, xcb_intern_atom(x->conn, 0, (uint16_t)strlen(name), name), NULL);
    xcb_atom_t atom = ar ? ar->atom : XCB_ATOM_NONE;
    free(ar);
    return atom;
}

static void x11_init(BnX11 *x) {
    memset(x, 0, sizeof(*x));
    x->win = XCB_WINDOW_NONE;
    x->frame = XCB_WINDOW_NONE;
    const char *disp = getenv("DISPLAY");
    if (!disp || !disp[0]) return;
    int screen = 0;
    x->conn = xcb_connect(NULL, &screen);
    if (!x->conn || xcb_connection_has_error(x->conn)) {
        if (x->conn) xcb_disconnect(x->conn);
        x->conn = NULL;
        return;
    }
    const xcb_setup_t *setup = xcb_get_setup(x->conn);
    xcb_screen_iterator_t it = xcb_setup_roots_iterator(setup);
    for (int i = 0; i < screen && it.rem; i++) xcb_screen_next(&it);
    if (!it.rem) {
        xcb_disconnect(x->conn);
        x->conn = NULL;
        return;
    }
    xcb_screen_t *scr = it.data;
    x->root = scr->root;
    x->root_w = scr->width_in_pixels;
    x->root_h = scr->height_in_pixels;
}

static xcb_window_t x11_find_pid_window(BnX11 *x, xcb_window_t w, xcb_atom_t pid_atom, int depth) {
    xcb_get_property_reply_t *rep = xcb_get_property_reply(
        x->conn, xcb_get_property(x->conn, 0, w, pid_atom, XCB_ATOM_CARDINAL, 0, 1), NULL);
    if (rep) {
        if (rep->format == 32 && rep->value_len >= 1) {
            uint32_t *vals = (uint32_t *)xcb_get_property_value(rep);
            if (vals && vals[0] == (uint32_t)getpid()) {
                free(rep);
                return w;
            }
        }
        free(rep);
    }
    if (depth <= 0) return XCB_WINDOW_NONE;
    xcb_query_tree_reply_t *tree = xcb_query_tree_reply(x->conn, xcb_query_tree(x->conn, w), NULL);
    if (!tree) return XCB_WINDOW_NONE;
    int n = xcb_query_tree_children_length(tree);
    xcb_window_t *kids = xcb_query_tree_children(tree);
    xcb_window_t found = XCB_WINDOW_NONE;
    for (int i = 0; i < n && found == XCB_WINDOW_NONE; i++) {
        if (kids[i] != x->root) found = x11_find_pid_window(x, kids[i], pid_atom, depth - 1);
    }
    free(tree);
    return found;
}

static void x11_update_frame(BnX11 *x) {
    x->frame = XCB_WINDOW_NONE;
    if (x->win == XCB_WINDOW_NONE) return;
    xcb_window_t w = x->win;
    for (int depth = 0; depth < 16; depth++) {
        xcb_query_tree_reply_t *t = xcb_query_tree_reply(x->conn, xcb_query_tree(x->conn, w), NULL);
        if (!t) {
            x->win = XCB_WINDOW_NONE;
            return;
        }
        xcb_window_t parent = t->parent;
        free(t);
        if (parent == x->root || parent == XCB_WINDOW_NONE) {
            x->frame = w;
            return;
        }
        w = parent;
    }
    x->frame = w;
}

static int x11_refresh_geom(BnX11 *x, uint64_t now) {
    if (!x->conn) return 0;
    if (x->win != XCB_WINDOW_NONE && now - x->last_check_ns < BN_GEOM_REFRESH_NS) return 1;
    x->last_check_ns = now;
    if (x->win == XCB_WINDOW_NONE) {
        if (x->pid_atom == XCB_ATOM_NONE) x->pid_atom = intern_atom(x, "_NET_WM_PID");
        if (x->pid_atom != XCB_ATOM_NONE) x->win = x11_find_pid_window(x, x->root, x->pid_atom, 6);
        if (x->win == XCB_WINDOW_NONE) return 0;
        x11_update_frame(x);
        if (x->win == XCB_WINDOW_NONE) return 0;
    }
    xcb_get_geometry_reply_t *g = xcb_get_geometry_reply(
        x->conn, xcb_get_geometry(x->conn, x->win), NULL);
    if (!g || g->width == 0 || g->height == 0) {
        free(g);
        x->win = XCB_WINDOW_NONE;
        x->frame = XCB_WINDOW_NONE;
        return 0;
    }
    xcb_translate_coordinates_reply_t *t = xcb_translate_coordinates_reply(
        x->conn, xcb_translate_coordinates(x->conn, x->win, x->root, 0, 0), NULL);
    if (!t) {
        free(g);
        x->win = XCB_WINDOW_NONE;
        x->frame = XCB_WINDOW_NONE;
        return 0;
    }
    x->win_x = t->dst_x;
    x->win_y = t->dst_y;
    x->win_w = g->width;
    x->win_h = g->height;
    free(t);
    free(g);
    return 1;
}

static void x11_refresh_geom_force(BnX11 *x, uint64_t now) {
    x->last_check_ns = 0uLL;
    (void)x11_refresh_geom(x, now);
}

static int x11_window_contains_screen(BnX11 *x, double sx, double sy) {
    if (!x->conn || x->win == XCB_WINDOW_NONE) return 0;
    return sx >= (double)x->win_x && sx < (double)(x->win_x + x->win_w)
        && sy >= (double)x->win_y && sy < (double)(x->win_y + x->win_h);
}

// True when the pointer is over our client area, not merely inside its screen rectangle
// (checks the top-level window under the pointer so overlaying windows/other apps are excluded).
static int x11_pointer_in_window(BnX11 *x) {
    if (!x->conn || x->win == XCB_WINDOW_NONE || x->frame == XCB_WINDOW_NONE) return 0;
    xcb_query_pointer_reply_t *p = xcb_query_pointer_reply(
        x->conn, xcb_query_pointer(x->conn, x->root), NULL);
    if (!p) return 0;
    int inside = p->same_screen && p->child == x->frame
        && x11_window_contains_screen(x, p->root_x, p->root_y);
    free(p);
    return inside;
}

// --- XInput 2 backend --------------------------------------------------------

static BnXiDev *xi_find_dev(BnX11 *x, uint16_t id) {
    for (int i = 0; i < x->ndev; i++) {
        if (x->devs[i].id == id) return &x->devs[i];
    }
    return NULL;
}

static int xi_any_tablet_tip_down(BnX11 *x) {
    for (int i = 0; i < x->ndev; i++) {
        if (x->devs[i].is_tablet && x->devs[i].tip_down) return 1;
    }
    return 0;
}

static void xi_publish_tablet(BnXiDev *d) {
    if (!d) {
        atomic_store(&g_pressure_q12, BN_TABLET_DEFAULT_Q12);
        atomic_store(&g_tool_kind, 0);
        atomic_store(&g_barrel, 0);
        return;
    }
    int q = d->tip_down ? d->pressure_q12 : BN_TABLET_DEFAULT_Q12;
    if (q < 1) q = 1;
    if (q > 4096) q = 4096;
    atomic_store(&g_pressure_q12, q);
    atomic_store(&g_tool_kind, d->is_eraser ? 2 : 1);
    atomic_store(&g_tablet_last_ns, mono_ns());
    atomic_store(&g_barrel, d->barrel_down ? 1 : 0);
    if (g_debug) {
        fprintf(stderr, "bloodnotes xi: tablet %u%s tip=%d pressure=%d/4096 barrel=%d\n",
                (unsigned)d->id, d->is_eraser ? " eraser" : "", d->tip_down, q, d->barrel_down);
    }
}

static void xi_clear_tablet(BnX11 *x) {
    for (int i = 0; i < x->ndev; i++) {
        if (x->devs[i].is_tablet) {
            x->devs[i].tip_down = 0;
            x->devs[i].barrel_down = 0;
            x->devs[i].pressure_q12 = BN_TABLET_DEFAULT_Q12;
        }
    }
    xi_publish_tablet(NULL);
}

static void xi_refresh_devices(BnX11 *x) {
    if (!x->conn || x->xi_opcode == 0u) return;
    xcb_input_xi_query_device_reply_t *rep = xcb_input_xi_query_device_reply(
        x->conn, xcb_input_xi_query_device(x->conn, XCB_INPUT_DEVICE_ALL), NULL);
    if (!rep) return;
    BnXiDev old[BN_XI_DEV_MAX];
    int old_n = x->ndev;
    memcpy(old, x->devs, sizeof(old));
    int nd = 0;
    xcb_input_xi_device_info_iterator_t it = xcb_input_xi_query_device_infos_iterator(rep);
    while (it.rem && nd < BN_XI_DEV_MAX) {
        xcb_input_xi_device_info_t *info = it.data;
        BnXiDev d;
        memset(&d, 0, sizeof(d));
        d.id = info->deviceid;
        d.pressure_axis = -1;
        d.touch_x_axis = -1;
        d.touch_y_axis = -1;
        d.hscroll_axis = -1;
        d.pressure_q12 = BN_TABLET_DEFAULT_Q12;
        char name[128];
        int nl = info->name_len < 127 ? info->name_len : 127;
        const char *np = (const char *)xcb_input_xi_device_info_name(info);
        if (np && nl > 0) memcpy(name, np, (size_t)nl);
        else nl = 0;
        name[nl] = 0;
        int touch_direct = 0;
        double fb_x0 = 0.0, fb_x1 = 1.0, fb_y0 = 0.0, fb_y1 = 1.0;
        xcb_input_device_class_iterator_t cit = xcb_input_xi_device_info_classes_iterator(info);
        while (cit.rem) {
            xcb_input_device_class_t *cls = cit.data;
            if (cls->type == XCB_INPUT_DEVICE_CLASS_TYPE_VALUATOR) {
                const xcb_input_valuator_class_t *v = (const xcb_input_valuator_class_t *)cls;
                double mn = fp3232(&v->min);
                double mx = fp3232(&v->max);
                if (v->label == x->atom_abs_pressure) {
                    d.pressure_axis = v->number;
                    d.pressure_min = mn;
                    d.pressure_max = mx;
                }
                if (v->label == x->atom_abs_mt_x) {
                    d.touch_x_axis = v->number;
                    d.touch_x_min = mn;
                    d.touch_x_max = mx;
                }
                if (v->label == x->atom_abs_mt_y) {
                    d.touch_y_axis = v->number;
                    d.touch_y_min = mn;
                    d.touch_y_max = mx;
                }
                if (v->number == 0) { fb_x0 = mn; fb_x1 = mx; }
                if (v->number == 1) { fb_y0 = mn; fb_y1 = mx; }
            } else if (cls->type == XCB_INPUT_DEVICE_CLASS_TYPE_SCROLL) {
                const xcb_input_scroll_class_t *s = (const xcb_input_scroll_class_t *)cls;
                if (s->scroll_type == XCB_INPUT_SCROLL_TYPE_HORIZONTAL && d.hscroll_axis < 0) {
                    double inc = fp3232(&s->increment);
                    d.hscroll_axis = s->number;
                    d.hscroll_increment = inc != 0.0 ? inc : 1.0;
                }
            } else if (cls->type == XCB_INPUT_DEVICE_CLASS_TYPE_TOUCH) {
                const xcb_input_touch_class_t *t = (const xcb_input_touch_class_t *)cls;
                if (t->mode == XCB_INPUT_TOUCH_MODE_DIRECT) touch_direct = 1;
            }
            xcb_input_device_class_next(&cit);
        }
        if (touch_direct) {
            d.is_touchscreen = 1;
            if (d.touch_x_axis < 0) {
                d.touch_x_axis = 0;
                d.touch_x_min = fb_x0;
                d.touch_x_max = fb_x1;
            }
            if (d.touch_y_axis < 0) {
                d.touch_y_axis = 1;
                d.touch_y_min = fb_y0;
                d.touch_y_max = fb_y1;
            }
            if (d.touch_x_max <= d.touch_x_min) d.touch_x_max = d.touch_x_min + 1.0;
            if (d.touch_y_max <= d.touch_y_min) d.touch_y_max = d.touch_y_min + 1.0;
        }
        if (d.pressure_axis >= 0 && !touch_direct
            && info->type != XCB_INPUT_DEVICE_TYPE_MASTER_POINTER
            && info->type != XCB_INPUT_DEVICE_TYPE_MASTER_KEYBOARD) {
            d.is_tablet = 1;
            if (d.pressure_max <= d.pressure_min) d.pressure_max = d.pressure_min + 1.0;
            d.is_eraser = name_has_ci(name, "eraser") || name_has_ci(name, "rubber");
        }
        for (int k = 0; k < old_n; k++) {
            if (old[k].id != d.id) continue;
            d.tip_down = old[k].tip_down;
            d.barrel_down = old[k].barrel_down;
            d.pressure_q12 = old[k].pressure_q12;
            if (d.hscroll_axis >= 0 && old[k].hscroll_axis == d.hscroll_axis) {
                d.hscroll_prev = old[k].hscroll_prev;
                d.hscroll_prev_valid = old[k].hscroll_prev_valid;
            }
            break;
        }
        if (g_debug && (d.is_tablet || d.is_touchscreen || d.hscroll_axis >= 0)) {
            fprintf(stderr,
                    "bloodnotes xi: dev %u '%s' type=%u tablet=%d%s touch=%d pressure_ax=%d hscroll_ax=%d\n",
                    (unsigned)d.id, name, (unsigned)info->type, d.is_tablet,
                    d.is_eraser ? " eraser" : "", d.is_touchscreen, d.pressure_axis, d.hscroll_axis);
        }
        x->devs[nd++] = d;
        xcb_input_xi_device_info_next(&it);
    }
    x->ndev = nd;
    free(rep);
}

static void x11_xi_init(BnX11 *x) {
    if (!x->conn) return;
    const char *off = getenv("BLOODNOTES_LINUX_XI2");
    if (off && off[0] != '\0' && strcmp(off, "0") == 0) {
        if (g_debug) fprintf(stderr, "bloodnotes xi: disabled by BLOODNOTES_LINUX_XI2\n");
        return;
    }
    const xcb_query_extension_reply_t *ext = xcb_get_extension_data(x->conn, &xcb_input_id);
    if (!ext || !ext->present) return;
    x->xi_opcode = ext->major_opcode;
    xcb_input_xi_query_version_reply_t *vr = xcb_input_xi_query_version_reply(
        x->conn, xcb_input_xi_query_version(x->conn, 2, 4), NULL);
    if (!vr) return;
    x->xi_major = vr->major_version;
    x->xi_minor = vr->minor_version;
    free(vr);
    if (x->xi_major < 2) return;
    x->atom_abs_pressure = intern_atom(x, "Abs Pressure");
    x->atom_abs_mt_x = intern_atom(x, "Abs MT Position X");
    x->atom_abs_mt_y = intern_atom(x, "Abs MT Position Y");
    uint32_t mask = XCB_INPUT_XI_EVENT_MASK_RAW_MOTION
        | XCB_INPUT_XI_EVENT_MASK_RAW_BUTTON_PRESS
        | XCB_INPUT_XI_EVENT_MASK_RAW_BUTTON_RELEASE;
    if (x->xi_minor >= 2) {
        mask |= XCB_INPUT_XI_EVENT_MASK_RAW_TOUCH_BEGIN
            | XCB_INPUT_XI_EVENT_MASK_RAW_TOUCH_UPDATE
            | XCB_INPUT_XI_EVENT_MASK_RAW_TOUCH_END;
    }
    struct {
        xcb_input_event_mask_t hdr;
        uint32_t mask;
    } m;
    memset(&m, 0, sizeof(m));
    m.hdr.deviceid = XCB_INPUT_DEVICE_ALL_MASTER;
    m.hdr.mask_len = 1;
    m.mask = mask;
    xcb_generic_error_t *err = xcb_request_check(
        x->conn, xcb_input_xi_select_events_checked(x->conn, x->root, 1, &m.hdr));
    if (err) {
        if (g_debug) fprintf(stderr, "bloodnotes xi: raw event select failed code=%u\n", err->error_code);
        free(err);
        return;
    }
    x->raw_motion_ok = 1;
    x->raw_touch_ok = x->xi_minor >= 2;
    if (g_debug) {
        fprintf(stderr, "bloodnotes xi: version %d.%d raw_motion=%d raw_touch=%d\n",
                x->xi_major, x->xi_minor, x->raw_motion_ok, x->raw_touch_ok);
    }
    x->last_dev_refresh_ns = 0uLL;
    xi_refresh_devices(x);
    xcb_flush(x->conn);
}

static void x11_try_select_gestures(BnX11 *x) {
    if (!x->conn || x->win == XCB_WINDOW_NONE || x->xi_minor < 4 || x->gesture_attempted) return;
    x->gesture_attempted = 1;
    struct {
        xcb_input_event_mask_t hdr;
        uint32_t mask;
    } m;
    memset(&m, 0, sizeof(m));
    m.hdr.deviceid = XCB_INPUT_DEVICE_ALL_MASTER;
    m.hdr.mask_len = 1;
    m.mask = BN_XI_GESTURE_PINCH_BEGIN_MASK | BN_XI_GESTURE_PINCH_UPDATE_MASK | BN_XI_GESTURE_PINCH_END_MASK;
    xcb_generic_error_t *err = xcb_request_check(
        x->conn, xcb_input_xi_select_events_checked(x->conn, x->win, 1, &m.hdr));
    if (!err) {
        x->gesture_selected = 1;
        if (g_debug) fprintf(stderr, "bloodnotes xi: pinch gestures selected on 0x%x\n", (unsigned)x->win);
        return;
    }
    uint8_t code = err->error_code;
    free(err);
    if (g_debug) fprintf(stderr, "bloodnotes xi: pinch gesture select failed code=%u\n", (unsigned)code);
    if (code == XCB_WINDOW) {
        x->win = XCB_WINDOW_NONE;
        x->frame = XCB_WINDOW_NONE;
        x->gesture_attempted = 0;
        x->gesture_selected = 0;
    }
}

static void x11_tick(BnX11 *x, uint64_t now) {
    if (!x->conn) return;
    if (x->xi_opcode != 0u && now - x->last_dev_refresh_ns >= BN_DEV_REFRESH_NS) {
        x->last_dev_refresh_ns = now;
        xi_refresh_devices(x);
    }
    (void)x11_refresh_geom(x, now);
    if (x->win != XCB_WINDOW_NONE) x11_try_select_gestures(x);
}

// --- XI2 touchscreen gestures ------------------------------------------------

static void xi_touch_process(BnX11 *x) {
    int n = 0, s0 = -1, s1 = -1;
    for (int i = 0; i < BN_XI_TOUCH_SLOTS; i++) {
        if (!x->tslots[i].active) continue;
        if (n == 0) s0 = i;
        else if (n == 1) s1 = i;
        n++;
    }
    if (n == 0) {
        x->touch_two_active = 0;
        x->touch_synth = 0;
        x->touch_prev_dist = 0.0;
        x->touch_pinch_accum = 0.0;
        return;
    }
    double view_w = (double)atomic_load(&g_view_w_q4) / 16.0;
    double view_h = (double)atomic_load(&g_view_h_q4) / 16.0;
    double sx_scale = (view_w > 1.0 && x->win_w > 0) ? view_w / (double)x->win_w : 1.0;
    double sy_scale = (view_h > 1.0 && x->win_h > 0) ? view_h / (double)x->win_h : 1.0;
    if (n == 1) {
        double cx = x->tslots[s0].x;
        double cy = x->tslots[s0].y;
        if (x->touch_synth) {
            double dx = (cx - x->touch_prev_cx) * sx_scale;
            double dy = (cy - x->touch_prev_cy) * sy_scale;
            if (fabs(dx) > 0.01 || fabs(dy) > 0.01) post_wheel(0, dx, dy);
        }
        x->touch_prev_cx = cx;
        x->touch_prev_cy = cy;
        x->touch_two_active = 0;
        x->touch_prev_dist = 0.0;
        x->touch_pinch_accum = 0.0;
        return;
    }
    double x0 = x->tslots[s0].x, y0 = x->tslots[s0].y;
    double x1 = x->tslots[s1].x, y1 = x->tslots[s1].y;
    double cx = (x0 + x1) * 0.5;
    double cy = (y0 + y1) * 0.5;
    double dist = hypot(x1 - x0, y1 - y0);
    if (!x->touch_two_active) {
        x->touch_two_active = 1;
        x->touch_synth = 1;
        x->touch_prev_cx = cx;
        x->touch_prev_cy = cy;
        x->touch_prev_dist = dist;
        x->touch_pinch_accum = 0.0;
        // A tiny wheel delta hands control over from the one-finger Pan gesture to wheel
        // pan/pinch, cancelling the in-flight pan without a visible jump.
        post_wheel(0, 0.1, 0.0);
        return;
    }
    double dcx = cx - x->touch_prev_cx;
    double dcy = cy - x->touch_prev_cy;
    double dfx = dcx * sx_scale;
    double dfy = dcy * sy_scale;
    if (fabs(dfx) > 0.01 || fabs(dfy) > 0.01) post_wheel(0, dfx, dfy);
    double center_move = hypot(dcx, dcy);
    double d_dist = dist - x->touch_prev_dist;
    if (x->touch_prev_dist > 1.0 && fabs(d_dist) > 1.0
        && fabs(d_dist) > center_move * 0.75) {
        double ratio = dist / x->touch_prev_dist;
        if (ratio > 0.2 && ratio < 5.0) x->touch_pinch_accum += log(ratio);
    }
    if (fabs(x->touch_pinch_accum) >= BN_PINCH_THRESHOLD) {
        post_wheel(BN_MOD_CMD, 0.0, x->touch_pinch_accum / BN_ZOOM_K);
        x->touch_pinch_accum = 0.0;
    }
    x->touch_prev_cx = cx;
    x->touch_prev_cy = cy;
    x->touch_prev_dist = dist;
}

static void xi_handle_raw_touch(BnX11 *x, const xcb_input_raw_touch_begin_event_t *ev,
                                int kind, uint64_t now) {
    uint16_t devid = ev->sourceid ? ev->sourceid : ev->deviceid;
    BnXiDev *d = xi_find_dev(x, devid);
    if (!d || !d->is_touchscreen) return;
    uint32_t touchid = ev->detail;
    int slot = -1;
    int active_before = 0;
    for (int i = 0; i < BN_XI_TOUCH_SLOTS; i++) {
        if (x->tslots[i].active) {
            active_before++;
            if (x->tslots[i].id == touchid) slot = i;
        }
    }
    double nx = 0.0, ny = 0.0;
    int have_x = 0, have_y = 0;
    if (kind == XCB_INPUT_RAW_TOUCH_END) {
        if (slot < 0) return;
        x->tslots[slot].active = 0;
        x->tslots[slot].id = 0u;
    } else {
        if (kind == XCB_INPUT_RAW_TOUCH_BEGIN && slot < 0) {
            for (int i = 0; i < BN_XI_TOUCH_SLOTS; i++) {
                if (!x->tslots[i].active) {
                    slot = i;
                    break;
                }
            }
            if (slot < 0) return;
            memset(&x->tslots[slot], 0, sizeof(x->tslots[slot]));
            x->tslots[slot].active = 1;
            x->tslots[slot].id = touchid;
        }
        if (slot < 0) return;
        const uint32_t *mask = (const uint32_t *)xcb_input_raw_touch_begin_valuator_mask(ev);
        int words = ev->valuators_len;
        const xcb_input_fp3232_t *vals = xcb_input_raw_touch_begin_axisvalues(ev);
        int idx = 0;
        for (int bit = 0; bit < words * 32; bit++) {
            if (((mask[bit / 32] >> (bit % 32)) & 1u) == 0u) continue;
            double v = fp3232(&vals[idx]);
            idx++;
            if (bit == d->touch_x_axis) {
                double r = d->touch_x_max - d->touch_x_min;
                nx = clampd((v - d->touch_x_min) / (r > 1e-6 ? r : 1.0), 0.0, 1.0)
                    * (double)x->root_w;
                have_x = 1;
            } else if (bit == d->touch_y_axis) {
                double r = d->touch_y_max - d->touch_y_min;
                ny = clampd((v - d->touch_y_min) / (r > 1e-6 ? r : 1.0), 0.0, 1.0)
                    * (double)x->root_h;
                have_y = 1;
            }
        }
        if (have_x) x->tslots[slot].x = nx;
        if (have_y) x->tslots[slot].y = ny;
        if (kind == XCB_INPUT_RAW_TOUCH_BEGIN) {
            if (active_before == 0) {
                x11_refresh_geom_force(x, now);
                x->touch_ignored = 0;
                x->touch_owned = 0;
                x->touch_two_active = 0;
                x->touch_synth = 0;
                x->touch_prev_dist = 0.0;
                x->touch_pinch_accum = 0.0;
                if (x->win == XCB_WINDOW_NONE
                    || !x11_window_contains_screen(x, x->tslots[slot].x, x->tslots[slot].y)) {
                    x->touch_ignored = 1;
                } else {
                    x->touch_owned = 1;
                }
            }
        }
    }
    if (x->touch_ignored) {
        int any = 0;
        for (int i = 0; i < BN_XI_TOUCH_SLOTS; i++) {
            if (x->tslots[i].active) { any = 1; break; }
        }
        if (!any) {
            x->touch_ignored = 0;
            x->touch_owned = 0;
        }
        return;
    }
    if (!x->touch_owned) return;
    mark_touch_active(now);
    xi_touch_process(x);
}

static void xi_handle_gesture_pinch(BnX11 *x, const xcb_input_gesture_pinch_begin_event_t *ev,
                                    int kind, uint64_t now) {
    (void)now;
    if (kind == XCB_INPUT_GESTURE_PINCH_BEGIN) {
        x->pinch_active = 1;
        x->pinch_last_scale = 1.0;
        x->pinch_accum = 0.0;
        return;
    }
    if (!x->pinch_active) {
        if (kind != XCB_INPUT_GESTURE_PINCH_UPDATE) return;
        x->pinch_active = 1;
        x->pinch_last_scale = 1.0;
        x->pinch_accum = 0.0;
    }
    double scale = fp1616(ev->scale);
    if (kind == XCB_INPUT_GESTURE_PINCH_UPDATE && scale > 0.0 && x->pinch_last_scale > 0.0) {
        double ratio = scale / x->pinch_last_scale;
        if (ratio > 0.2 && ratio < 5.0) x->pinch_accum += log(ratio);
        x->pinch_last_scale = scale;
        if (fabs(x->pinch_accum) >= 0.001) {
            post_wheel(BN_MOD_CMD, 0.0, x->pinch_accum / BN_ZOOM_K);
            x->pinch_accum = 0.0;
        }
    }
    if (kind == XCB_INPUT_GESTURE_PINCH_END) {
        x->pinch_active = 0;
        x->pinch_accum = 0.0;
        x->pinch_last_scale = 1.0;
    }
}

static int xi_hscroll_allowed(BnX11 *x, uint64_t now) {
    if (x->hscroll_last_ns == 0uLL || now - x->hscroll_last_ns > BN_HSCROLL_LATCH_NS) {
        x->hscroll_in_window = x11_pointer_in_window(x);
    }
    x->hscroll_last_ns = now;
    return x->hscroll_in_window;
}

static void xi_update_pressure(BnXiDev *d, double value) {
    double r = d->pressure_max - d->pressure_min;
    if (r <= 0.0) r = 1.0;
    double t = clampd((value - d->pressure_min) / r, 0.0, 1.0);
    int q = (int)llround(t * 4096.0);
    if (value > d->pressure_min && q < 1) q = 1;
    d->pressure_q12 = q;
}

static void xi_handle_raw_motion(BnX11 *x, const xcb_input_raw_button_press_event_t *ev, uint64_t now) {
    uint16_t devid = ev->sourceid ? ev->sourceid : ev->deviceid;
    BnXiDev *d = xi_find_dev(x, devid);
    if (!d) return;
    const uint32_t *mask = (const uint32_t *)xcb_input_raw_button_press_valuator_mask(ev);
    int words = ev->valuators_len;
    const xcb_input_fp3232_t *vals = xcb_input_raw_button_press_axisvalues(ev);
    int idx = 0;
    int have_pressure = 0, have_hscroll = 0;
    double pressure_val = 0.0, hscroll_val = 0.0;
    for (int bit = 0; bit < words * 32; bit++) {
        if (((mask[bit / 32] >> (bit % 32)) & 1u) == 0u) continue;
        double v = fp3232(&vals[idx]);
        idx++;
        if (d->is_tablet && bit == d->pressure_axis) {
            pressure_val = v;
            have_pressure = 1;
        }
        if (d->hscroll_axis >= 0 && bit == d->hscroll_axis) {
            hscroll_val = v;
            have_hscroll = 1;
        }
    }
    if (d->is_tablet) {
        if (have_pressure) xi_update_pressure(d, pressure_val);
        xi_publish_tablet(d);
    } else if (!xi_any_tablet_tip_down(x)) {
        // Mouse/touchpad movement is not stylus input; clear any lingering tablet tool state.
        xi_publish_tablet(NULL);
    }
    if (have_hscroll && d->hscroll_axis >= 0 && d->hscroll_increment != 0.0) {
        if (d->hscroll_prev_valid) {
            double delta = hscroll_val - d->hscroll_prev;
            if (isfinite(delta) && fabs(delta) < 2147483647.0 * 0.95) {
                double units = delta / d->hscroll_increment;
                if (fabs(units) > 1e-5 && xi_hscroll_allowed(x, now)) {
                    // Positive scroll-axis delta = scroll right/down; content moves left/up.
                    post_wheel(0, -units * 120.0, 0.0);
                }
            }
        }
        d->hscroll_prev = hscroll_val;
        d->hscroll_prev_valid = 1;
    }
}

static void xi_handle_raw_button(BnX11 *x, const xcb_input_raw_button_press_event_t *ev,
                                 int press, uint64_t now) {
    uint16_t devid = ev->sourceid ? ev->sourceid : ev->deviceid;
    BnXiDev *d = xi_find_dev(x, devid);
    uint32_t detail = ev->detail;
    if (d && d->is_tablet) {
        // Tablet raw button events can carry the current pressure valuator as well.
        const uint32_t *mask = (const uint32_t *)xcb_input_raw_button_press_valuator_mask(ev);
        int words = ev->valuators_len;
        const xcb_input_fp3232_t *vals = xcb_input_raw_button_press_axisvalues(ev);
        int idx = 0;
        for (int bit = 0; bit < words * 32; bit++) {
            if (((mask[bit / 32] >> (bit % 32)) & 1u) == 0u) continue;
            double v = fp3232(&vals[idx]);
            idx++;
            if (bit == d->pressure_axis) xi_update_pressure(d, v);
        }
        if (detail == 1) {
            d->tip_down = press;
            if (!press) d->pressure_q12 = BN_TABLET_DEFAULT_Q12;
        } else if (detail == 2 || detail == 3) {
            d->barrel_down = press;
        }
        xi_publish_tablet(d);
        return;
    }
    // A click from a mouse/touchpad clears a stale eraser/barrel state left by a hovering
    // tablet tool, unless a tablet tip is physically held down.
    if (press && !xi_any_tablet_tip_down(x)) xi_clear_tablet(x);
    (void)now;
}

static void xi_handle_event(BnX11 *x, xcb_generic_event_t *ev, uint64_t now) {
    if ((ev->response_type & 0x7fu) != XCB_GE_GENERIC) return;
    xcb_ge_generic_event_t *ge = (xcb_ge_generic_event_t *)ev;
    if (x->xi_opcode == 0u || ge->extension != x->xi_opcode) return;
    switch (ge->event_type) {
        case XCB_INPUT_RAW_MOTION:
            xi_handle_raw_motion(x, (const xcb_input_raw_button_press_event_t *)ev, now);
            break;
        case XCB_INPUT_RAW_BUTTON_PRESS:
            xi_handle_raw_button(x, (const xcb_input_raw_button_press_event_t *)ev, 1, now);
            break;
        case XCB_INPUT_RAW_BUTTON_RELEASE:
            xi_handle_raw_button(x, (const xcb_input_raw_button_press_event_t *)ev, 0, now);
            break;
        case XCB_INPUT_RAW_TOUCH_BEGIN:
            xi_handle_raw_touch(x, (const xcb_input_raw_touch_begin_event_t *)ev,
                                XCB_INPUT_RAW_TOUCH_BEGIN, now);
            break;
        case XCB_INPUT_RAW_TOUCH_UPDATE:
            xi_handle_raw_touch(x, (const xcb_input_raw_touch_begin_event_t *)ev,
                                XCB_INPUT_RAW_TOUCH_UPDATE, now);
            break;
        case XCB_INPUT_RAW_TOUCH_END:
            xi_handle_raw_touch(x, (const xcb_input_raw_touch_begin_event_t *)ev,
                                XCB_INPUT_RAW_TOUCH_END, now);
            break;
        case XCB_INPUT_GESTURE_PINCH_BEGIN:
            xi_handle_gesture_pinch(x, (const xcb_input_gesture_pinch_begin_event_t *)ev,
                                    XCB_INPUT_GESTURE_PINCH_BEGIN, now);
            break;
        case XCB_INPUT_GESTURE_PINCH_UPDATE:
            xi_handle_gesture_pinch(x, (const xcb_input_gesture_pinch_begin_event_t *)ev,
                                    XCB_INPUT_GESTURE_PINCH_UPDATE, now);
            break;
        case XCB_INPUT_GESTURE_PINCH_END:
            xi_handle_gesture_pinch(x, (const xcb_input_gesture_pinch_begin_event_t *)ev,
                                    XCB_INPUT_GESTURE_PINCH_END, now);
            break;
        default:
            break;
    }
}

// --- Evdev fallback: graphics tablets ----------------------------------------

static int open_tablet_dev(const char *path) {
    int fd = open(path, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) return -1;
    unsigned long evbits[8], absbits[8], keybits[8];
    memset(evbits, 0, sizeof(evbits));
    memset(absbits, 0, sizeof(absbits));
    memset(keybits, 0, sizeof(keybits));
    if (ioctl(fd, EVIOCGBIT(0, sizeof(evbits)), evbits) < 0
        || !bit_set(evbits, EV_ABS) || !bit_set(evbits, EV_KEY) || !bit_set(evbits, EV_SYN)
        || ioctl(fd, EVIOCGBIT(EV_ABS, sizeof(absbits)), absbits) < 0
        || ioctl(fd, EVIOCGBIT(EV_KEY, sizeof(keybits)), keybits) < 0
        || !bit_set(absbits, ABS_X) || !bit_set(absbits, ABS_Y) || !bit_set(absbits, ABS_PRESSURE)
        || (!bit_set(keybits, BTN_TOOL_PEN) && !bit_set(keybits, BTN_TOOL_RUBBER))) {
        close(fd);
        return -1;
    }
    struct input_absinfo ai;
    memset(&ai, 0, sizeof(ai));
    if (ioctl(fd, EVIOCGABS(ABS_PRESSURE), &ai) < 0) {
        close(fd);
        return -1;
    }
    return fd;
}

static void update_pressure(BnDev *d, int value) {
    int lo = d->pressure_min;
    int hi = d->pressure_max;
    int range = hi - lo;
    if (range <= 0) range = 4095;
    int v = value - lo;
    if (v < 0) v = 0;
    if (v > range) v = range;
    int q = (int)(((int64_t)v * 4096) / range);
    if (value > lo && q < 1) q = 1;
    d->pressure_q12 = q;
}

static void handle_tablet_event(BnDev *d, const struct input_event *ev) {
    if (ev->type == EV_ABS && ev->code == ABS_PRESSURE) {
        update_pressure(d, ev->value);
    } else if (ev->type == EV_KEY) {
        switch (ev->code) {
            case BTN_TOOL_PEN:
                d->prox_pen = ev->value != 0;
                if (ev->value) { d->pressure_q12 = BN_TABLET_DEFAULT_Q12; d->contact = 0; }
                break;
            case BTN_TOOL_RUBBER:
                d->prox_rubber = ev->value != 0;
                if (ev->value) { d->pressure_q12 = BN_TABLET_DEFAULT_Q12; d->contact = 0; }
                break;
            case BTN_TOUCH:
                d->contact = ev->value != 0;
                if (!d->contact) d->pressure_q12 = BN_TABLET_DEFAULT_Q12;
                break;
            case BTN_STYLUS:
                d->stylus1 = ev->value != 0;
                break;
            case BTN_STYLUS2:
                d->stylus2 = ev->value != 0;
                break;
            default:
                break;
        }
    } else if (ev->type == EV_SYN && ev->code == SYN_REPORT) {
        if (!d->prox_pen && !d->prox_rubber) {
            d->contact = 0;
            d->stylus1 = 0;
            d->stylus2 = 0;
            d->pressure_q12 = BN_TABLET_DEFAULT_Q12;
        }
    }
}

// --- Evdev fallback: touchpad / touchscreen -----------------------------------

static int open_touch_dev(const char *path, int *is_direct) {
    int fd = open(path, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) return -1;
    unsigned long evbits[8], absbits[8], props[8];
    memset(evbits, 0, sizeof(evbits));
    memset(absbits, 0, sizeof(absbits));
    memset(props, 0, sizeof(props));
    if (ioctl(fd, EVIOCGBIT(0, sizeof(evbits)), evbits) < 0
        || !bit_set(evbits, EV_ABS) || !bit_set(evbits, EV_SYN)
        || ioctl(fd, EVIOCGBIT(EV_ABS, sizeof(absbits)), absbits) < 0
        || !bit_set(absbits, ABS_MT_POSITION_X) || !bit_set(absbits, ABS_MT_POSITION_Y)
        || !bit_set(absbits, ABS_MT_TRACKING_ID)
        || ioctl(fd, EVIOCGPROP(sizeof(props)), props) < 0) {
        close(fd);
        return -1;
    }
    int direct = bit_set(props, INPUT_PROP_DIRECT);
    int pointer = bit_set(props, INPUT_PROP_POINTER);
    if (!direct && !pointer) {
        close(fd);
        return -1;
    }
    *is_direct = direct;
    return fd;
}

static void reset_touch_slots(BnDev *d) {
    for (int i = 0; i < BN_MT_SLOTS; i++) {
        d->slot_active[i] = 0;
        d->slot_id[i] = -1;
        d->slot_x[i] = 0;
        d->slot_y[i] = 0;
    }
    d->two_active = 0;
    d->prev_dist = 0.0;
    d->pinch_accum = 0.0;
    d->pad_axis = 0;
    d->pad_travel_x = 0.0;
    d->pad_travel_y = 0.0;
    d->pad_dx_accum = 0.0;
}

static int touch_active_count(const BnDev *d, int *s0, int *s1) {
    int n = 0;
    *s0 = -1;
    *s1 = -1;
    for (int i = 0; i < BN_MT_SLOTS; i++) {
        if (!d->slot_active[i]) continue;
        if (n == 0) *s0 = i;
        else if (n == 1) *s1 = i;
        n++;
    }
    return n;
}

static void publish_tablets(BnDev *devs, int n) {
    int best = -1;
    uint64_t best_ns = 0;
    for (int i = 0; i < n; i++) {
        if (devs[i].kind != BN_DEV_TABLET) continue;
        if (devs[i].prox_pen || devs[i].prox_rubber) {
            if (best < 0 || devs[i].last_ns > best_ns) { best = i; best_ns = devs[i].last_ns; }
        }
    }
    if (best < 0) {
        atomic_store(&g_pressure_q12, BN_TABLET_DEFAULT_Q12);
        atomic_store(&g_tool_kind, 0);
        atomic_store(&g_barrel, 0);
        return;
    }
    BnDev *d = &devs[best];
    int q = d->contact ? d->pressure_q12 : BN_TABLET_DEFAULT_Q12;
    if (q < 1) q = 1;
    if (q > 4096) q = 4096;
    atomic_store(&g_pressure_q12, q);
    atomic_store(&g_tool_kind, d->prox_rubber ? 2 : 1);
    atomic_store(&g_tablet_last_ns, d->last_ns);
    atomic_store(&g_barrel, (d->stylus1 || d->stylus2) ? 1 : 0);
}

static void evdev_touch_report(BnDev *d, BnX11 *x, uint64_t now,
                               int allow_pinch, int allow_hscroll) {
    int s0, s1;
    int n = touch_active_count(d, &s0, &s1);
    if (g_debug && n >= 2) fprintf(stderr, "bloodnotes evdev: touch n=%d kind=%d\n", n, (int)d->kind);
    if (n < 2) {
        d->two_active = 0;
        d->pinch_accum = 0.0;
        d->pad_axis = 0;
        d->pad_travel_x = 0.0;
        d->pad_travel_y = 0.0;
        d->pad_dx_accum = 0.0;
        return;
    }
    if (d->kind == BN_DEV_TOUCHPAD && !allow_pinch && !allow_hscroll) {
        d->two_active = 0;
        return;
    }
    (void)x11_refresh_geom(x, now);
    double x0 = d->slot_x[s0], y0 = d->slot_y[s0];
    double x1 = d->slot_x[s1], y1 = d->slot_y[s1];
    double cx = (x0 + x1) * 0.5;
    double cy = (y0 + y1) * 0.5;
    double dx = x1 - x0, dy = y1 - y0;
    double dist = hypot(dx, dy);
    if (!d->two_active) {
        d->two_active = 1;
        d->prev_dist = dist;
        d->prev_cx = cx;
        d->prev_cy = cy;
        d->pinch_accum = 0.0;
        d->pad_axis = 0;
        d->pad_travel_x = 0.0;
        d->pad_travel_y = 0.0;
        d->pad_dx_accum = 0.0;
        if (d->kind == BN_DEV_TOUCHSCREEN) {
            if (g_debug) fprintf(stderr, "bloodnotes evdev: geom win=%d %d,%d %dx%d\n", (int)x->win, x->win_x, x->win_y, x->win_w, x->win_h);
            if (x11_refresh_geom(x, now)) {
                double rx = d->xmax > d->xmin ? (double)x->root_w / (double)(d->xmax - d->xmin) : 1.0;
                double ry = d->ymax > d->ymin ? (double)x->root_h / (double)(d->ymax - d->ymin) : 1.0;
                double sx = (cx - d->xmin) * rx;
                double sy = (cy - d->ymin) * ry;
                d->gesture_in_window = x11_window_contains_screen(x, sx, sy);
            } else {
                d->gesture_in_window = 0;
            }
            if (d->gesture_in_window) post_wheel(0, 0.1, 0.0);
        } else {
            d->gesture_in_window = x11_pointer_in_window(x);
        }
        return;
    }
    if (!d->gesture_in_window) {
        d->prev_dist = dist;
        d->prev_cx = cx;
        d->prev_cy = cy;
        return;
    }
    double view_w = (double)atomic_load(&g_view_w_q4) / 16.0;
    double view_h = (double)atomic_load(&g_view_h_q4) / 16.0;
    double dcx = cx - d->prev_cx;
    double dcy = cy - d->prev_cy;
    if (d->kind == BN_DEV_TOUCHSCREEN) {
        if (x->win_w <= 0 || x->win_h <= 0) return;
        if (view_w <= 1.0) view_w = (double)x->win_w;
        if (view_h <= 1.0) view_h = (double)x->win_h;
        double sx_per_raw = (double)x->root_w / (double)(d->xmax > d->xmin ? d->xmax - d->xmin : 1);
        double sy_per_raw = (double)x->root_h / (double)(d->ymax > d->ymin ? d->ymax - d->ymin : 1);
        double cx_scale = sx_per_raw * view_w / (double)x->win_w;
        double cy_scale = sy_per_raw * view_h / (double)x->win_h;
        double dfx = dcx * cx_scale;
        double dfy = dcy * cy_scale;
        if (fabs(dfx) > 0.01 || fabs(dfy) > 0.01) post_wheel(0, dfx, dfy);
        double center_raw_move = hypot(dcx * sx_per_raw, dcy * sy_per_raw);
        double d_dist = dist - d->prev_dist;
        if (allow_pinch && d->prev_dist > 1.0 && fabs(d_dist) > 1.0
            && fabs(d_dist) > center_raw_move * 0.75) {
            double ratio = dist / d->prev_dist;
            if (ratio > 0.2 && ratio < 5.0) d->pinch_accum += log(ratio);
            if (fabs(d->pinch_accum) >= BN_PINCH_THRESHOLD) {
                post_wheel(BN_MOD_CMD, 0.0, d->pinch_accum / BN_ZOOM_K);
                d->pinch_accum = 0.0;
            }
        }
    } else {
        if (allow_pinch) {
            double center_raw_move = hypot(dcx, dcy);
            double d_dist = dist - d->prev_dist;
            if (d->prev_dist > 1.0 && fabs(d_dist) > 0.5
                && fabs(d_dist) > center_raw_move * 0.75) {
                double ratio = dist / d->prev_dist;
                if (ratio > 0.2 && ratio < 5.0) d->pinch_accum += log(ratio);
                if (fabs(d->pinch_accum) >= BN_PINCH_THRESHOLD) {
                    post_wheel(BN_MOD_CMD, 0.0, d->pinch_accum / BN_ZOOM_K);
                    d->pinch_accum = 0.0;
                }
            }
        }
        if (allow_hscroll) {
            double range_x = (double)(d->xmax > d->xmin ? d->xmax - d->xmin : 1);
            double range_y = (double)(d->ymax > d->ymin ? d->ymax - d->ymin : 1);
            double dx_pts = dcx / range_x * 500.0;
            double dy_pts = dcy / range_y * 500.0;
            d->pad_travel_x += fabs(dx_pts);
            d->pad_travel_y += fabs(dy_pts);
            if (d->pad_axis == 0 && d->pad_travel_x + d->pad_travel_y > 3.0) {
                d->pad_axis = d->pad_travel_x > d->pad_travel_y * 1.5 ? 1 : 2;
            }
            if (d->pad_axis == 1 && fabs(dx_pts) > 0.01) {
                d->pad_dx_accum += dx_pts;
                if (fabs(d->pad_dx_accum) >= BN_PAD_SCROLL_THRESHOLD) {
                    post_wheel(0, d->pad_dx_accum, 0.0);
                    d->pad_dx_accum = 0.0;
                }
            }
        }
    }
    d->prev_dist = dist;
    d->prev_cx = cx;
    d->prev_cy = cy;
}

static void handle_touch_event(BnDev *d, const struct input_event *ev) {
    if (ev->type == EV_ABS) {
        switch (ev->code) {
            case ABS_MT_SLOT:
                d->cur_slot = clampi(ev->value, 0, BN_MT_SLOTS - 1);
                break;
            case ABS_MT_TRACKING_ID:
                if (d->cur_slot >= 0 && d->cur_slot < BN_MT_SLOTS) {
                    if (ev->value >= 0) {
                        d->slot_active[d->cur_slot] = 1;
                        d->slot_id[d->cur_slot] = ev->value;
                    } else {
                        d->slot_active[d->cur_slot] = 0;
                        d->slot_id[d->cur_slot] = -1;
                    }
                }
                break;
            case ABS_MT_POSITION_X:
                if (d->cur_slot >= 0 && d->cur_slot < BN_MT_SLOTS) d->slot_x[d->cur_slot] = ev->value;
                break;
            case ABS_MT_POSITION_Y:
                if (d->cur_slot >= 0 && d->cur_slot < BN_MT_SLOTS) d->slot_y[d->cur_slot] = ev->value;
                break;
            default:
                break;
        }
    } else if (ev->type == EV_SYN && ev->code == SYN_DROPPED) {
        reset_touch_slots(d);
    }
}

static void scan_devices(BnDev *devs, int *count, BnX11 *x) {
    int xi_tablet = x->raw_motion_ok;
    int xi_touch = x->raw_touch_ok;
    for (int i = 0; i < 64 && *count < BN_DEV_MAX; i++) {
        char path[64];
        snprintf(path, sizeof(path), "/dev/input/event%d", i);
        int known = 0;
        for (int k = 0; k < *count; k++) {
            if (strcmp(devs[k].path, path) == 0) { known = 1; break; }
        }
        if (known) continue;
        int fd = open_tablet_dev(path);
        BnDev *d = &devs[*count];
        memset(d, 0, sizeof(*d));
        if (fd >= 0) {
            if (xi_tablet) { close(fd); continue; }
            struct input_absinfo ai;
            memset(&ai, 0, sizeof(ai));
            if (ioctl(fd, EVIOCGABS(ABS_PRESSURE), &ai) < 0) { close(fd); continue; }
            d->kind = BN_DEV_TABLET;
            d->fd = fd;
            snprintf(d->path, sizeof(d->path), "%s", path);
            d->pressure_min = ai.minimum;
            d->pressure_max = ai.maximum;
            d->pressure_q12 = BN_TABLET_DEFAULT_Q12;
            d->last_ns = mono_ns();
            (*count)++;
            if (g_debug) fprintf(stderr, "bloodnotes evdev: add tablet %s\n", path);
            continue;
        }
        int direct = 0;
        fd = open_touch_dev(path, &direct);
        if (fd < 0) continue;
        if (direct && xi_touch) { close(fd); continue; }
        struct input_absinfo xi_pos, yi_pos;
        memset(&xi_pos, 0, sizeof(xi_pos));
        memset(&yi_pos, 0, sizeof(yi_pos));
        if (ioctl(fd, EVIOCGABS(ABS_MT_POSITION_X), &xi_pos) < 0
            || ioctl(fd, EVIOCGABS(ABS_MT_POSITION_Y), &yi_pos) < 0) {
            close(fd);
            continue;
        }
        d->kind = direct ? BN_DEV_TOUCHSCREEN : BN_DEV_TOUCHPAD;
        d->fd = fd;
        snprintf(d->path, sizeof(d->path), "%s", path);
        d->xmin = xi_pos.minimum;
        d->xmax = xi_pos.maximum;
        d->ymin = yi_pos.minimum;
        d->ymax = yi_pos.maximum;
        d->cur_slot = 0;
        reset_touch_slots(d);
        d->last_ns = mono_ns();
        (*count)++;
        if (g_debug) fprintf(stderr, "bloodnotes evdev: add %s kind=%d\n", path, (int)d->kind);
    }
}

// --- Input thread: XInput2 events + evdev fallback ---------------------------

static void drain_x11_events(BnX11 *x) {
    if (!x->conn) return;
    xcb_generic_event_t *ev;
    while ((ev = xcb_poll_for_queued_event(x->conn)) != NULL) {
        xi_handle_event(x, ev, mono_ns());
        free(ev);
    }
    while ((ev = xcb_poll_for_event(x->conn)) != NULL) {
        xi_handle_event(x, ev, mono_ns());
        free(ev);
    }
}

static void *input_thread(void *arg) {
    (void)arg;
    BnDev devs[BN_DEV_MAX];
    int n = 0;
    uint64_t last_scan = 0;
    BnX11 x11;
    x11_init(&x11);
    if (x11.conn) {
        x11_xi_init(&x11);
        if (x11.raw_motion_ok && x11.xi_opcode != 0u) xi_refresh_devices(&x11);
        x11_tick(&x11, mono_ns());
    }
    for (;;) {
        uint64_t now = mono_ns();
        if (now - last_scan >= BN_SCAN_NS) {
            int old_n = n;
            scan_devices(devs, &n, &x11);
            last_scan = now;
            if (n != old_n) publish_tablets(devs, n);
        }
        if (x11.conn) {
            x11_tick(&x11, now);
            drain_x11_events(&x11);
        }
        struct pollfd pfds[BN_DEV_MAX + 1];
        int nf = 0;
        int xfd = -1;
        if (x11.conn) {
            xfd = xcb_get_file_descriptor(x11.conn);
            if (xfd >= 0) {
                pfds[nf].fd = xfd;
                pfds[nf].events = POLLIN;
                pfds[nf].revents = 0;
                nf++;
            }
        }
        int ev_base = nf;
        for (int i = 0; i < n; i++) {
            pfds[nf].fd = devs[i].fd;
            pfds[nf].events = POLLIN;
            pfds[nf].revents = 0;
            nf++;
        }
        int timeout = (n > 0 || x11.conn) ? 50 : 500;
        int pr = poll(pfds, (nfds_t)nf, timeout);
        if (x11.conn) drain_x11_events(&x11);
        if (pr <= 0) continue;
        int table_changed = 0;
        for (int i = 0; i < n; i++) {
            if (pfds[ev_base + i].revents & POLLIN) {
                for (;;) {
                    struct input_event ev;
                    ssize_t r = read(devs[i].fd, &ev, sizeof(ev));
                    if (r != (ssize_t)sizeof(ev)) break;
                    now = mono_ns();
                    devs[i].last_ns = now;
                    if (devs[i].kind == BN_DEV_TABLET) {
                        handle_tablet_event(&devs[i], &ev);
                        table_changed = 1;
                    } else {
                        handle_touch_event(&devs[i], &ev);
                        if (ev.type == EV_SYN && ev.code == SYN_REPORT) {
                            if (devs[i].kind == BN_DEV_TOUCHSCREEN) mark_touch_active(now);
                            evdev_touch_report(&devs[i], &x11, now,
                                               !x11.gesture_selected,
                                               !x11.raw_motion_ok);
                        }
                    }
                }
            }
            if (pfds[ev_base + i].revents & (POLLERR | POLLHUP | POLLNVAL)) {
                close(devs[i].fd);
                devs[i] = devs[n - 1];
                n--;
                i--;
                table_changed = 1;
            }
        }
        if (table_changed) publish_tablets(devs, n);
    }
    return NULL;
}

int bn_linux_prefer_x11(int native_wayland) {
    const char *native = getenv("BLOODNOTES_LINUX_NATIVE_WAYLAND");
    if (native && native[0] != '\0' && strcmp(native, "0") != 0) return 0;
    if (native_wayland != 0) return 0;
    const char *disp = getenv("DISPLAY");
    if (!disp || !disp[0]) return 0;
    int screen = 0;
    xcb_connection_t *c = xcb_connect(NULL, &screen);
    if (!c) return 0;
    int err = xcb_connection_has_error(c);
    xcb_disconnect(c);
    if (err) return 0;
    unsetenv("WAYLAND_DISPLAY");
    return 1;
}

void bn_linux_tablet_start(uint64_t host) {
    const char *dbg = getenv("BLOODNOTES_LINUX_INPUT_DEBUG");
    g_debug = dbg && dbg[0] != '\0' && strcmp(dbg, "0") != 0;
    atomic_store(&g_host, host);
    if (atomic_exchange(&g_thread_started, 1)) return;
    pthread_t th;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if (pthread_create(&th, &attr, input_thread, NULL) != 0) {
        atomic_store(&g_thread_started, 0);
    }
    pthread_attr_destroy(&attr);
}

int bn_linux_tablet_pressure_q12(void) { return atomic_load(&g_pressure_q12); }
int bn_linux_tablet_tool_kind(void) {
    int kind = atomic_load(&g_tool_kind);
    if (kind == 0) return 0;
    uint64_t now = mono_ns();
    uint64_t last = (uint64_t)atomic_load(&g_tablet_last_ns);
    if (last == 0uLL || now > last + BN_TABLET_LATCH_NS) return 0;
    // A touchscreen finger event newer than the last tablet event wins; this keeps a
    // hovering/previous stylus from classifying the next finger touch as stylus input.
    uint64_t touch_last = (uint64_t)atomic_load(&g_touch_last_ns);
    if (atomic_load(&g_touch_marked) && touch_last > last
        && now <= touch_last + BN_TOUCH_LATCH_NS) {
        return 0;
    }
    return kind;
}
int bn_linux_tablet_barrel(void) { return atomic_load(&g_barrel); }
int bn_linux_touch_active(void) { return touch_active_now(); }

void bn_linux_view_size_set(float w, float h) {
    if (!(w > 0.0f) || !(h > 0.0f)) return;
    if (w > 100000.0f) w = 100000.0f;
    if (h > 100000.0f) h = 100000.0f;
    atomic_store(&g_view_w_q4, (int)(w * 16.0f + 0.5f));
    atomic_store(&g_view_h_q4, (int)(h * 16.0f + 0.5f));
}

float bn_linux_view_width(void) { return (float)atomic_load(&g_view_w_q4) / 16.0f; }
float bn_linux_view_height(void) { return (float)atomic_load(&g_view_h_q4) / 16.0f; }


// --- rotated text rasterizer -------------------------------------------------
// pkg/ui's Linux shell ignores Style.rotation, so the app renders rotated text boxes
// (and their live selection previews) as RGBA textures through FreeType/HarfBuzz with the
// same Fontconfig sans-serif face pkg/ui's text engine uses. An upright coverage mask is
// cached per (lines, size, box, line metrics); each angle rotates that mask into the output.

#define BN_RT_CACHE 8
#define BN_RT_MAX_DIM 4096u
#define BN_RT_MAX_AREA (8u * 1024u * 1024u)

typedef struct {
    int      used;
    uint64_t hash;
    uint64_t last_use;
    uint32_t w, h;
    float    size_px, line_h_px, base_px;
    uint64_t text_len;
    uint8_t *text;
    uint8_t *mask;
} BnRtMask;

static FT_Library g_rt_ft;
static FT_Face    g_rt_face;
static int        g_rt_face_state; /* 0 untried, 1 ok, -1 failed */
static BnRtMask   g_rt_cache[BN_RT_CACHE];
static uint64_t   g_rt_clock;

static int bn_rt_face_ready(void) {
    if (g_rt_face_state != 0) return g_rt_face_state > 0;
    g_rt_face_state = -1;
    if (!FcInit()) return 0;
    FcPattern *pat = FcPatternBuild(NULL,
        FC_FAMILY, FcTypeString, (const FcChar8 *)"sans-serif",
        FC_WEIGHT, FcTypeInteger, FC_WEIGHT_REGULAR,
        (char *)NULL);
    if (!pat) return 0;
    FcConfigSubstitute(NULL, pat, FcMatchPattern);
    FcDefaultSubstitute(pat);
    FcResult res = FcResultNoMatch;
    FcPattern *m = FcFontMatch(NULL, pat, &res);
    char path[1024];
    int index = 0;
    int ok = 0;
    if (res == FcResultMatch && m) {
        FcChar8 *file = NULL;
        if (FcPatternGetString(m, FC_FILE, 0, &file) == FcResultMatch && file) {
            snprintf(path, sizeof(path), "%s", (const char *)file);
            if (FcPatternGetInteger(m, FC_INDEX, 0, &index) != FcResultMatch) index = 0;
            if (index >= 0) ok = 1;
        }
    }
    if (m) FcPatternDestroy(m);
    FcPatternDestroy(pat);
    if (!ok) return 0;
    if (FT_Init_FreeType(&g_rt_ft) != 0) return 0;
    if (FT_New_Face(g_rt_ft, path, index, &g_rt_face) != 0) {
        FT_Done_FreeType(g_rt_ft);
        g_rt_ft = NULL;
        return 0;
    }
    g_rt_face_state = 1;
    return 1;
}

static uint64_t bn_rt_hash(const uint8_t *text, uint64_t len, uint32_t w, uint32_t h,
                           float size_px, float line_h_px, float base_px) {
    uint64_t hash = 0xcbf29ce484222325uLL;
    const uint8_t *p = text;
    for (uint64_t i = 0; i < len; i++) {
        hash = (hash ^ (uint64_t)p[i]) * 0x00000100000001b3uLL;
    }
    uint32_t u;
    memcpy(&u, &w, 4); hash = (hash ^ u) * 0x00000100000001b3uLL;
    memcpy(&u, &h, 4); hash = (hash ^ u) * 0x00000100000001b3uLL;
    memcpy(&u, &size_px, 4); hash = (hash ^ u) * 0x00000100000001b3uLL;
    memcpy(&u, &line_h_px, 4); hash = (hash ^ u) * 0x00000100000001b3uLL;
    memcpy(&u, &base_px, 4); hash = (hash ^ u) * 0x00000100000001b3uLL;
    hash = (hash ^ (hash >> 30u)) * 0xbf58476d1ce4e5b9uLL;
    hash = (hash ^ (hash >> 27u)) * 0x94d049bb133111ebuLL;
    return hash ^ (hash >> 31u);
}

static uint8_t *bn_rt_build_mask(const uint8_t *text, uint64_t len, uint32_t w, uint32_t h,
                                 float size_px, float line_h_px, float base_px) {
    if (!bn_rt_face_ready() || w == 0u || h == 0u || w > BN_RT_MAX_DIM || h > BN_RT_MAX_DIM) return NULL;
    if ((uint64_t)w * (uint64_t)h > BN_RT_MAX_AREA) return NULL;
    if (!(size_px > 0.0f) || !isfinite(size_px) || !isfinite(line_h_px) || !isfinite(base_px)) return NULL;
    if (FT_Set_Char_Size(g_rt_face, 0, (FT_F26Dot6)lroundf(size_px * 64.0f), 72, 72) != 0) return NULL;
    uint8_t *mask = (uint8_t *)calloc((size_t)w * (size_t)h, 1u);
    if (!mask) return NULL;
    hb_font_t *hb = hb_ft_font_create_referenced(g_rt_face);
    hb_buffer_t *buf = hb_buffer_create();
    if (!hb || !hb_buffer_allocation_successful(buf)) {
        if (buf) hb_buffer_destroy(buf);
        if (hb) hb_font_destroy(hb);
        free(mask);
        return NULL;
    }
    uint64_t line_i = 0;
    uint64_t pos = 0;
    while (pos <= len) {
        uint64_t end = pos;
        while (end < len && text[end] != (uint8_t)'\n') end++;
        if (end > pos) {
            hb_buffer_clear_contents(buf);
            hb_buffer_add_utf8(buf, (const char *)text + pos, (int)(end - pos), 0, (int)(end - pos));
            hb_buffer_guess_segment_properties(buf);
            hb_shape(hb, buf, NULL, 0);
            unsigned int count = 0;
            const hb_glyph_info_t *info = hb_buffer_get_glyph_infos(buf, &count);
            const hb_glyph_position_t *adv = hb_buffer_get_glyph_positions(buf, &count);
            float pen_x = 0.0f;
            float baseline = (float)line_i * line_h_px + base_px;
            for (unsigned int i = 0; i < count; i++) {
                uint32_t gid = info[i].codepoint;
                if (gid == 0u) gid = FT_Get_Char_Index(g_rt_face, '?');
                if (gid != 0u && FT_Load_Glyph(g_rt_face, gid, FT_LOAD_DEFAULT | FT_LOAD_TARGET_LIGHT) == 0) {
                    FT_GlyphSlot gl = g_rt_face->glyph;
                    if (gl->format != FT_GLYPH_FORMAT_BITMAP) {
                        (void)FT_Render_Glyph(gl, FT_RENDER_MODE_NORMAL);
                    }
                    const FT_Bitmap *bm = &gl->bitmap;
                    if (gl->format == FT_GLYPH_FORMAT_BITMAP && bm->buffer &&
                        bm->pixel_mode == FT_PIXEL_MODE_GRAY && bm->width > 0u && bm->rows > 0u) {
                        int gx = (int)lroundf(pen_x + (float)adv[i].x_offset / 64.0f) + gl->bitmap_left;
                        int gy = (int)lroundf(baseline - (float)adv[i].y_offset / 64.0f) - gl->bitmap_top;
                        uint32_t bw = bm->width, bh = bm->rows;
                        size_t stride = bm->pitch >= 0 ? (size_t)bm->pitch : (size_t)(-(ptrdiff_t)bm->pitch);
                        for (uint32_t row = 0; row < bh; row++) {
                            int dy = gy + (int)row;
                            if (dy < 0 || (uint32_t)dy >= h) continue;
                            const uint8_t *src = bm->buffer + (size_t)(bm->pitch >= 0 ? row : bh - 1u - row) * stride;
                            for (uint32_t col = 0; col < bw; col++) {
                                int dx = gx + (int)col;
                                if (dx < 0 || (uint32_t)dx >= w) continue;
                                uint8_t cov = src[col];
                                if (cov == 0u) continue;
                                uint8_t *dst = &mask[(size_t)dy * w + (size_t)dx];
                                if (cov > *dst) *dst = cov;
                            }
                        }
                    }
                }
                pen_x += (float)adv[i].x_advance / 64.0f;
            }
            line_i++;
        } else {
            line_i++;
        }
        if (end >= len) break;
        pos = end + 1u;
    }
    hb_buffer_destroy(buf);
    hb_font_destroy(hb);
    return mask;
}

static const BnRtMask *bn_rt_mask_get(const uint8_t *text, uint64_t len, uint32_t w, uint32_t h,
                                      float size_px, float line_h_px, float base_px) {
    uint64_t hash = bn_rt_hash(text, len, w, h, size_px, line_h_px, base_px);
    int free_ix = -1;
    int oldest = 0;
    for (int i = 0; i < BN_RT_CACHE; i++) {
        BnRtMask *e = &g_rt_cache[i];
        if (!e->used) {
            if (free_ix < 0) free_ix = i;
            continue;
        }
        if (e->hash == hash && e->w == w && e->h == h && e->text_len == len &&
            fabsf(e->size_px - size_px) < 1e-4f && fabsf(e->line_h_px - line_h_px) < 1e-4f &&
            fabsf(e->base_px - base_px) < 1e-4f &&
            (len == 0u || memcmp(e->text, text, (size_t)len) == 0)) {
            e->last_use = ++g_rt_clock;
            return e;
        }
        if (e->last_use < g_rt_cache[oldest].last_use) oldest = i;
    }
    uint8_t *mask = bn_rt_build_mask(text, len, w, h, size_px, line_h_px, base_px);
    if (!mask) return NULL;
    int slot = free_ix >= 0 ? free_ix : oldest;
    BnRtMask *e = &g_rt_cache[slot];
    if (e->used) {
        free(e->mask);
        free(e->text);
        memset(e, 0, sizeof(*e));
    }
    e->text = (uint8_t *)malloc(len > 0u ? (size_t)len : 1u);
    if (!e->text) {
        free(mask);
        return NULL;
    }
    if (len > 0u) memcpy(e->text, text, (size_t)len);
    e->used = 1;
    e->hash = hash;
    e->last_use = ++g_rt_clock;
    e->w = w;
    e->h = h;
    e->size_px = size_px;
    e->line_h_px = line_h_px;
    e->base_px = base_px;
    e->text_len = len;
    e->mask = mask;
    return e;
}

uint64_t bn_linux_rot_text_rgba(
    const uint8_t *lines, uint64_t lines_len,
    uint64_t box_w_px, uint64_t box_h_px,
    float size_px, float line_h_px, float base_px,
    float rot_deg, uint32_t rgb,
    uint64_t out_w, uint64_t out_h,
    uint8_t *out, uint64_t out_cap
) {
    if (!lines && lines_len > 0u) return 0u;
    if (lines_len > 1024u * 1024u) return 0u;
    if (box_w_px == 0u || box_h_px == 0u || out_w == 0u || out_h == 0u) return 0u;
    if (out_w > BN_RT_MAX_DIM || out_h > BN_RT_MAX_DIM) return 0u;
    if (box_w_px > BN_RT_MAX_DIM || box_h_px > BN_RT_MAX_DIM) return 0u;
    uint64_t need = out_w * out_h * 4u;
    if (!out || out_cap < need || need > 64u * 1024u * 1024u) return 0u;
    const uint8_t *text = lines_len > 0u ? lines : (const uint8_t *)"";
    const BnRtMask *mask = bn_rt_mask_get(text, lines_len, (uint32_t)box_w_px, (uint32_t)box_h_px,
                                         size_px, line_h_px, base_px);
    if (!mask) return 0u;
    uint8_t cr = (uint8_t)((rgb >> 16u) & 255u);
    uint8_t cg = (uint8_t)((rgb >> 8u) & 255u);
    uint8_t cb = (uint8_t)(rgb & 255u);
    float theta = rot_deg * 3.14159265358979323846f / 180.0f;
    float cth = cosf(theta), sth = sinf(theta);
    float bw = (float)mask->w, bh = (float)mask->h;
    float ocx = (float)out_w * 0.5f, ocy = (float)out_h * 0.5f;
    for (uint64_t oy = 0u; oy < out_h; oy++) {
        for (uint64_t ox = 0u; ox < out_w; ox++) {
            float ux = (float)ox + 0.5f - ocx;
            float uy = (float)oy + 0.5f - ocy;
            float lx = ux * cth + uy * sth + bw * 0.5f;
            float ly = -ux * sth + uy * cth + bh * 0.5f;
            float cov = 0.0f;
            if (lx > 0.0f && ly > 0.0f && lx < bw && ly < bh) {
                float sx = lx - 0.5f, sy = ly - 0.5f;
                int x0 = (int)floorf(sx), y0 = (int)floorf(sy);
                float fx = sx - (float)x0, fy = sy - (float)y0;
                float a00 = 0.0f, a10 = 0.0f, a01 = 0.0f, a11 = 0.0f;
                if (x0 >= 0 && y0 >= 0 && x0 < (int)mask->w && y0 < (int)mask->h)
                    a00 = (float)mask->mask[(size_t)y0 * mask->w + (size_t)x0] / 255.0f;
                if (x0 + 1 >= 0 && y0 >= 0 && x0 + 1 < (int)mask->w && y0 < (int)mask->h)
                    a10 = (float)mask->mask[(size_t)y0 * mask->w + (size_t)(x0 + 1)] / 255.0f;
                if (x0 >= 0 && y0 + 1 >= 0 && x0 < (int)mask->w && y0 + 1 < (int)mask->h)
                    a01 = (float)mask->mask[(size_t)(y0 + 1) * mask->w + (size_t)x0] / 255.0f;
                if (x0 + 1 >= 0 && y0 + 1 >= 0 && x0 + 1 < (int)mask->w && y0 + 1 < (int)mask->h)
                    a11 = (float)mask->mask[(size_t)(y0 + 1) * mask->w + (size_t)(x0 + 1)] / 255.0f;
                cov = (a00 * (1.0f - fx) + a10 * fx) * (1.0f - fy)
                    + (a01 * (1.0f - fx) + a11 * fx) * fy;
            }
            size_t at = (size_t)(oy * out_w + ox) * 4u;
            out[at + 0u] = cr;
            out[at + 1u] = cg;
            out[at + 2u] = cb;
            out[at + 3u] = (uint8_t)lroundf(fmaxf(0.0f, fminf(1.0f, cov)) * 255.0f);
        }
    }
    return 1u;
}
