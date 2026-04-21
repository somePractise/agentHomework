#include "Adc_Cfg.h"

static const Adc_ChannelConfigType Adc_Group0_Channels[ADC_GROUP0_NUM_CHANNELS] = {
    { BOARD_ADC_AN20 }, /* Temperature */
    { BOARD_ADC_AN7 }   /* Voltage */
};

Adc_ValueGroupType Adc_Group0_Results[ADC_GROUP0_NUM_CHANNELS];

static const Adc_GroupConfigType Adc_Groups[] = {
    {
        ADC_GROUP0_ID,
        Adc_Group0_Channels,
        ADC_GROUP0_NUM_CHANNELS,
        Adc_Group0_Results
    }
};

const Adc_ConfigType Adc_Config = {
    Adc_Groups,
    (uint8)(sizeof(Adc_Groups) / sizeof(Adc_Groups[0]))
};
