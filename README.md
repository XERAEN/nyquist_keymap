# Keebio Nyquist and Levinson keymaps

Personal [QMK](https://qmk.fm) keymaps and config for two Keebio split
ortholinear keyboards. Both use the same layout idea: QWERTY with home-row
modifiers and layers on the thumb keys.

| Directory   | Keyboard                                              | Size | QMK target            | Firmware |
|-------------|-------------------------------------------------------|------|-----------------------|----------|
| `nyquist/`  | Nyquist Rev 3.5                                       | 5x12 | `keebio/nyquist/rev3` | `.hex`   |
| `levinson/` | Nyquist/Levinson Rev. 5 PCB, bottom row snapped off   | 4x12 | `keebio/nyquist/rev5` | `.uf2`   |

QMK has no `keebio/levinson/rev5`. The "Levinson Rev 5" is the Nyquist Rev. 5
PCB with one row removed, so it builds as `keebio/nyquist/rev5` with the
`LAYOUT_ortho_4x12` layout.

Each directory holds a complete QMK keymap: `keymap.c`, `config.h` and
`rules.mk`.

## Building

These steps assume QMK is cloned at `~/dev/qmk_firmware` and this repo at
`~/dev/nyquist_keymap`.

Link each directory into the QMK tree once. Both boards live under
`keebio/nyquist`, so the two keymaps need different names:

```sh
cd ~/dev/qmk_firmware/keyboards/keebio/nyquist/keymaps
ln -s ~/dev/nyquist_keymap/nyquist nyquist
ln -s ~/dev/nyquist_keymap/levinson levinson
```

Then compile from the QMK directory:

```sh
cd ~/dev/qmk_firmware
qmk compile -kb keebio/nyquist/rev3 -km nyquist     # Nyquist
qmk compile -kb keebio/nyquist/rev5 -km levinson    # Levinson
```

Replace `compile` with `flash` to build and flash in one step. Each half has
its own controller, so flash both halves, one at a time, with the USB cable
plugged into the half being flashed.

## Entering the bootloader

**Nyquist:** press the reset button on the PCB.

**Levinson:** any of these works. The board then shows up as a USB drive
that takes the `.uf2` file.

- Hold Ent/Ly (right thumb) and press the top-right corner key (`\`).
- Hold the top-left key while plugging in the left half, or the top-right
  key while plugging in the right half.
- Double-tap the reset button on the PCB.

## Layers

| Layer    | What it holds                                                    | How to reach it                         |
|----------|------------------------------------------------------------------|-----------------------------------------|
| CAGS     | QWERTY, home-row mods in Ctrl, Alt, GUI, Shift order (default)   | CAGS key, bottom-right corner           |
| GACS     | QWERTY, home-row mods in GUI, Alt, Ctrl, Shift order             | GACS keys, bottom row                   |
| Symbols  | Symbols, Esc, Ins, Del, password macro                           | Hold Sp/Sym (right thumb)               |
| Numbers  | Number pad on the right hand                                     | Hold BS/Num (left thumb) or Tab         |
| Nav      | Arrows, Home, End, Page Up, Page Down                            | Hold Tb/Nav (left thumb) or the Nav key |
| Function | F1 to F12 on the right hand                                      | Hold Sp/Fnc or Func (left thumb)        |
| Layers   | Layer switching, one-shot Function                               | Hold Ent/Ly (right thumb)               |
| Gaming   | Plain QWERTY without home-row mods (Nyquist only)                | Layers layer                            |

The thumb keys are tap-hold: tap for Space, Tab, Backspace or Enter, hold for
the layer. CapWrd on the bottom row toggles Caps Word. The layer diagrams in
each `keymap.c` show every key.

## How the Levinson differs from the Nyquist

- No number row. Digits are on the Numbers layer, Esc is on the Symbols
  layer and Backspace is on the left thumb.
- No mouse keys and no Gaming layer.
- A reset key (`QK_BOOT`) on the Layers layer.
- Lighting is solid purple, set at boot in `keyboard_post_init_user()`.
  The Nyquist has its lighting turned off.
- The layer order puts Function above Layers so the one-shot Function key
  works while Ent/Ly is still held.

## Notes

- `nyquist/keymap.c` does not compile against current QMK. Its mouse keys
  use the old `KC_MS_*` names, which QMK has removed. They need renaming to
  the `MS_*` names (`MS_UP`, `MS_BTN1`, `MS_WHLU` and so on).
- The `XPW` key on the Symbols layer types a fixed string. The value in this
  repo is a placeholder; do not commit a real password.
