/*
Copyright 2020 Dimitris Mantzouranis
Copyright 2022 Philip Mourdjis
Copyright 2023 Fernando Birra

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

// Paralelismo export MAKEFLAGS="-j6"
#include QMK_KEYBOARD_H
#include "raw_hid.h"

#define CAPS_LOCK_LED   28
#define NUM_LOCK_LED    32

typedef union {
  uint32_t raw;
  struct {
    uint8_t rgb_brightness_cache :8; // to store brightness when toggling off RGB
    uint8_t h_saved :8; // Save h value of HSV
    // bool    rgb_brightness_state :1; // rbg is on or off
  };
} user_config_t;

user_config_t user_config;

static uint16_t rgb_toh_timer; // timer for RGB toggle on/off

// Each layer gets a name for readability, which is then used in the keymap matrix below.
// The underscores don't mean anything - you can have a layer called STUFF or any other name.
// Layer names don't all need to be of the same length, obviously, and you can also skip them
// entirely and just use numbers.
enum layer_names {
    BASE,
    FN,
    FK,
    FO,
    VLA, // vim like arrows
    // !!!! for mor layers, check qmk docs and keyboard.json file (dynamic_keymap.layer_count)
};

enum custom_keycodes {
    RGB_TOH = SAFE_RANGE,
    // Smart light specials keys
    SL_OF, // ON/OFF
    SL_BH, // Brightness
    SL_TP, // Temperature
    SL_1, // Preset 1
    SL_2, // Preset 2
    SL_3, // Preset 3
    SL_R, // Increase Red color
    SL_G, // Increase Green color
    SL_B, // Increase Blue color
};

// #define RGB_TOL LT(RGB_TOG, RGB_LOW) // RGB toggle or low brightness

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /* Base
     * ┌───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───────┐
     * │Esc│ 1 │ 2 │ 3 │ 4 │ 5 │ 6 │ 7 │ 8 │ 9 │ 0 │ - │ = │ Backsp│
     * ├───┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─────┤
     * │ Tab │ Q │ W │ E │ R │ T │ Y │ U │ I │ O │ P │ [ │ ] │  \  │
     * ├─────┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴─────┤
     * │ Caps │ A │ S │ D │ F │ G │ H │ J │ K │ L │ ; │ ' │  Enter │
     * ├──────┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴────────┤
     * │ Shift  │ Z │ X │ C │ V │ B │ N │ M │ , │ . │ ↑ │   Shift  │
     * ├────┬───┴┬──┴─┬─┴───┴───┴───┴───┴───┴──┬┴───┴───┴┬────┬────┤
     * │Ctrl│GUI │Alt │         Space          │  ← │  ↓ │  → │ Fn │
     * └────┴────┴────┴────────────────────────┴────┴────┴────┴────┘
     */
    [BASE] = LAYOUT_60_ansi(
    //  ┌────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬─────────────────┐
    //  │        │        │        │        │        │        │        │        │        │        │        │        │        │                 │
         QK_GESC,   KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,  KC_MINS,  KC_EQL,      KC_BSPC,
    //  │        │        │        │        │        │        │        │        │        │        │        │        │        │                 │
    //  ├────────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬─────────────┤
    //  │            │        │        │        │        │        │        │        │        │        │        │        │        │             │
            KC_TAB,     KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,  KC_LBRC, KC_RBRC,    KC_BSLS,
    //  │            │        │        │        │        │        │        │        │        │        │        │        │        │             │
    //  ├────────────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴─────────────┤
    //  │               │        │        │        │        │        │        │        │        │        │        │        │                   │
         LT(VLA, KC_CAPS), KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,  KC_SCLN, KC_QUOT,       KC_ENT,
    //  │               │        │        │        │        │        │        │        │        │        │        │        │                   │
    //  ├───────────────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴───────────────────┤
    //  │                  │        │        │        │        │        │        │        │        │        │        │                         │
               KC_LSFT,       KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,  KC_COMM,  KC_DOT,  KC_UP,          KC_RSFT,
    //  │                  │        │        │        │        │        │        │        │        │        │        │                         │
    //  ├──────────┬───────┴──┬─────┴────┬───┴────────┴────────┴────────┴────────┴────────┴────────┬────────┴─┬──────┴───┬──────────┬──────────┤
    //  │          │          │          │                                                         │          │          │          │          │
          KC_LCTL,   KC_LWIN,   KC_LALT,                          KC_SPC,                            KC_LEFT,   KC_DOWN,  KC_RIGHT,    MO(FN)
    //  │          │          │          │                                                         │          │          │          │          │
    //  └──────────┴──────────┴──────────┴─────────────────────────────────────────────────────────┴──────────┴──────────┴──────────┴──────────┘
    ),
    /* Fn
     * ┌───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───────┐
     * │`~ │F1 │F2 │F3 │F4 │F5 │F6 │F7 │F8 │F9 │F10│F11│F12│  Del  │
     * ├───┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─────┤
     * │  __ │PK1│PK2│PK3│   │   │Prt│Scr│Pau│FK │TOG│VAD│VAI│ MOD │
     * ├─────┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴─────┤
     * │      │PK4│PK5│PK6│NL │   │Ins│Hom│PgU│FO │SPD│SPI│        │
     * ├──────┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴────────┤
     * │   __   │PK7│PK8│PK9│PK0│   │Del│End│PgD│HUI│ / │    __    │
     * ├────┬───┴┬──┴─┬─┴───┴───┴───┴───┴───┴──┬┴───┴───┴┬────┬────┤
     * │ __ │ __ │ __ │           BOOT         │Alt │APP │Ctr │ Fn │
     * └────┴────┴────┴────────────────────────┴────┴────┴────┴────┘
     */
    [FN] = LAYOUT_60_ansi(
    //  ┌────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬─────────────────┐
    //  │        │        │        │        │        │        │        │        │        │        │        │        │        │                 │
          KC_GRV,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,      KC_DEL,
    //  │        │        │        │        │        │        │        │        │        │        │        │        │        │                 │
    //  ├────────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬─────────────┤
    //  │            │        │        │        │        │        │        │        │        │        │        │        │        │             │
           _______,    KC_P1,   KC_P2,   KC_P3,  XXXXXXX, XXXXXXX, KC_PSCR, KC_SCRL, KC_PAUS,  TG(FK), RGB_TOH, RM_VALD, RM_VALU,    RM_NEXT,
    //  │            │        │        │        │        │        │        │        │        │        │        │        │        │             │
    //  ├────────────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴─────────────┤
    //  │               │        │        │        │        │        │        │        │        │        │        │        │                   │
            XXXXXXX,      KC_P4,   KC_P5,   KC_P6,   KC_NUM, XXXXXXX,  KC_INS, KC_HOME, KC_PGUP,  MO(FO), RM_SPDD, RM_SPDU,       XXXXXXX,
    //  │               │        │        │        │        │        │        │        │        │        │        │        │                   │
    //  ├───────────────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴───────────────────┤
    //  │                  │        │        │        │        │        │        │        │        │        │        │                         │
             _______,        KC_P7,   KC_P8,   KC_P9,   KC_P0,  XXXXXXX,  KC_DEL,  KC_END, KC_PGDN, RM_HUEU, KC_SLSH,         _______,
    //  │                  │        │        │        │        │        │        │        │        │        │        │                         │
    //  ├──────────┬───────┴──┬─────┴────┬───┴────────┴────────┴────────┴────────┴────────┴────────┬────────┴─┬──────┴───┬──────────┬──────────┤
    //  │          │          │          │                                                         │          │          │          │          │
          _______,   _______,   _______,                           QK_BOOT,                          KC_RALT,    KC_APP,   KC_RCTL,   _______
    //  │          │          │          │                                                         │          │          │          │          │
    //  └──────────┴──────────┴──────────┴─────────────────────────────────────────────────────────┴──────────┴──────────┴──────────┴──────────┘
    ),
    /* Functions Keys
     * ┌───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───────┐
     * │ESC│F1 │F2 │F3 │F4 │F5 │F6 │F7 │F8 │F9 │F10│F11│F12│  Del  │
     * ├───┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─────┤
     * │ Tab │ Q │ W │ E │ R │ T │ Y │ U │ I │ O │ P │ [ │ ] │  \  │
     * ├─────┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴─────┤
     * │ Caps │ A │ S │ D │ F │ G │ H │ J │ K │ L │ ; │ ' │  Enter │
     * ├──────┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴────────┤
     * │ Shift  │ Z │ X │ C │ V │ B │ N │ M │ , │ . │ ↑ │   Shift  │
     * ├────┬───┴┬──┴─┬─┴───┴───┴───┴───┴───┴──┬┴───┴───┴┬────┬────┤
     * │Ctrl│GUI │Alt │         Space          │  ← │  ↓ │  → │Base│
     * └────┴────┴────┴────────────────────────┴────┴────┴────┴────┘
     */
    [FK] = LAYOUT_60_ansi(
    //  ┌────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬─────────────────┐
    //  │        │        │        │        │        │        │        │        │        │        │        │        │        │                 │
         QK_GESC,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,      KC_DEL,
    //  │        │        │        │        │        │        │        │        │        │        │        │        │        │                 │
    //  ├────────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬─────────────┤
    //  │            │        │        │        │        │        │        │        │        │        │        │        │        │             │
            KC_TAB,     KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,  KC_LBRC, KC_RBRC,    KC_BSLS,
    //  │            │        │        │        │        │        │        │        │        │        │        │        │        │             │
    //  ├────────────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴─────────────┤
    //  │               │        │        │        │        │        │        │        │        │        │        │        │                   │
             KC_CAPS,      KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,  KC_SCLN, KC_QUOT,       KC_ENT,
    //  │               │        │        │        │        │        │        │        │        │        │        │        │                   │
    //  ├───────────────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴───────────────────┤
    //  │                  │        │        │        │        │        │        │        │        │        │        │                         │
               KC_LSFT,       KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,  KC_COMM,  KC_DOT,  KC_UP,          KC_RSFT,
    //  │                  │        │        │        │        │        │        │        │        │        │        │                         │
    //  ├──────────┬───────┴──┬─────┴────┬───┴────────┴────────┴────────┴────────┴────────┴────────┬────────┴─┬──────┴───┬──────────┬──────────┤
    //  │          │          │          │                                                         │          │          │          │          │
          KC_LCTL,   KC_LWIN,   KC_LALT,                          KC_SPC,                            KC_LEFT,   KC_DOWN,  KC_RIGHT,   TO(BASE)
    //  │          │          │          │                                                         │          │          │          │          │
    //  └──────────┴──────────┴──────────┴─────────────────────────────────────────────────────────┴──────────┴──────────┴──────────┴──────────┘
    ),
    /* Functions of os
     * ┌───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───────┐
     * │   │BRD│BRU│   │MUT│VOD│VOU│   │   │   │   │   │   │       │
     * ├───┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─────┤
     * │     │SOF│SBH│STP│   │   │   │   │   │   │   │   │   │     │
     * ├─────┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴─────┤
     * │      │S1 │S2 │S3 │   │   │   │   │   │   │   │   │        │
     * ├──────┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴────────┤
     * │        │SR │SG │SB │   │   │   │   │   │   │   │          │
     * ├────┬───┴┬──┴─┬─┴───┴───┴───┴───┴───┴──┬┴───┴───┴┬────┬────┤
     * │    │    │    │                        │    │    │    │    │
     * └────┴────┴────┴────────────────────────┴────┴────┴────┴────┘
     */
    [FO] = LAYOUT_60_ansi(
    //  ┌────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬─────────────────┐
    //  │        │        │        │        │        │        │        │        │        │        │        │        │        │                 │
         XXXXXXX, KC_BRID, KC_BRIU, XXXXXXX, KC_MUTE, KC_VOLD, KC_VOLU, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      XXXXXXX,
    //  │        │        │        │        │        │        │        │        │        │        │        │        │        │                 │
    //  ├────────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬─────────────┤
    //  │            │        │        │        │        │        │        │        │        │        │        │        │        │             │
           XXXXXXX,    SL_OF,   SL_BH,   SL_TP,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX,
    //  │            │        │        │        │        │        │        │        │        │        │        │        │        │             │
    //  ├────────────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴─────────────┤
    //  │               │        │        │        │        │        │        │        │        │        │        │        │                   │
             XXXXXXX,      SL_1,    SL_2,    SL_3,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,       XXXXXXX,
    //  │               │        │        │        │        │        │        │        │        │        │        │        │                   │
    //  ├───────────────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴───────────────────┤
    //  │                  │        │        │        │        │        │        │        │        │        │        │                         │
              XXXXXXX,        SL_R,    SL_G,    SL_B,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,          XXXXXXX,
    //  │                  │        │        │        │        │        │        │        │        │        │        │                         │
    //  ├──────────┬───────┴──┬─────┴────┬───┴────────┴────────┴────────┴────────┴────────┴────────┬────────┴─┬──────┴───┬──────────┬──────────┤
    //  │          │          │          │                                                         │          │          │          │          │
          XXXXXXX,   XXXXXXX,   XXXXXXX,                           XXXXXXX,                          XXXXXXX,   XXXXXXX,   XXXXXXX,   XXXXXXX
    //  │          │          │          │                                                         │          │          │          │          │
    //  └──────────┴──────────┴──────────┴─────────────────────────────────────────────────────────┴──────────┴──────────┴──────────┴──────────┘
    ),
    /* Vim Like Arrows
     * ┌───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───┬───────┐
     * │   │   │   │   │   │   │   │   │   │   │   │   │   │   __  │
     * ├───┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─────┤
     * │  __ │   │   │   │   │   │   │   │   │   │   │   │   │     │
     * ├─────┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴┬──┴─────┤
     * │      │   │   │CTL│SFT│   │ ← │ ↓ │ ↑ │ → │   │   │        │
     * ├──────┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴─┬─┴────────┤
     * │   __   │   │   │   │   │   │   │   │   │   │   │    __    │
     * ├────┬───┴┬──┴─┬─┴───┴───┴───┴───┴───┴──┬┴───┴───┴┬────┬────┤
     * │ __ │ __ │ __ │                        │ __ │    │ __ │    │
     * └────┴────┴────┴────────────────────────┴────┴────┴────┴────┘
     */
    [VLA] = LAYOUT_60_ansi(
    //  ┌────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┬─────────────────┐
    //  │        │        │        │        │        │        │        │        │        │        │        │        │        │                 │
         XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      _______,
    //  │        │        │        │        │        │        │        │        │        │        │        │        │        │                 │
    //  ├────────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬────┴───┬─────────────┤
    //  │            │        │        │        │        │        │        │        │        │        │        │        │        │             │
           _______,   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX,
    //  │            │        │        │        │        │        │        │        │        │        │        │        │        │             │
    //  ├────────────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴─────────────┤
    //  │               │        │        │        │        │        │        │        │        │        │        │        │                   │
             XXXXXXX,    XXXXXXX, XXXXXXX, KC_LCTL, KC_LSFT, XXXXXXX, KC_LEFT, KC_DOWN,  KC_UP,  KC_RIGHT, XXXXXXX, XXXXXXX,       XXXXXXX,
    //  │               │        │        │        │        │        │        │        │        │        │        │        │                   │
    //  ├───────────────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴──┬─────┴───────────────────┤
    //  │                  │        │        │        │        │        │        │        │        │        │        │                         │
              _______,      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,          _______,
    //  │                  │        │        │        │        │        │        │        │        │        │        │                         │
    //  ├──────────┬───────┴──┬─────┴────┬───┴────────┴────────┴────────┴────────┴────────┴────────┬────────┴─┬──────┴───┬──────────┬──────────┤
    //  │          │          │          │                                                         │          │          │          │          │
          _______,   _______,   _______,                           XXXXXXX,                          _______,   XXXXXXX,   _______,   XXXXXXX
    //  │          │          │          │                                                         │          │          │          │          │
    //  └──────────┴──────────┴──────────┴─────────────────────────────────────────────────────────┴──────────┴──────────┴──────────┴──────────┘
    )
};

