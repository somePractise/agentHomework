/**
 * @file Port_Arch.h
 * @brief Port MCAL API seam — canonical type and function contract.
 *
 * Both the iLLD adapter (mcal/TC3xx/Port/Port_iLLD_Adapter.c) and any future
 * backend implement every signature declared here.
 * No iLLD types cross this boundary.
 */

#ifndef PORT_ARCH_H
#define PORT_ARCH_H

#include "Std_Types.h"

/* ---- module identification ----------------------------------------------- */
#define PORT_VENDOR_ID          1u
#define PORT_MODULE_ID          124u
#define PORT_SW_MAJOR_VERSION   1u
#define PORT_SW_MINOR_VERSION   0u
#define PORT_SW_PATCH_VERSION   0u

/* ---- API service IDs ----------------------------------------------------- */
#define PORT_INIT_API_ID                    0x00u
#define PORT_SET_PIN_DIRECTION_API_ID       0x01u
#define PORT_REFRESH_PORT_DIRECTION_API_ID  0x02u
#define PORT_GET_VERSION_INFO_API_ID        0x03u
#define PORT_SET_PIN_MODE_API_ID            0x04u

/* ---- DET error IDs ------------------------------------------------------- */
#define PORT_E_PARAM_PIN        0x0Au
#define PORT_E_DIRECTION_UNCHANGEABLE 0x0Bu
#define PORT_E_INIT_FAILED      0x0Cu
#define PORT_E_PARAM_INVALID_MODE 0x0Du
#define PORT_E_MODE_UNCHANGEABLE  0x0Eu
#define PORT_E_UNINIT           0x0Fu
#define PORT_E_PARAM_POINTER    0x10u

/* ---- types --------------------------------------------------------------- */
/* Encoding: bits [15:4] = port number (0..40), bits [3:0] = pin number (0..15).
 * Example: PORT_PIN_ID(20, 8) = (20<<4)|8 = 0x0148.
 *   PORT_PIN_PORT(0x0148) = 0x0148>>4 = 20.
 *   PORT_PIN_NUM(0x0148)  = 0x0148 & 0x0F = 8.
 * Matches generated/Port/Port_Cfg.h — do not change independently. */
typedef uint16 Port_PinType;
#define PORT_PIN_ID(port, pin)  ((Port_PinType)(((port) << 4u) | ((pin) & 0x0Fu)))
#define PORT_PIN_PORT(pin_id)   ((uint8)((pin_id) >> 4u))
#define PORT_PIN_NUM(pin_id)    ((uint8)((pin_id) & 0x0Fu))

typedef uint8  Port_PinModeType;
/* Mode values map to TC377 IOCR PC field (TC377 Reference Manual, §21 Port).
 * ALT1..ALT7 select iLLD IfxPort_OutputIdx_alt1..alt7 respectively.
 * Example: P20.8 CAN0_TXD = ALT1 (see iLLD IfxCan0_TXD0_P20_8_OUT PinMap). */
#define PORT_PIN_MODE_DIO       0x00u   /* general-purpose I/O              */
#define PORT_PIN_MODE_ALT1      0x01u   /* alternate function 1 (e.g. CAN)  */
#define PORT_PIN_MODE_ALT2      0x02u
#define PORT_PIN_MODE_ALT3      0x03u
#define PORT_PIN_MODE_ALT4      0x04u
#define PORT_PIN_MODE_ALT5      0x05u
#define PORT_PIN_MODE_ALT6      0x06u
#define PORT_PIN_MODE_ALT7      0x07u
#define PORT_PIN_MODE_INPUT     0x10u   /* pure input (no pull) */
#define PORT_PIN_MODE_INPUT_PU  0x11u   /* input with pull-up   */
#define PORT_PIN_MODE_INPUT_PD  0x12u   /* input with pull-down */
#define PORT_PIN_MODE_ANALOG    0x20u   /* analog / ADC         */

typedef uint8  Port_PinDirectionType;
#define PORT_PIN_IN             0x00u
#define PORT_PIN_OUT            0x01u

typedef uint8  Port_PinLevelType;
#define PORT_PIN_LEVEL_LOW      0x00u
#define PORT_PIN_LEVEL_HIGH     0x01u

/* ---- per-pin configuration ---------------------------------------------- */
typedef struct {
    Port_PinType          PinId;
    Port_PinModeType      PinMode;
    Port_PinDirectionType PinDirection;
    Port_PinLevelType     PinLevelValue;    /* for output pins: initial level */
    boolean               DirectionChangeable;
    boolean               ModeChangeable;
} Port_PinConfigType;

typedef struct {
    const Port_PinConfigType *PinConfig;
    uint8                     PinCount;
} Port_ConfigType;

/* =========================================================================
 * API function declarations
 * ========================================================================= */

void Port_Init(const Port_ConfigType *ConfigPtr);
void Port_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction);
void Port_SetPinMode(Port_PinType Pin, Port_PinModeType Mode);
void Port_RefreshPortDirection(void);
void Port_GetVersionInfo(Std_VersionInfoType *versioninfo);

#endif /* PORT_ARCH_H */
