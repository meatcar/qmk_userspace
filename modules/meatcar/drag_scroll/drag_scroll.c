// Copyright 2026 meatcar (@meatcar)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "drag_scroll.h"

ASSERT_COMMUNITY_MODULES_MIN_API_VERSION(1, 0, 0);

static bool     held, latched, tap_eligible;
static uint32_t pressed_at;
static int32_t  remainder_h, remainder_v;
static uint32_t recent_h, recent_v;
static enum { AXIS_UNDECIDED, AXIS_HORIZONTAL, AXIS_VERTICAL } axis;

drag_scroll_config_t drag_scroll_default_config(void) {
    drag_scroll_config_t config = {.tap_ms = DRAG_SCROLL_TAP_MS, .divisor_h = DRAG_SCROLL_DIVISOR_H, .divisor_v = DRAG_SCROLL_DIVISOR_V};
#ifdef DRAG_SCROLL_INVERT_H
    config.invert_h = true;
#endif
#ifdef DRAG_SCROLL_INVERT_V
    config.invert_v = true;
#endif
#ifdef DRAG_SCROLL_STRAIGHTEN
    config.straighten = true;
#endif
#ifdef DRAG_SCROLL_STOP_ON_KEYPRESS
    config.stop_on_keypress = true;
#endif
#if defined(POINTING_DEVICE_HIRES_SCROLL_ENABLE) && defined(OS_DETECTION_ENABLE)
    /* NOTE: Only Linux and Windows enable the HID resolution multiplier. */
    os_variant_t os = detected_host_os();
    if (os == OS_WINDOWS || os == OS_LINUX) config.wheel = DRAG_SCROLL_WHEEL_SMOOTH;
#endif
    return config;
}

__attribute__((weak)) drag_scroll_config_t drag_scroll_get_config(void) {
    return drag_scroll_default_config();
}

__attribute__((weak)) bool drag_scroll_is_key(uint16_t keycode) {
    return keycode == DRAG_SCROLL;
}

bool drag_scroll_active(void) {
    return held || latched;
}

void drag_scroll_reset(void) {
    remainder_h = remainder_v = 0;
    recent_h = recent_v = 0;
    axis                = AXIS_UNDECIDED;
}

static void stop(void) {
    held = latched = tap_eligible = false;
    drag_scroll_reset();
}

void keyboard_post_init_drag_scroll(void) {
    stop();
}

bool pre_process_record_drag_scroll(uint16_t keycode, keyrecord_t *record) {
    if (IS_KEYEVENT(record->event) && record->event.pressed && !drag_scroll_is_key(keycode) && drag_scroll_get_config().stop_on_keypress) stop();
    return true;
}

/* Tap to latch, hold for momentary. */
bool process_record_drag_scroll(uint16_t keycode, keyrecord_t *record) {
    if (!drag_scroll_is_key(keycode)) return true;
    if (record->event.pressed) {
        tap_eligible = !latched;
        latched      = false;
        held         = true;
        pressed_at   = timer_read32();
    } else {
        held         = false;
        latched      = tap_eligible && timer_elapsed32(pressed_at) < drag_scroll_get_config().tap_ms;
        tap_eligible = false;
    }
    drag_scroll_reset();
    return false;
}

static mouse_hv_report_t scroll_steps(int32_t *remainder, uint8_t divisor, int32_t scale) {
    int32_t steps = *remainder / divisor;
    if (steps > MOUSE_REPORT_HV_MAX / scale) steps = MOUSE_REPORT_HV_MAX / scale;
    if (steps < MOUSE_REPORT_HV_MIN / scale) steps = MOUSE_REPORT_HV_MIN / scale;
    *remainder -= steps * divisor;
    return steps * scale;
}

/* Straightening scrolls one axis; it switches when the other is twice as strong. */
report_mouse_t pointing_device_task_drag_scroll(report_mouse_t report) {
    if (!held && !latched) return report;
    if (held && (report.x || report.y)) tap_eligible = false;

    drag_scroll_config_t config = drag_scroll_get_config();
    int32_t              in = 1, out = 1;
#ifdef POINTING_DEVICE_HIRES_SCROLL_ENABLE
    if (config.wheel == DRAG_SCROLL_WHEEL_SMOOTH) in = pointing_device_get_hires_scroll_resolution();
    if (config.wheel == DRAG_SCROLL_WHEEL_NOTCHES) out = pointing_device_get_hires_scroll_resolution();
#endif
    remainder_h += (config.invert_h ? -(int32_t)report.x : report.x) * in;
    remainder_v += (config.invert_v ? -(int32_t)report.y : report.y) * in;

    if (config.straighten) {
        if (report.x || report.y) {
            recent_h = recent_h * 3 / 4 + abs(report.x);
            recent_v = recent_v * 3 / 4 + abs(report.y);
            if (axis == AXIS_UNDECIDED)
                axis = recent_h > recent_v ? AXIS_HORIZONTAL : AXIS_VERTICAL;
            else if (axis == AXIS_HORIZONTAL && recent_v > recent_h * 2)
                axis = AXIS_VERTICAL;
            else if (axis == AXIS_VERTICAL && recent_h > recent_v * 2)
                axis = AXIS_HORIZONTAL;
        }
        if (axis == AXIS_HORIZONTAL)
            remainder_v = 0;
        else
            remainder_h = 0;
    }

    /* Add, so wheel scrolling in the same report is kept. */
    report.h += scroll_steps(&remainder_h, config.divisor_h, out);
    report.v += scroll_steps(&remainder_v, config.divisor_v, out);
    report.x = report.y = 0;
    return report;
}
