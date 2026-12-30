/* Modified by the LX1WJ project, 2026-12-30: independent accessibility output interface; original notices retained. */
/* Modified by the LX1WJ project, 2026-12-30: Morse-only ARDF remediation; original notices retained. */
#include "app/chFrScanner.h"
#include "audio.h"
#include "functions.h"
#include "misc.h"
#include "settings.h"
#include "ui/ui.h"

#ifdef ENABLE_ARDF
#include "app/ardf.h"
#endif

#ifdef ENABLE_MORSE
#include "app/menu.h"
#include "app/accessibility.h"
#include "external/printf/printf.h"
void COMMON_PlayChannelMorse(const uint8_t channel_save, const uint32_t frequency)
{
    if (IS_MR_CHANNEL(channel_save)) {
        char text[20];
        snprintf(text, sizeof(text), "C%u", (unsigned)(channel_save + 1U));
        (void)ACCESS_Announce(ACCESS_CHANNEL, text, true);
    } else {
        (void)ACCESS_AnnounceFrequency10Hz(frequency, true);
    }
}
void COMMON_PlayCurrentVfoMorse(void)
{
    COMMON_PlayChannelMorse(gTxVfo->CHANNEL_SAVE, gTxVfo->pRX->Frequency);
}
#endif

void COMMON_KeypadLockToggle() 
{

    if (gScreenToDisplay != DISPLAY_MENU)
    {	// toggle the keyboad lock


        gEeprom.KEY_LOCK = !gEeprom.KEY_LOCK;
#ifdef ENABLE_MORSE
        (void)ACCESS_Announce(ACCESS_STATUS, gEeprom.KEY_LOCK ? "LOCK" : "UNLOCK", true);
#endif

        gRequestSaveSettings = true;
    }
}

void COMMON_SwitchVFOs()
{
#ifdef ENABLE_SCAN_RANGES    
    gScanRangeStart = 0;
#endif

#ifdef ENABLE_ARDF
//fixme: can be used with gain remember off

    // vfo switch. undo mistune frequncy shift if active. only necessary if gain remember is active.
    if ( (gSetting_ARDFEnable) && (ARDF_ActVfoHasGainRemember(gEeprom.RX_VFO) != false)
        && (ardf_mistune_active[gEeprom.RX_VFO][gARDFActiveFox] != false) )
    {
        ARDF_UndoMistuneFreq(); // only undo the frequency shift
    }
#endif

    gEeprom.TX_VFO ^= 1;

    if (gEeprom.DUAL_WATCH != DUAL_WATCH_OFF)
        gEeprom.DUAL_WATCH = gEeprom.TX_VFO + 1;

#ifdef ENABLE_ARDF
// fixme. has to be activated later

    // vfo switch. restore mistune frequncy shift if active. only necessary if gain remember is active.
/*    if ( (gSetting_ARDFEnable) && (ARDF_ActVfoHasGainRemember(gEeprom.RX_VFO) != false)
        && (ardf_mistune_active[gEeprom.RX_VFO][gARDFActiveFox] != false) )
    {
        ARDF_DoMistuneFreq(); // only do the frequency shift
    }*/
#endif

    gRequestSaveSettings  = 1;
    gFlagReconfigureVfos  = true;
    gScheduleDualWatch = true;

    gRequestDisplayScreen = DISPLAY_MAIN;

#ifdef ENABLE_ARDF
    if ( gScreenToDisplay == DISPLAY_ARDF )
        gRequestDisplayScreen = DISPLAY_ARDF;
#endif

#ifdef ENABLE_MORSE
    COMMON_PlayCurrentVfoMorse();
#endif

}

void COMMON_SwitchVFOMode()
{
#ifdef ENABLE_NOAA
    if (gEeprom.VFO_OPEN && !IS_NOAA_CHANNEL(gTxVfo->CHANNEL_SAVE))
#else
    if (gEeprom.VFO_OPEN)
#endif
    {

#ifdef ENABLE_ARDF
        ARDF_StopFreqMistune();
#endif

        if (IS_MR_CHANNEL(gTxVfo->CHANNEL_SAVE))
        {	// swap to frequency mode
            gEeprom.ScreenChannel[gEeprom.TX_VFO] = gEeprom.FreqChannel[gEeprom.TX_VFO];
            #ifdef ENABLE_MORSE
                COMMON_PlayChannelMorse(gEeprom.FreqChannel[gEeprom.TX_VFO], gTxVfo->pRX->Frequency);
            #endif
            gRequestSaveVFO            = true;
            gVfoConfigureMode          = VFO_CONFIGURE_RELOAD;
            return;
        }

        uint8_t Channel = RADIO_FindNextChannel(gEeprom.MrChannel[gEeprom.TX_VFO], 1, false, 0);
        if (Channel != 0xFF)
        {	// swap to channel mode
            gEeprom.ScreenChannel[gEeprom.TX_VFO] = Channel;
            #ifdef ENABLE_MORSE
                COMMON_PlayChannelMorse(Channel, gTxVfo->pRX->Frequency);
            #endif
            gRequestSaveVFO     = true;
            gVfoConfigureMode   = VFO_CONFIGURE_RELOAD;
            return;
        }
    }
}
