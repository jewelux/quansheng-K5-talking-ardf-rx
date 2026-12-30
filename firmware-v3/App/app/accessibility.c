/* SPDX-License-Identifier: Apache-2.0 */
/* Copyright 2026 LX1WJ project contributors. */
#include "app/accessibility.h"
#include <stddef.h>

static ACCESS_Backend backend;
static bool busy;

bool ACCESS_SetBackend(ACCESS_Backend replacement)
{
    if (busy)
        return false;
    backend = replacement;
    return true;
}

ACCESS_Result ACCESS_PollCancel(void)
{
    return busy ? ACCESS_PlatformPollCancel() : ACCESS_COMPLETE;
}

ACCESS_Result ACCESS_Announce(ACCESS_Event event, const char *text,
                              bool wait_for_release)
{
    if (busy || text == NULL || *text == '\0')
        return ACCESS_UNAVAILABLE;

    const ACCESS_Message message = { event, text };
    ACCESS_Result result;
    busy = true;
    ACCESS_PlatformPrepare(wait_for_release);
    result = backend ? backend(&message) : ACCESS_UNAVAILABLE;
    if (result == ACCESS_UNAVAILABLE)
        result = ACCESS_PlatformMorse(&message);

    /* Do not repeat an accepted or interrupted announcement in Morse. */
    switch (result) {
        case ACCESS_COMPLETE:
        case ACCESS_NAV_UP:
        case ACCESS_NAV_DOWN:
        case ACCESS_NAV_SIDE1:
        case ACCESS_NAV_SIDE2:
        case ACCESS_CANCELLED:
        case ACCESS_UNAVAILABLE:
            break;
        default:
            result = ACCESS_CANCELLED;
            break;
    }
    ACCESS_PlatformFinish(result);
    busy = false;
    return result;
}

/* Largest uint32_t requires ten decimal digits plus the NUL terminator. */
static char *format_unsigned(char *buffer, uint32_t value)
{
    char reversed[10];
    unsigned count = 0;
    do {
        reversed[count++] = (char)('0' + value % 10U);
        value /= 10U;
    } while (value != 0U);

    while (count != 0U)
        *buffer++ = reversed[--count];
    *buffer = '\0';
    return buffer;
}

ACCESS_Result ACCESS_AnnounceNumber(uint32_t value, bool wait_for_release)
{
    char text[11];
    format_unsigned(text, value);
    return ACCESS_Announce(ACCESS_NUMBER, text, wait_for_release);
}

ACCESS_Result ACCESS_AnnounceFrequency10Hz(uint32_t frequency,
                                          bool wait_for_release)
{
    /* Radio frequency in 10 Hz units: MHz with five decimal digits. */
    char text[12];
    char *end = format_unsigned(text, frequency / 100000U);
    *end++ = '.';
    uint32_t fraction = frequency % 100000U;
    for (uint32_t divisor = 10000U; divisor != 0U; divisor /= 10U) {
        *end++ = (char)('0' + fraction / divisor);
        fraction %= divisor;
    }
    *end = '\0';
    return ACCESS_Announce(ACCESS_FREQUENCY, text, wait_for_release);
}
