// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

enum layers { BASE, FN };

// Translate FuHual's symbol positions to the HID chords used by Kyriel.
#define ALTGR_OVERRIDE(name, key, output, suppressed)                                             \
    static const key_override_t name = {                                                          \
        .trigger           = (key),                                                               \
        .trigger_mods      = MOD_BIT(KC_RALT),                                                    \
        .replacement       = (output),                                                            \
        .suppressed_mods   = (suppressed),                                                        \
        .negative_mod_mask = MOD_MASK_CTRL | MOD_MASK_GUI | MOD_BIT(KC_LALT),                     \
        .layers            = 1 << BASE,                                                           \
        .options           = ko_option_activation_trigger_down | ko_option_no_reregister_trigger, \
    }

ALTGR_OVERRIDE(macron_q, KC_Q, KC_C, 0);
ALTGR_OVERRIDE(square_open, KC_D, KC_LBRC, MOD_BIT(KC_RALT) | MOD_MASK_SHIFT);
ALTGR_OVERRIDE(square_close, KC_C, KC_RBRC, MOD_BIT(KC_RALT) | MOD_MASK_SHIFT);
ALTGR_OVERRIDE(brace_open, KC_F, S(KC_LBRC), MOD_BIT(KC_RALT) | MOD_MASK_SHIFT);
ALTGR_OVERRIDE(brace_close, KC_V, S(KC_RBRC), MOD_BIT(KC_RALT) | MOD_MASK_SHIFT);
ALTGR_OVERRIDE(double_left, KC_G, KC_LBRC, 0);
ALTGR_OVERRIDE(double_right, KC_B, KC_RBRC, 0);
ALTGR_OVERRIDE(double_both, KC_T, KC_SLSH, 0);
ALTGR_OVERRIDE(logical_or, KC_M, KC_BSLS, 0);
ALTGR_OVERRIDE(text_left, KC_LEFT, KC_J, 0);
ALTGR_OVERRIDE(text_down, KC_DOWN, KC_K, 0);
ALTGR_OVERRIDE(text_up, KC_UP, KC_L, 0);
ALTGR_OVERRIDE(text_right, KC_RGHT, KC_SCLN, 0);

// Suppress the old aliases so the relocated symbols only have one binding.
ALTGR_OVERRIDE(slash_plain, KC_SLSH, KC_SLSH, MOD_BIT(KC_RALT));
ALTGR_OVERRIDE(semicolon_plain, KC_SCLN, KC_SCLN, MOD_BIT(KC_RALT));
ALTGR_OVERRIDE(enter_alias_off, KC_1, KC_1, MOD_BIT(KC_RALT));

const key_override_t *key_overrides[] = {
    &macron_q, &square_open, &square_close, &brace_open, &brace_close, &double_left, &double_right, &double_both, &logical_or, &text_left, &text_down, &text_up, &text_right, &slash_plain, &semicolon_plain, &enter_alias_off,
};

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [BASE] = LAYOUT(
        KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,           KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_GRV,  KC_EQL,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,           KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_MINS, KC_ENT,
        KC_CAPS, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,           KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,           KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT, KC_UP,
        SH_MON,  KC_LCTL, KC_LGUI, KC_LALT, MO(FN),  KC_SPC,         KC_SPC,  KC_BSPC, KC_RALT, KC_RGUI, KC_LEFT, KC_DOWN, KC_RGHT,
                                                   KC_MPLY,        KC_MUTE
    ),
    [FN] = LAYOUT(
        _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,          KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,
        _______, _______, _______, _______, _______, _______,       _______, _______, _______, _______, _______, KC_F17,  KC_INS,
        _______, _______, _______, _______, _______, _______,       KC_NUBS, KC_BSLS, S(KC_BSLS), S(KC_NUBS), _______, KC_F16,
        _______, _______, _______, _______, _______, _______,       _______, _______, _______, _______, _______, KC_F24,  KC_PGUP,
        _______, _______, _______, _______, _______, _______,       _______, KC_DEL,  _______, _______, KC_HOME, KC_PGDN, KC_END,
                                                   RM_TOGG,        _______
    )
};

const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [BASE] = {ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [FN]   = {ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(KC_TRNS, KC_TRNS)}
};

// Mirror the first four rows from the split outward. Extra keys stay put.
// QMK's swap-hands table stores {col, row}, unlike the JSON layout.
const keypos_t PROGMEM hand_swap_config[MATRIX_ROWS][MATRIX_COLS] = {
    {{0, 6},  {1, 6},  {2, 6},  {3, 6},  {4, 6},  {5, 6},  {6, 0}},
    {{0, 7},  {1, 7},  {2, 7},  {3, 7},  {4, 7},  {5, 7},  {6, 1}},
    {{0, 8},  {1, 8},  {2, 8},  {3, 8},  {4, 8},  {5, 8},  {6, 2}},
    {{0, 9},  {1, 9},  {2, 9},  {3, 9},  {4, 9},  {5, 9},  {6, 3}},
    {{0, 4},  {1, 4},  {2, 4},  {3, 4},  {4, 4},  {5, 4},  {6, 4}},
    {{0, 5},  {1, 5},  {2, 5},  {3, 5},  {4, 5},  {5, 5},  {6, 5}},
    {{0, 0},  {1, 0},  {2, 0},  {3, 0},  {4, 0},  {5, 0},  {6, 6}},
    {{0, 1},  {1, 1},  {2, 1},  {3, 1},  {4, 1},  {5, 1},  {6, 7}},
    {{0, 2},  {1, 2},  {2, 2},  {3, 2},  {4, 2},  {5, 2},  {6, 8}},
    {{0, 3},  {1, 3},  {2, 3},  {3, 3},  {4, 3},  {5, 3},  {6, 9}},
    {{0, 10}, {1, 10}, {2, 10}, {3, 10}, {4, 10}, {5, 10}, {6, 10}},
    {{0, 11}, {1, 11}, {2, 11}, {3, 11}, {4, 11}, {5, 11}, {6, 11}}
};

const uint8_t PROGMEM encoder_hand_swap_config[NUM_ENCODERS] = {0, 1};
// clang-format on

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    // Kyriel's gold underglow, dimmed independently of the typing effect.
    const RGB gold = hsv_to_rgb((HSV){34, 221, rgb_matrix_get_val() / 2});
    for (uint8_t i = led_min; i < led_max; ++i) {
        if (g_led_config.flags[i] & LED_FLAG_UNDERGLOW) {
            rgb_matrix_set_color(i, gold.r, gold.g, gold.b);
        }
    }
    return false;
}
