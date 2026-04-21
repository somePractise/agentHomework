# TriBoard TC3X7 (TC377) Board Pin Map

This project targets the HITEX KIT_A2G_TC377_5V_TRB_S and uses the TC3X7 TriBoard manual.

## LEDs (active-low)

- D302..D305 -> P33.4..P33.7 (standby domain)
- D306..D309 -> P20.11..P20.14 (normal domain)

## CAN

- CAN0 (default): RX P20.7, TX P20.8
- CAN1 (default): RX P23.0, TX P23.1
- CAN transceivers: TLE9251 (CAN-FD capable)
- Optional CAN0 routing: P14.0/P14.1 via R303/R304 (remove R301/R302)

## ADC (low-pass filtered pins)

- AN7  -> P02.5
- AN20 -> P02.2
- AN21 -> P02.3
- AN31 -> P10.6
- AN44 -> P32.5
- AN45 -> P33.8

## Buttons / Wake

- User button S202 -> P33.11
- ENA button S502 -> TLF35584 enable (power IC)

## Clock

- 20 MHz crystal

Source: infineon-triboardmanual-tc3x71-usermanual-en.pdf (TriBoard TC3X7 manual)
