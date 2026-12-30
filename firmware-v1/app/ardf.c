/* Modified by the LX1WJ project, 2026-12-30: Morse-only ARDF remediation; original notices retained. */
/* Copyright 2024 Dennis Real
 * https://github.com/reald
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

#ifdef ENABLE_ARDF

#include "app/ardf.h"
#include "app/app.h"
#include "driver/bk4819.h"
#include "driver/gpio.h"
#include "driver/st7565.h"
#include "driver/system.h"
#include "audio.h"
#include "bsp/dp32g030/gpio.h"
#include "functions.h"
#include "misc.h"
#include "radio.h"
#include "settings.h"
#include "ui/main.h"
#include "ui/ui.h"
#include "ui/ardf.h"


uint8_t ardf_gain_index[2][ARDF_NUM_FOX_MAX];
uint8_t ardf_gain_index_steps_mistune[2][ARDF_NUM_FOX_MAX];
bool    ardf_mistune_active[2][ARDF_NUM_FOX_MAX];
uint8_t ardf_neg_gain_level[2][ARDF_NUM_FOX_MAX];

// {0x03BE, -7},   //  0 .. 3 5 3 6 ..   0dB  -4dB  0dB  -3dB ..  -7dB original
#define ARDF_ORIG_GAIN_DB -7

t_ardf_gain_table ardf_gain_table[] =
{
/* old measurement
   {0x0000, -90},         //   0 .. 0 0 0 0 .. -27dB -25dB -6dB -32dB .. -90dB
   {0x0020, -85},         //   1 .. 0 1 0 0 .. -27dB -20dB -6dB -32dB .. -85dB
   {0x0128, -80},         //   2 .. 1 1 1 0 .. -24dB -20dB -4dB -32dB .. -80dB
   {0x0060, -75},         //   3 .. 0 3 0 0 .. -27dB -10dB -6dB -32dB .. -75dB
   {0x0202, -70},         //   4 .. 2 0 0 2 .. -19dB -25dB -6dB -20dB .. -70dB
   {0x0081, -65},         //   5 .. 0 4 0 1 .. -27dB  -6dB -6dB -26dB .. -65dB
   {0x0053, -60},         //   6 .. 0 2 2 3 .. -27dB -16dB -2dB -15dB .. -60dB
   {0x00AA, -55},         //   7 .. 0 5 1 2 .. -27dB  -4dB -4dB -20dB .. -55dB
   {0x004E, -50},         //   8 .. 0 2 1 6 .. -27dB -16dB -4dB  -3dB .. -50dB
   {0x02E2, -45},         //   9 .. 2 7 0 2 .. -19dB   0dB -6dB -20dB .. -45dB
   {0x02B3, -40},         //  10 .. 2 5 2 3 .. -19dB  -4dB -2dB -15dB .. -40dB
   {0x0097, -35},         //  11 .. 0 4 2 7 .. -27dB  -6dB -2dB   0dB .. -35dB
   {0x01B7, -30},         //  12 .. 1 5 2 7 .. -24dB  -4dB -2dB   0dB .. -30dB
   {0x0392, -28},         //  13 .. 3 4 2 2 ..   0dB  -6dB -2dB -20dB .. -28dB
   {0x0336, -25},         //  14 .. 3 1 2 6 ..   0dB -20dB -2dB  -3dB .. -25dB
   {0x034F, -20},         //  15 .. 3 2 1 7 ..   0dB -16dB -4dB   0dB .. -20dB
   {0x039C, -15},         //  16 .. 3 4 3 4 ..   0dB  -6dB  0dB  -9dB .. -15dB
   {0x03A7, -10},         //  17 .. 3 5 0 7 ..   0dB  -4dB -6dB   0dB .. -10dB
   {0x03DE, -5},          //  18 .. 3 6 3 6 ..   0dB  -2dB  0dB  -3dB ..  -5dB
   {0x03FF, 0},           //  19 .. 3 7 3 7 ..   0dB   0dB  0dB   0dB ..   0dB */

   /* new measurement uv-k5+ 251215 */
   {0x0000, -79.0}, // 0: 0, -79dB
   {0x0109, -74.0}, // 1: 265, -74dB
   {0x0148, -69.0}, // 2: 328, -69dB
   {0x012A, -64.0}, // 3: 298, -64dB
   {0x0104, -59.0}, // 4: 260, -59dB
   {0x000E, -54.0}, // 5: 14, -54dB
   {0x020D, -49.0}, // 6: 525, -49dB
   {0x020F, -44.0}, // 7: 527, -44dB
   {0x0057, -39.0}, // 8: 87, -39dB
   {0x008D, -34.0}, // 9: 141, -34dB
   {0x00C6, -29.0}, // 10: 198, -29dB
   {0x02FB, -24.0}, // 11: 763, -24dB
   {0x03EB, -19.0}, // 12: 1003, -19dB
   {0x03D4, -14.0}, // 13: 980, -14dB
   {0x03FC, -9.0}, // 14: 1020, -9dB
   {0x03FE, -4.0}, // 15: 1022, -4dB
   {0x03FF, 0.0}, // 16: 1023, 0dB
};

