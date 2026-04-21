#include "Com_Cfg.h"

static const Com_SignalConfigType Com_Signals[] = {
    { 0u, 0u, 0u, 2u },
    { 1u, 0u, 2u, 2u },
    { 2u, 0u, 4u, 2u },
    { 3u, 0u, 6u, 1u },
    { 4u, 1u, 0u, 1u },
    { 5u, 1u, 1u, 1u },
};

static const Com_PduConfigType Com_Pdus[] = {
    { 0u, 8u, 100u, 0u },
    { 1u, 2u, 0u, 500u },
};

const Com_ConfigType Com_Config = {
    Com_Signals,
    (uint8)(sizeof(Com_Signals) / sizeof(Com_Signals[0])),
    Com_Pdus,
    (uint8)(sizeof(Com_Pdus) / sizeof(Com_Pdus[0]))
};
