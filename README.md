# QMK userspace

Personal [QMK userspace](https://docs.qmk.fm/newbs_external_userspace) for all my QMK-able devices.

| Device | Keymap | Configuration |
| ------ | ------ | ------------- |
| `fc660c` | [`meatcar`](keyboards/fc660c/keymaps/meatcar/README.md) | Hasu controller, ATmega32U4; fixed keyboard map without VIA |
| `cipulot/ec_660c` | `meatcar` | Cipulot controller, STM32F401; keyboard map with VIA and EC settings |
| `ploopyco/madromys/rev1_001` | [`meatcar`](keyboards/ploopyco/madromys/keymaps/meatcar/README.md) | Ploopy Adept, RP2040; scrolling, straightening, pointer acceleration and VIA settings |
| `ploopyco/aplus/rev2_001` | [`meatcar`](keyboards/ploopyco/aplus/keymaps/meatcar/README.md) | Ploopy A+, RP2040; stock keymap, knobs, gestures and VIA; natural tap-to-latch ball scroll; keyboard from Ploopy's fork |
| `fc660c` | [`via`](keyboards/fc660c/keymaps/via/README.md) | Hasu controller; stock-style defaults with VIA remapping, built separately |

[`modules/meatcar/drag_scroll`](modules/meatcar/README.md) is the tap-to-latch
ball scrolling both Ploopy keymaps share, packaged as a reusable QMK module.

## Setup and build

The Nix development shell provides QMK and its toolchains on x86-64 Linux. For a
fresh checkout, create the separate firmware clone and configure QMK once:

```sh
nix develop
git clone https://github.com/qmk/qmk_firmware.git qmk_firmware
./scripts/sync-qmk
qmk config user.qmk_home="$(realpath qmk_firmware)"
qmk config user.overlay_dir="$(realpath .)"
```

With setup complete, build from the repository root:

```sh
nix develop
qmk userspace-compile
# Or build a single target:
qmk compile -kb fc660c -km meatcar
qmk compile -kb cipulot/ec_660c -km meatcar
qmk compile -kb ploopyco/madromys/rev1_001 -km meatcar
qmk compile -kb ploopyco/aplus/rev2_001 -km meatcar
# Optional Hasu VIA map, not registered in qmk.json:
qmk compile -kb fc660c -km via
```

[qmk.json](qmk.json) registers the four `meatcar` targets for local batch builds
and CI. QMK does not include the A+ yet; `scripts/sync-qmk` and CI run
[scripts/fetch-aplus](scripts/fetch-aplus) to copy its keyboard definition from
Ploopy's fork into `qmk_firmware/`. Firmware outputs appear in the repository
root and are ignored by VCS.

## Tests

The Adept has native QMK GoogleTest coverage with AddressSanitizer and
UndefinedBehaviorSanitizer. After setup, run from the repository root:

```sh
nix develop
make test-adept -j4
```

See the [Adept guide](keyboards/ploopyco/madromys/keymaps/meatcar/README.md#build-and-test)
for filtered and repeated runs. There is no userspace test suite for the keyboard
maps; check their builds and test their behavior on hardware.

## Flash

### Cipulot EC660C

The EC660C uses `stm32-dfu`. Hold Fn and press grave, or short the exposed reset
pads on the PCB, to enter the bootloader. Then:

```sh
qmk flash -kb cipulot/ec_660c -km meatcar
# Or flash the built .bin manually:
sudo dfu-util -a 0 -d 0483:df11 -s 0x08000000:leave -D cipulot_ec_660c_meatcar.bin
```

After an EEPROM reset, run noise-floor and bottom-out calibration in
[usevia.app](https://usevia.app). `VIA_ENABLE = yes` exposes the Cipulot
calibration, actuation, and rapid-trigger menus.

### Hasu FC660C

The Hasu controller uses `atmel-dfu` and `.hex` firmware. Enter its bootloader
with the controller's reset button, then run:

```sh
qmk flash -kb fc660c -km meatcar
# Or use -km via for the separate VIA map.
```

### Ploopy A+

The A+ `meatcar` keymap is Ploopy's stock keymap with natural, tap-to-latch
ball scrolling and a 2× vertical knob. See the
[A+ guide](keyboards/ploopyco/aplus/keymaps/meatcar/README.md) for controls.
To flash, unplug the A+, hold the bottom-left button, and plug it back in. Copy
`ploopyco_aplus_rev2_001_meatcar.uf2` to the USB drive that appears. Holding
bottom-left also resets saved options and VIA mappings.

To copy it automatically, start this first; it waits for the bootloader drive,
mounts it on Linux if needed, and flashes:

```sh
scripts/flash-ploopy ploopyco_aplus_rev2_001_meatcar.uf2
```

### Ploopy Adept

The Adept is called `madromys` in QMK. Its `meatcar` keymap keeps the stock button
positions, adds tap/hold high-resolution scrolling, continuous straightening, and mode/DPI chords,
and exposes saved DPI, scrolling, and timing settings in VIA. Normal mode adds
pointer acceleration; layer 1 leaves it disabled for macOS. See the
[feature guide and source attribution](keyboards/ploopyco/madromys/keymaps/meatcar/README.md)
for controls and loading the matching VIA definition.

To flash, unplug the Adept, hold the bottom-left button, and plug it back in.
Copy `ploopyco_madromys_rev1_001_meatcar.uf2` to the USB drive that appears.
The Adept installs the firmware and restarts automatically. Holding bottom-left
also resets saved settings and VIA mappings; back them up first.
`scripts/flash-ploopy ploopyco_madromys_rev1_001_meatcar.uf2` waits for the
drive and copies the firmware for you. See the
[Adept programming guide](https://ploopyco.github.io/adept-trackball/appendices/programming/)
for bootloader recovery instructions.

## Firmware version

`qmk_firmware/` is a separate local clone, not part of this userspace repository.
The QMK version is pinned in
[.github/workflows/build_binaries.yaml](.github/workflows/build_binaries.yaml)
under `qmk_ref`. That pin is the source of truth for CI and `scripts/sync-qmk`.
[Renovate](renovate.json) opens PRs updating QMK and the Nix inputs. After a QMK
version bump, sync the local clone:

```sh
./scripts/sync-qmk
```
