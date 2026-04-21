#include "Can_Cfg.h"
#include "Can.h"

static const Can_ControllerConfigType Can_Controllers[] = {
    { 0u, 500000u, 875u, 1u, 2u, 5u, 2u, 0u, 1u, 1u, 2000000u, 800u, 1u, 1u, 4u, 3u, 0u },
};

const Can_ConfigType Can_Config = {
    Can_Controllers,
    (uint8)(sizeof(Can_Controllers) / sizeof(Can_Controllers[0]))
};
