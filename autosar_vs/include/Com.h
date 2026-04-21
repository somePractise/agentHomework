/**
 * @file Com.h
 * @brief Public wrapper for Com module (autosar_vs include tree)
 *
 * This header exposes the Com public API from the project's top-level
 * include directory. It forwards to the implementation header in
 * src/Com so other modules can include <autosar_vs/include/Com.h>.
 */

#ifndef AUTOSAR_VS_COM_H
#define AUTOSAR_VS_COM_H

/* Forward to the module header in src/Com. The relative path assumes the
 * repository layout where autosar_vs/include and src are siblings. */
#include "../../src/Com/Com.h"

#endif /* AUTOSAR_VS_COM_H */
