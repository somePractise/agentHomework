#include "Dem.h"

#define DEM_MAX_EVENTS 32u

static Dem_EventStatusType Dem_EventStatus[DEM_MAX_EVENTS];
static boolean Dem_Initialized = FALSE;

void Dem_Init(const void* ConfigPtr)
{
    (void)ConfigPtr;
    for (uint16 i = 0u; i < DEM_MAX_EVENTS; i++) {
        Dem_EventStatus[i] = DEM_EVENT_STATUS_PASSED;
    }
    Dem_Initialized = TRUE;
}

void Dem_ReportErrorStatus(Dem_EventIdType EventId, Dem_EventStatusType EventStatus)
{
    if (Dem_Initialized == FALSE) {
        return;
    }
    if (EventId < DEM_MAX_EVENTS) {
        Dem_EventStatus[EventId] = EventStatus;
    }
}

Dem_EventStatusType Dem_GetEventStatus(Dem_EventIdType EventId)
{
    if (Dem_Initialized == FALSE) {
        return DEM_EVENT_STATUS_PASSED;
    }
    if (EventId < DEM_MAX_EVENTS) {
        return Dem_EventStatus[EventId];
    }

    return DEM_EVENT_STATUS_PASSED;
}
