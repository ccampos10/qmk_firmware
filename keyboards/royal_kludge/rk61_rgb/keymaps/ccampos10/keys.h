/* Copyright 2026 Guillermo Campos <ccampos.pisis10@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#pragma once

#include QMK_KEYBOARD_H
#include "raw_hid.h"

#include "eeprom_config.h"

enum layer_names {
    BASE,
    FN,
    FK,
    FO,
    _NUM_LAYERS // Numero de capas, esto SIEMPRE debe de estar al final
};

enum custom_keycodes {
    RGB_TOH = SAFE_RANGE,
    // Smart light specials keys
    SL_1, // Preset 1
    SL_2, // Preset 2
    SL_3, // Preset 3
    SL_4, // Preset 4
    SL_5, // Preset 5
    SL_6, // Preset 6
    SL_7, // Preset 7
    SL_8, // Preset 8
    SL_9, // Preset 9
};

extern const uint16_t PROGMEM keymaps[_NUM_LAYERS][MATRIX_ROWS][MATRIX_COLS];
