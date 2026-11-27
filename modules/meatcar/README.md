# meatcar QMK modules

## Drag scroll

[`drag_scroll/`](drag_scroll) turns ball motion into wheel scrolling for Ploopy
trackballs. It replaces Ploopy's built-in drag scroll on the `DRAG_SCROLL` key:

- Tap the key to latch scrolling on; tap again to stop. Hold it to scroll only
  while held. Moving the ball while holding makes the press momentary.
- Fractional motion accumulates, so slow movement still scrolls.
- Optional straightening scrolls one axis at a time and switches when the other
  axis is twice as strong.
- Optional stop on any other keypress.
- With `POINTING_DEVICE_HIRES_SCROLL_ENABLE` and `OS_DETECTION_ENABLE`, sends
  fractional high-resolution wheel units on Linux and Windows, and whole notches
  on macOS and unknown hosts, which ignore the resolution multiplier. Add
  `WHEEL_EXTENDED_REPORT` so a full notch fits in a report.

The Adept and A+ keymaps in this repository use it.

### Use it

Copy `modules/meatcar/drag_scroll` into your userspace, then add the module to
your keymap's `keymap.json`:

```json
"modules": ["meatcar/drag_scroll"]
```

Set options in your keymap's `config.h`:

| Define | Default | Effect |
| ------ | ------- | ------ |
| `DRAG_SCROLL_TAP_MS` | 200 | Longest press that latches |
| `DRAG_SCROLL_DIVISOR_H` | 8 | Ball counts per horizontal wheel notch |
| `DRAG_SCROLL_DIVISOR_V` | 8 | Ball counts per vertical wheel notch |
| `DRAG_SCROLL_INVERT_H` | off | Reverse horizontal scroll |
| `DRAG_SCROLL_INVERT_V` | off | Reverse vertical scroll; off is natural on the A+ |
| `DRAG_SCROLL_STRAIGHTEN` | off | Scroll one axis at a time |
| `DRAG_SCROLL_STOP_ON_KEYPRESS` | off | Any other keypress stops scrolling |

### Runtime settings

Override these in `keymap.c` to change behavior at runtime:

- `drag_scroll_config_t drag_scroll_get_config(void)`: return the settings to
  use now. Start from `drag_scroll_default_config()`. The Adept reads its VIA
  settings and layer here. Set `.wheel` to `DRAG_SCROLL_WHEEL_NOTCHES` for whole
  notches in high-resolution units, as the A+ whole-notch toggle does; use it
  only when the default is `DRAG_SCROLL_WHEEL_SMOOTH`.
- `bool drag_scroll_is_key(uint16_t keycode)`: add keycodes that act as the
  scroll key. The A+ adds its `PKC_DRAG_SCROLL`.

`drag_scroll_active()` reports whether scrolling is on, for example to bypass
pointer acceleration. Call `drag_scroll_reset()` after changing divisors,
inversion, or straightening, to drop leftover fractional scroll.
