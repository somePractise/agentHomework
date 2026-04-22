/* Host mock — all Port MCAL functions are no-ops. */
#include "Port_Arch.h"

void Port_Init(const Port_ConfigType *cfg)                             { (void)cfg; }
void Port_SetPinDirection(Port_PinType pin, Port_PinDirectionType dir) { (void)pin; (void)dir; }
void Port_SetPinMode(Port_PinType pin, Port_PinModeType mode)          { (void)pin; (void)mode; }
void Port_RefreshPortDirection(void)                                   { }
void Port_GetVersionInfo(Std_VersionInfoType *v)                       { (void)v; }
