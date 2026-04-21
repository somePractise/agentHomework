/**
 * @file Dio.c
 * @brief Digital I/O Driver - Implementation
 */

#include "Dio.h"
#include "Port_Reg.h"

static boolean Dio_Initialized = FALSE;

static volatile Port_Type* Dio_GetPortBase(Dio_ChannelType channel)
{
    uint8 portIndex = (uint8)(channel >> 4u);

    if (portIndex < PORT_MAX_PORTS) {
        return (volatile Port_Type*)((uintptr_t)(PORT0_BASE_ADDRESS + (portIndex * PORT_PORT_SIZE)));
    }

    return NULL_PTR;
}

static uint8 Dio_GetPinNumber(Dio_ChannelType channel)
{
    return (uint8)(channel & 0x0Fu);
}

void Dio_Init(void)
{
    Dio_Initialized = TRUE;
}

Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelId)
{
    volatile Port_Type* port = Dio_GetPortBase(ChannelId);
    uint8 pinNum = Dio_GetPinNumber(ChannelId);

    if (port == NULL_PTR || Dio_Initialized == FALSE) {
        return DIO_LEVEL_LOW;
    }

    return ((port->IN >> pinNum) & 0x01u) ? DIO_LEVEL_HIGH : DIO_LEVEL_LOW;
}

void Dio_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level)
{
    volatile Port_Type* port = Dio_GetPortBase(ChannelId);
    uint8 pinNum = Dio_GetPinNumber(ChannelId);

    if (port == NULL_PTR || Dio_Initialized == FALSE) {
        return;
    }

    if (Level == DIO_LEVEL_HIGH) {
        port->OMR.B.PS = (uint16)(1u << pinNum);
    } else {
        port->OMR.B.PR = (uint16)(1u << pinNum);
    }
}

Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelId)
{
    Dio_LevelType level = Dio_ReadChannel(ChannelId);
    Dio_WriteChannel(ChannelId, (level == DIO_LEVEL_HIGH) ? DIO_LEVEL_LOW : DIO_LEVEL_HIGH);
    return Dio_ReadChannel(ChannelId);
}

Dio_PortLevelType Dio_ReadPort(Dio_PortType PortId)
{
    volatile Port_Type* port = (volatile Port_Type*)((uintptr_t)(PORT0_BASE_ADDRESS + ((uint32)PortId * PORT_PORT_SIZE)));

    if (port == NULL_PTR || Dio_Initialized == FALSE) {
        return 0u;
    }

    return (Dio_PortLevelType)(port->IN & 0xFFFFu);
}

void Dio_WritePort(Dio_PortType PortId, Dio_PortLevelType Level)
{
    volatile Port_Type* port = (volatile Port_Type*)((uintptr_t)(PORT0_BASE_ADDRESS + ((uint32)PortId * PORT_PORT_SIZE)));
    uint16 setMask;
    uint16 resetMask;

    if (port == NULL_PTR || Dio_Initialized == FALSE) {
        return;
    }

    setMask = (uint16)(Level & 0xFFFFu);
    resetMask = (uint16)(~Level & 0xFFFFu);

    port->OMR.B.PS = setMask;
    port->OMR.B.PR = resetMask;
}

void Dio_GetVersionInfo(Std_VersionInfoType* versioninfo)
{
    if (versioninfo != NULL_PTR) {
        versioninfo->vendorID = 0x01u;
        versioninfo->moduleID = DIO_MODULE_ID;
        versioninfo->sw_major_version = DIO_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = DIO_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = DIO_SW_PATCH_VERSION;
    }
}