// Negative gain: AF attenuation beyond minimum RF gain (REG_48 values)
// REG_48 format: (bits15:12 ??? | bits11:10 AF_Gain1 | bits9:4 AF_Gain2 | bits3:0 DAC_Gain)
// AF_Gain1: 0=0dB, 1=-6dB, 2=-12dB, 3=-18dB
// AF_Gain2: 0-63, 0=MUTE, 1=-25.5dB ... 63=+5.5dB, 0.5dB/step
// DAC_Gain: 0-15, approx 2dB/step
// Normal default: (11<<12)|(0<<10)|(58<<4)|(8<<0) = 0xB3A8
//
// For the deepest levels we also narrow the IF bandwidth (REG_43)
// to reject more noise energy and reduce effective sensitivity.
// reg43_override: 0 = don't touch REG_43, nonzero = write this value to REG_43

typedef struct {
   uint16_t reg48;           // AF gain register value
   uint16_t reg43_override;  // IF bandwidth override (0 = no change)
} t_ardf_neg_gain_entry;

static const t_ardf_neg_gain_entry ardf_neg_gain_table[ARDF_NEG_GAIN_LEVELS] =
{
   // --- Moderate AF reduction (RF gain already at minimum -79dB) ---
   { (11u << 12) | (0u << 10) | (32u << 4) | (6u << 0), 0 },     // N1: Gain2 roughly -13dB from default, DAC=6
   { (11u << 12) | (1u << 10) | (20u << 4) | (4u << 0), 0 },     // N2: Gain1=-6dB, Gain2 reduced, DAC=4
   { (11u << 12) | (2u << 10) | (12u << 4) | (3u << 0), 0 },     // N3: Gain1=-12dB, Gain2 low, DAC=3

   // --- Strong AF reduction ---
   { (11u << 12) | (3u << 10) | ( 8u << 4) | (2u << 0), 0 },     // N4: Gain1=-18dB, Gain2 very low, DAC=2
   { (11u << 12) | (3u << 10) | ( 4u << 4) | (1u << 0), 0 },     // N5: Gain1=-18dB, Gain2 near-mute, DAC=1
   { ( 0u << 12) | (3u << 10) | ( 3u << 4) | (0u << 0), 0 },     // N6: bits15:12=0, Gain1=-18dB, Gain2~mute, DAC=0

   // --- Near-deaf: combine minimum AF with narrow IF bandwidth ---
   // 0x0058 = IF BW 1.7kHz both strong+weak, BW mode 6.25k, bit3 set
   { ( 0u << 12) | (3u << 10) | ( 2u << 4) | (0u << 0), 0x0058 },// N7: + IF BW 1.7kHz
   { ( 0u << 12) | (3u << 10) | ( 1u << 4) | (0u << 0), 0x0058 },// N8: Gain2 absolute minimum + narrow IF
   // 0x0018 = IF BW 1.7kHz both strong+weak, BW mode 12.5k (tighter), bit3 set
   { ( 0u << 12) | (3u << 10) | ( 1u << 4) | (0u << 0), 0x0018 },// N9: tightest IF + weakest AF
};