void send_smart_light_codes(uint8_t code) {
    uint8_t data[32] = {0};
    data[0] = 0x47;
    data[1] = 0x43;
    data[2] = code;

    raw_hid_send(data, sizeof(data));
}

void eeconfig_init_user(void) {  // EEPROM is getting reset!
  user_config.raw = 0;
  eeconfig_update_user(user_config.raw); // Write default value to EEPROM now
}

void keyboard_post_init_user(void) {
  user_config.raw = eeconfig_read_user();
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
    case RGB_TOH:
        if (record->event.pressed) {
            rgb_toh_timer = timer_read();
            return false;
        }
        if (timer_elapsed(rgb_toh_timer) >= TAPPING_TERM) {
            // HOLD
            rgb_matrix_toggle();
            return false;
        }
        // TAP
        if (!rgb_matrix_is_enabled()) {rgb_matrix_enable();}
        hsv_t act = rgb_matrix_get_hsv();
        if (act.v == 0) {
            act.v = user_config.rgb_brightness_cache;
        }
        else {
            user_config.rgb_brightness_cache = act.v;
            act.v = 0;
        }
        // load the hvs saved
        rgb_matrix_sethsv(user_config.h_saved, act.s, act.v);
        // save the current hv
        user_config.h_saved = act.h;
        eeconfig_update_user(user_config.raw);
        return false;
    // Estoy programando un firmware para mi teclado con QMK, y quiero usar la función RAW HID, que quiero capturar con un programa en Rust,
    // que libreria nesecito instalar o rust ya tiene alguna herramienta para hacer esto??
    default:
        if (SAFE_RANGE < keycode && keycode <= SL_B && record->event.pressed) {
            send_smart_light_codes((uint8_t)(keycode-SAFE_RANGE));
            return false;
        }
    // case SL_OF:
    //     if (record->event.pressed) {
    //         send_smart_light_codes(0x01);
    //     }
    //     return false;
    // case SL_BH:
    //     if (record->event.pressed) {
    //         send_smart_light_codes(0x01);
    //     }
    //     return false;
    // case SL_TP:
    //     if (record->event.pressed) {
    //         send_smart_light_codes(0x01);
    //     }
    //     return false;
    // case SL_1:
    //     if (record->event.pressed) {
    //         send_smart_light_codes(0x01);
    //     }
    //     return false;
    // case SL_2:
    //     if (record->event.pressed) {
    //         send_smart_light_codes(0x01);
    //     }
    //     return false;
    // case SL_3:
    //     if (record->event.pressed) {
    //         send_smart_light_codes(0x01);
    //     }
    //     return false;
    // case SL_R:
    //     if (record->event.pressed) {
    //         send_smart_light_codes(0x01);
    //     }
    //     return false;
    // case SL_G:
    //     if (record->event.pressed) {
    //         send_smart_light_codes(0x01);
    //     }
    //     return false;
    // case SL_B:
    //     if (record->event.pressed) {
    //         send_smart_light_codes(0x01);
    //     }
    //     return false;
    }
    return true;
}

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
    
            // layer indicator
            sn32f2xx_set_color(23, rgb_color.r, rgb_color.g, rgb_color.b);
            sn32f2xx_set_color(37, rgb_color.r, rgb_color.g, rgb_color.b);
        }
    }
    if (IS_LAYER_ON(VLA)) {
        sn32f2xx_set_color_all(0x00,0x00,0x00);

        // fix led color error. Esto enciende una columna con un color blanco leve, para que la luz verde encienda
        // sn32f2xx_set_color(0, 0x01, 0x01, 0x01);
        // sn32f2xx_set_color(14, 0x01, 0x01, 0x01);
        // sn32f2xx_set_color(28, 0x01, 0x01, 0x01);
        // sn32f2xx_set_color(41, 0x01, 0x01, 0x01);
        // sn32f2xx_set_color(53, 0x01, 0x01, 0x01);


        sn32f2xx_set_color(28, 0xf0, 0xf0, 0x00);

        sn32f2xx_set_color(29, 0xf0, 0xf0, 0x00);
        sn32f2xx_set_color(30, 0xf0, 0xf0, 0x00);

        sn32f2xx_set_color(31, 0xf0, 0xf0, 0x00);
        sn32f2xx_set_color(32, 0xf0, 0xf0, 0x00);
        
        sn32f2xx_set_color(33, 0xf0, 0xf0, 0x00);

        sn32f2xx_set_color(34, 0xf0, 0xf0, 0x00);
        sn32f2xx_set_color(35, 0xf0, 0xf0, 0x00);
        sn32f2xx_set_color(36, 0xf0, 0xf0, 0x00);
        sn32f2xx_set_color(37, 0xf0, 0xf0, 0x00);

        sn32f2xx_set_color(38, 0xf0, 0xf0, 0x00);
        sn32f2xx_set_color(39, 0xf0, 0xf0, 0x00);
        sn32f2xx_set_color(40, 0xf0, 0xf0, 0x00);
    }

    // return rgb_matrix_check_finished_leds(led_max);
    return true;
}