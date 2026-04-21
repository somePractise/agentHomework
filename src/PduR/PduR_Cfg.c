#include "PduR_Cfg.h"

static const PduR_RoutingPathType PduR_Paths[] = {
    { 0u, 0u },
    { 1u, 1u }
};

const PduR_ConfigType PduR_Config = {
    PduR_Paths,
    (uint8)(sizeof(PduR_Paths) / sizeof(PduR_Paths[0]))
};
