#include "Can_Cfg.h"
#include "Can_Arch.h"

/* R24-11 Can_ControllerConfigType (nested Nominal/Data bit-timing). The old
 * pre-R24-11 flat structure is NOT emitted here - Phase 3 migrated the MCAL
 * to Can_Arch.h. BaudRate is uint16 in kbps; the ARXML bps value is divided
 * by 1000 above to fit the narrower type. */
static const Can_ControllerConfigType Can_Controllers[] = {
    {
        .ControllerId = 0u,
        .Nominal = {
            .BaudRate      = 500u,
            .Prescaler     = 0u,
            .PropSeg       = 2u,
            .PhaseSeg1     = 5u,
            .PhaseSeg2     = 2u,
            .SyncJumpWidth = 1u,
        },
        .Data = {
            .BaudRate      = 2000u,
            .Prescaler     = 0u,
            .PropSeg       = 1u,
            .PhaseSeg1     = 4u,
            .PhaseSeg2     = 3u,
            .SyncJumpWidth = 1u,
        },
        .CanFdEnabled       = TRUE,
        .CanFdBitRateSwitch = TRUE,
    },
};

const Can_ConfigType Can_Config = {
    .ControllerConfig = Can_Controllers,
    .ControllerCount  = (uint8)(sizeof(Can_Controllers) / sizeof(Can_Controllers[0]))
};
