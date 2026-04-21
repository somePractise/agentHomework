````chatagent
```chatagent
---
description: Agent to scaffold CanTrcv implementer deliverables (duplicate-safe checks, SWDD, SWUT, code stubs, tests, TODOs)
argument-hint: Implement CanTrcv scaffolding / duplicate-safe checks
model: Claude Opus 4.6 (copilot)
---
Tasks:

- Validate configuration duplicate-safe checks for CanTrcv (IDs, controller/network refs).
- If scaffolding missing: create `src/CanTrcv` skeleton and unit tests under `tests/unit/CanTrcv`.
- If scaffolding exists: perform quick verification and add missing TODO fragment if absent.

```chatagent
---
name: implementer-cantrcv-agent
description: Agent to scaffold CanTrcv implementer deliverables and verify duplicate-safe checks
argument-hint: Implement CanTrcv scaffolding
model: Claude Opus 4.6 (copilot)
---

Tasks:
- Ensure config validation enforces unique transceiver IDs and valid references.
- Add unit test that asserts duplicate IDs are detected by `tools/validate_config.py`.
- Record follow-ups (integration hooks, platform transceiver driver mapping) in `docs/implementation/TODOS.md`.
- If repository already contains `src/CanTrcv` and `tests/unit/CanTrcv`, skip generating code stubs and instead only create TODO JSON if missing.

Notes:
- The agent is careful not to overwrite existing implementations.
- Do not add `*_todo.json` files; the repo uses `docs/implementation/TODOS.md` as the single TODO tracker.

```

````