/* Host mock — all Mcu MCAL functions return safe no-op values. */
#include "Mcu_Arch.h"

void              Mcu_Init(const Mcu_ConfigType *cfg)   { (void)cfg; }
Std_ReturnType    Mcu_InitClock(Mcu_ClockType clk)      { (void)clk; return E_OK; }
Std_ReturnType    Mcu_DistributePllClock(void)          { return E_OK; }
Mcu_PllStatusType Mcu_GetPllStatus(void)                { return MCU_PLL_LOCKED; }
Mcu_ResetType     Mcu_GetResetReason(void)              { return MCU_RESET_POWER_ON; }
void              Mcu_SetMode(Mcu_ModeType mode)        { (void)mode; }
void              Mcu_PerformReset(void)                { while (TRUE) {} }
uint32            Mcu_GetCanClockFrequency(uint8 id)    { (void)id; return 80000000u; }
Mcu_ClockType     Mcu_GetActiveClock(void)               { return 0u; }
void              Mcu_GetVersionInfo(Std_VersionInfoType *v) { (void)v; }