uint32_t          gARDFTime10ms = 0;
uint32_t          gARDFFoxDuration10ms = ARDF_DEFAULT_FOX_DURATION;  /* 60s * 100 ticks per second */
uint32_t          gARDFFoxDuration10ms_corr = ARDF_DEFAULT_FOX_DURATION + (ARDF_DEFAULT_FOX_DURATION * ARDF_CLOCK_CORR_TICKS_PER_MIN)/6000;
uint8_t           gARDFNumFoxes = ARDF_DEFAULT_NUM_FOXES;
uint8_t           gARDFActiveFox = 0;
uint8_t           gARDFGainRemember = ARDF_DEFAULT_GAIN_REMEMBER; /* remember gain on VFO 1 by default. */
uint8_t           gARDFCycleEndBeep_s = ARDF_CYCLE_END_BEEP_S_DEFAULT;
bool              gARDFDFSimpleMode = false;
bool              gARDFPlayEndBeep = false;
unsigned int      gARDFRssiMax = 0; /* max rssi of last half second */
uint8_t           gARDFMemModeFreqToggleCnt_s = 0; /* toggle memory bank/frequency display every x s */
bool              gARDFRequestSaveEEPROM = false;
int16_t           gARDFClockCorrAddTicksPerMin = ARDF_CLOCK_CORR_TICKS_PER_MIN;
int8_t            gARDFMistuneFreqRaw = ARDF_GAIN_MISTUNE_HZ_DEFAULT/ARDF_MISTUNE_RES_HZ;
uint8_t           gARDFMistuneAddGainIdxSteps = ARDF_GAIN_INDEX_ADD_STEPS_MISTUNE_DEFAULT;
uint8_t           gARDFSnapshotSpeed = ARDF_SNAPSHOT_SPEED_DEFAULT;
uint8_t           gARDFUpDownMode = ARDF_UPDOWN_GAIN;  // UP/DOWN mode: 0=gain, 1=squelch, 2=frequency
#ifdef ARDF_ENABLE_SHOW_DEBUG_DATA
int16_t           gARDFdebug = 0;
int16_t           gARDFdebug2 = 0;
#endif

#ifdef ENABLE_MORSE
#include "app/menu.h"
#endif

static uint8_t ARDF_DFSimpleAudio_dBmToBarLevel(int16_t dBm)
{
   int16_t rssi_dBm = dBm + dBmCorrTable[gRxVfo->Band];

   rssi_dBm = -rssi_dBm;

   if ( rssi_dBm > 141 )
      rssi_dBm = 141;
   if ( rssi_dBm < 53 )
      rssi_dBm = 53;

   if ( rssi_dBm >= 93 )
      return map(rssi_dBm, 141, 93, 1, 9);

   return 9;
}

static uint8_t ARDF_DFSimpleAudio_GetLevelFromdBm(int16_t rssi_dBm)
{
   if ( rssi_dBm < -125 )
      return 0;

   return ARDF_DFSimpleAudio_dBmToBarLevel(rssi_dBm);
}

static void ARDF_PlaySingleSnapshotBeep(uint8_t level)
{
   const uint8_t old_beep_control = gEeprom.BEEP_CONTROL;

   gEeprom.BEEP_CONTROL = 1;

   if ( level <= 3 )
      AUDIO_PlayBeep(BEEP_440HZ_40MS_OPTIONAL);
   else if ( level <= 6 )
      AUDIO_PlayBeep(BEEP_880HZ_40MS_OPTIONAL);
   else
      AUDIO_PlayBeep(BEEP_1KHZ_60MS_OPTIONAL);

   gEeprom.BEEP_CONTROL = old_beep_control;
}

static uint16_t ARDF_SnapshotBeepGapMs(void)
{
   static const uint16_t gaps[ARDF_SNAPSHOT_SPEED_MAX] = {
      110, 70, 34, 14, 4
   };

   return gaps[(gARDFSnapshotSpeed > 0 ? gARDFSnapshotSpeed : 1) - 1];
}

static uint16_t ARDF_SnapshotGroupGapMs(void)
{
   static const uint16_t gaps[ARDF_SNAPSHOT_SPEED_MAX] = {
      260, 185, 120, 82, 64
   };

   return gaps[(gARDFSnapshotSpeed > 0 ? gARDFSnapshotSpeed : 1) - 1];
}

static void ARDF_PlaySnapshotSpeedFeedback(void)
{
   const uint8_t old_beep_control = gEeprom.BEEP_CONTROL;

   gARDFPlayEndBeep = true;
   gEeprom.BEEP_CONTROL = 1;

   for ( uint8_t i = 0; i < gARDFSnapshotSpeed; i++ )
   {
      AUDIO_PlayBeep(BEEP_1KHZ_60MS_OPTIONAL);
      SYSTEM_DelayMs(50);
   }

   gEeprom.BEEP_CONTROL = old_beep_control;
   gARDFPlayEndBeep = false;
   BK4819_TurnsOffTones_TurnsOnRX();
   RADIO_SetModulation(gRxVfo->Modulation);
   AUDIO_AudioPathOn();
   gEnableSpeaker = true;
   SYSTEM_DelayMs(10);
   APP_StartListening(gMonitor ? FUNCTION_MONITOR : FUNCTION_RECEIVE);
   ARDF_ActivateGainIndex();
   gARDFRssiMax = BK4819_GetRSSI();
}

