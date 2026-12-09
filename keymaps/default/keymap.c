// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "transactions.h"

enum layers { BASE, FN };
enum custom_keycodes { FH_GLOW = SAFE_RANGE, FH_CAPS };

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
        FH_CAPS, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,           KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,           KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT, KC_UP,
        SH_MON,  KC_LCTL, KC_LGUI, KC_LALT, MO(FN),  KC_SPC,         KC_SPC,  KC_BSPC, KC_RALT, KC_RGUI, KC_LEFT, KC_DOWN, KC_RGHT,
                                                   KC_MPLY,        KC_MUTE
    ),
    [FN] = LAYOUT(
        _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,          KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,
        _______, _______, _______, _______, _______, KC_F17,        MS_BTN1, MS_BTN2, MS_UP,   MS_WHLU, MS_WHLD, KC_MFFD, KC_INS,
        _______, _______, _______, _______, _______, KC_F16,        _______, MS_LEFT, MS_DOWN, MS_RGHT, _______, KC_MPLY,
        _______, KC_NUBS, KC_BSLS, S(KC_BSLS), S(KC_NUBS), KC_F24,   _______, RM_VALD, RM_VALU, FH_GLOW, RM_TOGG, KC_MNXT, KC_PGUP,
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

// Kyriel's palette, with value always limited by FuHual's RGB setting.
enum indicator_color { IND_OFF, IND_GOLD, IND_VERMILION, IND_TANGERINE, IND_WHITE, IND_RED, IND_BLUE, IND_CAPS, IND_COUNT };

static enum indicator_color fn_indicator_color(uint16_t keycode) {
    switch (keycode) {
        case KC_NO:
        case KC_TRNS:
            return IND_OFF;
        case KC_F16:
        case KC_F17:
        case KC_F24:
        case RM_TOGG:
        case RM_VALD:
        case RM_VALU:
        case FH_GLOW:
            return IND_RED;
        case KC_MFFD:
        case KC_MPLY:
        case KC_MNXT:
            return IND_TANGERINE;
        case KC_INS:
        case KC_DEL:
        case KC_HOME:
        case KC_END:
        case KC_PGUP:
        case KC_PGDN:
        case MS_UP:
        case MS_LEFT:
        case MS_DOWN:
        case MS_RGHT:
        case MS_BTN1:
        case MS_BTN2:
        case MS_WHLU:
        case MS_WHLD:
            return IND_WHITE;
        case KC_NUBS:
        case KC_BSLS:
        case S(KC_BSLS):
        case S(KC_NUBS):
            return IND_VERMILION;
        default:
            return IND_GOLD;
    }
}

static bool symbol_indicator_key(uint16_t keycode) {
    // FuHual's distinct AltGr legends, including the native Kyriel chords.
    switch (keycode) {
        case KC_2 ... KC_0:
        case KC_Q:
        case KC_U:
        case KC_O:
        case KC_A:
        case KC_S:
        case KC_D:
        case KC_F:
        case KC_G:
        case KC_X:
        case KC_C:
        case KC_V:
        case KC_B:
        case KC_N:
        case KC_M:
        case KC_T:
        case KC_GRV:
        case KC_EQL:
        case KC_MINS:
        case KC_QUOT:
        case KC_COMM:
        case KC_DOT:
        case KC_RGHT ... KC_UP:
            return true;
        default:
            return false;
    }
}

static bool symbol_indicator_capital(uint16_t code) {
    return code == KC_Q || code == KC_A || code == KC_O || code == KC_U;
}

enum indicator_state { STATE_MIRROR = 1 << 0, STATE_NO_UNDERGLOW = 1 << 1, STATE_KEYPAD = 1 << 2, STATE_CAPS_LOCK = 1 << 3 };
static uint8_t remote_indicators;
static bool    underglow_off;

static bool     caps_held;
static bool     caps_interrupted;
static uint16_t caps_timer;

static uint8_t keypad_keycode(uint16_t keycode) {
    switch (keycode) {
        case KC_1 ... KC_0:
            return KC_P1 + (keycode - KC_1);
        case KC_SLSH:
            return KC_PSLS;
        case KC_MINS:
            return KC_PMNS;
        case KC_EQL:
            return KC_PEQL;
        case KC_DOT:
            return KC_PDOT;
        case KC_ENT:
            return KC_PENT;
        case KC_GRV:
            return KC_PPLS;
        case KC_QUOT:
            return KC_PAST;
        case KC_BSPC:
            return KC_NUM;
        default:
            return KC_NO;
    }
}

// Latch each translated key until its own release, even if Caps comes up first.
static bool process_caps_keypad(uint16_t keycode, keyrecord_t *record) {
    static uint8_t held_keypad[MATRIX_ROWS][MATRIX_COLS];
    const bool     pressed = record->event.pressed;
    if (keycode == FH_CAPS) {
        if (pressed) {
            caps_held        = true;
            caps_interrupted = false;
            caps_timer       = timer_read();
        } else {
            caps_held = false;
            if (!caps_interrupted && timer_elapsed(caps_timer) < TAPPING_TERM) {
                tap_code(KC_CAPS);
            }
        }
        return false;
    }

    if (caps_held && pressed) {
        caps_interrupted = true;
    }
    if (record->event.key.row >= MATRIX_ROWS || record->event.key.col >= MATRIX_COLS) {
        return true;
    }
    uint8_t *held = &held_keypad[record->event.key.row][record->event.key.col];
    if (!pressed && *held) {
        unregister_code(*held);
        *held = KC_NO;
        return false;
    }
    if (pressed && caps_held && !layer_state_is(FN) && (*held = keypad_keycode(keycode)) != KC_NO) {
        register_code(*held);
        return false;
    }
    return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!process_caps_keypad(keycode, record)) {
        return false;
    }
    if (keycode == FH_GLOW) {
        if (record->event.pressed) {
            underglow_off = !underglow_off;
        }
        return false;
    }
    return true;
}

