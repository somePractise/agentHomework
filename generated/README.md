# Generated Configuration Files

This directory is generated from `config/modules/*.arxml` using `tools/generate_config.py`.
Do not hand-edit these files.

## Contents

BSW configuration:
- `Det/Det_Cfg.h`
- `EcuM/EcuM_Cfg.h`, `EcuM/EcuM_Cfg.c`
- `BswM/BswM_Cfg.h`, `BswM/BswM_Cfg.c`
- `Com/Com_Cfg.h`, `Com/Com_Cfg.c`
- `PduR/PduR_Cfg.h`, `PduR/PduR_Cfg.c`
- `CanSM/CanSM_Cfg.h`, `CanSM/CanSM_Cfg.c`
- `CanIf/CanIf_Cfg.h`, `CanIf/CanIf_Cfg.c`
- `CanTrcv/CanTrcv_Cfg.h`, `CanTrcv/CanTrcv_Cfg.c`
- `ComM/ComM_Cfg.h`, `ComM/ComM_Cfg.c`
- `Os/Os_Cfg.h`, `Os/Os_Cfg.c`

MCAL configuration:
- `Can/Can_Cfg.h`, `Can/Can_Cfg.c`
- `Port/Port_Cfg.h`, `Port/Port_Cfg.c`
- `Mcu/Mcu_Cfg.h`, `Mcu/Mcu_Cfg.c`
- `Adc/Adc_Cfg.h`, `Adc/Adc_Cfg.c`
- `Pwm/Pwm_Cfg.h`, `Pwm/Pwm_Cfg.c`
- `Dma/Dma_Cfg.h`

## Regenerate

```
python tools/validate_config.py --input-dir config/modules
python tools/generate_config.py --input-dir config/modules --output generated
```
