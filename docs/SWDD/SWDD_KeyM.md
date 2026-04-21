# Software Design Description: KeyM

Module: KeyM

Purpose:
- Provide secure storage and retrieval of symmetric keys used by upper-layer modules.

Responsibilities:
- Initialize key storage.
- Store a single key instance identified by an ID.
- Retrieve a key by ID.
- Provide simple validity checks for stored keys.

Interfaces:
- `KeyM_Init()` - initialize internal storage.
- `KeyM_SetKey(const KeyM_Key_t *key)` - store a key.
- `KeyM_GetKey(uint32_t id, KeyM_Key_t *out)` - retrieve stored key by id.

Design Notes:
- Minimal in-memory storage for single key; later extensions may add persistence or multiple-key support.
# Software Design Description (SWDD) - KeyM

Purpose
- Provide a short design description for the Key Manager (KeyM) module. This is a scaffolded document and must be expanded before delivery.

Scope
- KeyM is responsible for scanning key inputs, debouncing, and providing a stable interface for higher-level modules to receive key events.

Responsibilities
- Initialize and de-initialize input hardware.
- Periodic scanning and debouncing.
- Report key state/events via API.

Interfaces
- API: `KeyM_Init()`, `KeyM_Deinit()`, `KeyM_Process()`, `KeyM_GetStatus()` (see header for details)

Behavior
- On `KeyM_Init` the module configures inputs and internal state.
- `KeyM_Process` performs the scan+debounce algorithm and must be called cyclically.

TODO
- Define exact GPIO/pin configuration.
- Define debounce algorithm and timing.
- Define event API for higher layers (callbacks/queues).
