# TexElec Firmware Changes

The firmware is based on IanSB's audio-enabled RGBtoHDMI tree at commit
`ceca3d72`. The low-level audio transport remains from that baseline. The
[firmware source diff](firmware-changes-vs-ceca3d72.patch) records the changes
in detail.

- V1 and V2 builds select the corresponding SW1/SW3 button mapping.
- EDID handling validates checksums and CTA block boundaries, distinguishes
  DVI, audio-capable HDMI, no-advertised-audio and unknown states, and protects
  saved HDMI settings when monitor identification fails.
- Monitor and mailbox failures use bounded waits and fallback reporting in
  several paths. Audio actions are gated by monitor capability, with an
  explicit override for unknown capability.
- Display geometry, framebuffer handling and diagnostics were improved; an
  optional filter limits the profile list to relevant 6-bit modes.

A Pi Zero has been tested with a DVI display and with an HDMI audio-capable
display. Missing-display recovery uses a watchdog: in the observed no-monitor
case, the device reset repeatedly until a display was connected. The underlying
capture-loop stall and some malformed-EDID and reconnect cases remain open.

The project also retains known robustness risks around full-capacity file
reads, audio-buffer limits, and some hardware waits. Avoid relying on unattended
recovery or arbitrary large WAV files without further validation.