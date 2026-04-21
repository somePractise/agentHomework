#include "WdgM_Cfg.h"

static const WdgM_EntityConfigType WdgM_Entities[] = {
    { 0u, 1u, 10u },
};

const WdgM_ConfigType WdgM_Config = {
    WDGM_MODE_SLOW,
    200u,
    50u,
    WdgM_Entities,
    (uint8)(sizeof(WdgM_Entities) / sizeof(WdgM_Entities[0]))
};
