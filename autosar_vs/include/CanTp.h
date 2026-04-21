/**
 * @file CanTp.h
 * @brief Public wrapper for CanTp module (autosar_vs include tree)
 *
 * This header exposes the CanTp public API from the project's top-level
 * include directory. It forwards to the implementation header in
 * src/CanTp so other modules can include <autosar_vs/include/CanTp.h>.
 */

#ifndef AUTOSAR_VS_CANTP_H
#define AUTOSAR_VS_CANTP_H

/* Forward to the module header in src/CanTp. The relative path assumes the
 * repository layout where autosar_vs/include and src are siblings. */
#include "../../src/CanTp/CanTp.h"

#endif /* AUTOSAR_VS_CANTP_H */