void ARDF_PlaySnapshot(void)
{
   uint8_t level;
   uint8_t remaining;

   if ( !gSetting_ARDFEnable )
      return;

   level = ARDF_DFSimpleAudio_GetLevelFromdBm((gARDFRssiMax / 2) - 160);

   gARDFPlayEndBeep = true;

   if ( level == 0 )
   {
      AUDIO_PlayBeep(BEEP_500HZ_60MS_DOUBLE_BEEP);
   }
   else
   {
      remaining = level;

      while ( remaining > 0 )
      {
         const uint8_t group_count = (remaining > 3) ? 3 : remaining;

         for ( uint8_t i = 0; i < group_count; i++ )
         {
            ARDF_PlaySingleSnapshotBeep(level);
            SYSTEM_DelayMs(ARDF_SnapshotBeepGapMs());
         }

         remaining -= group_count;

         if ( remaining > 0 )
            SYSTEM_DelayMs(ARDF_SnapshotGroupGapMs());
      }
   }

   gARDFPlayEndBeep = false;
   BK4819_TurnsOffTones_TurnsOnRX();
   RADIO_SetModulation(gRxVfo->Modulation);
   AUDIO_AudioPathOn();
   gEnableSpeaker = true;
   SYSTEM_DelayMs(10);
   APP_StartListening(gMonitor ? FUNCTION_MONITOR : FUNCTION_RECEIVE);
   ARDF_ActivateGainIndex();
   gARDFRssiMax = BK4819_GetRSSI();
}

void ARDF_SnapshotSpeedIncr(void)
{
   if ( gARDFSnapshotSpeed < ARDF_SNAPSHOT_SPEED_MAX )
   {
      gARDFSnapshotSpeed++;
      gARDFRequestSaveEEPROM = true;
   }

   ARDF_PlaySnapshotSpeedFeedback();
#ifdef ENABLE_MORSE
   MENU_PlayMorseNumber(gARDFSnapshotSpeed);
#endif
}

void ARDF_SnapshotSpeedDecr(void)
{
   if ( gARDFSnapshotSpeed > 1 )
   {
      gARDFSnapshotSpeed--;
      gARDFRequestSaveEEPROM = true;
   }

   ARDF_PlaySnapshotSpeedFeedback();
#ifdef ENABLE_MORSE
   MENU_PlayMorseNumber(gARDFSnapshotSpeed);
#endif
}



