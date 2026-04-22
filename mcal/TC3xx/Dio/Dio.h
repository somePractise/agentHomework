/**
 * @file Dio.h
 * @brief Digital I/O Driver - Header File
 */

#ifndef DIO_H
#define DIO_H

#include "Std_Types.h"
#include "Dio_Cfg.h"

#define DIO_SW_MAJOR_VERSION   1u
#define DIO_SW_MINOR_VERSION   0u
#define DIO_SW_PATCH_VERSION   0u

#define DIO_MODULE_ID          120u

typedef uint16 Dio_ChannelType;
typedef uint8 Dio_LevelType;
typedef uint16 Dio_PortLevelType;
typedef uint8 Dio_PortType;

#define DIO_LEVEL_LOW          0x00u
#define DIO_LEVEL_HIGH         0x01u
/* DIO_CHANNEL(port, pin) is defined in Dio_Cfg.h (included above). */

typedef struct {
    Dio_PortType Port;
    Dio_PortLevelType Mask;
    uint8 Offset;
} Dio_ChannelGroupType;

void Dio_Init(void);
Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelId);
void Dio_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level);
Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelId);
Dio_PortLevelType Dio_ReadPort(Dio_PortType PortId);
void Dio_WritePort(Dio_PortType PortId, Dio_PortLevelType Level);
void Dio_MaskedWritePort(Dio_PortType PortId, Dio_PortLevelType Level, Dio_PortLevelType Mask);
Dio_PortLevelType Dio_ReadChannelGroup(const Dio_ChannelGroupType* ChannelGroupIdPtr);
void Dio_WriteChannelGroup(const Dio_ChannelGroupType* ChannelGroupIdPtr, Dio_PortLevelType Level);
void Dio_GetVersionInfo(Std_VersionInfoType* versioninfo);

#endif /* DIO_H */
