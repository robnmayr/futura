# zmk-module-futura-status

Own ZMK module with two drivers:

- `futura_status.c`: status LEDs for the Bluetooth connection and the battery.
- `futura_fade.c`: backlight driver that fades the underglow softly in and out.

It is loaded with `-DZMK_EXTRA_MODULES=<path to this folder>` when building.
