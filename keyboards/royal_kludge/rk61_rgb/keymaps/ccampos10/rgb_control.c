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
#include QMK_KEYBOARD_H
#include "keys.h"

#define CAPS_LOCK_LED   28
#define NUM_LOCK_LED    32

/* Leds index
* ┌───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───────┐
* │ 0 │ 1 │ 2 │ 3 │ 4 │ 5 │ 6 │ 7 │ 8 │ 9 │10 │11 │12 │  13   │
* ├───┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─────┤
* │ 14  │15 │16 │17 │18 │19 │20 │21 │22 │23 │24 │25 │26 │ 27  │
* ├─────┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴─────┤
* │  28  │29 │30 │31 │32 │33 │34 │35 │36 │37 │38 │39 │   40   │
* ├──────┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴────────┤
* │   41   │42 │43 │44 │45 │46 │47 │48 │49 │50 │51 │    52    │
* ├────┬───┴┬──┴─┬─┴───┴───┴───┴───┴───┴──┬┴───┴───┴┬────┬────┤
* │ 53 │ 54 │ 55 │           56           │ 57 │ 58 │ 59 │ 60 │
* └────┴────┴────┴────────────────────────┴────┴────┴────┴────┘
*/

bool rgb_matrix_indicators_user(void) {
    if (host_keyboard_led_state().caps_lock) {
        sn32f2xx_set_color(CAPS_LOCK_LED, 255, 255, 255);
    }
    if (IS_LAYER_ON(FN)) {
        if (host_keyboard_led_state().num_lock) {
            sn32f2xx_set_color(NUM_LOCK_LED, 255, 255, 255);
        }
        if (rgb_matrix_get_hsv().v == 0) {
            rgb_t rgb_color = hsv_to_rgb((hsv_t){rgb_matrix_get_hsv().h, 255, 255});

            // keypad indicators
            sn32f2xx_set_color(15, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(16, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(17, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(29, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(30, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(31, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(42, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(43, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(44, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(45, rgb_color.r, rgb_color.g, rgb_color.b);

            // functionality keys indicators
            sn32f2xx_set_color(20, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(21, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(22, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(34, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(35, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(36, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(47, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(48, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(49, rgb_color.r, rgb_color.g, rgb_color.b);

            // rgbs indicators
            sn32f2xx_set_color(24, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(25, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(26, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(27, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(38, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(39, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(50, rgb_color.r, rgb_color.g, rgb_color.b);
        }
    }
    else if (IS_LAYER_ON(FO)) {
        sn32f2xx_set_color_all(0, 0, 0);
        rgb_t rgb_color = hsv_to_rgb((hsv_t){rgb_matrix_get_hsv().h, 255, 255});

        // Smart light keys
        sn32f2xx_set_color(15, rgb_color.r, rgb_color.g, rgb_color.b);
        sn32f2xx_set_color(16, rgb_color.r, rgb_color.g, rgb_color.b);
        sn32f2xx_set_color(17, rgb_color.r, rgb_color.g, rgb_color.b);
        sn32f2xx_set_color(29, rgb_color.r, rgb_color.g, rgb_color.b);
        sn32f2xx_set_color(30, rgb_color.r, rgb_color.g, rgb_color.b);
        sn32f2xx_set_color(31, rgb_color.r, rgb_color.g, rgb_color.b);
        sn32f2xx_set_color(42, rgb_color.r, rgb_color.g, rgb_color.b);
        sn32f2xx_set_color(43, rgb_color.r, rgb_color.g, rgb_color.b);
        sn32f2xx_set_color(44, rgb_color.r, rgb_color.g, rgb_color.b);

        // System control keys
        sn32f2xx_set_color(1, rgb_color.r, rgb_color.g, rgb_color.b);
        sn32f2xx_set_color(2, rgb_color.r, rgb_color.g, rgb_color.b);
        sn32f2xx_set_color(4, rgb_color.r, rgb_color.g, rgb_color.b);
        sn32f2xx_set_color(5, rgb_color.r, rgb_color.g, rgb_color.b);
        sn32f2xx_set_color(6, rgb_color.r, rgb_color.g, rgb_color.b);
    }
    else if (IS_LAYER_ON(FK)) {
        sn32f2xx_set_color(1, 255, 255, 255);
        sn32f2xx_set_color(2, 255, 255, 255);
        sn32f2xx_set_color(3, 255, 255, 255);
        sn32f2xx_set_color(4, 255, 255, 255);
        sn32f2xx_set_color(5, 255, 255, 255);
        sn32f2xx_set_color(6, 255, 255, 255);
        sn32f2xx_set_color(7, 255, 255, 255);
        sn32f2xx_set_color(8, 255, 255, 255);
        sn32f2xx_set_color(9, 255, 255, 255);
        sn32f2xx_set_color(10, 255, 255, 255);
        sn32f2xx_set_color(11, 255, 255, 255);
        sn32f2xx_set_color(12, 255, 255, 255);
    }

    // return rgb_matrix_check_finished_leds(led_max);
    return true;
}
