#pragma once

/*
 * Single-File Custom Board Overlay ("start empty" mode).
 */
#define FW_CUSTOM_BOARD_OVERLAY 1
#define FW_BOARD_TARGET_SOC     FW_SOC_NRF54L05

/* 1 = Internal 32.768 kHz RC (LFRC), 0 = External crystal (LFXO) */
#define FW_LFCLK_USE_LFRC       1

/* LED0 on P2.01 (schematic LED4 via Q1, Active HIGH -> maps to LED_BUILTIN) */
#define FW_LED0_ENABLE          1
#define FW_PIN_LED0             FW_PIN(2, 1)
#define FW_LED0_ACTIVE_HIGH     1

/* UART0 on P1.04 (TX) / P1.05 (RX) for Serial (FT230XS-R USB-UART bridge) */
#define FW_UART0_ENABLE         1
#define FW_UART0_TX_PIN         FW_PIN(1, 4)
#define FW_UART0_RX_PIN         FW_PIN(1, 5)


#define TFT_SCK  P1_07
#define TFT_MOSI P1_08
#define TFT_CS   P1_09
#define TFT_DC   P1_13
#define TFT_RST  P1_14