void ARDF_CompassMode(void)
{
   // Continuous RSSI-to-tone compass mode.
   // Uses time-slicing: briefly switches to RX to read RSSI, then
   // plays a tone whose frequency represents signal strength.
   // Audio path stays enabled throughout to avoid amplifier settle issues.
   // Runs while PTT is held; returns when PTT is released.

   // Tone frequency mapping: RSSI dBm range to audible Hz range
   #define COMPASS_FREQ_MIN_HZ   300   // tone at weakest signal
   #define COMPASS_FREQ_MAX_HZ   2400  // tone at strongest signal
   #define COMPASS_RSSI_MIN_DBM  (-130) // weakest signal (dBm)
   #define COMPASS_RSSI_MAX_DBM  (-50)  // strongest signal (dBm)
   #define COMPASS_FREQ_SPAN     (COMPASS_FREQ_MAX_HZ - COMPASS_FREQ_MIN_HZ)
   #define COMPASS_RSSI_SPAN     (COMPASS_RSSI_MAX_DBM - COMPASS_RSSI_MIN_DBM)

   #define COMPASS_TONE_MS       60    // audible tone pulse duration
   #define COMPASS_RX_SETTLE_MS  30    // time for RSSI to stabilize

   uint16_t tone_cfg = BK4819_ReadRegister(BK4819_REG_71);
   uint16_t af_gain_cfg = BK4819_ReadRegister(BK4819_REG_48);

   // Set a fixed AF DAC gain for consistent compass tone volume
   BK4819_WriteRegister(BK4819_REG_48,
      (11u << 12) |
      ( 0u << 10) |
      (58u <<  4) |
      ( 8u <<  0));

   // Keep audio path enabled throughout the loop to avoid amplifier
   // power-up settling issues that caused silence after the first tone.
   AUDIO_AudioPathOn();

   while (!GPIO_CheckBit(&GPIOC->DATA, GPIOC_PIN_PTT))
   {
      // --- Phase 1: Switch to RX mode and read RSSI ---
      BK4819_EnterTxMute();
      BK4819_WriteRegister(BK4819_REG_70, 0);
      BK4819_WriteRegister(BK4819_REG_30, 0);
      BK4819_WriteRegister(BK4819_REG_30,
         BK4819_REG_30_ENABLE_VCO_CALIB |
         BK4819_REG_30_ENABLE_RX_LINK   |
         BK4819_REG_30_ENABLE_AF_DAC    |
         BK4819_REG_30_ENABLE_DISC_MODE |
         BK4819_REG_30_ENABLE_PLL_VCO   |
         BK4819_REG_30_ENABLE_RX_DSP);
      BK4819_SetAF(BK4819_AF_MUTE);       // mute AF during RX phase
      SYSTEM_DelayMs(COMPASS_RX_SETTLE_MS);

      uint16_t rssi_raw = BK4819_GetRSSI();
      int16_t  rssi_dBm = (rssi_raw / 2) - 160;

      // Map RSSI to tone frequency
      int16_t freq = COMPASS_FREQ_MIN_HZ +
                     ((rssi_dBm - COMPASS_RSSI_MIN_DBM) * COMPASS_FREQ_SPAN / COMPASS_RSSI_SPAN);
      if (freq < COMPASS_FREQ_MIN_HZ)  freq = COMPASS_FREQ_MIN_HZ;
      if (freq > COMPASS_FREQ_MAX_HZ)  freq = COMPASS_FREQ_MAX_HZ;

      // --- Phase 2: Play tone pulse ---
      BK4819_PlayTone((uint16_t)freq, true);
      SYSTEM_DelayMs(2);
      BK4819_ExitTxMute();
      SYSTEM_DelayMs(COMPASS_TONE_MS);
      BK4819_EnterTxMute();
   }

   // Teardown: restore original state
   BK4819_EnterTxMute();
   BK4819_WriteRegister(BK4819_REG_71, tone_cfg);
   BK4819_TurnsOffTones_TurnsOnRX();
   RADIO_SetModulation(gRxVfo->Modulation);
   // Restore AF gain after RADIO_SetModulation (which forces DAC gain to 0xF)
   BK4819_WriteRegister(BK4819_REG_48, af_gain_cfg);
   AUDIO_AudioPathOn();
   gEnableSpeaker = true;
   SYSTEM_DelayMs(10);
   APP_StartListening(gMonitor ? FUNCTION_MONITOR : FUNCTION_RECEIVE);
   ARDF_ActivateGainIndex();
   gARDFRssiMax = BK4819_GetRSSI();
}


