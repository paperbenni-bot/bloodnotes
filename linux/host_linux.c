// Linux desktop host bridge for Bloodnotes.
//
// 1. Graphics tablets: pkg/ui's Linux shell only forwards core pointer events, so pressure,
//    eraser tool type and barrel-button state come directly from evdev tablet devices
//    (/dev/input/event*). A background thread watches all readable tablet devices and
//    publishes the active tool state; the Blood host polls it before routing each pointer
//    event. Devices are optional: without readable tablets the defaults (mouse pressure
//    0.55, no eraser/barrel) are reported and everything behaves exactly as before.
// 2. Live window size: pkg/ui keeps the authoritative viewport in its Scene; the draw
//    callback reports it here so `on` messages can synchronize `State.view` and keep PDF
//    camera geometry in step after desktop window resizes.
//
// Deliberately small platform glue with no app logic; no extra libraries are needed.

#define _GNU_SOURCE
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/input.h>
#include <linux/input-event-codes.h>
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

#define BN_TABLET_MAX_DEV 16
#define BN_TABLET_DEFAULT_Q12 2253   /* 0.55 * 4096 */
#define BN_TABLET_SCAN_NS 2000000000ULL

typedef struct {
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
} BnTabletDev;

static atomic_int g_tablet_started = 0;
static atomic_int g_pressure_q12 = BN_TABLET_DEFAULT_Q12;
static atomic_int g_tool_kind = 0; /* 0 = unknown/pen, 2 = eraser (Bloodnotes PointerKind) */
static atomic_int g_barrel = 0;
static atomic_int g_view_w_q4 = 0;
static atomic_int g_view_h_q4 = 0;

static uint64_t mono_ns(void) {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) return 0uLL;
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

static int bit_set(const unsigned long *bits, unsigned code) {
    return (bits[code / (sizeof(unsigned long) * 8u)] >> (code % (sizeof(unsigned long) * 8u))) & 1ul;
}

static int open_tablet_dev(const char *path) {
    int fd = open(path, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) return -1;
    unsigned long evbits[8];
    unsigned long absbits[8];
    unsigned long keybits[8];
    memset(evbits, 0, sizeof(evbits));
    memset(absbits, 0, sizeof(absbits));
    memset(keybits, 0, sizeof(keybits));
    if (ioctl(fd, EVIOCGBIT(0, sizeof(evbits)), evbits) < 0
        || !bit_set(evbits, EV_ABS) || !bit_set(evbits, EV_KEY) || !bit_set(evbits, EV_SYN)
        || ioctl(fd, EVIOCGBIT(EV_ABS, sizeof(absbits)), absbits) < 0
        || ioctl(fd, EVIOCGBIT(EV_KEY, sizeof(keybits)), keybits) < 0
        || !bit_set(absbits, ABS_X) || !bit_set(absbits, ABS_Y) || !bit_set(absbits, ABS_PRESSURE)
        || (!bit_set(keybits, BTN_TOOL_PEN) && !bit_set(keybits, BTN_TOOL_RUBBER))
        || (!bit_set(keybits, BTN_STYLUS) && !bit_set(keybits, BTN_STYLUS2))) {
        close(fd);
        return -1;
    }
    struct input_absinfo ai;
    memset(&ai, 0, sizeof(ai));
    if (ioctl(fd, EVIOCGABS(ABS_PRESSURE), &ai) < 0) {
        close(fd);
        return -1;
    }
    (void)ai;
    return fd;
}

static void publish_tablets(BnTabletDev *devs, int n) {
    int best = -1;
    uint64_t best_ns = 0;
    for (int i = 0; i < n; i++) {
        if (devs[i].prox_pen || devs[i].prox_rubber) {
            if (best < 0 || devs[i].last_ns > best_ns) {
                best = i;
                best_ns = devs[i].last_ns;
            }
        }
    }
    if (best < 0) {
        atomic_store(&g_pressure_q12, BN_TABLET_DEFAULT_Q12);
        atomic_store(&g_tool_kind, 0);
        atomic_store(&g_barrel, 0);
        return;
    }
    BnTabletDev *d = &devs[best];
    int q = d->contact ? d->pressure_q12 : BN_TABLET_DEFAULT_Q12;
    if (q < 1) q = 1;
    if (q > 4096) q = 4096;
    atomic_store(&g_pressure_q12, q);
    atomic_store(&g_tool_kind, d->prox_rubber ? 2 : 0);
    atomic_store(&g_barrel, (d->stylus1 || d->stylus2) ? 1 : 0);
}

