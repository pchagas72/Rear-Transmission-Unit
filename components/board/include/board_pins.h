#pragma once

#include "soc/gpio_num.h"
#include "hal/uart_types.h"

/*
 * Pinout RTU produto — ESP32-WROOM-32D (PCB comunicação nacional).
 * Sem GPS nesta placa — UART1 reservado ao A7670 (via TXS0108 1.8↔3.3).
 * Nets KiCad TXLora/RXLora nomeiam o lado do E32; UART cruzado em R8/R9.
 */

/* ---- LEDs de debug ---- */
#define PIN_LED_STATUS          GPIO_NUM_2   /* D1 — saúde CAN */
#define PIN_LED_SD              GPIO_NUM_25  /* D2 — saúde LoRa (AUX) */

/* ---- LoRa Ebyte E32 (UART2) — VCC 5 V ---- */
#define PIN_E32_UART_NUM        UART_NUM_2
#define PIN_E32_TX              GPIO_NUM_17  /* ESP TX → net RXLora → E32 RXD */
#define PIN_E32_RX              GPIO_NUM_16  /* ESP RX ← net TXLora ← E32 TXD */
#define PIN_E32_M0              GPIO_NUM_18
#define PIN_E32_M1              GPIO_NUM_5
#define PIN_E32_AUX             GPIO_NUM_4

/* ---- GPRS A7670SA (UART1, via TXS0108) — nets RXGPRS/TXGPRS = lado modem ---- */
#define PIN_A7670_UART_NUM      UART_NUM_1
#define PIN_A7670_TX            GPIO_NUM_26  /* ESP TX → net RXGPRS → modem RXD */
#define PIN_A7670_RX            GPIO_NUM_32  /* ESP RX ← net TXGPRS ← modem TXD */

/* ---- SD SPI (SPI2) ---- */
#define PIN_SD_MISO             GPIO_NUM_19
#define PIN_SD_MOSI             GPIO_NUM_22
#define PIN_SD_CLK              GPIO_NUM_21
#define PIN_SD_CS               GPIO_NUM_23

/* ---- CAN TWAI — TJA1050 ---- */
#define PIN_CAN_TX              GPIO_NUM_27  /* ESP TWAI TX → TJA TXD */
#define PIN_CAN_RX              GPIO_NUM_14  /* ESP TWAI RX ← TJA RXD */
