#include "CanTrcv_Cfg.h"

static const CanTrcv_ChannelConfigType CanTrcv_Channels[] = {
    { 0u, 0u, 0u, ECUM_WKSOURCE_CAN },
};

const CanTrcv_ConfigType CanTrcv_Config = {
    CanTrcv_Channels,
    (uint8)(sizeof(CanTrcv_Channels) / sizeof(CanTrcv_Channels[0]))
};
