#include "Pwm_Cfg.h"

static Pwm_ChannelConfigType Pwm_Channels[] = {
    { PWM_CHANNEL_LED, BOARD_PWM_PORT, BOARD_PWM_PIN, 1000u, 5000u }
};

const Pwm_ConfigType Pwm_Config = {
    Pwm_Channels,
    (uint8)(sizeof(Pwm_Channels) / sizeof(Pwm_Channels[0]))
};
