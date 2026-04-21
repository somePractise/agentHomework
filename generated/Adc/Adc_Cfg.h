/**
 * @file Adc_Cfg.h
 * @brief ADC Driver - Configuration Header
 * @details Generated from ARXML
 */

#ifndef ADC_CFG_H
#define ADC_CFG_H

#include "Adc.h"

#define ADC_MAX_GROUPS          1u
#define ADC_GROUP0_ID           0u
#define ADC_GROUP0_NUM_CHANNELS 2u
#ifndef ADC_HW_ENABLE
#define ADC_HW_ENABLE           1u
#endif

extern const Adc_ConfigType Adc_Config;
extern Adc_ValueGroupType Adc_Group0_Results[ADC_GROUP0_NUM_CHANNELS];

#endif /* ADC_CFG_H */
