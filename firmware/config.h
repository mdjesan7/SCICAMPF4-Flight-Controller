/*
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Betaflight board definition for Jesanul Haq's F405, schematic fc_final_ V1.0.
 * Bench bring-up only. Verify the installed crystal and IMU orientation.
 * Distributed without warranty. See COPYING.
 */
#pragma once

#define FC_TARGET_MCU STM32F405
#define BOARD_NAME SCICAMPF405
#define MANUFACTURER_ID CUST
#define SYSTEM_HSE_MHZ 12

// U7, BMI270. GYRO_INIT is wired to INT1. Rotation is provisional.
#define USE_ACC
#define USE_GYRO
#define USE_ACCGYRO_BMI270
#define SPI1_SCK_PIN PA5
#define SPI1_SDI_PIN PA6
#define SPI1_SDO_PIN PA7
#define GYRO_1_SPI_INSTANCE SPI1
#define GYRO_1_CS_PIN PA4
#define GYRO_1_EXTI_PIN PC4
#define GYRO_1_ALIGN CW0_DEG

// U2, DPS368 uses the DPS310 driver. With SDO open expect I2C address 0x77.
#define USE_BARO
#define USE_BARO_DPS310
#define I2C1_SCL_PIN PB8
#define I2C1_SDA_PIN PB9
#define BARO_I2C_INSTANCE I2CDEV_1

// U10, W25Q128JVSIQ, standard SPI with the Winbond 128 Mbit ID.
#define USE_FLASH
#define USE_FLASH_W25Q128FV
#define SPI2_SCK_PIN PB13
#define SPI2_SDI_PIN PB14
#define SPI2_SDO_PIN PB15
#define FLASH_SPI_INSTANCE SPI2
#define FLASH_CS_PIN PB12
#define DEFAULT_BLACKBOX_DEVICE BLACKBOX_DEVICE_FLASH

// U6, AT7456E analog video overlay.
#define USE_MAX7456
#define SPI3_SCK_PIN PB3
#define SPI3_SDI_PIN PB4
#define SPI3_SDO_PIN PB5
#define MAX7456_SPI_INSTANCE SPI3
#define MAX7456_SPI_CS_PIN PA15

// S1 to S4 follow U11 pins 5 to 8. These are pad labels, not frame positions.
// Timer occurrence and DMA option follow the same four F405 pads in BLADE_F4.
// Check timer, dma and resource show all before any ESC tests.
#define MOTOR1_PIN PC8
#define MOTOR2_PIN PC9
#define MOTOR3_PIN PA8
#define MOTOR4_PIN PA9
#define TIMER_PIN_MAPPING \
    TIMER_PIN_MAP(0, PC8, 2, 1) \
    TIMER_PIN_MAP(1, PC9, 2, 0) \
    TIMER_PIN_MAP(2, PA8, 1, 2) \
    TIMER_PIN_MAP(3, PA9, 1, 0)

// Q1 permanently inverts the SBUS pad into PB7. No inverter control GPIO.
// Select a receiver protocol and port in the App after USB bring-up.
#define UART1_TX_PIN PB6
#define UART1_RX_PIN PB7
#define UART2_TX_PIN PA2
#define UART2_RX_PIN PA3
#define UART3_TX_PIN PB10
#define UART3_RX_PIN PB11
#define UART4_TX_PIN PA0
#define UART4_RX_PIN PA1
#define UART5_TX_PIN PC12
#define UART5_RX_PIN PD2
#define UART6_TX_PIN PC6
#define UART6_RX_PIN PC7

// R6 = 100k and R18 = 10k. Verify against an independent meter.
// Leave current measurement off until the ESC sensor scaling is known.
#define ADC_INSTANCE ADC1
#define ADC1_DMA_OPT 0
#define ADC_VBAT_PIN PC1
#define ADC_RSSI_PIN PC2
#define ADC_CURR_PIN PC3
#define DEFAULT_VOLTAGE_METER_SOURCE VOLTAGE_METER_ADC
#define DEFAULT_VOLTAGE_METER_SCALE 110
#define DEFAULT_CURRENT_METER_SOURCE CURRENT_METER_NONE

// USB FS uses the MCU's fixed PA11/PA12 pins. PA9 belongs to S4.
// Deliberately no pin assignments for PC13 (Q2), PC14 or PC15 (LEDs).
