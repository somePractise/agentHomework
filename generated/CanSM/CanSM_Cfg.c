#include "CanSM_Cfg.h"
#include "CanSM_Types.h"

static const uint8 CanSM_ControllerIds[] = { 0u };

const CanSM_ConfigType CanSM_Config = {
    CANSM_MAX_NETWORKS,
    CanSM_ControllerIds,
    CANSM_BUS_OFF_RECOVERY_TIME_MS,
    CANSM_MAX_BUS_OFF_RECOVERY_ATTEMPTS
};
