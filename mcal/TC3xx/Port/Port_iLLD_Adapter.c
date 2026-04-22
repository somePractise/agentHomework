/**
 * @file Port_iLLD_Adapter.c
 * @brief Port MCAL iLLD adapter for TC377 — GPIO and pin-mux control.
 *
 * Implements the Port_Arch.h API using iLLD IfxPort_* functions.
 * All IfxPort_* types are static to this file.
 *
 * CAN0 pin assignments (HITEX KIT_A2G_TC377_5V_TRB_S):
 *   P20.8  CAN0_TXD  — output, ALT1 (IfxPort_OutputIdx_alt1)
 *   P20.7  CAN0_RXD  — input,  pull-up
 *   TLE9251 STB — not routed to GPIO on standard TriBoard; transceiver
 *                 is always in normal mode unless STB pin is wired (see
 *                 Can_iLLD_Adapter.c for the optional STB control).
 *
 * Port_PinModeType → iLLD output index mapping:
 *   PORT_PIN_MODE_DIO  (0x00) → OutputIdx_general
 *   PORT_PIN_MODE_ALT1 (0x01) → OutputIdx_alt1
 *   …
 *   PORT_PIN_MODE_ALT7 (0x07) → OutputIdx_alt7
 *   PORT_PIN_MODE_INPUT*      → IfxPort_setPinModeInput
 */

/* ---- iLLD headers -------------------------------------------------------- */
#include "IfxPort.h"

/* ---- AUTOSAR / project headers ------------------------------------------- */
#include "Port_Arch.h"
#include "Det.h"

/* =========================================================================
 * Internal state
 * ========================================================================= */
static boolean               Port_Initialized = FALSE;
static const Port_ConfigType *Port_ConfigPtr  = NULL_PTR;

/* =========================================================================
 * Helpers
 * ========================================================================= */

static Ifx_P *Port_iLLD_GetModulePtr(uint8 portNum)
{
    /* iLLD provides MODULE_P0 … MODULE_P40 as extern symbols.
     * A lookup table is the safest approach — switch covers the TC377 GPIOs. */
    switch (portNum) {
        case  0u: return &MODULE_P00;
        case  1u: return &MODULE_P01;
        case  2u: return &MODULE_P02;
        case 10u: return &MODULE_P10;
        case 11u: return &MODULE_P11;
        case 12u: return &MODULE_P12;
        case 13u: return &MODULE_P13;
        case 14u: return &MODULE_P14;
        case 15u: return &MODULE_P15;
        case 20u: return &MODULE_P20;
        case 21u: return &MODULE_P21;
        case 22u: return &MODULE_P22;
        case 23u: return &MODULE_P23;
        case 32u: return &MODULE_P32;
        case 33u: return &MODULE_P33;
        case 34u: return &MODULE_P34;
        case 40u: return &MODULE_P40;
        default:  return NULL_PTR;
    }
}

static IfxPort_OutputIdx Port_iLLD_ModeToOutputIdx(Port_PinModeType mode)
{
    switch (mode) {
        case PORT_PIN_MODE_ALT1: return IfxPort_OutputIdx_alt1;
        case PORT_PIN_MODE_ALT2: return IfxPort_OutputIdx_alt2;
        case PORT_PIN_MODE_ALT3: return IfxPort_OutputIdx_alt3;
        case PORT_PIN_MODE_ALT4: return IfxPort_OutputIdx_alt4;
        case PORT_PIN_MODE_ALT5: return IfxPort_OutputIdx_alt5;
        case PORT_PIN_MODE_ALT6: return IfxPort_OutputIdx_alt6;
        case PORT_PIN_MODE_ALT7: return IfxPort_OutputIdx_alt7;
        default:                 return IfxPort_OutputIdx_general;
    }
}

static void Port_iLLD_ConfigurePin(const Port_PinConfigType *pinCfg)
{
    uint8  portNum = PORT_PIN_PORT(pinCfg->PinId);
    uint8  pinNum  = PORT_PIN_NUM(pinCfg->PinId);
    Ifx_P *port    = Port_iLLD_GetModulePtr(portNum);

    if (port == NULL_PTR) {
        Det_ReportError(PORT_MODULE_ID, (uint8)pinCfg->PinId,
                        PORT_INIT_API_ID, PORT_E_PARAM_PIN);
        return;
    }

    switch (pinCfg->PinMode) {
        case PORT_PIN_MODE_INPUT:
            IfxPort_setPinModeInput(port, pinNum, IfxPort_InputMode_noPullDevice);
            break;
        case PORT_PIN_MODE_INPUT_PU:
            IfxPort_setPinModeInput(port, pinNum, IfxPort_InputMode_pullUp);
            break;
        case PORT_PIN_MODE_INPUT_PD:
            IfxPort_setPinModeInput(port, pinNum, IfxPort_InputMode_pullDown);
            break;
        case PORT_PIN_MODE_ANALOG:
            /* Analog mode: disable digital output driver, no pull */
            IfxPort_setPinModeInput(port, pinNum, IfxPort_InputMode_noPullDevice);
            break;
        default:
            /* Output mode (DIO or alternate function) */
            IfxPort_setPinModeOutput(port, pinNum,
                                     IfxPort_OutputMode_pushPull,
                                     Port_iLLD_ModeToOutputIdx(pinCfg->PinMode));
            /* Set initial level */
            if (pinCfg->PinLevelValue == PORT_PIN_LEVEL_HIGH) {
                IfxPort_setPinHigh(port, pinNum);
            } else {
                IfxPort_setPinLow(port, pinNum);
            }
            break;
    }
}

/* =========================================================================
 * Port_Init
 * Configures all pins from the AUTOSAR config table via iLLD.
 * CAN0 TX/RX are in the config table with PORT_PIN_MODE_ALT1 / INPUT_PU.
 * ========================================================================= */
