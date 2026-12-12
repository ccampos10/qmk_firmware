## Introduction

This repository contains my custom configuration for the RK61_RGB mechanical keyboard, featuring:

- Integration with the [OpenRGB module](/modules/ccampos10/openrgb/README.md).
- Custom keycodes handled by a personal software application.

## RGB LED Fix

The latest version of [SonixQMK](https://github.com/SonixQMK/qmk_firmware/tree/c9f3803ff1cb910a713c6202cab357268cf98fa6) currently has a bug affecting the green LED channel. To address this issue, the fix from an upstream pull request ([PR](https://github.com/SonixQMK/qmk_firmware/pull/484)), which has not yet been merged into the forked repository, was integrated into this project.

## RGB animations enabled

| Name                      | Internal order | Is enabled | OpenRGB Support |
| ------------------------- | :------------: | :--------: | :-------------: |
| alphas_mods               |  40            |   ✗        |  ✓              |
| gradient_up_down          |  41            |   ✗        |  ✓              |
| gradient_left_right       |  42            |   ✗        |  ✓              |
| breathing                 |  43            |   ✓        |  ✓              |
| band_sat                  |  44            |   ✗        |  ✓              |
| band_val                  |  45            |   ✓        |  ✓              |
| band_pinwheel_sat         |  46            |   ✗        |  ✓              |
| band_pinwheel_val         |  47            |   ✗        |  ✓              |
| band_spiral_sat           |  48            |   ✗        |  ✓              |
| band_spiral_val           |  49            |   ✓        |  ✓              |
| cycle_all                 |  50            |   ✗        |  ✓              |
| cycle_left_right          |  1             |   ✓        |  ✓              |
| cycle_up_down             |  2             |   ✓        |  ✓              |
| rainbow_moving_chevron    |  3             |   ✓        |  ✓              |
| cycle_out_in              |  4             |   ✓        |  ✓              |
| cycle_out_in_dual         |  5             |   ✗        |  ✓              |
| cycle_pinwheel            |  6             |   ✗        |  ✓              |
| cycle_spiral              |  7             |   ✓        |  ✓              |
| dual_beacon               |  8             |   ✓        |  ✓              |
| rainbow_beacon            |  9             |   ✗        |  ✓              |
| rainbow_pinwheels         |  10            |   ✗        |  ✓              |
| flower_blooming           |  11            |   ✓        |  ✗              |
| raindrops                 |  12            |   ✗        |  ✓              |
| jellybean_raindrops       |  13            |   ✓        |  ✓              |
| hue_breathing             |  14            |   ✓        |  ✓              |
| hue_pendulum              |  15            |   ✗        |  ✓              |
| hue_wave                  |  16            |   ✗        |  ✓              |
| pixel_rain                |  17            |   ✓        |  ✗              |
| pixel_flow                |  18            |   ✓        |  ✗              |
| pixel_fractal             |  19            |   ✓        |  ✗              |
| typing_heatmap            |  20            |   ✓        |  ✓              |
| digital_rain              |  21            |   ✗        |  ✓              |
| solid_reactive_simple     |  22            |   ✓        |  ✓              |
| solid_reactive            |  23            |   ✓        |  ✓              |
| solid_reactive_wide       |  24            |   ✗        |  ✓              |
| solid_reactive_multiwide  |  25            |   ✓        |  ✓              |
| solid_reactive_cross      |  26            |   ✓        |  ✓              |
| solid_reactive_multicross |  27            |   ✓        |  ✓              |
| solid_reactive_nexus      |  28            |   ✗        |  ✓              |
| solid_reactive_multinexus |  29            |   ✓        |  ✓              |
| splash                    |  30            |   ✗        |  ✓              |
| multispash                |  31            |   ✗        |  ✓              |
| solid_splash              |  32            |   ✗        |  ✓              |
| solid_multisplash         |  33            |   ✗        |  ✓              |
| starlight                 |  34            |   ✓        |  ✗              |
| starlight_smooth          |  36            |   ✓        |  ✗              |
| starlight_dual_hue        |  35            |   ✓        |  ✗              |
| starlight_dual_sat        |  38            |   ✗        |  ✗              |
| riverflow                 |  37            |   ✓        |  ✗              |
| solid_color               |  39            |   ✗        |  ✗              |

## Recommendations

When updating the firmware, it is recommended to run the following command to initialize and update the repository's submodules:

```bash
git submodule update --init --recursive
```

### Compilation

Firmware compilation is recommended on a Linux distribution, as the build process is considerably faster. It is also recommended to use multiple threads to speed up compilation:

```bash
qmk compile -j 8
```

To flash the compiled firmware, it is recommended to use the [flashing tool](https://github.com/SonixQMK/SonixFlasherC) provided by SonixQMK:

> The flashing tool version used was v3.1.0.

```bash
sonixflasher -v <VID/PID> -f <Firmware.bin>
```

### Code Formatting and Validation

Before creating a commit or pushing changes, it is recommended to identify all modified files and list their paths in a temporary `files_changed.txt` file, separated by spaces.

For example:

```text
folder/file.c folder/folder2/file.h
```

Then, execute the following commands:

```bash
qmk format-c --core-only ./files_changed.txt
qmk format-python ./files_changed.txt
qmk format-text ./files_changed.txt
qmk lint --strict --keyboard <keyboard>
qmk info -l --keyboard <keyboard>
```

These commands will format the modified files and perform validation checks on the keyboard configuration. The temporary `files_changed.txt` file can be deleted afterward.
