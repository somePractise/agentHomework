#ifndef RTE_H
#define RTE_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Simple RTE types */
typedef uint8_t Rte_StatusType;
typedef uint32_t Rte_PortIdType;

#define RTE_E_OK 0u
#define RTE_E_NOT_OK 1u

/* Configuration limits - tune for target and safety analysis */
#define RTE_MAX_PORTS 32u
#define RTE_MAX_DATA_SIZE 64u

/* Public API (R24-11 style names, compact subset) */
void Rte_Init(void);
Rte_StatusType Rte_Write(Rte_PortIdType portId, const void *data, size_t size);
Rte_StatusType Rte_Read(Rte_PortIdType portId, void *data, size_t size);

#ifdef __cplusplus
}
#endif

#endif /* RTE_H */