void ARDF_10ms(void)
{
   uint8_t vfo = gEeprom.RX_VFO;
   static uint16_t rssimaxhold_cnt = 0;
   rssimaxhold_cnt++;

   if ( gARDFTime10ms >= gARDFFoxDuration10ms_corr )
   {
      // new fox cycle
      gARDFTime10ms = 0;


      // clean up old fox: undo mistune frequncy shift if active. only necessary if gain remember is active.
      if ( (gSetting_ARDFEnable) && (ARDF_ActVfoHasGainRemember(vfo) != false)
           && (ardf_mistune_active[vfo][gARDFActiveFox] != false) )
      {
         ARDF_UndoMistuneFreq(); // only undo the frequency shift. mistuning will be restored if fox becomes active again
      }


      // switch to next fox
      if ( (gARDFActiveFox + 1) >= gARDFNumFoxes ) // gARDFNumFoxes can be 0 if timing is disabled
      {
         gARDFActiveFox = 0;
      }
      else
      {
         gARDFActiveFox++;
      }

      if ( gSetting_ARDFEnable )
      {
         // recall last gain index if needed
         ARDF_ActivateGainIndex();

         // restore mistuning if gain remember is active
         if ( (ARDF_ActVfoHasGainRemember(vfo) != false)
              && (ardf_mistune_active[vfo][gARDFActiveFox] != false) )
         {
            ARDF_DoMistuneFreq();
         }

#ifdef ENABLE_MORSE
         if ( gARDFNumFoxes > 0 )
            MENU_PlayMorseNumber(gARDFActiveFox + 1);
#endif
      }
      
      if ( gScreenToDisplay == DISPLAY_ARDF )
      {
         // update complete screen
         UI_DisplayARDF();
      }   

   }
   else if ( (gScreenToDisplay == DISPLAY_ARDF) && ( (gARDFTime10ms % 20) == 0) )
   {
      // update most important values ~5 times per second
      if ( gARDFNumFoxes > 0 )
      {
         UI_DisplayARDF_Timer();
      }

      if ( rssimaxhold_cnt >= 80 )
      {
         // reset max level after 0.8s
         gARDFRssiMax = BK4819_GetRSSI();
      }
      UI_DisplayARDF_RSSI();

#ifdef ARDF_ENABLE_SHOW_DEBUG_DATA
      UI_DisplayARDF_Debug();
#elif defined(ENABLE_AGC_SHOW_DATA)
      UI_MAIN_PrintAGC(true);
#else
      center_line = CENTER_LINE_RSSI;

      if ( gARDFDFSimpleMode != false )
      {
         Ui_DisplayARDF_RSSIBar_Simple();
      }
      else if( !(gLowBattery && !gLowBatteryConfirmed) )
      {
         DisplayRSSIBar(true);
      }

#endif

   }
   else if ( (gScreenToDisplay == DISPLAY_ARDF) && ( (gARDFTime10ms % 5) == 0) )
   {
      // reduce call rate if i2c traffic is too high
      unsigned int rssi = BK4819_GetRSSI();
      if ( rssi > gARDFRssiMax )
      {
         gARDFRssiMax = rssi;
         rssimaxhold_cnt = 0;
      }
   }

}



void ARDF_500ms(void)
{
   static uint8_t u8Secnd = 0;

   if ( gSetting_ARDFEnable && gScreenToDisplay==DISPLAY_MAIN )
   {
      // switch to ardf screen
      GUI_SelectNextDisplay(DISPLAY_ARDF);
   }
   else if ( !gSetting_ARDFEnable && gScreenToDisplay==DISPLAY_ARDF )
   {
      // ARDF is off now. switch back to main screen
      GUI_SelectNextDisplay(DISPLAY_MAIN);
   }


   u8Secnd++;
   
   if ( u8Secnd >= 2 )
   {

      // update status bar every second
      gUpdateStatus = 1;
      u8Secnd = 0;

      // counter for memory mode / frequency display toggle
      gARDFMemModeFreqToggleCnt_s++;

      if ( (gScreenToDisplay==DISPLAY_ARDF)
            && (gARDFMemModeFreqToggleCnt_s == ARDF_MEM_MODE_FREQ_TOGGLE_S) )
      {
         // screen update only really necessary in memory mode
         UI_DisplayARDF_FreqCh();
      }
      else if ( (gScreenToDisplay==DISPLAY_ARDF)
                 && (gARDFMemModeFreqToggleCnt_s >= (2 * ARDF_MEM_MODE_FREQ_TOGGLE_S)) )
      {
         gARDFMemModeFreqToggleCnt_s = 0;
         // screen update only really necessary in memory mode
         // UI_DisplayARDF_FreqCh(); // frequency update would be sufficient but problems deleting pixels
         UI_DisplayARDF();
      }


      // generate fox cycle end signal

      if ( (gScreenToDisplay==DISPLAY_ARDF)
           && (gARDFNumFoxes > 0)
           && (gARDFCycleEndBeep_s != 0)
           && (ARDF_GetRestTime_s() == gARDFCycleEndBeep_s) )
      {
         gARDFPlayEndBeep = true;
         AUDIO_PlayBeep( BEEP_880HZ_60MS_TRIPLE_BEEP );
         gARDFPlayEndBeep = false;
      }

   }

   if ( gARDFRequestSaveEEPROM != false )
   {
      // save ARDF settings to eeprom
      gARDFRequestSaveEEPROM = false;
      SETTINGS_SaveARDF();
   }

}



