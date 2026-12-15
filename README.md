# Nyquist, Levinson and Rhymestone keymaps

Personal [QMK](https://qmk.fm) keymaps and config for three split
ortholinear keyboards: the Keebio Nyquist and Levinson, and the marksard
Rhymestone. All use the same layout idea: QWERTY with home-row modifiers and
layers on the thumb keys.

| Directory     | Keyboard                                            | Size | QMK target                 | Firmware |
|---------------|-----------------------------------------------------|------|----------------------------|----------|
| `nyquist/`    | Nyquist Rev 3.5                                     | 5x12 | `keebio/nyquist/rev3`      | `.hex`   |
| `levinson/`   | Nyquist/Levinson Rev. 5 PCB, bottom row snapped off | 4x12 | `keebio/nyquist/rev5`      | `.uf2`   |
| `rhymestone/` | marksard Rhymestone with Pro Micro controllers      | 4x10 | `marksard/rhymestone/rev1` | `.hex`   |

QMK has no `keebio/levinson/rev5`. The "Levinson Rev 5" is the Nyquist Rev. 5
PCB with one row removed, so it builds as `keebio/nyquist/rev5` with the
`LAYOUT_ortho_4x12` layout.

Each directory holds a complete QMK keymap: `keymap.c`, `config.h` and
`rules.mk`.

## Building

These steps assume QMK is cloned at `~/dev/qmk_firmware` and this repo at
`~/dev/qmk_keymaps`.

Link each directory into the QMK tree once. The two Keebio boards both live
under `keebio/nyquist`, so their keymaps need different names:

```sh
cd ~/dev/qmk_firmware/keyboards/keebio/nyquist/keymaps
ln -s ~/dev/qmk_keymaps/nyquist nyquist
ln -s ~/dev/qmk_keymaps/levinson levinson

cd ~/dev/qmk_firmware/keyboards/marksard/rhymestone/keymaps
ln -s ~/dev/qmk_keymaps/rhymestone rhymestone
```

Then compile from the QMK directory:

```sh
cd ~/dev/qmk_firmware
qmk compile -kb keebio/nyquist/rev3 -km nyquist     # Nyquist
qmk compile -kb keebio/nyquist/rev5 -km levinson    # Levinson
qmk compile -kb marksard/rhymestone/rev1 -km rhymestone    # Rhymestone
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

**Rhymestone:** any of these works. `qmk flash` then picks up the Pro Micro
by itself.

- Hold Ent/Ly (right thumb) and press the top-right corner key (`P`).
- Hold the outer top corner key of a half while plugging the USB cable into
  that half: `Q` on the left half, `P` on the right half.
- Press the reset button on the PCB.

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

## How the Rhymestone differs from the Levinson

The Rhymestone keymap is the Levinson keymap without its two outer columns.
Apart from the last two keys of the bottom row and the reset key (both
described below), every remaining key is in the same place on every layer.
The removed columns held these keys, which are reached another way:

| Removed key                    | Use instead                                      |
|--------------------------------|--------------------------------------------------|
| Tab (hold for Numbers)         | Tb/Nav (left thumb); hold BS/Num for Numbers     |
| Nav                            | Hold Tb/Nav (left thumb)                         |
| Left Shift, Right Shift        | Home-row Shift on `F` and `J`                    |
| `\`                            | Symbols layer, on `,`                            |
| `'` and `"`                    | Symbols layer, on `K` and `J`                    |
| GACS, bottom-left corner       | GACS, second key from the right, bottom row      |
| CAGS, bottom-right corner      | CAGS, new bottom-right corner                    |

Other differences:

- The bottom row ends in GACS, CAGS, as on the Levinson, so either base
  layer can be picked without holding Ent/Ly. This moves GACS one key to the
  right and replaces the right GUI key; GUI is still on the home row. The
  Numbers layer keeps `.` and Enter on those two keys.
- The reset key (`QK_BOOT`) on the Layers layer moved from the removed
  top-right key to the new top-right corner key (`P`).
- The firmware is a `.hex` file for the Pro Micro, not a `.uf2`.
- The board has no pin that tells the halves apart. Plug the USB cable into
  the left half, or uncomment `MASTER_RIGHT` in `rhymestone/config.h` to use
  the right half.
- RGB Matrix and Bootmagic are off by default on this board.
  `rhymestone/rules.mk` turns both on to match the Levinson.

## Notes

- `nyquist/keymap.c` does not compile against current QMK. Its mouse keys
  use the old `KC_MS_*` names, which QMK has removed. They need renaming to
  the `MS_*` names (`MS_UP`, `MS_BTN1`, `MS_WHLU` and so on).
- The `XPW` key on the Symbols layer types a fixed string. The value in this
  repo is a placeholder; do not commit a real password.
