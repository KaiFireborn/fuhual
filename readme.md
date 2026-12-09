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
* Fn+Backspace sends Delete. Fn+Z/X/C/V sends §, backslash, pipe, and ±, respectively; no extra Shift is needed.
* The key left of Enter (`3,11`) types `-` or `_`. `/` and `?` are on `7,10`, immediately left of Right Shift (`7,11`).
* Fn+T/G/B captures a window, the current monitor, or a region, top to bottom (F17/F16/F24, as on Kyriel). The right-hand Fn column at `3,11`, `5,11`, and `7,11` sends Fast Forward, Play/Pause, and Next Track, respectively. Fast Forward requires player support.
* Hold Mirror to swap the paired keys in the top four rows from the split outward; the bottom row and the four unpaired right keys remain unchanged.
* While Mirror is held, swapped positions on both halves get a dim Kyriel Cosm tangerine cue. Fn and AltGr highlights follow the swap table and take precedence on assigned keys.
* Left encoder: previous/next track and play/pause. Right encoder: volume and mute. Hold Fn to use the left encoder for RGB brightness and its push for the RGB toggle.
* RGB Matrix starts with Kyriel-derived gold-to-red typing ripples and steady, dim gold underglow. The LED map follows PCB chain order (36 left / 41 right), not visual key order.
* Fn+M/comma lowers/raises RGB brightness, Fn+period toggles underglow separately for the current session, and Fn+slash toggles all RGB. The Fn+left encoder shortcuts still work.
* Right-hand mouse controls: hold Fn and use I for up, J/K/L for left/down/right, Y/U for left/right click, and O/P to scroll up/down. These keys light white with Fn.
* Hold Fn to light only its assigned keys: gold for function keys, white for navigation, vermilion for punctuation, tangerine for media, and Cornell red for screenshots and RGB toggle. AltGr highlights symbols with Kyriel's Sym vermilion; Shift+AltGr accents uppercase variants in tangerine. Fn takes priority if both are held.
* Tap Caps by itself to send Caps Lock; the Caps key glows warm orange-white when the host reports Caps Lock on. If the host remaps Caps Lock, a tap follows that mapping. Hold Caps to highlight and send real keypad codes: the number row, `/`, `-`, `=`, `.`, and Enter match their keypad equivalents; the grave/F11 key is keypad plus, apostrophe (`5,11`) is keypad multiply, and Backspace is Num Lock. The host's Num Lock determines whether the digit and decimal keycodes type numbers or navigate. Using any other key while holding Caps cancels the tap, and Fn takes priority over keypad mappings.

### Linux AltGr symbols

Use the same `custom` host layout as Kyriel. FuHual's firmware translates its AltGr positions to the existing Kyriel key combinations; no separate host layout is required. AltGr+Q types `ā` (hold Shift for `Ā`), and AltGr+arrow types the corresponding arrow character. Plain and Shift+arrow still navigate; Fn+arrow still sends Home, End, Page Up, or Page Down.

AltGr+D/C types `[` and `]`; AltGr+F/V types `{` and `}`. AltGr+G/B types `⇐` and `⇒`, AltGr+T types `⇔`, and AltGr+M types `∨`. AltGr+S still types `ß`. Shift+AltGr is only needed for the uppercase AltGr letters.

In the KLE-ng diagrams: base is centered, orange Fn is bottom-left, blue Shift is top-left, purple AltGr is top-right, and uppercase AltGr letters are middle-right. Grey PCB coordinates are bottom-right. Deep blue front legends show the held-Caps keypad bindings.

The KLE-ng display files put the PCB coordinates in the bottom-right legend. For KiCad kbplacer, make a copy with the coordinates back in the top-left legend and the bottom-right legends cleared; kbplacer uses the bottom-right slot for layout options.

## Offline layout previews

To regenerate and open the combined FuHual preview, run `keyboards/fuhual/scripts/preview.sh`. It writes `FuHual Preview.svg` next to the script and opens it with `xdg-open`.

From QMK's root, render either KLE-ng export or both in one image:

    python keyboards/fuhual/scripts/render_layout.py "../FuHual/FuHual LEFT/FuHual LEFT.json" "../FuHual/FuHual RIGHT/FuHual RIGHT.json" -o "keyboards/fuhual/scripts/FuHual Preview.svg"

The renderer reads the keys, geometry, legend positions, sizes, and colors directly from the normalized KLE-ng JSON. It uses Python's standard library for SVG; to get PNG, choose a `.png` output and have `rsvg-convert` (librsvg) on PATH. No website or firmware build is needed. This is a KLE-ng-style renderer for plain-text legends, not a full clone of the web editor's rich-text renderer.
