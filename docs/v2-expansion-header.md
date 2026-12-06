# TexElec RGBtoHDMI V2 Expansion Header

This reference is for hardware developers designing add-ons for the V2
6-bit TTL Audio Edition using a Raspberry Pi Zero or Zero 2 W.

J4 is a 2 x 13, 2.54 mm-pitch socket in the design.

## Pinout

| Pin | Signal | Pin | Signal |
| --- | --- | --- | --- |
| 1 | R0 | 2 | SYNC |
| 3 | No connection | 4 | VSYNC |
| 5 | R1 | 6 | DETECT |
| 7 | R2 | 8 | GPIO0_sp_data |
| 9 | R3 | 10 | GPIO1_sp_clken |
| 11 | G0 | 12 | GPIO22_analog |
| 13 | G1 | 14 | 6B_Disable |
| 15 | G2 | 16 | L_Audio |
| 17 | G3 | 18 | R_Audio |
| 19 | B0 | 20 | GND |
| 21 | B1 | 22 | 3V3 |
| 23 | B2 | 24 | 5V0 |
| 25 | B3 | 26 | GND |

## Design Notes

- The R, G and B nets connect to the CPLD; SYNC and VSYNC are shared video
  timing nets. An adapter could use these for a suitable digital-video source,
  but connector pins alone do not establish supported color depths, modes,
  timing, or compatibility with a particular upstream add-on.
- The original 6-bit input circuitry shares some video nets with J4. Pin 14
  connects to the active-low output-enable pins of the 74HCT244 input buffer;
  its asserted state disables those outputs.
  Avoid contention between the DB9 input and any add-on driver.
- Pins 8, 10 and 12 are shared with Raspberry Pi GPIO and existing control
  circuitry. DETECT is also shared with the existing design. They are not
  general-purpose spare pins; their direction, levels and protocol depend on
  the firmware and attached hardware. Do not drive them without checking the
  firmware for the intended mode.
- Pins 16 and 18 share the board's left and right audio input nets with the
  audio jack. Avoid connecting two driven audio sources at once.
- Pins 22 and 24 expose the board's 3.3 V and 5 V rails; pins 20 and 26 are
  ground. Pins are unfused, so please add appropriate fusing to your design.

## Compatible Add-ons

No add-ons have been designed or tested for the V2 expansion port yet.
An analog add-on is planned, but has not been designed or tested.
