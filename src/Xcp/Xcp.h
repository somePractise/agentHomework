/**
 * @file Xcp.h
 * @brief XCP module public header
 */

#ifndef XCP_H
#define XCP_H

#include "Std_Types.h"

/* Module version */
#define XCP_SW_MAJOR_VERSION 0u
#define XCP_SW_MINOR_VERSION 1u

/* Module ID and API IDs */
#define XCP_MODULE_ID  250u
#define XCP_INIT_API_ID 0u
#define XCP_CONNECT_API_ID 1u
#define XCP_DISCONNECT_API_ID 2u
#define XCP_PROCESSCOMMAND_API_ID 3u

/* Error IDs */
#define XCP_E_UNINIT 0x01u

/* Public API */
void Xcp_Init(const void* ConfigPtr);
Std_ReturnType Xcp_Connect(void);
Std_ReturnType Xcp_Disconnect(void);
void Xcp_ProcessCommand(const uint8* cmd, uint16 length);

#endif /* XCP_H */
/**
 * @file Xcp.h
 * @brief XCP module public API (skeleton)
 */

#ifndef XCP_H
#define XCP_H

#include "Std_Types.h"

/* Initialization */
void Xcp_Init(const void* ConfigPtr);

/* Connection control (placeholders) */
Std_ReturnType Xcp_Connect(void);
Std_ReturnType Xcp_Disconnect(void);

/* Command processing (placeholder) */
void Xcp_ProcessCommand(const uint8* cmd, uint16 length);

#endif /* XCP_H */
