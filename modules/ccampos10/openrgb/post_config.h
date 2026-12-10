/* OpenRGB QMK Protocol - Revision D - Community Module
 * Copyright 2020 Kasper
 * Copyright 2021 Neneya
 * Copyright 2025 Christopher Courtney, aka Drashna Jael're  (@drashna) <drashna@live.com>
 * Copyright 2026 Adam Honse <calcprogrammer1@gmail.com>
 * Copyright 2026 Guillermo Campos <ccampos.pisis10@gmail.com>
 *
 * This module was copied from the original repository:
 * https://gitlab.com/OpenRGBDevelopers/QMK-OpenRGB
 *
 * Original commit: 2e27589c74a14e3ff79ffa7adeedab0a591813e3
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
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

// This version of the OpenRGB protocol requires a 64-byte endpoint size
#define RAW_EPSIZE 64

/*
///////////////////////////////////////////////////////////////////////
| Nombre Json formato              | Orden  | Habilitado?| OpenRGB Support |
| -------------------------------- | ------ | ---------- | --------------- |
|"alphas_mods": true,              |  41    |           |                |
|"gradient_up_down": true,         |  42    |           |                |
|"gradient_left_right": true,      |  43    |           |                |
|"breathing": true,                |  44    |           |                |
|"band_sat": true,                 |  45    |           |                |
|"band_val": true,                 |  46    |           |                |
|"band_pinwheel_sat": true,        |  47    |           |                |
|"band_pinwheel_val": true,        |  48    |           |                |
|"band_spiral_sat": true,          |  49    |           |                |
|"band_spiral_val": true,          |  50    |           |                |
|"cycle_all": true,                |  1     |           |                |
|"cycle_left_right": true,         |  2     |           |                |
|"cycle_up_down": true,            |  3     |           |                |
|"rainbow_moving_chevron": true,   |  4     |           |                |
|"cycle_out_in": true,             |  5     |           |                |
|"cycle_out_in_dual": true,        |  6     |           |                |
|"cycle_pinwheel": true,           |  7     |           |                |
|"cycle_spiral": true,             |  8     |           |                |
|"dual_beacon": true,              |  9     |           |                |
|"rainbow_beacon": true,           |  10    |           |                |
|"rainbow_pinwheels": true,        |  11    |           |                |
|"flower_blooming" : true,         |  12    |           |  
|"raindrops": true,                |  13    |           |                |
|"jellybean_raindrops": true,      |  14    |           |                |
|"hue_breathing": true,            |  15    |           |                |
|"hue_pendulum": true,             |  16    |           |                |
|"hue_wave": true,                 |  17    |           |                |
|"pixel_rain": true,               |  18    |           |                |
|"pixel_flow": true,               |  19    |           |                |
|"pixel_fractal": true,            |  20    |           |                |
|"typing_heatmap": true,           |  21    |           |                |
|"digital_rain": true,             |  22    |           |                |
|"solid_reactive_simple": true,    |  23    |           |                |
|"solid_reactive": true,           |  24    |           |                |
|"solid_reactive_wide": true,      |  25    |           |                |
|"solid_reactive_multiwide": true, |  26    |           |                |
|"solid_reactive_cross": true,     |  27    |           |                |
|"solid_reactive_multicross": true,|  28    |           |                |
|"solid_reactive_nexus": true,     |  29    |           |                |
|"solid_reactive_multinexus": true,|  30    |           |                |
|"splash": true,                   |  31    |           |                |
|"multispash": true,               |  32    |           |                |
|"solid_splash": true,             |  33    |           |                |
|"solid_multisplash": true,        |  34    |           |                |
|"starlight": true,                |  36    |           |                 |
|"starlight_smooth": true,         |  35    |           |                 |
|"starlight_dual_hue": true,       |  38    |           |                 |
|"starlight_dual_sat": true,       |  37    |           |                 |
|"riverflow": true,                |  39    |           |                 |
|"solid_color": true               |  40    |           |                 |
*/