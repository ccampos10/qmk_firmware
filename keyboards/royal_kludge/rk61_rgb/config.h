/* Copyright (C) 2023 Benjamín Ausensi <bausensi@protonmail.com>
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

/* RGB matrix configuration can't be fully expressed in JSON as of now */
#define SN32F2XX_RGB_MATRIX_ROW_PINS { \
    /* Fila 1 (R G B) */ C5, C6, C4, \
    /* Fila 2 (R G B) */ C8, C9, C7, \
    /* Fila 3 (R G B) */ C11, C12, C10, \
    /* Fila 4 (R G B) */ C14, B13, C13, \
    /* Fila 5 (R G B) */ B15, B14, D3 \
}
// #define SN32F2XX_RGB_MATRIX_COL_PINS {A8,  A9,  A10,  A11, A12, A13,  A14,  A15,  B0, B1, B2, B3, B4, B5}



#define RGB_MATRIX_SLEEP
// #define RGB_MATRIX_HUE_STEP 8
#define RGB_MATRIX_VAL_STEP 32
#define RGB_MATRIX_SPD_STEP 16

/* Configure the effects:                                              */
#define RGB_MATRIX_TYPING_HEATMAP_DECREASE_DELAY_MS 50