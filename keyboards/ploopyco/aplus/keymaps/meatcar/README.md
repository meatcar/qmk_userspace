# Ploopy A+ controls

This keymap is Ploopy's stock A+ firmware with reworked ball scrolling and a
faster vertical knob. It started as a copy of the `default` keymap from Ploopy's
[`ploopyco/a+` branch at ed6bc42](https://github.com/ploopyco/qmk_firmware/tree/ed6bc4231cc0c39f5f4c0ff82f0d5ad5d8ef7e6e/keyboards/ploopyco/aplus/keymaps/default).
The build target is `ploopyco/aplus/rev2_001:meatcar`.

## Buttons

| Button | Navigation layer | Control layer |
| ------ | ---------------- | ------------- |
| Top left left | Back | Cycle DPI; blinks N times for preset N |
| Top left | Forward | Cycle LED brightness |
| Top right | Ball scroll: tap to latch, hold | Toggle vertical knob: scroll / up-down arrows |
| Top right right | Right click | Toggle horizontal knob: scroll / left-right arrows |
| Bottom left | Left click | Toggle left-hand mode |
| Bottom right | Middle click | Toggle scroll units: by OS / whole notches |
| Left knob press | Hold for gestures | Back to navigation |
| Right knob press | Toggle control layer | Back to navigation |

Left-hand mode mirrors the buttons and swaps the knobs. The LEDs change colour
with the layer and while a gesture is held, and blink to confirm an option
change. Options and brightness persist across restarts.

## Ball scrolling

Tap the scroll button to latch scrolling on; tap it again or press any other
button to stop. Hold it to scroll only while held. Vertical scrolling is
natural: roll the ball up to move down the page, as on a trackpad. Horizontal
scrolling follows the ball. Scrolling sticks to one axis and switches when the
other axis is clearly stronger. Pointer acceleration is off while scrolling.
The shared [drag scroll module](../../../../../modules/meatcar/README.md)
implements this, as on the Adept.

## Knobs

The left knob scrolls vertically at twice stock speed, and the right knob
scrolls horizontally. On the control layer both knobs change volume.

## Scroll units

Ball and knob scrolling use high-resolution wheel reports on Linux and Windows,
and whole notches on macOS and unknown hosts. The control-layer bottom-right
button forces whole notches, still sent in high-resolution units on Linux and
Windows, for apps that ignore fractions or OS detection that sees the wrong host. It blinks once for whole notches and twice for
the OS default. For smooth scrolling on macOS, use an app such as
[Mos](https://mos.caldis.me/).

## Gestures

Hold the left knob and flick the ball:

| Direction | Linux (niri) | Windows, macOS |
| --------- | ------------ | -------------- |
| Right | Super+L | Next desktop |
| Down-right | Paste (Shift+Insert) | Paste |
| Down | Super+J | Copy |
| Down-left | Copy (Ctrl+Insert) | Cut |
| Left | Super+H | Previous desktop |
| Up-left | Undo | Undo |
| Up | Super+K | Play/pause |
| Up-right | Redo | Redo |

On Linux the arrow directions send niri's Super+H/J/K/L focus binds, and copy and
paste use the Insert shortcuts so a terminal does not get Ctrl+C. Windows and
macOS keep Ploopy's [stock layout](https://ploopyco.github.io/aplus-trackball/appendices/manual/),
with OS-specific desktop and redo shortcuts. Cut, copy, paste, and undo send
Ctrl, not Cmd, on macOS.

## Build and flash

QMK 0.33.8 does not include the A+ yet. [`scripts/fetch-aplus`](../../../../../scripts/fetch-aplus)
copies the keyboard definition and knob driver from Ploopy's fork into
`qmk_firmware/`; `scripts/sync-qmk` and CI run it before building. The shared
`ploopyco.c` stays at the QMK pin, so the Adept build is unaffected. The drag scroll
module handles ball scrolling, so Ploopy's changes to that file do not apply.

To flash, unplug the A+, hold the bottom-left button, and plug it back in. Copy
`ploopyco_aplus_rev2_001_meatcar.uf2` to the USB drive that appears, or start
[`scripts/flash-ploopy`](../../../../../scripts/flash-ploopy) with that file first
to wait for the drive and copy it. Holding bottom-left also resets saved options
and VIA mappings. VIA needs Ploopy's
[A+ definition](https://ploopyco.github.io/aplus-trackball/appendices/via/).
