// Copyright 2026 meatcar (@meatcar)
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifndef DRAG_SCROLL_TAP_MS
#    define DRAG_SCROLL_TAP_MS 200
#endif
/* Ball counts per wheel notch. */
#ifndef DRAG_SCROLL_DIVISOR_H
#    define DRAG_SCROLL_DIVISOR_H 8
#endif
#ifndef DRAG_SCROLL_DIVISOR_V
#    define DRAG_SCROLL_DIVISOR_V 8
#endif

typedef enum {
    DRAG_SCROLL_WHEEL_LEGACY,  /* One unit per notch. */
    DRAG_SCROLL_WHEEL_NOTCHES, /* High-resolution units, whole notches only. */
    DRAG_SCROLL_WHEEL_SMOOTH,  /* High-resolution units, fractional notches. */
} drag_scroll_wheel_t;

typedef struct {
    uint16_t tap_ms;
    uint8_t  divisor_h, divisor_v;
    bool     invert_h, invert_v;
    bool     straighten;
    bool     stop_on_keypress;
    drag_scroll_wheel_t wheel;
} drag_scroll_config_t;

/* Settings from the DRAG_SCROLL_* defines and the detected host OS. */
drag_scroll_config_t drag_scroll_default_config(void);

/* Weak: override to change settings at runtime. */
drag_scroll_config_t drag_scroll_get_config(void);

/* Weak: override to add keycodes that act as the scroll button. */
bool drag_scroll_is_key(uint16_t keycode);

bool drag_scroll_active(void);

/* Discard fractional scroll and the straightening axis. */
void drag_scroll_reset(void);