static void update_pressure(BnTabletDev *d, int value) {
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

static void handle_tablet_event(BnTabletDev *d, const struct input_event *ev) {
    if (ev->type == EV_ABS && ev->code == ABS_PRESSURE) {
        update_pressure(d, ev->value);
    } else if (ev->type == EV_KEY) {
        switch (ev->code) {
            case BTN_TOOL_PEN:
                d->prox_pen = ev->value != 0;
                if (ev->value) {
                    d->pressure_q12 = BN_TABLET_DEFAULT_Q12;
                    d->contact = 0;
                }
                break;
            case BTN_TOOL_RUBBER:
                d->prox_rubber = ev->value != 0;
                if (ev->value) {
                    d->pressure_q12 = BN_TABLET_DEFAULT_Q12;
                    d->contact = 0;
                }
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

static void scan_tablets(BnTabletDev *devs, int *count) {
    for (int i = 0; i < 64 && *count < BN_TABLET_MAX_DEV; i++) {
        char path[64];
        snprintf(path, sizeof(path), "/dev/input/event%d", i);
        int known = 0;
        for (int k = 0; k < *count; k++) {
            if (strcmp(devs[k].path, path) == 0) {
                known = 1;
                break;
            }
        }
        if (known) continue;
        int fd = open_tablet_dev(path);
        if (fd < 0) continue;
        struct input_absinfo ai;
        memset(&ai, 0, sizeof(ai));
        if (ioctl(fd, EVIOCGABS(ABS_PRESSURE), &ai) < 0) {
            close(fd);
            continue;
        }
        BnTabletDev *d = &devs[*count];
        memset(d, 0, sizeof(*d));
        d->fd = fd;
        snprintf(d->path, sizeof(d->path), "%s", path);
        d->pressure_min = ai.minimum;
        d->pressure_max = ai.maximum;
        d->pressure_q12 = BN_TABLET_DEFAULT_Q12;
        d->last_ns = mono_ns();
        (*count)++;
    }
}

static void *tablet_thread(void *arg) {
    (void)arg;
    BnTabletDev devs[BN_TABLET_MAX_DEV];
    int n = 0;
    uint64_t last_scan = 0;
    for (;;) {
        uint64_t now = mono_ns();
        if (now - last_scan >= BN_TABLET_SCAN_NS) {
            scan_tablets(devs, &n);
            last_scan = now;
            if (n == 0) publish_tablets(devs, 0);
        }
        struct pollfd pfds[BN_TABLET_MAX_DEV];
        for (int i = 0; i < n; i++) {
            pfds[i].fd = devs[i].fd;
            pfds[i].events = POLLIN;
            pfds[i].revents = 0;
        }
        int timeout = (n == 0) ? 500 : 100;
        int pr = poll(pfds, (nfds_t)n, timeout);
        if (pr <= 0) continue;
        int changed = 0;
        for (int i = 0; i < n; i++) {
            if (pfds[i].revents & POLLIN) {
                for (;;) {
                    struct input_event ev;
                    ssize_t r = read(devs[i].fd, &ev, sizeof(ev));
                    if (r != (ssize_t)sizeof(ev)) break;
                    devs[i].last_ns = mono_ns();
                    handle_tablet_event(&devs[i], &ev);
                    changed = 1;
                }
            }
            if (pfds[i].revents & (POLLERR | POLLHUP | POLLNVAL)) {
                close(devs[i].fd);
                devs[i] = devs[n - 1];
                n--;
                i--;
                changed = 1;
            }
        }
        if (changed) publish_tablets(devs, n);
    }
    return NULL;
}

void bn_linux_tablet_start(void) {
    if (atomic_exchange(&g_tablet_started, 1)) return;
    pthread_t th;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if (pthread_create(&th, &attr, tablet_thread, NULL) != 0) {
        atomic_store(&g_tablet_started, 0);
    }
    pthread_attr_destroy(&attr);
}

int bn_linux_tablet_pressure_q12(void) {
    return atomic_load(&g_pressure_q12);
}

int bn_linux_tablet_tool_kind(void) {
    return atomic_load(&g_tool_kind);
}

int bn_linux_tablet_barrel(void) {
    return atomic_load(&g_barrel);
}

void bn_linux_view_size_set(float w, float h) {
    if (!(w > 0.0f) || !(h > 0.0f)) return;
    if (w > 100000.0f) w = 100000.0f;
    if (h > 100000.0f) h = 100000.0f;
    atomic_store(&g_view_w_q4, (int)(w * 16.0f + 0.5f));
    atomic_store(&g_view_h_q4, (int)(h * 16.0f + 0.5f));
}

float bn_linux_view_width(void) {
    return (float)atomic_load(&g_view_w_q4) / 16.0f;
}

float bn_linux_view_height(void) {
    return (float)atomic_load(&g_view_h_q4) / 16.0f;
}
