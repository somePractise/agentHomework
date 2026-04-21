# Configuration Inputs (ARXML Subset)

This project uses a **minimal ARXML subset** to generate configuration headers/sources.
Each module has its own ARXML file under `config/modules/`, which contain only the
elements needed for the demo profile.

Key assumptions:
- Elements and attribute names are simplified (not full AUTOSAR schema).
- IDs and names must match the macros used by the demo application/tests.
- IDs must be contiguous starting at 0 for signals/PDUs/routes.
- Signal offsets and lengths must fit in their PDU lengths.

Modeled modules:
- EcuM, Det, BswM, CanSM, ComM, Com, PduR, CanIf, CanTrcv, Os
- Can, Mcu, Port, Adc, Pwm, Dma

Generation:
```
python tools/generate_config.py --input-dir config/modules --output generated
```

Validation:
```
python tools/validate_config.py --input-dir config/modules
```
