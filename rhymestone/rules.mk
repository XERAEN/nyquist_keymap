# RGB Matrix is off by default for this board, so turn it on here to match
# the Levinson; the colour is fixed in keyboard_post_init_user() in keymap.c.
# Set RGB_MATRIX_ENABLE = no to turn the lighting off entirely (and remove
# keyboard_post_init_user() from keymap.c).
RGB_MATRIX_ENABLE = yes
RGBLIGHT_ENABLE = no

# Bootmagic is also off by default for this board. The Levinson has it on.
BOOTMAGIC_ENABLE = yes

CAPS_WORD_ENABLE = yes
MOUSEKEY_ENABLE = no

# The Pro Micro has 28 KB of flash. Link-time optimisation keeps the
# firmware well inside it.
LTO_ENABLE = yes
