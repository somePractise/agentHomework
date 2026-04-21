/**
 * @file WdgM_Cfg.h
 * @brief Watchdog Manager - Configuration Header
 * @details Generated from ARXML
 */

#ifndef WDGM_CFG_H
#define WDGM_CFG_H

#include "WdgM.h"

#define WDGM_SUPERVISED_ENTITY_COUNT 1u

#define WDGM_DEFAULT_MODE WDGM_MODE_SLOW
#define WDGM_TRIGGER_TIMEOUT_SLOW 200u
#define WDGM_TRIGGER_TIMEOUT_FAST 50u

#define WDGM_SEID_Main 0u

extern const WdgM_ConfigType WdgM_Config;

#endif /* WDGM_CFG_H */
