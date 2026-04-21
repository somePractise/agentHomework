#include "Adc_Cfg.h"

extern void App_AdcGroup0Notification(Adc_GroupType Group);

static const Adc_ChannelConfigType Adc_Group0_Channels[ADC_GROUP0_NUM_CHANNELS] = {
    { 20u },
    { 7u },
};


Adc_ValueGroupType Adc_Group0_Results[ADC_GROUP0_NUM_CHANNELS];

static const Adc_GroupConfigType Adc_Groups[] = {
    { ADC_GROUP0_ID, Adc_Group0_Channels, ADC_GROUP0_NUM_CHANNELS, Adc_Group0_Results, App_AdcGroup0Notification },
};

const Adc_ConfigType Adc_Config = {
    Adc_Groups,
    (uint8)(sizeof(Adc_Groups) / sizeof(Adc_Groups[0]))
};
