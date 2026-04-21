/**
 * @file Board.h
 * @brief TriBoard TC377 board mapping
 */

#ifndef BOARD_H
#define BOARD_H

#include "Std_Types.h"

/* LED pins (active-low) */
#define BOARD_LED0_PORT    33u
#define BOARD_LED0_PIN     4u
#define BOARD_LED1_PORT    33u
#define BOARD_LED1_PIN     5u
#define BOARD_LED2_PORT    33u
#define BOARD_LED2_PIN     6u
#define BOARD_LED3_PORT    33u
#define BOARD_LED3_PIN     7u

#define BOARD_LED4_PORT    20u
#define BOARD_LED4_PIN     11u
#define BOARD_LED5_PORT    20u
#define BOARD_LED5_PIN     12u
#define BOARD_LED6_PORT    20u
#define BOARD_LED6_PIN     13u
#define BOARD_LED7_PORT    20u
#define BOARD_LED7_PIN     14u

/* CAN pins */
#define BOARD_CAN0_RX_PORT 20u
#define BOARD_CAN0_RX_PIN  7u
#define BOARD_CAN0_TX_PORT 20u
#define BOARD_CAN0_TX_PIN  8u

#define BOARD_CAN1_RX_PORT 23u
#define BOARD_CAN1_RX_PIN  0u
#define BOARD_CAN1_TX_PORT 23u
#define BOARD_CAN1_TX_PIN  1u

/* ADC channels (ANx) */
#define BOARD_ADC_AN7       7u
#define BOARD_ADC_AN20      20u
#define BOARD_ADC_AN21      21u
#define BOARD_ADC_AN31      31u
#define BOARD_ADC_AN44      44u
#define BOARD_ADC_AN45      45u

/* Button */
#define BOARD_BUTTON0_PORT  33u
#define BOARD_BUTTON0_PIN   11u

/* PWM output (use LED2 as demo) */
#define BOARD_PWM_PORT      BOARD_LED2_PORT
#define BOARD_PWM_PIN       BOARD_LED2_PIN

#endif /* BOARD_H */
