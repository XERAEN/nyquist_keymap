#pragma once

// The Nyquist Rev 3.5 config only sets RGBLIGHT options. This board
// (keebio/nyquist/rev5) has per-key RGB Matrix LEDs instead of RGBLIGHT,
// so none of those apply here. The lighting is set to solid purple in
// keymap.c (keyboard_post_init_user).

/* Select hand configuration */
// #define MASTER_RIGHT
// #define EE_HANDS

// Bootmagic (hold a key while plugging in to enter the bootloader):
// the board's right-half key sits on the bottom PCB row, which is snapped
// off on a Levinson. Use the right half's top-right corner key instead,
// mirroring the left half's top-left key.
#undef BOOTMAGIC_ROW_RIGHT
#undef BOOTMAGIC_COLUMN_RIGHT
#define BOOTMAGIC_ROW_RIGHT 5
#define BOOTMAGIC_COLUMN_RIGHT 5
