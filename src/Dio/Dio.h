/**
 * @file Dio.h
 * @brief BSW DIO wrapper — re-exports the MCAL public API + legacy 2-arg stub.
 *
 * Structure mirrors src/Adc/Adc.h: this wrapper's guard (DIO_BSW_H) is
 * distinct from the MCAL header's (DIO_H), so both can coexist when a
 * caller pulls in "Dio.h" — the MCAL types (`Dio_ChannelType`,
 * `DIO_LEVEL_LOW/HIGH`, `Dio_ReadChannel`, `Dio_FlipChannel`, ...) and
 * the per-board channel aliases (`DIO_CHANNEL_LED4`, `DIO_CHANNEL_BUTTON0`,
 * ... from Dio_Cfg.h) become visible without forcing every caller to
 * reach into mcal/TC3xx/Dio directly.
 *
 * The legacy 2-arg stub (`Dio_WritePin` / `Dio_ReadPin` / `DIO_LOW` /
 * `DIO_HIGH`) lives on in src/Dio/Dio.c for host unit tests that predate
 * the MCAL channel-based API. Target code (App.c + board code) uses
 * the MCAL API.
 */

#ifndef DIO_BSW_H
#define DIO_BSW_H

#include "Std_Types.h"

/* MCAL public API: types + channel aliases + channel-based functions. */
#include "../../mcal/TC3xx/Dio/Dio.h"

/* Legacy 2-arg stub (host tests only). Values are kept distinct from the
 * MCAL's DIO_LEVEL_* so a caller that uses DIO_LOW/DIO_HIGH explicitly
 * signals it's on the legacy path. */
#define DIO_LOW   0x00u
#define DIO_HIGH  0x01u

void          Dio_WritePin(uint8 port, uint8 pin, Dio_LevelType level);
Dio_LevelType Dio_ReadPin(uint8 port, uint8 pin);

#endif /* DIO_BSW_H */
