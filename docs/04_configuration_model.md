# Configuration Model - ARXML Subset and Generation

This project uses a minimal ARXML subset focused on the demo profile. The input
is intentionally small and does not follow the full AUTOSAR schema. The goal is
repeatable config generation for the MVP and test flows.

## Configuration Flow

```
config/modules/*.arxml
    |
    +-- tools/validate_config.py
    |
    +-- tools/generate_config.py
            |
            +-- generated/<Module>/*_Cfg.h
            +-- generated/<Module>/*_Cfg.c
```

## Required Inputs

### config/modules/*.arxml

Each module has its own simplified ARXML file. Together they cover the modules
needed for the MVP communication and IO scenarios.

Modules currently modeled:
- EcuM, Det, BswM, CanSM, ComM, Com, PduR, CanIf, CanTrcv, Os
- Can, Mcu, Port, Adc, Pwm, Dma

Minimal example (module file):

```xml
<AUTOSAR>
  <ECUC>
    <MODULE SHORT-NAME="EcuM">
      <DEFAULT-SHUTDOWN-TARGET>OFF</DEFAULT-SHUTDOWN-TARGET>
      <ENABLED-WAKEUP-SOURCES>CAN</ENABLED-WAKEUP-SOURCES>
      <DEFAULT-NETWORK>0</DEFAULT-NETWORK>
    </MODULE>
  </ECUC>
</AUTOSAR>
```

Com PDU attributes (optional):
- `TX-PERIOD-MS` enables periodic transmission scheduling.
- `RX-DEADLINE-MS` enables deadline monitoring.

CanTrcv transceiver attributes:
- `CONTROLLER-ID` links transceiver to CanIf/Can controller.
- `NETWORK` links transceiver to CanSM network handle.
- `WAKEUP-SOURCE` selects the EcuM wakeup source.

Adc group attributes (optional):
- `NOTIFICATION` configures a group end notification callback symbol.

Os attributes (optional):
- `EXECUTION-BUDGET` on TASK/ISR configures timing protection budget (ticks).
- `SYNC-STRATEGY` and `SYNC-MAX-DEVIATION` on schedule tables configure sync handling.

## Generated Outputs

Generated files live under `generated/<Module>/` and are used by the build.
The output includes `*_Cfg.h` and `*_Cfg.c` for modules with config data.

## Validation Rules

`tools/validate_config.py` checks:
- Required modules are present.
- IDs are unique and contiguous from 0.
- Com signals fit within PDU lengths.
- PduR routes reference valid Com/CanIf PDUs.
- CanSM network/controller counts are consistent.
- CanTrcv transceiver IDs are contiguous and reference valid networks.
- BswM rules reference valid networks and action types.
- Os cores, tasks, counters, alarms, resources, schedule tables, and ISRs are consistent.

Run validation before generation:

```
python tools/validate_config.py --input-dir config/modules
```

## Generation

```
python tools/generate_config.py --input-dir config/modules --output generated
```

## Known Limitations

- This is not a full AUTOSAR schema implementation.
