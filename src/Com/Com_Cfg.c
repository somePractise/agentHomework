#include "Com_Cfg.h"

static const Com_SignalConfigType Com_Signals[] = {
    { COM_SIGNAL_ID_TempC, COM_PDU_ID_DemoStatus, 0u, 2u },
    { COM_SIGNAL_ID_Vbatt, COM_PDU_ID_DemoStatus, 2u, 2u },
    { COM_SIGNAL_ID_Tick,  COM_PDU_ID_DemoStatus, 4u, 2u },
    { COM_SIGNAL_ID_Flags, COM_PDU_ID_DemoStatus, 6u, 1u },
    { COM_SIGNAL_ID_LedCommand, COM_PDU_ID_DemoCommand, 0u, 1u },
    { COM_SIGNAL_ID_SleepReq, COM_PDU_ID_DemoCommand, 1u, 1u }
};

static const Com_PduConfigType Com_Pdus[] = {
    { COM_PDU_ID_DemoStatus, 8u, 100u, 0u },
    { COM_PDU_ID_DemoCommand, 2u, 0u, 500u }
};

const Com_ConfigType Com_Config = {
    Com_Signals,
    (uint8)(sizeof(Com_Signals) / sizeof(Com_Signals[0])),
    Com_Pdus,
    (uint8)(sizeof(Com_Pdus) / sizeof(Com_Pdus[0]))
};
