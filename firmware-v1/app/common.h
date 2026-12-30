/* Modified by the LX1WJ project, 2026-12-30: Morse-only ARDF remediation; original notices retained. */

#ifndef APP_COMMON_H
#define APP_COMMON_H

#include "functions.h"
#include "settings.h"
#include "ui/ui.h"

void COMMON_KeypadLockToggle();
void COMMON_SwitchVFOs();
void COMMON_SwitchVFOMode();

#ifdef ENABLE_MORSE
void COMMON_PlayChannelMorse(uint8_t channel_save, uint32_t frequency);
void COMMON_PlayCurrentVfoMorse(void);
#endif

#endif
