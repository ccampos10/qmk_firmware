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

typedef union {
  uint32_t raw;
  struct {
    uint8_t rgb_brightness_cache :8; // to store brightness when toggling off RGB
    uint8_t h_saved :8; // Save h value of HSV
  };
} user_config_t;

extern user_config_t user_config;

void eeconfig_init_user(void);
void keyboard_post_init_user(void);
