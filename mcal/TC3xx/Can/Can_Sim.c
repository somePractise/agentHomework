/**
 * @file Can_Sim.c
 * @brief CAN Driver - Host test simulation helpers
 */

#include "Can_Sim.h"
#include "Can.h"
#include "Can_Reg.h"

#ifdef MCAL_HOST_TEST
#include <string.h>

extern volatile Can_NodeType Can_HalNodes[];
extern volatile Can_MoType Can_HalMos[][CAN_MAX_MO_PER_CONTROLLER];

void Can_Sim_InjectRxFrame(uint8 ControllerId, uint8 MoIndex, uint32 CanId, const uint8* data, uint8 length)
{
    if (ControllerId >= CAN_MAX_CONTROLLERS || MoIndex >= CAN_MAX_MO_PER_CONTROLLER) {
        return;
    }

    volatile Can_NodeType* node = &Can_HalNodes[ControllerId];
    volatile Can_MoType* mo = &Can_HalMos[ControllerId][MoIndex];

    /* Fill arbitration */
    mo->MOAR.B.ID = CanId;
    mo->MOAR.B.IDE = (CanId > 0x7FFu) ? 1u : 0u;

    /* Set DLC and data */
    uint8 dlc = (length <= 8u) ? length : 8u;
    mo->MOFCR.B.DLC = dlc;
    mo->MOFCR.B.EDL = (length > 8u) ? 1u : 0u;

    for (uint8 i = 0u; i < 4u; i++) {
        mo->MODATAL.B[i] = (i < dlc && data != NULL) ? data[i] : 0u;
    }
    for (uint8 i = 0u; i < 4u; i++) {
        mo->MODATAH.B[i] = (i + 4u < dlc && data != NULL) ? data[i + 4u] : 0u;
    }

    /* Flag new data and node RXOK */
    mo->MOSTAT.B.NEWDAT = 1u;
    node->NSR.B.RXOK = 1u;

    /* Call ISR to process */
    Can_IsrHandler(ControllerId);

    /* Clear RXOK to avoid repeated processing */
    node->NSR.B.RXOK = 0u;
}

void Can_Sim_CompleteTx(uint8 ControllerId, uint8 MoIndex)
{
    if (ControllerId >= CAN_MAX_CONTROLLERS) {
        return;
    }

    volatile Can_NodeType* node = &Can_HalNodes[ControllerId];

    /* Set TXOK and call ISR */
    node->NSR.B.TXOK = 1u;
    Can_IsrHandler(ControllerId);
    node->NSR.B.TXOK = 0u;
}

void Can_Sim_SetBusOff(uint8 ControllerId)
{
    if (ControllerId >= CAN_MAX_CONTROLLERS) {
        return;
    }

    volatile Can_NodeType* node = &Can_HalNodes[ControllerId];
    node->NSR.B.BOFF = 1u;
    node->NSR.B.ALERT = 1u;
    Can_IsrHandler(ControllerId);
}

void Can_Sim_ClearBusOff(uint8 ControllerId)
{
    if (ControllerId >= CAN_MAX_CONTROLLERS) {
        return;
    }

    volatile Can_NodeType* node = &Can_HalNodes[ControllerId];
    node->NSR.B.BOFF = 0u;
    node->NSR.B.ALERT = 0u;
    node->ECR = 0u; /* reset error counters */
}

void Can_Sim_TriggerWakeup(uint8 ControllerId)
{
    if (ControllerId >= CAN_MAX_CONTROLLERS) {
        return;
    }

    volatile Can_NodeType* node = &Can_HalNodes[ControllerId];
    node->NSR.B.WUPD = 1u;
}

#endif /* MCAL_HOST_TEST */