void ARDF_init(void)
{
   uint8_t gain_index = ARDF_GAIN_INDEX_DEFAULT;

   if ( gARDFDFSimpleMode != false )
   {
      gain_index = ARDF_GAIN_INDEX_DF_SIMPLE;
   }

   for ( uint8_t i=0; i<ARDF_NUM_FOX_MAX; i++ )
   {
      ardf_gain_index[0][i] = gain_index;
      ardf_gain_index[1][i] = gain_index;
      ardf_gain_index_steps_mistune[0][i] = 0;
      ardf_gain_index_steps_mistune[1][i] = 0;
      ardf_mistune_active[0][i] = false;
      ardf_mistune_active[1][i] = false;
      ardf_neg_gain_level[0][i] = 0;
      ardf_neg_gain_level[1][i] = 0;
   }

}



void ARDF_GainIncr(void)
{
   uint8_t vfo = gEeprom.RX_VFO;
   uint8_t activefox = gARDFActiveFox;
   
   if ( ARDF_ActVfoHasGainRemember(vfo) == false )
   {
      // do not remember fox gains on this vfo
      activefox = 0;
   }


   if ( ardf_neg_gain_level[vfo][activefox] > 0 )
   {
      // exit negative gain territory first
      ardf_neg_gain_level[vfo][activefox]--;
   }
   else if ( (ardf_mistune_active[vfo][activefox] != false)
        && (ardf_gain_index[vfo][activefox] == ardf_gain_index_steps_mistune[vfo][activefox])
      )
   {
      // step reached. leave mistuning
      ARDF_StopFreqMistune();
   }
   else if ( ardf_gain_index[vfo][activefox] < (sizeof(ardf_gain_table)/sizeof(t_ardf_gain_table))-1 )
   {
      ardf_gain_index[vfo][activefox]++;
   }
   else
   {
      // upper boundary already reached. do nothing
   }

}



void ARDF_GainDecr(void)
{
   uint8_t vfo = gEeprom.RX_VFO;
   uint8_t activefox = gARDFActiveFox;

   if ( ARDF_ActVfoHasGainRemember(vfo) == false )
   {
      // do not remember fox gains on this vfo
      activefox = 0;
   }


   if ( ardf_neg_gain_level[vfo][activefox] > 0
        && ardf_neg_gain_level[vfo][activefox] < ARDF_NEG_GAIN_LEVELS )
   {
      // already in negative gain territory, go deeper
      ardf_neg_gain_level[vfo][activefox]++;
   }
   else if ( ardf_gain_index[vfo][activefox] > 0 )
   {
      ardf_gain_index[vfo][activefox]--;
   }
   else if ( (ardf_gain_index[vfo][activefox] == 0)
             && (ardf_neg_gain_level[vfo][activefox] == 0)
             && (gARDFMistuneFreqRaw != 0)
             && (ardf_mistune_active[vfo][activefox] == false) 
           )
   {
      // enable mistuning
      ardf_mistune_active[vfo][activefox] = true;
      ardf_gain_index[vfo][activefox] = gARDFMistuneAddGainIdxSteps;
      ardf_gain_index_steps_mistune[vfo][activefox] = gARDFMistuneAddGainIdxSteps;

      // mistune frequency
      ARDF_DoMistuneFreq();
   }
   else if ( ardf_gain_index[vfo][activefox] == 0
             && ardf_neg_gain_level[vfo][activefox] == 0 )
   {
      // at minimum RF gain, enter negative gain territory
      ardf_neg_gain_level[vfo][activefox] = 1;
   }
   else
   {
      // min gain finally reached. do nothing
   }

}



uint8_t ARDF_Get_GainIndex(uint8_t vfo)
{
   if ( ARDF_ActVfoHasGainRemember(vfo) == false )
   {
      // remember fox gains not on this vfo
      return ardf_gain_index[vfo][0];
   }
   else
   {
      return ardf_gain_index[vfo][gARDFActiveFox];
   }

}



uint8_t ARDF_Get_NegGainLevel(uint8_t vfo)
{
   if ( ARDF_ActVfoHasGainRemember(vfo) == false )
   {
      return ardf_neg_gain_level[vfo][0];
   }
   else
   {
      return ardf_neg_gain_level[vfo][gARDFActiveFox];
   }
}



bool ARDF_ActVfoHasGainRemember(uint8_t vfo)
{
   /* "OFF", 0
      "VFO A", 1
      "VFO B", 2
      "BOTH" 3 */
   
   if ( (vfo+1) & gARDFGainRemember )
   {
      return true;
   }
   else
   {
      return false;
   }

}



