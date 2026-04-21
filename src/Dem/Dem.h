/**
 * @file Dem.h
 * @brief Diagnostic Event Manager stubs
 */

#ifndef DEM_H
#define DEM_H

#include "Std_Types.h"

typedef uint16 Dem_EventIdType;
typedef uint8 Dem_EventStatusType;

#define DEM_EVENT_STATUS_PASSED 0u
#define DEM_EVENT_STATUS_FAILED 1u

void Dem_Init(const void* ConfigPtr);
void Dem_ReportErrorStatus(Dem_EventIdType EventId, Dem_EventStatusType EventStatus);
Dem_EventStatusType Dem_GetEventStatus(Dem_EventIdType EventId);

#endif /* DEM_H */
