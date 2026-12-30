# Engine-independent accessibility interface

## Purpose and scope

This branch separates the existing accessible menu and status announcements from their rendering mechanism. It retains the current generated Morse renderer as the default. The ARDF snapshot and compass tones, radio controls, receive-only configuration, and EEPROM layout are unchanged. No speech engine, speech data, audio samples, external TTS dependency, new speech menu, or optional binary is provided.

The interface builds on the accessibility work in the original project, including Richard (DO9RE)'s contributions to navigation, interruption, timing and acoustic feedback. The implementation is newly written on top of the reviewed Morse-only source, not a restoration of the former speech-specific code.

## API

The same `app/accessibility.h` and `app/accessibility.c` are present in each firmware directory so V1 and V3 can continue to build independently, including in their existing container workflows. Keep both copies byte-identical; CI checks this.

- `ACCESS_Announce(event, text, wait_for_release)` sends a semantic category and a NUL-terminated text payload. Categories identify menu labels and values, status, mode, frequency, channel, gain, numbers and generic text.
- `ACCESS_AnnounceNumber(value, wait_for_release)` and `ACCESS_AnnounceFrequency10Hz(frequency, wait_for_release)` format values without an external library. The frequency is the radio's integer frequency in 10 Hz units; the payload is MHz with five decimal digits.
- `ACCESS_SetBackend(renderer)` is an optional foreground-only registration point. The renderer is not supplied. Passing NULL restores Morse.
- `ACCESS_PollCancel()` must be polled by a renderer during its synchronous call. It returns a generic key/navigation result and does not expose a board-specific key type.
- The result is returned to the calling code and mapped into the existing menu interruption and re-announcement logic by the platform adapter. A renderer must return the actual interruption reason, not restart or navigate independently.

The built-in renderer is called when no optional backend is registered, or when that backend explicitly returns `ACCESS_UNAVAILABLE` **before** starting output or changing audio state. An accepted or interrupted announcement never triggers automatic replay. Invalid or recursive calls are rejected before touching the audio path.

## Future renderer contract

Implement a separately licensed renderer using the `ACCESS_Backend` function signature in the public header. Register it once at foreground initialization after the required hardware resources are ready. The current build does not register one. The callback is synchronous: text and message pointers are borrowed and cannot be retained. No dynamic allocation, queue, ISR invocation, or background task is required or supported by this interface.

A future renderer is responsible for:

1. Interpreting text and event categories (some existing Morse labels are abbreviated).
2. Checking the device's memory/flash budget and suitable audio hardware path.
3. Polling for cancellation at short intervals; returning the corresponding navigation/cancellation result after restoring all audio resources.
4. Restoring receiver audio and registers on every exit and preventing RF transmission.
5. Establishing and documenting provenance and distribution terms for the renderer, data, dependencies and linked runtime.

Do not reintroduce a historical implementation or recordings simply because the interface can accept text. No specific future engine is assumed. The low-level DAC/DMA, storage, text normalization and actual pronunciation support for a new speech engine would be a separate implementation and review, particularly because V1 and V3 use different hardware.

## Verification

Run the portable contract tests against both copies of the dispatcher and perform a source inventory and both firmware builds. The tests cover default output, typed payloads, number/frequency formatting including boundaries, backend registration and fallback, interruption, cancellation polling and reentrancy. No firmware binaries are distributed by CI. Hardware tests remain pending; see [hardware acceptance plan](HARDWARE-TESTS.md). A successful build or an interface test is not a device validation.

The interface is an extension point for independent development in a fork. It does not imply a new collaborator role or a commitment to provide a speech engine.
