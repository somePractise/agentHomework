#include "CanTp_Cfg.h"

static uint8 CanTp_TxBuffer_0[256u];
static uint8 CanTp_RxBuffer_0[256u];

static const CanTp_ChannelConfigType CanTp_Channels[] = {
    { 0u, 4u, 5u, CanTp_TxBuffer_0, 256u, CanTp_RxBuffer_0, 256u, 8u, 10u, 1000u, 1000u, 1000u, 1000u, 1000u },
};

const CanTp_ConfigType CanTp_Config = {
    CanTp_Channels,
    (uint8)(sizeof(CanTp_Channels) / sizeof(CanTp_Channels[0]))
};