void Port_Init(const Port_ConfigType *ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        Det_ReportError(PORT_MODULE_ID, 0u, PORT_INIT_API_ID, PORT_E_PARAM_POINTER);
        return;
    }

    Port_ConfigPtr = ConfigPtr;

    for (uint8 i = 0u; i < ConfigPtr->PinCount; i++) {
        Port_iLLD_ConfigurePin(&ConfigPtr->PinConfig[i]);
    }

    Port_Initialized = TRUE;
}

/* =========================================================================
 * Port_SetPinMode
 * Changes an individual pin's mode at runtime.
 * CAN0 TX mux example: Port_SetPinMode(PORT_PIN_ID(20,8), PORT_PIN_MODE_ALT1)
 * ========================================================================= */
void Port_SetPinMode(Port_PinType Pin, Port_PinModeType Mode)
{
    if (Port_Initialized == FALSE) {
        Det_ReportError(PORT_MODULE_ID, (uint8)Pin,
                        PORT_SET_PIN_MODE_API_ID, PORT_E_UNINIT);
        return;
    }

    uint8  portNum = PORT_PIN_PORT(Pin);
    uint8  pinNum  = PORT_PIN_NUM(Pin);
    Ifx_P *port    = Port_iLLD_GetModulePtr(portNum);

    if (port == NULL_PTR) {
        Det_ReportError(PORT_MODULE_ID, (uint8)Pin,
                        PORT_SET_PIN_MODE_API_ID, PORT_E_PARAM_PIN);
        return;
    }

    switch (Mode) {
        case PORT_PIN_MODE_INPUT:
            IfxPort_setPinModeInput(port, pinNum, IfxPort_InputMode_noPullDevice);
            break;
        case PORT_PIN_MODE_INPUT_PU:
            IfxPort_setPinModeInput(port, pinNum, IfxPort_InputMode_pullUp);
            break;
        case PORT_PIN_MODE_INPUT_PD:
            IfxPort_setPinModeInput(port, pinNum, IfxPort_InputMode_pullDown);
            break;
        case PORT_PIN_MODE_ANALOG:
            IfxPort_setPinModeInput(port, pinNum, IfxPort_InputMode_noPullDevice);
            break;
        default:
            IfxPort_setPinModeOutput(port, pinNum,
                                     IfxPort_OutputMode_pushPull,
                                     Port_iLLD_ModeToOutputIdx(Mode));
            break;
    }
}

/* =========================================================================
 * Port_SetPinDirection
 * ========================================================================= */
void Port_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction)
{
    if (Port_Initialized == FALSE) {
        Det_ReportError(PORT_MODULE_ID, (uint8)Pin,
                        PORT_SET_PIN_DIRECTION_API_ID, PORT_E_UNINIT);
        return;
    }

    /* AUTOSAR Port SWS: runtime direction change only permitted for pins
     * configured with DirectionChangeable = TRUE.  Alternate-function pins
     * (e.g. CAN0 TX = P20.8 ALT1) must not be remuxed to GPIO here. */
    if (Port_ConfigPtr != NULL_PTR) {
        for (uint8 i = 0u; i < Port_ConfigPtr->PinCount; i++) {
            if (Port_ConfigPtr->PinConfig[i].PinId == Pin) {
                if (Port_ConfigPtr->PinConfig[i].DirectionChangeable == FALSE) {
                    Det_ReportError(PORT_MODULE_ID, (uint8)Pin,
                                    PORT_SET_PIN_DIRECTION_API_ID,
                                    PORT_E_DIRECTION_UNCHANGEABLE);
                    return;
                }
                break;
            }
        }
    }

    uint8  portNum = PORT_PIN_PORT(Pin);
    uint8  pinNum  = PORT_PIN_NUM(Pin);
    Ifx_P *port    = Port_iLLD_GetModulePtr(portNum);

    if (port == NULL_PTR) {
        Det_ReportError(PORT_MODULE_ID, (uint8)Pin,
                        PORT_SET_PIN_DIRECTION_API_ID, PORT_E_PARAM_PIN);
        return;
    }

    if (Direction == PORT_PIN_OUT) {
        IfxPort_setPinModeOutput(port, pinNum,
                                 IfxPort_OutputMode_pushPull,
                                 IfxPort_OutputIdx_general);
    } else {
        IfxPort_setPinModeInput(port, pinNum, IfxPort_InputMode_noPullDevice);
    }
}

/* =========================================================================
 * Port_RefreshPortDirection
 * Re-applies direction from the static config for non-changeable pins.
 * ========================================================================= */
void Port_RefreshPortDirection(void)
{
    if (Port_Initialized == FALSE || Port_ConfigPtr == NULL_PTR) { return; }

    for (uint8 i = 0u; i < Port_ConfigPtr->PinCount; i++) {
        const Port_PinConfigType *pin = &Port_ConfigPtr->PinConfig[i];
        if (pin->DirectionChangeable == FALSE) {
            /* Re-apply full configured mode (mode + direction + alt-function).
             * Do NOT call Port_SetPinDirection here — that only handles GPIO
             * and would reset OutputIdx_general, destroying any ALT mux. */
            Port_iLLD_ConfigurePin(pin);
        }
    }
}

/* =========================================================================
 * Port_GetVersionInfo
 * ========================================================================= */
void Port_GetVersionInfo(Std_VersionInfoType *versioninfo)
{
    if (versioninfo != NULL_PTR) {
        versioninfo->vendorID         = PORT_VENDOR_ID;
        versioninfo->moduleID         = PORT_MODULE_ID;
        versioninfo->sw_major_version = PORT_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = PORT_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = PORT_SW_PATCH_VERSION;
    }
}
