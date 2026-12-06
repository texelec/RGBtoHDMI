# RGBtoHDMI Product Descriptions

## RGBtoHDMI 6-bit TTL Edition with Audio

Connect vintage TTL video and audio to a modern HDMI display. TexElec's V2
combines a 6-bit RGBtoHDMI interface, input buffer, and audio capture on one
four-layer board.

Connect your computer's audio output separately to the 3.5 mm input. **Audio
requires an HDMI display or receiver that accepts HDMI audio.** A DVI-only
monitor can display video but cannot receive HDMI audio.

The 9-pin video input supports MDA, Hercules, CGA, EGA, and compatible
6-bit-or-less TTL signals. Use the on-screen menu to select a profile and
sub-profile. For monochrome, leave the sub-profile unselected if automatic
switching causes unnecessary resyncing.

A straight-through cable supports many PC compatibles, the Olivetti Prodest
PC1, and Commodore 128 80-column output. Other supported TTL sources may need
custom wiring, including Apple II, IIe, IIc and Laser 128; TRS-80 Model 3;
Spectrum 128, ZX80 and QL; Acorn Atom; Apple Lisa; Aquarius; Camputers Lynx;
Colour Genie; Mac Classic; Oric 1 and Atmos; RML 480Z; and Sam Coupe.
Compatibility depends on the source's signal and wiring; not every system has
been tested by TexElec.

Additional profiles include the Tandy 2000 high-resolution CGA adapter, Tseng
ET3000AX, and OTI VGA/EGA. The upstream project supports more hardware than
this 6-bit TTL board; some sources require additional circuitry. TexElec's
profile selection is tailored to this board, while upstream software may
include profiles for other interfaces.

An HDMI-to-VGA adapter may be used for video with appropriate display
adjustment.

RGBtoHDMI is an open project created by **Ian Bradbury (IanB/IanSB)** and
**David Banks (Hoglet67)**. TexElec's board and firmware are modified versions
of their work, including Ian's TTL buffer and audio-enabled firmware.

- [RGBtoHDMI wiki](https://github.com/hoglet67/RGBtoHDMI/wiki)
- [Audio guide](https://github.com/hoglet67/RGBtoHDMI/wiki/Audio)
- [Original project](https://github.com/hoglet67/RGBtoHDMI)
- [IanSB upstream releases](https://github.com/IanSB/RGBtoHDMI/releases)
- [Product demonstration](https://youtu.be/VUcYIZmQ990)
- [TexElec firmware releases](https://github.com/texelec/RGBtoHDMI/releases):
  select V2. Upstream images may not include the V2 button fix.
- [V2 expansion header for hardware developers](v2-expansion-header.md)

## RGBtoHDMI Audio Add-On for Original RGBtoHDMI

Add HDMI audio capture to the original TexElec 6-bit TTL RGBtoHDMI board.
Connect your computer's audio output to the add-on's 3.5 mm input; the existing
RGBtoHDMI continues to handle video.

**An HDMI display or receiver that accepts audio is required.** DVI-only
monitors can display video but cannot receive HDMI audio.

This add-on is intended for the original V1 TexElec board. The newer V2 board
already has audio built in. Use the V1 audio-enabled firmware: V2 firmware
reverses two button functions on the older board.

Based on the open RGBtoHDMI project by **Ian Bradbury (IanB/IanSB)** and
**David Banks (Hoglet67)**, including Ian's audio work. See the
[project wiki](https://github.com/hoglet67/RGBtoHDMI/wiki) and
[audio guide](https://github.com/hoglet67/RGBtoHDMI/wiki/Audio). Select the V1
download on the [releases page](https://github.com/texelec/RGBtoHDMI/releases).