static uint8_t indicator_state(void) {
    return (is_swap_hands_on() ? STATE_MIRROR : 0) | (underglow_off ? STATE_NO_UNDERGLOW : 0) | (caps_held ? STATE_KEYPAD : 0) | (host_keyboard_led_state().caps_lock ? STATE_CAPS_LOCK : 0);
}

static void indicator_sync_handler(uint8_t in_size, const void *in_data, uint8_t out_size, void *out_data) {
    (void)out_size;
    (void)out_data;
    if (in_size == sizeof(remote_indicators)) {
        remote_indicators = *(const uint8_t *)in_data;
    }
}

void keyboard_post_init_user(void) {
    transaction_register_rpc(FUHUAL_INDICATOR_SYNC, indicator_sync_handler);
}

void housekeeping_task_user(void) {
    if (!is_keyboard_master()) {
        return;
    }
    static uint32_t last_attempt, last_success;
    static uint8_t  last_sent;
    const uint8_t   indicators = indicator_state();
    // Retry promptly after a change, and refresh after a split reconnect.
    if (timer_elapsed32(last_attempt) >= 20 && (indicators != last_sent || timer_elapsed32(last_success) >= 500)) {
        last_attempt = timer_read32();
        if (transaction_rpc_send(FUHUAL_INDICATOR_SYNC, sizeof(indicators), &indicators)) {
            last_sent    = indicators;
            last_success = last_attempt;
        }
    }
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    const uint8_t value = rgb_matrix_get_val();
    // clang-format off
    const RGB palette[IND_COUNT] = {
        [IND_OFF]       = {0, 0, 0},
        [IND_GOLD]      = hsv_to_rgb((HSV){34, 221, value}),
        [IND_VERMILION] = hsv_to_rgb((HSV){3, 182, value}),
        [IND_TANGERINE] = hsv_to_rgb((HSV){15, 144, value}),
        [IND_WHITE]     = hsv_to_rgb((HSV){202, 4, value}),
        [IND_RED]       = hsv_to_rgb((HSV){2, 215, value}),
        [IND_BLUE]      = hsv_to_rgb((HSV){166, 255, value}),
        [IND_CAPS]      = hsv_to_rgb((HSV){22, 108, value}),
    };
    // clang-format on
    const RGB     gold    = hsv_to_rgb((HSV){34, 221, value / 2});
    const uint8_t mods    = get_mods();
    const bool    fn      = layer_state_is(FN);
    const bool    symbols = (mods & MOD_BIT(KC_RALT)) && !(mods & (MOD_MASK_CTRL | MOD_MASK_GUI | MOD_BIT(KC_LALT)));
    const uint8_t state   = is_keyboard_master() ? indicator_state() : remote_indicators;
    const bool    mirror  = state & STATE_MIRROR;
    const bool    keypad  = (state & STATE_KEYPAD) && !fn;
    const RGB     tint    = hsv_to_rgb((HSV){15, 144, value / 3});
    const RGB     glow    = state & STATE_NO_UNDERGLOW ? palette[IND_OFF] : gold;
    for (uint8_t i = led_min; i < led_max; ++i) {
        if (g_led_config.flags[i] & LED_FLAG_UNDERGLOW) {
            rgb_matrix_set_color(i, glow.r, glow.g, glow.b);
        }
    }
    if (fn || symbols || mirror || keypad || (state & STATE_CAPS_LOCK)) {
        for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
            for (uint8_t col = 0; col < MATRIX_COLS; ++col) {
                const uint8_t led = g_led_config.matrix_co[row][col];
                if (led < led_min || led >= led_max) {
                    continue;
                }
                keypos_t pos = {.col = col, .row = row};
                if (mirror) {
                    memcpy_P(&pos, &hand_swap_config[row][col], sizeof(pos));
                }
                const bool           swapped = pos.row != row || pos.col != col;
                const uint16_t       base    = keymap_key_to_keycode(BASE, pos);
                enum indicator_color color   = IND_OFF;
                if (base == FH_CAPS && (state & STATE_CAPS_LOCK)) {
                    color = IND_CAPS;
                } else if (fn) {
                    color = fn_indicator_color(keymap_key_to_keycode(FN, pos));
                } else if (keypad && keypad_keycode(base) != KC_NO) {
                    color = IND_BLUE;
                } else if (symbols && symbol_indicator_key(base)) {
                    color = (mods & MOD_MASK_SHIFT) && symbol_indicator_capital(base) ? IND_TANGERINE : IND_VERMILION;
                }
                if (mirror && swapped && color == IND_OFF) {
                    rgb_matrix_set_color(led, tint.r, tint.g, tint.b);
                } else if (color != IND_OFF || fn || symbols) {
                    const RGB rgb = palette[color];
                    rgb_matrix_set_color(led, rgb.r, rgb.g, rgb.b);
                }
            }
        }
    }
    return false;
}
