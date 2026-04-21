#include "CanIf_Cfg.h"

static const CanIf_PduConfigType CanIf_Pdus[] = {
    { CANIF_PDU_ID_DemoStatus, 0x100u, CANIF_HTH_0, CANIF_HRH_0, 1u },
    { CANIF_PDU_ID_DemoCommand, 0x101u, CANIF_HTH_0, CANIF_HRH_0, 0u }
};

const CanIf_ConfigType CanIf_Config = {
    CanIf_Pdus,
    (uint8)(sizeof(CanIf_Pdus) / sizeof(CanIf_Pdus[0]))
};
