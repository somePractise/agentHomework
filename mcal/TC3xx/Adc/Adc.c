/**
 * @file Adc.c
 * @brief ADC Driver - Implementation
 */

#include "Adc.h"
#include "Adc_Cfg.h"
#include "Adc_Reg.h"

static boolean Adc_Initialized = FALSE;
static const Adc_ConfigType* Adc_ConfigPtr = NULL_PTR;
static Adc_StatusType Adc_GroupStatus[ADC_MAX_GROUPS];
static uint8 Adc_GroupNotificationEnabled[ADC_MAX_GROUPS];

#if !ADC_HW_ENABLE
static uint16 Adc_SimCounter = 0u;

static Adc_ValueGroupType Adc_SimulateSample(Adc_ChannelType channel)
{
    uint16 base = (uint16)(channel * 17u);
    Adc_SimCounter++;
    return (Adc_ValueGroupType)((base + Adc_SimCounter) & 0x0FFFu);
}
#endif

void Adc_Init(const Adc_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        return;
    }

    Adc_ConfigPtr = ConfigPtr;
    for (uint8 i = 0u; i < Adc_ConfigPtr->GroupCount; i++) {
        Adc_GroupStatus[i] = ADC_IDLE;
        Adc_GroupNotificationEnabled[i] = 0u;
    }
#if ADC_HW_ENABLE
    VADC->CLC = 0u;
    VADC->G0.QMR0 = 0u;
    VADC->G0.QCTRL0 = 0u;
#endif
    Adc_Initialized = TRUE;
}

void Adc_StartGroupConversion(Adc_GroupType Group)
{
    if (Adc_Initialized == FALSE || Adc_ConfigPtr == NULL_PTR) {
        return;
    }

    if (Group >= Adc_ConfigPtr->GroupCount) {
        return;
    }

    Adc_GroupStatus[Group] = ADC_BUSY;

    const Adc_GroupConfigType* grp = &Adc_ConfigPtr->Groups[Group];
    for (uint8 i = 0u; i < grp->NumChannels; i++) {
#if ADC_HW_ENABLE
        VADC->G0.QINR0 = (uint32)(grp->Channels[i].ChannelId & 0x1Fu);
        VADC->G0.QMR0 |= 1u;
        grp->ResultBuffer[i] = (Adc_ValueGroupType)(VADC->G0.RES[0].SR0 & 0x0FFFu);
#else
        grp->ResultBuffer[i] = Adc_SimulateSample(grp->Channels[i].ChannelId);
#endif
    }

    Adc_GroupStatus[Group] = ADC_COMPLETED;

    if (Adc_GroupNotificationEnabled[Group] != 0u) {
        if (grp->Notification != NULL_PTR) {
            grp->Notification(Group);
        }
    }
}

void Adc_StopGroupConversion(Adc_GroupType Group)
{
    if (Adc_Initialized == FALSE || Adc_ConfigPtr == NULL_PTR) {
        return;
    }

    if (Group < Adc_ConfigPtr->GroupCount) {
        Adc_GroupStatus[Group] = ADC_IDLE;
    }
}

Adc_StatusType Adc_GetGroupStatus(Adc_GroupType Group)
{
    if (Adc_Initialized == FALSE || Adc_ConfigPtr == NULL_PTR) {
        return ADC_IDLE;
    }

    if (Group >= Adc_ConfigPtr->GroupCount) {
        return ADC_IDLE;
    }

    return Adc_GroupStatus[Group];
}

Std_ReturnType Adc_ReadGroup(Adc_GroupType Group, Adc_ValueGroupType* DataBufferPtr)
{
    if (Adc_Initialized == FALSE || DataBufferPtr == NULL_PTR) {
        return E_NOT_OK;
    }

    if (Group >= Adc_ConfigPtr->GroupCount) {
        return E_NOT_OK;
    }

    const Adc_GroupConfigType* grp = &Adc_ConfigPtr->Groups[Group];
    for (uint8 i = 0u; i < grp->NumChannels; i++) {
        DataBufferPtr[i] = grp->ResultBuffer[i];
    }

    return E_OK;
}

Adc_ValueGroupType* Adc_GetStreamLastPointer(Adc_GroupType Group, Adc_ValueGroupType** PtrToSample)
{
    if (Adc_Initialized == FALSE || PtrToSample == NULL_PTR) {
        return NULL_PTR;
    }

    if (Group >= Adc_ConfigPtr->GroupCount) {
        return NULL_PTR;
    }

    *PtrToSample = Adc_ConfigPtr->Groups[Group].ResultBuffer;
    return *PtrToSample;
}

void Adc_EnableGroupNotification(Adc_GroupType Group)
{
    if (Adc_Initialized == FALSE || Adc_ConfigPtr == NULL_PTR) {
        return;
    }

    if (Group < Adc_ConfigPtr->GroupCount) {
        Adc_GroupNotificationEnabled[Group] = 1u;
    }
}

void Adc_DisableGroupNotification(Adc_GroupType Group)
{
    if (Adc_Initialized == FALSE || Adc_ConfigPtr == NULL_PTR) {
        return;
    }

    if (Group < Adc_ConfigPtr->GroupCount) {
        Adc_GroupNotificationEnabled[Group] = 0u;
    }
}
