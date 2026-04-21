#include "PduR_Cfg.h"

static const PduR_RoutingPathType PduR_Paths[] = {
    { 0u, 0u, PDUR_UPPER_COM },
    { 1u, 1u, PDUR_UPPER_COM },
    { 2u, 2u, PDUR_UPPER_CANNM },
    { 3u, 3u, PDUR_UPPER_CANNM },
    { 4u, 4u, PDUR_UPPER_CANTP },
    { 5u, 5u, PDUR_UPPER_CANTP },
};

const PduR_ConfigType PduR_Config = {
    PduR_Paths,
    (uint8)(sizeof(PduR_Paths) / sizeof(PduR_Paths[0]))
};
