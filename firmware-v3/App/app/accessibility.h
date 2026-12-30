/* SPDX-License-Identifier: Apache-2.0 */
/* Copyright 2026 LX1WJ project contributors. */
#ifndef APP_ACCESSIBILITY_H
#define APP_ACCESSIBILITY_H
#include <stdbool.h>
#include <stdint.h>

/* Semantic categories independent of any output engine. */
typedef enum {
    ACCESS_TEXT = 0, ACCESS_MENU_LABEL, ACCESS_MENU_VALUE, ACCESS_NUMBER,
    ACCESS_FREQUENCY, ACCESS_CHANNEL, ACCESS_GAIN, ACCESS_MODE, ACCESS_STATUS
} ACCESS_Event;
typedef enum {
    ACCESS_COMPLETE = 0, /* also returned by polling when no key is pressed */
    ACCESS_NAV_UP, ACCESS_NAV_DOWN, ACCESS_NAV_SIDE1, ACCESS_NAV_SIDE2,
    ACCESS_CANCELLED, ACCESS_UNAVAILABLE
} ACCESS_Result;
typedef struct {
    ACCESS_Event event;
    const char *text; /* borrowed NUL-terminated text, valid only during the call */
} ACCESS_Message;

/* Synchronous renderer; must restore audio state on every return path.
 * Return ACCESS_UNAVAILABLE only if no output or audio state change occurred.
 * Poll ACCESS_PollCancel() regularly and return its result after releasing
 * audio resources. Never call ACCESS_Announce() recursively.
 */
typedef ACCESS_Result (*ACCESS_Backend)(const ACCESS_Message *message);

/* Optional independent renderer, registered in foreground initialization.
 * NULL restores the built-in Morse renderer. No backend is registered by the
 * supplied firmware. Returns false while rendering. Foreground only.
 */
bool ACCESS_SetBackend(ACCESS_Backend backend);

/* wait_for_release preserves the existing trigger-key handling. Pass false
 * only when the caller already released the key or prepared menu navigation.
 * All calls are synchronous, foreground only, and use no dynamic allocation.
 */
ACCESS_Result ACCESS_Announce(ACCESS_Event event, const char *text,
                              bool wait_for_release);
ACCESS_Result ACCESS_AnnounceNumber(uint32_t value, bool wait_for_release);
ACCESS_Result ACCESS_AnnounceFrequency10Hz(uint32_t frequency,
                                          bool wait_for_release);

/* Renderer-only cancellation poll. Returns ACCESS_COMPLETE if no key is
 * pending, otherwise a generic navigation/cancellation result. Does not
 * consume input outside an active announcement.
 */
ACCESS_Result ACCESS_PollCancel(void);

/* Internal platform adapter contract (implemented by each firmware).
 * Future renderers use the public API above, not these platform functions.
 */
void ACCESS_PlatformPrepare(bool wait_for_release);
ACCESS_Result ACCESS_PlatformMorse(const ACCESS_Message *message);
ACCESS_Result ACCESS_PlatformPollCancel(void);
void ACCESS_PlatformFinish(ACCESS_Result result);
#endif /* APP_ACCESSIBILITY_H */
