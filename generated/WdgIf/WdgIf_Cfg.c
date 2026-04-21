#include "WdgIf_Cfg.h"

static const WdgIf_DeviceConfigType WdgIf_Devices[] = {
    { 0u, WDGIF_SLOW_MODE, 200u, 200u, 50u },
};

const WdgIf_ConfigType WdgIf_Config = {
    WdgIf_Devices,
    (uint8)(sizeof(WdgIf_Devices) / sizeof(WdgIf_Devices[0]))
};
