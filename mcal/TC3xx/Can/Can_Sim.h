/**
 * @file Can_Sim.h
 * @brief CAN Driver - Host test simulation helpers
 */

#ifndef CAN_SIM_H
#define CAN_SIM_H

#include "Can_Reg.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Inject a receive frame into a message object and call ISR handling */
void Can_Sim_InjectRxFrame(uint8 ControllerId, uint8 MoIndex, uint32 CanId, const uint8* data, uint8 length);

/* Simulate a transmit completion event */
void Can_Sim_CompleteTx(uint8 ControllerId, uint8 MoIndex);

/* Simulate bus-off event */
void Can_Sim_SetBusOff(uint8 ControllerId);
void Can_Sim_ClearBusOff(uint8 ControllerId);

/* Trigger wakeup flag on node */
void Can_Sim_TriggerWakeup(uint8 ControllerId);

#ifdef __cplusplus
}
#endif

#endif /* CAN_SIM_H */
