#include "CanIf_Cfg.h"

static const CanIf_PduConfigType CanIf_Pdus[] = {
    { 0u, 0x100u, 0u, 0u, 1u },
    { 1u, 0x101u, 0u, 0u, 0u },
    { 2u, 0x600u, 0u, 0u, 1u },
    { 3u, 0x600u, 0u, 0u, 0u },
    { 4u, 0x700u, 0u, 0u, 1u },
    { 5u, 0x701u, 0u, 0u, 0u },
};

const CanIf_ConfigType CanIf_Config = {
    CanIf_Pdus,
    (uint8)(sizeof(CanIf_Pdus) / sizeof(CanIf_Pdus[0]))
};
