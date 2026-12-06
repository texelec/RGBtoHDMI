# TexElec RGBtoHDMI

TexElec's 6-bit TTL RGBtoHDMI converts compatible vintage computer video to
HDMI or DVI and supports HDMI audio. It uses a Raspberry Pi Zero or Zero 2 W.
This repository contains TexElec's modified firmware, based on Ian Bradbury's
audio-enabled RGBtoHDMI work, and upstream hardware reference designs. The original RGBtoHDMI
project was created by Ian Bradbury (IanB/IanSB) and David Banks (Hoglet67).
See the [original project wiki](https://github.com/hoglet67/RGBtoHDMI/wiki)
and [audio guide](https://github.com/hoglet67/RGBtoHDMI/wiki/Audio).

## Choose Your Firmware

| Hardware | SD bundle | Buttons |
| --- | --- | --- |
| V1: original TexElec board, with optional audio add-on | `RGBtoHDMI-TexElec-V1-SD.zip` | Normal SW1/SW3 mapping |
| V2: 6-bit TTL Audio Edition, with onboard audio | `RGBtoHDMI-TexElec-V2-SD.zip` | SW1/SW3 swapped |

Both builds support audio capture when the corresponding audio hardware is
fitted. Connect the computer's audio output separately to the audio input.
Audio requires an HDMI display or receiver that accepts HDMI audio; a DVI-only
monitor can display video but cannot receive HDMI audio. Test tones and WAV
files can play through an audio-capable HDMI output without a capture board.

The ready-to-use SD bundles are in [releases](releases/). Extract the contents
of the appropriate bundle to a freshly formatted microSD card. Do not mix V1
and V2 kernels: the incorrect image reverses two button functions.

## Build

Install Git, CMake 3.x, Ninja, and an ARM GNU Embedded toolchain containing
`arm-none-eabi-gcc` and `arm-none-eabi-objcopy`. Put the toolchain and Ninja
on `PATH`. The commands below were tested with CMake 3.31.5; CMake 4 has not
been validated. From the repository root, configure the two builds separately:

```sh
cmake -S src -B build/v1 -G Ninja -DCMAKE_TOOLCHAIN_FILE=toolchain-arm-none-eabi-rpi.cmake -DCMAKE_BUILD_TYPE=Release -DTEXELEC_SWAP_BUTTONS=OFF
cmake --build build/v1 --target rgb-to-hdmi
cmake -S src -B build/v2 -G Ninja -DCMAKE_TOOLCHAIN_FILE=toolchain-arm-none-eabi-rpi.cmake -DCMAKE_BUILD_TYPE=Release -DTEXELEC_SWAP_BUTTONS=ON
cmake --build build/v2 --target rgb-to-hdmi
```

These commands produce `kernelrpi.img` in each build directory. Each kernel
requires the matching SD-card files from its corresponding bundle; the kernel
alone is not a complete SD-card image. Use the same command syntax from a
terminal on Windows or Linux with the tools installed.

## Hardware And Documentation

- [V2 expansion header](docs/v2-expansion-header.md)
- [Product descriptions](docs/PRODUCT_DESCRIPTIONS.md)
- [Firmware changes and known limitations](docs/CHANGES.md)
- [TexElec releases](https://github.com/texelec/RGBtoHDMI/releases)

The repository includes upstream reference designs and profiles for other
interfaces. Their presence does not establish compatibility with the TexElec
V2 expansion socket.