#pragma once

// The Rhymestone supports both RGBLIGHT and RGB Matrix. This keymap uses
// RGB Matrix (turned on in rules.mk) so the lighting code matches the
// Levinson: solid purple, set in keymap.c (keyboard_post_init_user).
// Each half drives its own 20 LEDs.
#define RGB_MATRIX_SPLIT { 20, 20 }

/* Select hand configuration */
// #define MASTER_RIGHT
// #define EE_HANDS

// Bootmagic (hold a key while plugging in to enter the bootloader):
// the left half uses its top-left corner key (the default, row 0 column 0).
// Use the right half's top-right corner key for that half, mirroring it.
// This only applies when the firmware knows the half is the right one
// (MASTER_RIGHT or EE_HANDS above). Without either, the half that has the
// USB cable is treated as the left half, and its outer top corner key
// already works.
#define BOOTMAGIC_ROW_RIGHT 4
#define BOOTMAGIC_COLUMN_RIGHT 0
