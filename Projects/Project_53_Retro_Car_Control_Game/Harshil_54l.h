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

/* Optional: define your own custom macro name for direct use in main.cpp */
//#define MY_CUSTOM_LED           FW_PIN(2, 1)
/* External LED on P2.09 */
//#define LED1 FW_PIN(1, 6)
//#define LED2 FW_PIN(1, 9)
//#define LED3 FW_PIN(1, 10)
//#define LED4 FW_PIN(1, 8)
//#define LED5 FW_PIN(1, 7)
//#define MY_EXTERNAL_BUTTON      FW_PIN(2, 10)
/* DHT11 Temperature Sensor */
//#define SPEAKER_PIN FW_PIN(1, 6)
//#define DHT_PIN P1_07
//#define DHT_TYPE DHT11

//#define SPEAKER_PIN P1_10

//#define TEMP_LIMIT 2.0
//#define HUMIDITY_LIMIT 60.0
//#define IR_PIN P1_06

//#define HALL_PIN P1_06
//#define SDA_PIN P1_12
//#define SCL_PIN P1_11

//#define RED_LED    P0_03
//#define YELLOW_LED P0_02
//#define GREEN_LED  P0_01

//#define SENSOR_PIN P0_03
//#define LED_PIN    P0_02
//#define SPEAKER_PIN P1_06

//#define JOY_X P1_06
//#define JOY_Y P1_07
//#define JOY_SW P0_03
//#define LASER_PIN P0_02
//#define LDR_PIN   P1_06
//#define HEARTBEAT_PIN P1_06
//#define MY_EXTERNAL_LED P2_09
//#define POT_PIN P1_07
//#define BUTTON_PIN P0_03
//#define SERVO_PIN  P1_06
//#define IR_SENSOR_PIN P1_10
//#define TRIG_PIN  P1_08
//#define ECHO_PIN  P1_09
//#define JOYSTICK_X P1_07
//#define LASER_PIN P0_02
//#define LDR_PIN   P1_06
//#define SERVO_PIN P1_07
//#define HEARTBEAT_PIN P1_06
//#define BUTTON_PIN P0_03
// #define TOUCH_PIN P0_03
// #define RED_LED P0_04
// #define GREEN_LED P0_02
// #define SPEAKER_PIN P1_07
// #define SERVO_PIN P1_06
// #define FLAME_ANALOG_PIN P1_06
// #define SERVO_PIN P1_06
// #define SPEAKER_PIN P1_10
// #define TILT_PIN P1_13
//  #define LCD_SDA P1_12
//  #define LCD_SCL P1_11
//  #define IR_PIN P1_06
// #define CLK_PIN P1_06
// #define DT_PIN  P1_07
// #define SW_PIN  P1_08
// #define DOT_LED  P1_09
// #define DASH_LED P1_10
#define CLK_PIN P1_06
#define DT_PIN  P1_07
#define SW_PIN  P1_08
#define LCD_SDA P1_12
#define LCD_SCL P1_11
#define SPEAKER_PIN P1_10
