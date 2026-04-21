/**
 * @file Adc.h
 * @brief ADC Driver - Header File
 */

#ifndef ADC_H
#define ADC_H

#include "Std_Types.h"

#define ADC_SW_MAJOR_VERSION   1u
#define ADC_SW_MINOR_VERSION   0u
#define ADC_SW_PATCH_VERSION   0u

#define ADC_MODULE_ID          123u

typedef uint8 Adc_ChannelType;
typedef uint8 Adc_GroupType;
typedef uint16 Adc_ValueGroupType;

typedef uint8 Adc_StatusType;
#define ADC_IDLE               0u
#define ADC_BUSY               1u
#define ADC_COMPLETED          2u

typedef void (*Adc_GroupNotificationType)(Adc_GroupType Group);

typedef struct {
    Adc_ChannelType ChannelId;
} Adc_ChannelConfigType;

typedef struct {
    Adc_GroupType GroupId;
    const Adc_ChannelConfigType* Channels;
    uint8 NumChannels;
    Adc_ValueGroupType* ResultBuffer;
    Adc_GroupNotificationType Notification;
} Adc_GroupConfigType;

typedef struct {
    const Adc_GroupConfigType* Groups;
    uint8 GroupCount;
} Adc_ConfigType;

void Adc_Init(const Adc_ConfigType* ConfigPtr);
void Adc_StartGroupConversion(Adc_GroupType Group);
void Adc_StopGroupConversion(Adc_GroupType Group);
Adc_StatusType Adc_GetGroupStatus(Adc_GroupType Group);
Std_ReturnType Adc_ReadGroup(Adc_GroupType Group, Adc_ValueGroupType* DataBufferPtr);
Adc_ValueGroupType* Adc_GetStreamLastPointer(Adc_GroupType Group, Adc_ValueGroupType** PtrToSample);
void Adc_EnableGroupNotification(Adc_GroupType Group);
void Adc_DisableGroupNotification(Adc_GroupType Group);

#endif /* ADC_H */
