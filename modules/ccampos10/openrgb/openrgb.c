/* OpenRGB QMK Protocol - Revision D - Community Module
 * Copyright 2020 Kasper
 * Copyright 2021 Neneya
 * Copyright 2025 Christopher Courtney, aka Drashna Jael're  (@drashna) <drashna@live.com>
 * Copyright 2026 Adam Honse <calcprogrammer1@gmail.com>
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

#include "version.h"
#include "quantum.h"
#include "openrgb.h"
#include "raw_hid.h"
#include "string.h"
#include <color.h>

#ifndef RAW_ENABLE
#    error "RAW_ENABLE is not enabled"
#endif
#if RAW_EPSIZE != 64
#   error "RAW_EPSIZE is not 64"
#endif

ASSERT_COMMUNITY_MODULES_MIN_API_VERSION(1, 1, 1);

// Direct mode color buffer
RGB g_openrgb_direct_mode_colors[RGB_MATRIX_LED_COUNT] = {0};

// Mode index list
static const uint8_t openrgb_rgb_matrix_effects_indexes[] = {
// Direct Mode
    1,
// Solid Color
    2,
#ifndef DISABLE_RGB_MATRIX_ALPHAS_MODS
    3,
#endif
#ifndef DISABLE_RGB_MATRIX_GRADIENT_UP_DOWN
    4,
#endif
#ifndef DISABLE_RGB_MATRIX_GRADIENT_LEFT_RIGHT
    5,
#endif
#ifndef DISABLE_RGB_MATRIX_BREATHING
    6,
#endif
#ifndef DISABLE_RGB_MATRIX_BAND_SAT
    7,
#endif
#ifndef DISABLE_RGB_MATRIX_BAND_VAL
    8,
#endif
#ifndef DISABLE_RGB_MATRIX_BAND_PINWHEEL_SAT
    9,
#endif
#ifndef DISABLE_RGB_MATRIX_BAND_PINWHEEL_VAL
    10,
#endif
#ifndef DISABLE_RGB_MATRIX_BAND_SPIRAL_SAT
    11,
#endif
#ifndef DISABLE_RGB_MATRIX_BAND_SPIRAL_VAL
    12,
#endif
#ifndef DISABLE_RGB_MATRIX_CYCLE_ALL
    13,
#endif
#ifndef DISABLE_RGB_MATRIX_CYCLE_LEFT_RIGHT
    14,
#endif
#ifndef DISABLE_RGB_MATRIX_CYCLE_UP_DOWN
    15,
#endif
#ifndef DISABLE_RGB_MATRIX_CYCLE_OUT_IN
    16,
#endif
#ifndef DISABLE_RGB_MATRIX_CYCLE_OUT_IN_DUAL
    17,
#endif
#ifndef DISABLE_RGB_MATRIX_RAINBOW_MOVING_CHEVRON
    18,
#endif
#ifndef DISABLE_RGB_MATRIX_CYCLE_PINWHEEL
    19,
#endif
#ifndef DISABLE_RGB_MATRIX_CYCLE_SPIRAL
    20,
#endif
#ifndef DISABLE_RGB_MATRIX_DUAL_BEACON
    21,
#endif
#ifndef DISABLE_RGB_MATRIX_RAINBOW_BEACON
    22,
#endif
#ifndef DISABLE_RGB_MATRIX_RAINBOW_PINWHEELS
    23,
#endif
#ifndef DISABLE_RGB_MATRIX_RAINDROPS
    24,
#endif
#ifndef DISABLE_RGB_MATRIX_JELLYBEAN_RAINDROPS
    25,
#endif
#ifndef DISABLE_RGB_MATRIX_HUE_BREATHING
    26,
#endif
#ifndef DISABLE_RGB_MATRIX_HUE_PENDULUM
    27,
#endif
#ifndef DISABLE_RGB_MATRIX_HUE_WAVE
    28,
#endif
#if defined(RGB_MATRIX_FRAMEBUFFER_EFFECTS) && !defined(DISABLE_RGB_MATRIX_TYPING_HEATMAP)
    29,
#endif
#if defined(RGB_MATRIX_FRAMEBUFFER_EFFECTS) && !defined(DISABLE_RGB_MATRIX_DIGITAL_RAIN)
    30,
#endif
#if defined RGB_MATRIX_KEYREACTIVE_ENABLED && !defined DISABLE_RGB_MATRIX_SOLID_REACTIVE_SIMPLE
    31,
#endif
#if defined RGB_MATRIX_KEYREACTIVE_ENABLED && !defined DISABLE_RGB_MATRIX_SOLID_REACTIVE
    32,
#endif
#if defined RGB_MATRIX_KEYREACTIVE_ENABLED && !defined DISABLE_RGB_MATRIX_SOLID_REACTIVE_WIDE
    33,
#endif
#if defined RGB_MATRIX_KEYREACTIVE_ENABLED && !defined DISABLE_RGB_MATRIX_SOLID_REACTIVE_MULTIWIDE
    34,
#endif
#if defined RGB_MATRIX_KEYREACTIVE_ENABLED && !defined DISABLE_RGB_MATRIX_SOLID_REACTIVE_CROSS
    35,
#endif
#if defined RGB_MATRIX_KEYREACTIVE_ENABLED && !defined DISABLE_RGB_MATRIX_SOLID_REACTIVE_MULTICROSS
    36,
#endif
#if defined RGB_MATRIX_KEYREACTIVE_ENABLED && !defined DISABLE_RGB_MATRIX_SOLID_REACTIVE_NEXUS
    37,
#endif
#if defined RGB_MATRIX_KEYREACTIVE_ENABLED && !defined DISABLE_RGB_MATRIX_SOLID_REACTIVE_MULTINEXUS
    38,
#endif
#if defined RGB_MATRIX_KEYREACTIVE_ENABLED && !defined DISABLE_RGB_MATRIX_SPLASH
    39,
#endif
#if defined RGB_MATRIX_KEYREACTIVE_ENABLED && !defined DISABLE_RGB_MATRIX_MULTISPLASH
    40,
#endif
#if defined RGB_MATRIX_KEYREACTIVE_ENABLED && !defined DISABLE_RGB_MATRIX_SOLID_SPLASH
    41,
#endif
#if defined RGB_MATRIX_KEYREACTIVE_ENABLED && !defined DISABLE_RGB_MATRIX_SOLID_MULTISPLASH
    42,
#endif
// Estos no estan en OpenRGB
#ifndef DISABLE_RGB_MATRIX_FLOWER_BLOOMING
    43,
#endif
#ifndef DISABLE_RGB_MATRIX_PIXEL_RAIN
    44,
#endif
#ifndef DISABLE_RGB_MATRIX_PIXEL_FLOW
    45,
#endif
#ifndef DISABLE_RGB_MATRIX_PIXEL_FRACTAL
    46,
#endif
#ifndef DISABLE_RGB_MATRIX_STARLIGHT
    47,
#endif
#ifndef DISABLE_RGB_MATRIX_STARLIGHT_SMOOTH
    48,
#endif
#ifndef DISABLE_RGB_MATRIX_STARLIGHT_DUAL_HUE
    49,
#endif
#ifndef DISABLE_RGB_MATRIX_STARLIGHT_DUAL_SAT
    50,
#endif
#ifndef DISABLE_RGB_MATRIX_RIVERFLOW
    51,
#endif
};

// HID data buffer for holding packets
static uint8_t raw_hid_buffer[RAW_EPSIZE];

const uint8_t *find_ptr_effect(const uint8_t *lista, size_t size, uint8_t valor) {
    // busqueda binaria
    size_t izquierda = 0;
    size_t derecha = size;

    while (izquierda < derecha) {
        size_t medio = izquierda + (derecha - izquierda) / 2;

        if (lista[medio] == valor) {
            return &lista[medio];
        }

        if (lista[medio] < valor) {
            izquierda = medio + 1;
        } else {
            derecha = medio;
        }
    }

    if (izquierda == 0) {
        return NULL;
    }

    return &lista[izquierda - 1];
}

void fix_mode(uint8_t *mode) {
    uint8_t definidos = 0;
    #ifndef DISABLE_RGB_MATRIX_CYCLE_OUT_IN
        definidos++;
    #endif
    #ifndef DISABLE_RGB_MATRIX_CYCLE_OUT_IN_DUAL
        definidos++;
    #endif
    #ifndef DISABLE_RGB_MATRIX_RAINBOW_MOVING_CHEVRON
        if (openrgb_rgb_matrix_effects_indexes[*mode] == 16 || openrgb_rgb_matrix_effects_indexes[*mode] == 17) {
            *mode = *mode + 1;
            return;
        }
        else if (openrgb_rgb_matrix_effects_indexes[*mode] == 18) {
            *mode = *mode - definidos;
            return;
        }
    #endif

    #ifndef DISABLE_RGB_MATRIX_FLOWER_BLOOMING
        if (openrgb_rgb_matrix_effects_indexes[*mode] == 43) {
            size_t size = sizeof openrgb_rgb_matrix_effects_indexes / sizeof openrgb_rgb_matrix_effects_indexes[0];
            const uint8_t *ptr = find_ptr_effect(openrgb_rgb_matrix_effects_indexes, size, 23);
            *mode = ptr - openrgb_rgb_matrix_effects_indexes;
            *mode = *mode + 1;
            return;
        }
        if (openrgb_rgb_matrix_effects_indexes[*mode] >= 24 && openrgb_rgb_matrix_effects_indexes[*mode] <= 28) {
            *mode = *mode + 1;
            return;
        }
    #endif

    definidos = 0;
    #ifndef DISABLE_RGB_MATRIX_PIXEL_RAIN
        if (openrgb_rgb_matrix_effects_indexes[*mode] == 44) {
            size_t size = sizeof openrgb_rgb_matrix_effects_indexes / sizeof openrgb_rgb_matrix_effects_indexes[0];
            const uint8_t *ptr = find_ptr_effect(openrgb_rgb_matrix_effects_indexes, size, 28);
            *mode = ptr - openrgb_rgb_matrix_effects_indexes;
            *mode = *mode + 2;
            return;
        }
        definidos++;
    #endif
    #ifndef DISABLE_RGB_MATRIX_PIXEL_FLOW
        if (openrgb_rgb_matrix_effects_indexes[*mode] == 45) {
            size_t size = sizeof openrgb_rgb_matrix_effects_indexes / sizeof openrgb_rgb_matrix_effects_indexes[0];
            const uint8_t *ptr = find_ptr_effect(openrgb_rgb_matrix_effects_indexes, size, 28);
            *mode = ptr - openrgb_rgb_matrix_effects_indexes;
            *mode = *mode + definidos + 2;
            return;
        }
        definidos++;
    #endif
    #ifndef DISABLE_RGB_MATRIX_PIXEL_FRACTAL
        if (openrgb_rgb_matrix_effects_indexes[*mode] == 46) {
            size_t size = sizeof openrgb_rgb_matrix_effects_indexes / sizeof openrgb_rgb_matrix_effects_indexes[0];
            const uint8_t *ptr = find_ptr_effect(openrgb_rgb_matrix_effects_indexes, size, 28);
            *mode = ptr - openrgb_rgb_matrix_effects_indexes;
            *mode = *mode + definidos + 2;
            return;
        }
        definidos++;
    #endif

    if (openrgb_rgb_matrix_effects_indexes[*mode] >= 29 && openrgb_rgb_matrix_effects_indexes[*mode] <= 42) {
        *mode = *mode + definidos + 1;
        return;
    }
}

// Function for handling received data
void raw_hid_receive(uint8_t *data, uint8_t length) {
    // Process the packet based on the protocol ID
    switch (*data) {
        case OPENRGB_GET_PROTOCOL_VERSION:
            openrgb_get_protocol_version();
            break;
        case OPENRGB_GET_QMK_VERSION:
            openrgb_get_qmk_version();
            break;
        case OPENRGB_GET_DEVICE_INFO:
            openrgb_get_device_info();
            break;
        case OPENRGB_GET_MODE_INFO:
            openrgb_get_mode_info();
            break;
        case OPENRGB_GET_LED_INFO:
            openrgb_get_led_info(data);
            break;
        case OPENRGB_GET_ENABLED_MODES:
            openrgb_get_enabled_modes();
            break;

        case OPENRGB_SET_MODE:
            openrgb_set_mode(data);
            break;
        case OPENRGB_DIRECT_MODE_SET_SINGLE_LED:
            openrgb_direct_mode_set_single_led(data);
            break;
        case OPENRGB_DIRECT_MODE_SET_LEDS:
            openrgb_direct_mode_set_leds(data);
            break;
        default:
            openrgb_get_protocol_version();
            break;
    }

    // If sending a response, mark the end of message and send it
    if (*data != OPENRGB_DIRECT_MODE_SET_LEDS) {
        raw_hid_buffer[RAW_EPSIZE - 1] = OPENRGB_END_OF_MESSAGE;
        raw_hid_send(raw_hid_buffer, RAW_EPSIZE);
        memset(raw_hid_buffer, 0x00, RAW_EPSIZE);
    }
}

// OPENRGB_GET_PROTOCOL_VERSION
void openrgb_get_protocol_version(void) {
    raw_hid_buffer[0] = OPENRGB_GET_PROTOCOL_VERSION;
    raw_hid_buffer[1] = OPENRGB_PROTOCOL_VERSION;
}

// OPENRGB_GET_QMK_VERSION
void openrgb_get_qmk_version(void) {
    raw_hid_buffer[0]    = OPENRGB_GET_QMK_VERSION;
    uint8_t current_byte = 1;

    for (uint8_t i = 0; (current_byte < (RAW_EPSIZE - 2)) && (QMK_VERSION[i] != 0); i++) {
        raw_hid_buffer[current_byte] = QMK_VERSION[i];
        current_byte++;
    }
}

// OPENRGB_GET_DEVICE_INFO
void openrgb_get_device_info(void) {
    raw_hid_buffer[0] = OPENRGB_GET_DEVICE_INFO;
    raw_hid_buffer[1] = RGB_MATRIX_LED_COUNT;
    raw_hid_buffer[2] = MATRIX_COLS * MATRIX_ROWS;

    // Copy in the product string in up to the first half of the message
    uint8_t current_byte = 3;
    for (uint8_t i = 0; (current_byte < ((RAW_EPSIZE - 2) / 2)) && (PRODUCT[i] != 0); i++) {
        raw_hid_buffer[current_byte] = PRODUCT[i];
        current_byte++;
    }

    // Null terminate
    raw_hid_buffer[current_byte] = 0;
    current_byte++;

    // Copy in the manufacturer string
    for (uint8_t i = 0; (current_byte + 2 < RAW_EPSIZE) && (MANUFACTURER[i] != 0); i++) {
        raw_hid_buffer[current_byte] = MANUFACTURER[i];
        current_byte++;
    }
}

// OPENRGB_GET_MODE_INFO
void openrgb_get_mode_info(void) {
    const HSV   hsv_color   = rgb_matrix_get_hsv();
    uint8_t     mode        = rgb_matrix_get_mode();

    if(mode == RGB_MATRIX_COMMUNITY_MODULE_OPENRGB_DIRECT) {
        mode = 0;
    }
    else {
        // Correct for some reordered modes (Rainbow Moving Chevron, Cycle Out In, Cycle Out In Dual)
        if (mode == 15) mode = 17;
        else if (mode == 16) mode = 15;
        else if (mode == 17) mode = 16;

        mode = mode;
    }

    raw_hid_buffer[0] = OPENRGB_GET_MODE_INFO;
    raw_hid_buffer[1] = mode;
    raw_hid_buffer[2] = rgb_matrix_get_speed();
    raw_hid_buffer[3] = hsv_color.h;
    raw_hid_buffer[4] = hsv_color.s;
    raw_hid_buffer[5] = hsv_color.v;
}

// OPENRGB_GET_LED_INFO
void openrgb_get_led_info(uint8_t *data) {
    const uint8_t first_led   = data[1];
    const uint8_t number_leds = data[2];

    raw_hid_buffer[0] = OPENRGB_GET_LED_INFO;

    for (uint8_t i = 0; i < number_leds; i++) {
        const uint8_t led_idx = first_led + i;
        const uint8_t data_idx  = i * 7;

        if (led_idx >= RGB_MATRIX_LED_COUNT) {
            raw_hid_buffer[data_idx + 3] = OPENRGB_FAILURE;
        } else {
            raw_hid_buffer[data_idx + 1] = g_led_config.point[led_idx].x;
            raw_hid_buffer[data_idx + 2] = g_led_config.point[led_idx].y;
            raw_hid_buffer[data_idx + 3] = g_led_config.flags[led_idx];
            raw_hid_buffer[data_idx + 4] = g_openrgb_direct_mode_colors[led_idx].r;
            raw_hid_buffer[data_idx + 5] = g_openrgb_direct_mode_colors[led_idx].g;
            raw_hid_buffer[data_idx + 6] = g_openrgb_direct_mode_colors[led_idx].b;
        }

        uint8_t row   = 0;
        uint8_t col   = 0;
        uint8_t found = 0;

        for (row = 0; row < MATRIX_ROWS; row++) {
            for (col = 0; col < MATRIX_COLS; col++) {
                if (g_led_config.matrix_co[row][col] == led_idx) {
                    found = 1;
                    break;
                }
            }

            if (found == 1) {
                break;
            }
        }

        if (col >= MATRIX_COLS || row >= MATRIX_ROWS) {
            raw_hid_buffer[data_idx + 7] = KC_NO;
        }
        else {
            raw_hid_buffer[data_idx + 7] = keymap_key_to_keycode(0, (keypos_t){.row = row, .col = col});
        }
    }
}

// OPENRGB_GET_ENABLED_MODES
void openrgb_get_enabled_modes(void) {
    raw_hid_buffer[0] = OPENRGB_GET_ENABLED_MODES;
    const uint8_t size = sizeof openrgb_rgb_matrix_effects_indexes / sizeof openrgb_rgb_matrix_effects_indexes[0];
    for (int mode = 0; mode < size; mode++) {
        // Correct for some reordered modes (Rainbow Moving Chevron, Cycle Out In, Cycle Out In Dual)
        // if (mode == 15) mode = 16;
        // else if (mode == 16) mode = 17;
        // else if (mode == 17) mode = 15;

        raw_hid_buffer[mode + 1] = openrgb_rgb_matrix_effects_indexes[mode];
    }
}

// OPENRGB_SET_MODE
void openrgb_set_mode(uint8_t *data) {
    uint8_t h           = data[1];
    uint8_t s           = data[2];
    uint8_t v           = data[3];
    uint8_t mode        = data[4];
    uint8_t speed       = data[5];
    uint8_t save        = data[6];

    raw_hid_buffer[0]   = OPENRGB_SET_MODE;

    if (mode >= RGB_MATRIX_EFFECT_MAX) {
        raw_hid_buffer[RAW_EPSIZE - 2] = OPENRGB_FAILURE;
        return;
    }

    // Adjust mode offset
    if (mode > 0) {
        fix_mode(&mode);

        if (save == 1) {
            rgb_matrix_mode(mode);
            rgb_matrix_set_speed(speed);
            rgb_matrix_sethsv(h, s, v);
        }
        else {
            rgb_matrix_mode_noeeprom(mode);
            rgb_matrix_set_speed_noeeprom(speed);
            rgb_matrix_sethsv_noeeprom(h, s, v);
        }
    }
    else {
        if (save == 1) {
            rgb_matrix_mode(RGB_MATRIX_COMMUNITY_MODULE_OPENRGB_DIRECT);
        }
        else {
            rgb_matrix_mode_noeeprom(RGB_MATRIX_COMMUNITY_MODULE_OPENRGB_DIRECT);
        }
    }

    raw_hid_buffer[RAW_EPSIZE - 2] = OPENRGB_SUCCESS;
}

// OPENRGB_DIRECT_MODE_SET_SINGLE_LED
void openrgb_direct_mode_set_single_led(uint8_t *data) {
    const uint8_t led = data[1];
    const uint8_t r   = data[2];
    const uint8_t g   = data[3];
    const uint8_t b   = data[4];

    raw_hid_buffer[0] = OPENRGB_DIRECT_MODE_SET_SINGLE_LED;

    if (led >= RGB_MATRIX_LED_COUNT) {
        raw_hid_buffer[RAW_EPSIZE - 2] = OPENRGB_FAILURE;
        return;
    }

    g_openrgb_direct_mode_colors[led].r = r;
    g_openrgb_direct_mode_colors[led].g = g;
    g_openrgb_direct_mode_colors[led].b = b;

    raw_hid_buffer[RAW_EPSIZE - 2] = OPENRGB_SUCCESS;
}

// OPENRGB_DIRECT_MODE_SET_LEDS
void openrgb_direct_mode_set_leds(uint8_t *data) {
    const uint8_t number_leds = data[1];

    for (uint8_t i = 0; i < number_leds; i++) {
        const uint8_t data_idx  = i * 4;
        const uint8_t color_idx = data[data_idx + 2];

        g_openrgb_direct_mode_colors[color_idx].r = data[data_idx + 3];
        g_openrgb_direct_mode_colors[color_idx].g = data[data_idx + 4];
        g_openrgb_direct_mode_colors[color_idx].b = data[data_idx + 5];
    }
}

/*
QMK_OPENRGB_MODE_OPENRGB_DIRECT,            01  00
QMK_OPENRGB_MODE_SOLID_COLOR,               02  01
QMK_OPENRGB_MODE_ALPHA_MOD,                 
QMK_OPENRGB_MODE_GRADIENT_UP_DOWN,          
QMK_OPENRGB_MODE_GRADIENT_LEFT_RIGHT,       
QMK_OPENRGB_MODE_BREATHING,                 06  02
QMK_OPENRGB_MODE_BAND_SAT,                  
QMK_OPENRGB_MODE_BAND_VAL,                  08  03
QMK_OPENRGB_MODE_BAND_PINWHEEL_SAT,         
QMK_OPENRGB_MODE_BAND_PINWHEEL_VAL,         
QMK_OPENRGB_MODE_BAND_SPIRAL_SAT,           
QMK_OPENRGB_MODE_BAND_SPIRAL_VAL,           0c  04
QMK_OPENRGB_MODE_CYCLE_ALL,                 
QMK_OPENRGB_MODE_CYCLE_LEFT_RIGHT,          0e  05
QMK_OPENRGB_MODE_CYCLE_UP_DOWN,             0f  06
QMK_OPENRGB_MODE_CYCLE_OUT_IN,              10  07
QMK_OPENRGB_MODE_CYCLE_OUT_IN_DUAL,         
QMK_OPENRGB_MODE_RAINBOW_MOVING_CHEVRON,    12  08
QMK_OPENRGB_MODE_CYCLE_PINWHEEL,            
QMK_OPENRGB_MODE_CYCLE_SPIRAL,              14  09
QMK_OPENRGB_MODE_DUAL_BEACON,               15  0A
QMK_OPENRGB_MODE_RAINBOW_BEACON,            
QMK_OPENRGB_MODE_RAINBOW_PINWHEELS,         
QMK_OPENRGB_MODE_RAINDROPS,                 
QMK_OPENRGB_MODE_JELLYBEAN_RAINDROPS,       19  0B
QMK_OPENRGB_MODE_HUE_BREATHING,             1a  0C
QMK_OPENRGB_MODE_HUE_PENDULUM,              
QMK_OPENRGB_MODE_HUE_WAVE,                  
QMK_OPENRGB_MODE_TYPING_HEATMAP,            1d  0D
QMK_OPENRGB_MODE_DIGITAL_RAIN,              
QMK_OPENRGB_MODE_SOLID_REACTIVE_SIMPLE,     1f  0E
QMK_OPENRGB_MODE_SOLID_REACTIVE,            20  0F
QMK_OPENRGB_MODE_SOLID_REACTIVE_WIDE,       
QMK_OPENRGB_MODE_SOLID_REACTIVE_MULTIWIDE,  22  10
QMK_OPENRGB_MODE_SOLID_REACTIVE_CROSS,      23  11
QMK_OPENRGB_MODE_SOLID_REACTIVE_MULTICROSS, 24  12
QMK_OPENRGB_MODE_SOLID_REACTIVE_NEXUS,      
QMK_OPENRGB_MODE_SOLID_REACTIVE_MULTINEXUS, 26  13
QMK_OPENRGB_MODE_SPLASH,                    
QMK_OPENRGB_MODE_MULTISPLASH,               
QMK_OPENRGB_MODE_SOLID_SPLASH,              
QMK_OPENRGB_MODE_SOLID_MULTISPLASH,         
QMK_OPENRGB_MODE_PIXEL_RAIN,                2b  14
QMK_OPENRGB_MODE_PIXEL_FLOW,                2c  15
QMK_OPENRGB_MODE_PIXEL_FRACTAL,             2d  16  
                                            2e  17
                                            2f  18
                                            30  19
                                            31  1A
                                            33  1B

*/
