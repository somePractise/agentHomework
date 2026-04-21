## CanTrcv Software Unit Tests (SWUT)

- **Module:** CanTrcv
- **Location:** tests/unit/CanTrcv/
- **Test target:** unit_cantrcv (CMake target)

Test scope:
- Initialization and DeInit behaviour
- Mode transitions (Normal <-> Standby)
- Wakeup detection and CheckWakeup handling
- API parameter validation (NULL pointers, invalid IDs)

Notes:
- Unit tests are lightweight placeholders; expand with assertions and fixtures.
- See tests/unit/CanTrcv/test_CanTrcv.c for a minimal placeholder.
