// SPDX-License-Identifier: GPL-2.0-or-later
RGB_MATRIX_EFFECT(FUHUAL_FIRE)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS
// Kyriel's reactive splash decay, with gold fading toward red at the edges.
static HSV fuhual_fire_math(HSV hsv, int16_t dx, int16_t dy, uint8_t dist, uint16_t tick) {
    uint16_t effect = tick + dist * 5;
    if (effect > 255) effect = 255;

    hsv.h = 34 - scale8(effect, 32);
    hsv.s = 221;
    hsv.v = qadd8(hsv.v, 255 - effect);
    return hsv;
}

static bool FUHUAL_FIRE(effect_params_t *params) {
    return effect_runner_reactive_splash(0, params, &fuhual_fire_math);
}
#endif
