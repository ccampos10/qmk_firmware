# OpenRGB QMK Protocol Community Module (Protocol Version D)

This is a QMK Community Module to provide the OpenRGB QMK protocol (version D).

Add the following to the list of modules in your `keymap.json` to enable this module:

```json
{
    "modules": ["ccampos10/openrgb"]
}
```

## Caveat #1 - USB Endpoint Sizing

This version of the OpenRGB protocol requires that the raw endpoint to be 64 bytes (rather than the standard 32), and this isn't noramlly configurable.

The module automatically patches `tmk_core/protocol/usb_descriptor.h` at build time — replacing the bare `#define RAW_EPSIZE 32` with a guarded version so the endpoint size can be overridden:

```c
#ifndef RAW_EPSIZE
#    define RAW_EPSIZE 32
#endif
```

No manual file edits are required. 

## Caveat #2 - RGB Matrix Animations

In your keyboard configuration, enable the animations of your choice. This module will expose them in the following order:

| Name                      | Order  | OpenRGB Support |
| ------------------------- | :----: | :-------------: |
| openrgb_direct            |  1     |  ✓              |
| solid_color               |  2     |  ✓              |
| alphas_mods               |  3     |  ✓              |
| gradient_up_down          |  4     |  ✓              |
| gradient_left_right       |  5     |  ✓              |
| breathing                 |  6     |  ✓              |
| band_sat                  |  7     |  ✓              |
| band_val                  |  8     |  ✓              |
| band_pinwheel_sat         |  9     |  ✓              |
| band_pinwheel_val         |  10    |  ✓              |
| band_spiral_sat           |  11    |  ✓              |
| band_spiral_val           |  12    |  ✓              |
| cycle_all                 |  13    |  ✓              |
| cycle_left_right          |  14    |  ✓              |
| cycle_up_down             |  15    |  ✓              |
| rainbow_moving_chevron    |  16    |  ✓              |
| cycle_out_in              |  17    |  ✓              |
| cycle_out_in_dual         |  18    |  ✓              |
| cycle_pinwheel            |  19    |  ✓              |
| cycle_spiral              |  20    |  ✓              |
| dual_beacon               |  21    |  ✓              |
| rainbow_beacon            |  22    |  ✓              |
| rainbow_pinwheels         |  23    |  ✓              |
| raindrops                 |  25    |  ✓              |
| jellybean_raindrops       |  26    |  ✓              |
| hue_breathing             |  27    |  ✓              |
| hue_pendulum              |  28    |  ✓              |
| hue_wave                  |  29    |  ✓              |
| typing_heatmap            |  33    |  ✓              |
| digital_rain              |  34    |  ✓              |
| solid_reactive_simple     |  35    |  ✓              |
| solid_reactive            |  36    |  ✓              |
| solid_reactive_wide       |  37    |  ✓              |
| solid_reactive_multiwide  |  38    |  ✓              |
| solid_reactive_cross      |  39    |  ✓              |
| solid_reactive_multicross |  40    |  ✓              |
| solid_reactive_nexus      |  41    |  ✓              |
| solid_reactive_multinexus |  42    |  ✓              |
| splash                    |  43    |  ✓              |
| multispash                |  44    |  ✓              |
| solid_splash              |  45    |  ✓              |
| solid_multisplash         |  46    |  ✓              |
| flower_blooming           |  24    |                 |
| pixel_rain                |  30    |                 |
| pixel_flow                |  31    |                 |
| pixel_fractal             |  32    |                 |
| starlight                 |  47    |                 |
| starlight_smooth          |  48    |                 |
| starlight_dual_hue        |  49    |                 |
| starlight_dual_sat        |  50    |                 |
| riverflow                 |  51    |                 |

**Note 1:** OpenRGB does not recognize all animations available in QMK. However, this module exposes them regardless, making them available for reuse in custom software.

**Note 2:** The number exposed for each animation is not an identifier. To select an animation, you must send its index in the animation's numerical code, excluding any disabled entries.

> This module was copied from the original repository:
> https://gitlab.com/OpenRGBDevelopers/QMK-OpenRGB
>
> **Original commit:** 2e27589c74a14e3ff79ffa7adeedab0a591813e3
