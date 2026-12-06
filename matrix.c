// SPDX-License-Identifier: GPL-2.0-or-later
#include "gpio.h"
#include "keyboard.h"
#include "matrix.h"

static const pin_t  row_pins[]       = MATRIX_ROW_PINS;
static const pin_t  left_col_pins[]  = MATRIX_COL_PINS;
static const pin_t  right_col_pins[] = MATRIX_COL_PINS_RIGHT;
static const pin_t *col_pins;

void matrix_init_custom(void) {
    col_pins = is_keyboard_left() ? left_col_pins : right_col_pins;
    for (uint8_t col = 0; col < MATRIX_COLS; ++col) {
        if (col_pins[col] != NO_PIN) {
            gpio_set_pin_input_high(col_pins[col]);
        }
    }
    for (uint8_t row = 0; row < MATRIX_ROWS_PER_HAND - 1; ++row) {
        gpio_set_pin_input_high(row_pins[row]);
    }
    gpio_set_pin_input_high(ENCODER_SWITCH_PIN);
}

bool matrix_scan_custom(matrix_row_t current_matrix[]) {
    bool changed = false;
    for (uint8_t row = 0; row < MATRIX_ROWS_PER_HAND - 1; ++row) {
        matrix_row_t state = 0;
        gpio_write_pin_low(row_pins[row]);
        gpio_set_pin_output(row_pins[row]);
        matrix_output_select_delay();
        for (uint8_t col = 0; col < MATRIX_COLS; ++col) {
            if (col_pins[col] != NO_PIN && !gpio_read_pin(col_pins[col])) {
                state |= MATRIX_ROW_SHIFTER << col;
            }
        }
        gpio_set_pin_input_high(row_pins[row]);
        matrix_output_unselect_delay(row, state != 0);
        changed |= current_matrix[row] != state;
        current_matrix[row] = state;
    }

    // The active-low encoder push is not wired to a row or column.
    const uint8_t encoder_row = MATRIX_ROWS_PER_HAND - 1;
    matrix_row_t  state       = gpio_read_pin(ENCODER_SWITCH_PIN) ? 0 : MATRIX_ROW_SHIFTER;
    changed |= current_matrix[encoder_row] != state;
    current_matrix[encoder_row] = state;
    return changed;
}
