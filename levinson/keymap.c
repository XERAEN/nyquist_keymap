#include QMK_KEYBOARD_H

// Levinson port of the Nyquist keymap in ../nyquist.
// Board: Keebio Nyquist/Levinson Rev. 5 with the bottom PCB row snapped off.
// Build target: keebio/nyquist/rev5 (there is no keebio/levinson/rev5 in QMK).
// Based on the Nyquist keymap, minus its top (number) row, the mouse keys
// and the Gaming layer.


// Each layer gets a name for readability, which is then used in the keymap matrix below.
// The underscores don't mean anything - you can have a layer called STUFF or any other name.
// Layer names don't all need to be of the same length, obviously, and you can also skip them
// entirely and just use numbers.
enum layer_names {
    _CAGS,
    _GACS,
    _SYMBOLS,
    _NUMBERS,
    _NAV,
    _LAYERS,
    _FUNCTION  // must stay above _LAYERS: the FuncOS one-shot key lives on _LAYERS
};

enum custom_keycodes {
  XPW = SAFE_RANGE,
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/* CAGS Base Layer
 *   -uses CAGS for home row modifiers
 * ,-----------------------------------------------------------------------------------.
 * | TAB  |   Q  |   W  |   E  |   R  |   T  |   Y  |   U  |   I  |   O  |   P  |  \   |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * | NAV  |   A  |   S  |   D  |   F  |   G  |   H  |   J  |   K  |   L  |   ;  |  '"  |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |LSHIFT|   Z  |   X  |   C  |   V  |   B  |   N  |   M  |   ,  |   .  |   /  |RSHIFT|
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | GACS | Func | ENTER|Sp/Fnc|Tb/Nav|BS/Num|Sp/Sym|Ent/Ly|CapWrd|  GUI | GACS | CAGS |
 * `-----------------------------------------------------------------------------------'
 */
[_CAGS] = LAYOUT_ortho_4x12(
  LT(_NUMBERS,KC_TAB), KC_Q,          KC_W,        KC_E,                 KC_R,             KC_T,                  KC_Y,                 KC_U,                KC_I,         KC_O,         KC_P,            KC_BACKSLASH,
  MO(_NAV),            CTL_T(KC_A),   ALT_T(KC_S), GUI_T(KC_D),          SFT_T(KC_F),      KC_G,                  KC_H,                 RSFT_T(KC_J),        RGUI_T(KC_K), RALT_T(KC_L), RCTL_T(KC_SCLN), KC_QUOTE,
  KC_LSFT,             KC_Z,          KC_X,        KC_C,                 KC_V,             KC_B,                  KC_N,                 KC_M,                KC_COMM,      KC_DOT,       KC_SLSH,         KC_RSFT,
  TO(_GACS),           MO(_FUNCTION), KC_ENT,      LT(_FUNCTION,KC_SPC), LT(_NAV, KC_TAB), LT(_NUMBERS, KC_BSPC), LT(_SYMBOLS, KC_SPC), LT(_LAYERS, KC_ENT), CW_TOGG,      KC_RGUI,      TO(_GACS),       TO(_CAGS)
),

/* GACS Base Layer
 *   -uses GACS for home row modifiers
 * ,-----------------------------------------------------------------------------------.
 * | TAB  |   Q  |   W  |   E  |   R  |   T  |   Y  |   U  |   I  |   O  |   P  |  \   |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * | NAV  |   A  |   S  |   D  |   F  |   G  |   H  |   J  |   K  |   L  |   ;  |  '"  |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |LSHIFT|   Z  |   X  |   C  |   V  |   B  |   N  |   M  |   ,  |   .  |   /  |RSHIFT|
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | GACS | Func | ENTER|Sp/Fnc|Tb/Nav|BS/Num|Sp/Sym|Ent/Ly|CapWrd|  GUI | GACS | CAGS |
 * `-----------------------------------------------------------------------------------'
 */

[_GACS] = LAYOUT_ortho_4x12(
  LT(_NUMBERS,KC_TAB), KC_Q,          KC_W,        KC_E,                 KC_R,             KC_T,                  KC_Y,                 KC_U,                KC_I,         KC_O,         KC_P,            KC_BACKSLASH,
  MO(_NAV),            GUI_T(KC_A),   ALT_T(KC_S), CTL_T(KC_D),          SFT_T(KC_F),      KC_G,                  KC_H,                 RSFT_T(KC_J),        RCTL_T(KC_K), RALT_T(KC_L), RGUI_T(KC_SCLN), KC_QUOTE,
  KC_LSFT,             KC_Z,          KC_X,        KC_C,                 KC_V,             KC_B,                  KC_N,                 KC_M,                KC_COMM,      KC_DOT,       KC_SLSH,         KC_RSFT,
  TO(_GACS),           MO(_FUNCTION), KC_ENT,      LT(_FUNCTION,KC_SPC), LT(_NAV, KC_TAB), LT(_NUMBERS, KC_BSPC), LT(_SYMBOLS, KC_SPC), LT(_LAYERS, KC_ENT), CW_TOGG,      KC_RGUI,      TO(_GACS),       TO(_CAGS)
),

/* Symbols
 * ,-----------------------------------------------------------------------------------.
 * |      |  ~   |  #   |   {  |   }  |   *  |   +  |  <   |  >   | ESC  | ESC  |      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |  @   |  $   |   (  |   )  |   -  |   =  |  "   |  '   |  `   |  :   |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |  !   |  ^   |   [  |   ]  |   |  |   %  |  &   |  \   | INS  |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | GACS |      |      |  XPW |  DEL |   _  |   _  |      |      |      | GACS | CAGS |
 * `-----------------------------------------------------------------------------------'
 */
[_SYMBOLS] = LAYOUT_ortho_4x12(
  KC_NO,     KC_TILDE,   KC_HASH,       KC_LEFT_CURLY_BRACE, KC_RIGHT_CURLY_BRACE, KC_ASTERISK,   KC_PLUS,       KC_LEFT_ANGLE_BRACKET, KC_RIGHT_ANGLE_BRACKET, KC_ESC, KC_ESC,    KC_NO,
  KC_NO,     KC_AT,      KC_DOLLAR,     KC_LEFT_PAREN,       KC_RIGHT_PAREN,       KC_MINUS,      KC_EQUAL,      KC_DOUBLE_QUOTE,       KC_QUOTE,               KC_GRV, KC_COLON,  KC_NO,
  KC_NO,     KC_EXCLAIM, KC_CIRCUMFLEX, KC_LEFT_BRACKET,     KC_RIGHT_BRACKET,     KC_PIPE,       KC_PERCENT,    KC_AMPERSAND,          KC_BACKSLASH,           KC_INS, KC_NO,     KC_NO,
  TO(_GACS), KC_NO,      KC_NO,         XPW,                 KC_DEL,               KC_UNDERSCORE, KC_UNDERSCORE, KC_NO,                 KC_NO,                  KC_NO,  TO(_GACS), TO(_CAGS)
),

/* Numbers
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |   7  |   8  |   9  |  +   |      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |   4  |   5  |   6  |  +   |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |   1  |   2  |   3  |  +   | GACS |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | GACS |      |      |      |      |      |   0  |   0  |   0  |   .  |Enter | CAGS |
 * `-----------------------------------------------------------------------------------'
 */
[_NUMBERS] = LAYOUT_ortho_4x12(
  KC_NO,     KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_7, KC_8, KC_9,   KC_PLUS,  KC_NO,
  KC_NO,     KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_4, KC_5, KC_6,   KC_PLUS,  KC_NO,
  KC_NO,     KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_1, KC_2, KC_3,   KC_PLUS,  TO(_GACS),
  TO(_GACS), KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_0,  KC_0, KC_0, KC_DOT, KC_ENTER, TO(_CAGS)
),

/* Nav
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |      |      |      |      |      | Left | Down |  Up  |Right |      |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |      |      |      |      |      |      | Home | PgDn | PgUp | End  |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | GACS |      |      |      |      |      |      |      |      |      | GACS | CAGS |
 * `-----------------------------------------------------------------------------------'
 */

[_NAV] = LAYOUT_ortho_4x12(
  KC_NO,     KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,   KC_NO,   KC_NO,        KC_NO,      KC_NO,     KC_NO,
  KC_NO,     KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_LEFT, KC_DOWN, KC_UP,        KC_RIGHT,   KC_NO,     KC_NO,
  KC_NO,     KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,   KC_HOME, KC_PAGE_DOWN, KC_PAGE_UP, KC_END,    KC_NO,
  TO(_GACS), KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,   KC_NO,   KC_NO,        KC_NO,      TO(_GACS), TO(_CAGS)
),

/* Function
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |  F9  |  F10 |  F11 |  F12 |      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |  F5  |  F6  |  F7  |  F8  |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |  F1  |  F2  |  F3  |  F4  |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | GACS |      |      |      |      |      |      |      |      |      | GACS | CAGS |
 * `-----------------------------------------------------------------------------------'
 */

[_FUNCTION] = LAYOUT_ortho_4x12(
  KC_NO,     KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_F9, KC_F10, KC_F11, KC_F12,    KC_NO,
  KC_NO,     KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_F5, KC_F6,  KC_F7,  KC_F8,     KC_NO,
  KC_NO,     KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_F1, KC_F2,  KC_F3,  KC_F4,     KC_NO,
  TO(_GACS), KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,  KC_NO,  TO(_GACS), TO(_CAGS)
),

/* LAYERS
 * ,-----------------------------------------------------------------------------------.
 * |      |FuncOS|      | GACS | CAGS |      |      |      |      |      |      |Reset |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | GACS |      |      |      |      |      |      |      |      |      | GACS | CAGS |
 * `-----------------------------------------------------------------------------------'
 */

[_LAYERS] = LAYOUT_ortho_4x12(
  KC_NO,     OSL(_FUNCTION), KC_NO, TO(_GACS), TO(_CAGS), KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,     QK_BOOT,
  KC_NO,     KC_NO,          KC_NO, KC_NO,     KC_NO,     KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,     KC_NO,
  KC_NO,     KC_NO,          KC_NO, KC_NO,     KC_NO,     KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,     KC_NO,
  TO(_GACS), KC_NO,          KC_NO, KC_NO,     KC_NO,     KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, TO(_GACS), TO(_CAGS)
)

/* BLANK
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
/*
[_BLANK] = LAYOUT_ortho_4x12(
  KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
  KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
  KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
  KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO
),
*/

};

// Lighting: solid purple, set at every boot so it does not depend on whatever
// RGB settings are already stored on the board. Change HSV_PURPLE to recolour.
void keyboard_post_init_user(void) {
  rgb_matrix_enable_noeeprom();
  rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
  rgb_matrix_sethsv_noeeprom(HSV_PURPLE);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case XPW:
      if (record->event.pressed) {
        SEND_STRING("notactuallyanythingatall");
      }
      break;
  }
  return true;
}
