# FuHual

A wired split gaming keyboard with 64 keys, two push encoders, and 77 addressable LEDs.

* Keyboard Maintainer: [KaiFireborn](https://github.com/KaiFireborn)
* Hardware Supported: FuHual PCBs with two splitkb Liatris controllers. Other Pro Micro-shaped boards need the same GPIO mapping, VBUS detection, and compatible power wiring to use this build unchanged. The nice!nano v2 symbol in KiCad identifies the connector footprint; do not flash this UF2 to a nice!nano.

## Build and flash

    qmk compile -kb fuhual -km default

With TRRS disconnected, put each controller into its RP2040 bootloader by holding BOOT while connecting USB (or double-tapping RESET after QMK is installed). Copy `fuhual_default.uf2` to the `RPI-RP2` drive on each half. Then unplug USB, connect the TRRS cable, and plug USB into the left half for normal use.

**Before applying power:** TRRS carries VCC. Do not insert or remove it while powered, and do not plug both halves into USB with TRRS connected. The battery connector and switch are unused.

The schematic calls the rail 3.3 V, but the [SK6812MINI-E Rev. 02 datasheet](https://42keebs.eu/wp-content/uploads/2023/12/SK6812MINI-E_REV02_EN.pdf) lists a 3.7 V minimum, so neither 3.3 V nor the Liatris 3.6 V jumper setting meets that spec. Before using the [Liatris default 5 V VCC](https://docs.splitkb.com/product-guides/liatris/pinout), verify that the first WS2812B on each half accepts the controller's data level at 5 V, or use a suitable level shifter. Allow for the current draw of both halves; the firmware brightness cap does not limit LED idle current.

## Default keymap

* QWERTY with dedicated numbers, arrows, and modifiers. Hold Fn for F1–F12 across the number row and for extra symbols and navigation.
* Fn+Enter sends Insert.
* Hold Mirror to swap the paired keys in the top four rows from the split outward; the bottom row and the four unpaired right keys remain unchanged.
* Left encoder: previous/next track and play/pause. Right encoder: volume and mute. Hold Fn to use the left encoder for RGB brightness and its push for the RGB toggle.
* RGB Matrix starts with Kyriel-derived gold-to-red typing ripples and steady, dim gold underglow. The LED map follows PCB chain order (36 left / 41 right), not visual key order.
