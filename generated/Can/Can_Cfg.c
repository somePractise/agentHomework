#include "Can_Cfg.h"
#include "Can_Arch.h"

/* Old flat Can_ControllerConfigType (from Can.h) mapping reference:
 * { ControllerId, BaudRate(bps), SamplePoint(0.1%), SyncJumpWidth, PropSeg,
 *   PhaseSeg1, PhaseSeg2, Prescaler, CanFdEnabled, CanFdBitRateSwitch,
 *   DataBaudRate(bps), DataSamplePoint(0.1%), DataSyncJumpWidth, DataPropSeg,
 *   DataPhaseSeg1, DataPhaseSeg2, DataPrescaler }
 * Original values: { 0, 500000, 875, 1, 2, 5, 2, 0, 1, 1, 2000000, 800, 1, 1, 4, 3, 0 } */
static const Can_ControllerConfigType Can_Controllers[] = {
    {
        .ControllerId       = 0u,
        .Nominal = {
            .BaudRate       = 500u,   /* kbps — 500 kbps classical CAN / FD nominal */
            .Prescaler      = 0u,     /* 0 = computed by iLLD from BaudRate+samplePoint */
            .PropSeg        = 2u,
            .PhaseSeg1      = 5u,
            .PhaseSeg2      = 2u,
            .SyncJumpWidth  = 1u,
        },
        .Data = {
            .BaudRate       = 2000u,  /* kbps — 2 Mbps CAN FD data phase */
            .Prescaler      = 0u,
            .PropSeg        = 1u,
            .PhaseSeg1      = 4u,
            .PhaseSeg2      = 3u,
            .SyncJumpWidth  = 1u,
        },
        .CanFdEnabled       = TRUE,
        .CanFdBitRateSwitch = TRUE,
    },
};

const Can_ConfigType Can_Config = {
    Can_Controllers,
    (uint8)(sizeof(Can_Controllers) / sizeof(Can_Controllers[0]))
};
