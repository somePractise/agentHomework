#include "Can_Cfg.h"
#include "Can.h"

static const Can_ControllerConfigType Can_Controllers[] = {
    { CAN_CONTROLLER_0_ID, CAN_CONTROLLER_0_BAUDRATE, CAN_DEFAULT_SAMPLE_POINT, 1u, 2u, 5u, 2u, 0u,
      1u, 1u, CAN_DEFAULT_DATA_BAUDRATE, CAN_DEFAULT_DATA_SAMPLE_POINT, 1u, 1u, 4u, 3u, 0u },
    { 1u, CAN_CONTROLLER_0_BAUDRATE, CAN_DEFAULT_SAMPLE_POINT, 1u, 2u, 5u, 2u, 0u,
      1u, 1u, CAN_DEFAULT_DATA_BAUDRATE, CAN_DEFAULT_DATA_SAMPLE_POINT, 1u, 1u, 4u, 3u, 0u }
};

const Can_ConfigType Can_Config = {
    Can_Controllers,
    (uint8)(sizeof(Can_Controllers) / sizeof(Can_Controllers[0]))
};
