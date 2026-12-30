/* SPDX-License-Identifier: Apache-2.0 */
/* Copyright 2026 LX1WJ project contributors. */
#include "app/accessibility.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static unsigned prepared, rendered, alternatives, finished, polls;
static bool waited;
static ACCESS_Event event;
static char text[64];
static ACCESS_Result result, alternative_result, poll_result, last_result;
static bool test_reentrancy;

static void remember(const ACCESS_Message *message)
{
    event = message->event;
    assert(strlen(message->text) < sizeof(text));
    strcpy(text, message->text);
}
void ACCESS_PlatformPrepare(bool wait_for_release)
{
    ++prepared; waited = wait_for_release;
}
ACCESS_Result ACCESS_PlatformMorse(const ACCESS_Message *message)
{
    ++rendered; remember(message); return result;
}
ACCESS_Result ACCESS_PlatformPollCancel(void)
{
    ++polls; return poll_result;
}
void ACCESS_PlatformFinish(ACCESS_Result value)
{
    ++finished; last_result = value;
}
static ACCESS_Result alternative(const ACCESS_Message *message)
{
    ++alternatives; remember(message);
    if (test_reentrancy) {
        assert(!ACCESS_SetBackend(NULL));
        assert(ACCESS_Announce(ACCESS_TEXT, "nested", false) == ACCESS_UNAVAILABLE);
        return ACCESS_PollCancel();
    }
    return alternative_result;
}

int main(void)
{
    assert(ACCESS_PollCancel() == ACCESS_COMPLETE && polls == 0);
    assert(ACCESS_Announce(ACCESS_TEXT, NULL, true) == ACCESS_UNAVAILABLE);
    assert(ACCESS_Announce(ACCESS_TEXT, "", false) == ACCESS_UNAVAILABLE);
    assert(prepared == 0 && rendered == 0 && finished == 0);

    assert(ACCESS_Announce(ACCESS_MENU_LABEL, "ARDF", true) == ACCESS_COMPLETE);
    assert(prepared == 1 && rendered == 1 && finished == 1 && waited);
    assert(event == ACCESS_MENU_LABEL && !strcmp(text, "ARDF"));

    assert(ACCESS_AnnounceNumber(0, false) == ACCESS_COMPLETE);
    assert(!waited && event == ACCESS_NUMBER && !strcmp(text, "0"));
    assert(ACCESS_AnnounceNumber(UINT32_MAX, true) == ACCESS_COMPLETE);
    assert(!strcmp(text, "4294967295"));
    assert(ACCESS_AnnounceFrequency10Hz(43309200U, true) == ACCESS_COMPLETE);
    assert(event == ACCESS_FREQUENCY && !strcmp(text, "433.09200"));
    assert(ACCESS_AnnounceFrequency10Hz(0U, true) == ACCESS_COMPLETE);
    assert(!strcmp(text, "0.00000"));
    assert(ACCESS_AnnounceFrequency10Hz(UINT32_MAX, true) == ACCESS_COMPLETE);
    assert(!strcmp(text, "42949.67295"));

    assert(ACCESS_SetBackend(alternative));
    unsigned before = rendered;
    alternative_result = ACCESS_COMPLETE;
    assert(ACCESS_Announce(ACCESS_MENU_VALUE, "ON", true) == ACCESS_COMPLETE);
    assert(alternatives == 1 && rendered == before && !strcmp(text, "ON"));

    const ACCESS_Result interruptions[] = {ACCESS_NAV_UP, ACCESS_NAV_DOWN,
        ACCESS_NAV_SIDE1, ACCESS_NAV_SIDE2, ACCESS_CANCELLED};
    for (unsigned i = 0; i < sizeof(interruptions)/sizeof(interruptions[0]); ++i) {
        alternative_result = interruptions[i];
        assert(ACCESS_Announce(ACCESS_GAIN, "N20", false) == interruptions[i]);
        assert(last_result == interruptions[i] && rendered == before);
    }

    alternative_result = ACCESS_UNAVAILABLE;
    result = ACCESS_NAV_DOWN;
    assert(ACCESS_Announce(ACCESS_STATUS, "TEST", true) == ACCESS_NAV_DOWN);
    assert(rendered == before + 1 && last_result == ACCESS_NAV_DOWN);

    alternative_result = (ACCESS_Result)99;
    assert(ACCESS_Announce(ACCESS_STATUS, "TEST", true) == ACCESS_CANCELLED);
    assert(rendered == before + 1 && last_result == ACCESS_CANCELLED);

    test_reentrancy = true;
    poll_result = ACCESS_NAV_UP;
    assert(ACCESS_Announce(ACCESS_TEXT, "TEST", true) == ACCESS_NAV_UP);
    assert(polls == 1 && rendered == before + 1 && last_result == ACCESS_NAV_UP);
    test_reentrancy = false;

    assert(ACCESS_SetBackend(NULL));
    result = ACCESS_COMPLETE;
    assert(ACCESS_Announce(ACCESS_TEXT, "MORSE", true) == ACCESS_COMPLETE);
    assert(rendered == before + 2 && !strcmp(text, "MORSE"));
    assert(prepared == finished);
    puts("Accessibility contract tests passed.");
    return 0;
}
