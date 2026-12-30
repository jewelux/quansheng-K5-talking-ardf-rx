# Quansheng K5 ARDF Morse RX

**Source-only snapshot — experimental firmware, not hardware-tested.** This project is the Morse-and-tone-only successor to the original Talking ARDF receiver project. Spoken feedback, speech synthesis, stored speech data and historical binaries are excluded. No ready-to-flash firmware is distributed. Compilation and software checks do not establish device behaviour or receive-only safety.

## Goal

An accessible 2 m / 70 cm receive-only direction-finding firmware for UV-K5 V1 (DP32G030) and UV-K5 V3 / UV-K1 (PY32F071). Audible feedback is intended to use generated Morse and signal tones only: menu navigation, signal-strength snapshot, held-PTT compass, and sensitivity/attenuation information. No synthesized speech or distributed speech recordings.

## Credits and collaboration history

Jean (LX1WJ) initiated and maintains this project. Dennis Real (DL9CAT) provided the underlying ARDF firmware and RF gain control. Richard (DO9RE) made significant contributions to the original project, especially accessibility requirements, Morse navigation and timing improvements, acoustic direction-finding feedback and compass mode, close-range attenuation, V1/V3 adaptation, and build tooling, including AI-assisted development. His historical work is gratefully acknowledged.

## Accessibility interface

The engine-independent accessibility interface retains Morse as the default output and provides an optional renderer contract for independent future development. No speech engine or data is included. See [Accessibility interface](docs/ACCESSIBILITY-INTERFACE.md) for the API, interruption behaviour and integration requirements.

## Development build: V3

Use the Arm GNU 13.3.Rel1 toolchain with CMake and Ninja. From firmware-v3:

```sh
cmake --preset ARDF-Morse
cmake --build --preset ARDF-Morse
```

The V3 build is experimental. Do not treat compilation or software transmit guards as proof of receive-only behaviour on physical hardware. Hardware validation and release approval are mandatory.

## V1

V1 now uses its own `ENABLE_MORSE` build option and has no voice-chip playback feature. Build from `firmware-v1` with `make ENABLE_MORSE=1 ENABLE_PREVENT_TX=1 ENABLE_LTO=0`. Both V1 and V3 compiled successfully in the preparatory source review, including the linked Morse/snapshot/compass checks. Hardware testing is deferred. Do not flash or treat this experimental source as device-validated firmware.

## Third-Party Notices

This project is based on and informed by open-source alternative firmware work for Quansheng handheld radios.

Referenced upstream projects:

- Dennis DL9CAT — V1 ARDF base:
  [reald/uv-k5-firmware-custom](https://github.com/reald/uv-k5-firmware-custom)
- Dennis DL9CAT — V3 ARDF base (firmware-v3 source):
  [reald/uv-k1-k5v3-firmware-custom](https://github.com/reald/uv-k1-k5v3-firmware-custom) - Apache-2.0
- DualTachyon
  [DualTachyon/uv-k5-firmware](https://github.com/DualTachyon/uv-k5-firmware) - Apache-2.0
- OneOfEleven
  [OneOfEleven/uv-k5-firmware-custom](https://github.com/OneOfEleven/uv-k5-firmware-custom) - Apache-2.0
- egzumer
  [egzumer/uv-k5-firmware-custom](https://github.com/egzumer/uv-k5-firmware-custom) - Apache-2.0
- fagci
  [fagci/uv-k5-firmware-fagci-mod](https://github.com/fagci/uv-k5-firmware-fagci-mod) - Apache-2.0
- rebezhir
  [rebezhir/openquack](https://github.com/rebezhir/openquack) - Apache-2.0
- armel — V3 F4HWN firmware base:
  [armel/uv-k1-k5v3-firmware-custom](https://github.com/armel/uv-k1-k5v3-firmware-custom) - Apache-2.0
- muzkr — upstream V3 contributions:
  [muzkr contributions to uv-k1-k5v3-firmware-custom](https://github.com/armel/uv-k1-k5v3-firmware-custom)
- Tunas1337
  [Tunas1337/UV-K5-Modded-Firmwares](https://github.com/Tunas1337/UV-K5-Modded-Firmwares) - BSD-2-Clause
- qrp73 — K5TOOL flash utility (historical reference; not bundled):
  [qrp73/K5TOOL](https://github.com/qrp73/K5TOOL)

Please retain original copyright and license notices in files derived from upstream sources.


## Licensing

Apache-2.0 for rights properly licensed under that license; preserve all upstream notices and separate third-party license terms. The [third-party license inventory](docs/THIRD-PARTY-NOTICES.md) documents source and dependency provenance, and [runtime license notes](docs/RUNTIME-LICENSES.md) describe additional obligations for any future binary distribution. The speech-free source was reviewed for licensing and provenance; this is not a legal opinion. CHIRP plug-ins and legacy external tools are excluded. See the [hardware acceptance plan](docs/HARDWARE-TESTS.md) for pending tests.