void ARDF_ActivateGainIndex(void)
{
   uint8_t vfo = gEeprom.RX_VFO;
   BK4819_WriteRegister( BK4819_REG_13, ardf_gain_table[ ARDF_Get_GainIndex(vfo) ].reg_val );

   uint8_t neg_level = ARDF_Get_NegGainLevel(vfo);
   if ( neg_level > 0 && neg_level <= ARDF_NEG_GAIN_LEVELS )
   {
      const t_ardf_neg_gain_entry *entry = &ardf_neg_gain_table[neg_level - 1];

      // apply additional AF attenuation for negative gain
      BK4819_WriteRegister( BK4819_REG_48, entry->reg48 );

      // apply IF bandwidth override if specified
      if ( entry->reg43_override != 0 )
      {
         BK4819_WriteRegister( BK4819_REG_43, entry->reg43_override );
      }
   }
   else
   {
      // restore normal AF gain
      BK4819_WriteRegister(BK4819_REG_48,
         (11u << 12) |
         ( 0u << 10) |
         (gEeprom.VOLUME_GAIN << 4) |
         (gEeprom.DAC_GAIN    << 0));

      // restore normal IF bandwidth
      BK4819_SetFilterBandwidth(gRxVfo->CHANNEL_BANDWIDTH, true);
   }

   gARDFRssiMax = 0;
   gUpdateDisplay = true;
}



int32_t ARDF_GetRestTime_s(void)
{
   return (int32_t)(gARDFFoxDuration10ms - gARDFTime10ms * gARDFFoxDuration10ms/gARDFFoxDuration10ms_corr )/100;
}



int8_t ARDF_Get_GainDiff(void)
{
   return ARDF_ORIG_GAIN_DB - ardf_gain_table[ ARDF_Get_GainIndex(gEeprom.RX_VFO) ].gain_dB;
}



void ARDF_DoMistuneFreq(void)
{
   uint32_t frequency = gTxVfo->freq_config_RX.Frequency + (gARDFMistuneFreqRaw*ARDF_MISTUNE_RES_HZ/10);

   if ( RX_freq_check(frequency) < 0 )
   {
      // frequency not allowed
      gBeepToPlay = BEEP_500HZ_60MS_DOUBLE_BEEP_OPTIONAL;
      return;
   }

   gTxVfo->freq_config_RX.Frequency = frequency;
   BK4819_SetFrequency(frequency);
   // not gRequestSaveChannel = 1 because mistuning must not be saved!

   uint16_t reg = BK4819_ReadRegister(BK4819_REG_30);
   BK4819_WriteRegister(BK4819_REG_30, reg & ~BK4819_REG_30_ENABLE_VCO_CALIB);
   BK4819_WriteRegister(BK4819_REG_30, reg);

   return;
}



void ARDF_UndoMistuneFreq(void)
{
   uint32_t frequency = gTxVfo->freq_config_RX.Frequency - (gARDFMistuneFreqRaw*ARDF_MISTUNE_RES_HZ/10);

   if ( RX_freq_check(frequency) < 0 )
   {
      // frequency not allowed
      gBeepToPlay = BEEP_500HZ_60MS_DOUBLE_BEEP_OPTIONAL;
      return;
   }
   gTxVfo->freq_config_RX.Frequency = frequency;
   BK4819_SetFrequency(frequency);
   // not gRequestSaveChannel = 1 because mistuning must not be saved!


   uint16_t reg = BK4819_ReadRegister(BK4819_REG_30);
   BK4819_WriteRegister(BK4819_REG_30, reg & ~BK4819_REG_30_ENABLE_VCO_CALIB);
   BK4819_WriteRegister(BK4819_REG_30, reg);

   return;

}



void ARDF_StopFreqMistune(void)
{
   // stop frequency mistuning if active

   uint8_t vfo = gEeprom.RX_VFO;
   uint8_t activefox = gARDFActiveFox;

   if ( ARDF_ActVfoHasGainRemember(vfo) == false )
   {
      // do not remember fox gains on this vfo
      activefox = 0;
   }

   if ( (gSetting_ARDFEnable) && (ardf_mistune_active[vfo][activefox] != false) )
   {
      // frequency mistuning active. disable everything
      ARDF_UndoMistuneFreq();

      ardf_mistune_active[vfo][activefox] = false;
      ardf_gain_index[vfo][activefox] = 0;
      ardf_gain_index_steps_mistune[vfo][activefox] = 0;
      ardf_neg_gain_level[vfo][activefox] = 0;
   }


   return;
}


#endif
