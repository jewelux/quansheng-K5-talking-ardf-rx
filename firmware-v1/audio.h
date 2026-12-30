/* Modified by the LX1WJ project, 2026-12-30: Morse-only ARDF remediation; original notices retained. */
/* Copyright 2023 Dual Tachyon
 * https://github.com/DualTachyon
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 *     Unless required by applicable law or agreed to in writing, software
 *     distributed under the License is distributed on an "AS IS" BASIS,
 *     WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *     See the License for the specific language governing permissions and
 *     limitations under the License.
 */

#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>
#include <stdint.h>

#include "bsp/dp32g030/gpio.h"
#include "driver/gpio.h"

enum BEEP_Type_t
{
	BEEP_NONE = 0,
	BEEP_1KHZ_60MS_OPTIONAL,
	BEEP_500HZ_60MS_DOUBLE_BEEP_OPTIONAL,
	BEEP_440HZ_500MS,
	BEEP_880HZ_200MS,
	BEEP_880HZ_500MS,
	BEEP_500HZ_60MS_DOUBLE_BEEP,
	BEEP_440HZ_40MS_OPTIONAL,
	BEEP_880HZ_40MS_OPTIONAL,
	BEEP_880HZ_60MS_TRIPLE_BEEP
};

typedef enum BEEP_Type_t BEEP_Type_t;

extern BEEP_Type_t       gBeepToPlay;

void AUDIO_PlayBeep(BEEP_Type_t Beep);


static inline void AUDIO_AudioPathOn(void) {
	GPIO_SetBit(&GPIOC->DATA, GPIOC_PIN_AUDIO_PATH);
}

static inline void AUDIO_AudioPathOff(void) {
	GPIO_ClearBit(&GPIOC->DATA, GPIOC_PIN_AUDIO_PATH);
}


#endif
