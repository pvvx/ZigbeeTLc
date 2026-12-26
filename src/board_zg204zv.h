/********************************************************************************************************
 * @file    board_zg204zv.h
 *
 * @brief   This is the header file for board_zg204zv
 *
 *******************************************************************************************************/
#ifndef _BOARD_ZG204ZV_H_
#define _BOARD_ZG204ZV_H_

#include "version_cfg.h"

#if (BOARD == BOARD_ZG204ZV || BOARD == BOARD_ZG204ZV1 || BOARD == BOARD_ZG204ZV2 || BOARD == BOARD_ZG204ZV2_TH)

//#define SWS_PRINTF_MODE	1

#if (BOARD == BOARD_ZG204ZV || BOARD == BOARD_ZG204ZV2_TH)
#define DEV_SERVICES (SERVICE_ZIGBEE | SERVICE_LED | SERVICE_OTA | SERVICE_THS | SERVICE_PIR | SERVICE_ILLUMI)
#else
#define DEV_SERVICES (SERVICE_ZIGBEE | SERVICE_LED | SERVICE_OTA | SERVICE_PIR | SERVICE_ILLUMI)
#endif

/* https://pvvx.github.io/ZG-204ZL-3.0/
 TLSR8253F512ET32 512K Flash
 GPIO_PA7 - SWS, free, (debug TX)
 GPIO_PB1 - TX
 GPIO_PC2 - LED (+Vbat)
 GPIO_PB5 - R lx
 GPIO_PB6 - R lx
 GPIO_PB7 - RX
 GPIO_PD4 - KEY (GND)
 GPIO_PC3 - SDA
 GPIO_PC4 - SCL
 ver1:
 GPIO_PD7 - XBR818 OUT
 GPIO_PA0 - XBR818 SCL
 GPIO_PA1 - XBR818 SDA
 ver2:
 GPIO_PD7 - XBR818 SCL
 GPIO_PA0 - XBR818 SDA
 GPIO_PA1 - XBR818 OUT
*/

#define BLE_MAN_STR			"Sonoff"
#define ZCL_BASIC_MFG_NAME     {6,'S','o','n','o','f','f'} // Sonoff
#if (BOARD == BOARD_ZG204ZV)
#define BLE_MODEL_STR		"ZG-204ZV"
#define ZCL_BASIC_MODEL_ID	   {10,'Z','G','-','2','0','4','Z','V','-','z'} // ZG-204ZV-z
#elif (BOARD == BOARD_ZG204ZV1)
#define BLE_MODEL_STR		"ZG-204ZV1"
#define ZCL_BASIC_MODEL_ID	   {11,'Z','G','-','2','0','4','Z','V','1','-','z'} // ZG-204ZV1-z
#elif (BOARD == BOARD_ZG204ZV2)
#define BLE_MODEL_STR		"ZG-204ZV2"
#define ZCL_BASIC_MODEL_ID	   {11,'Z','G','-','2','0','4','Z','V','2','-','z'} // ZG-204ZV2-z
#elif (BOARD == BOARD_ZG204ZV2_TH)
#define BLE_MODEL_STR		"ZG-204ZV2-TH"
#define ZCL_BASIC_MODEL_ID	   {14,'Z','G','-','2','0','4','Z','V','2','-','T','H','-','z'} // ZG-204ZV2-TH-z
#endif

// Battery & RF Power
#define USE_BATTERY 	BATTERY_2AAA

#define USE_REMOTE_ONOFF	1

// DISPLAY
#define	USE_DISPLAY			0

#define USE_SENSOR_CHT8305		0
#define USE_SENSOR_CHT8215		0
#define USE_SENSOR_AHT20_30		1
#define USE_SENSOR_SHT4X		0
#define USE_SENSOR_SHTC3		0
#define USE_SENSOR_SHT30		0

// KEY, BUTTON
#define BUTTON1				GPIO_PD4
#define PD4_INPUT_ENABLE	1
#define PD4_DATA_OUT		0
#define PD4_OUTPUT_ENABLE	0
#define PD4_FUNC			AS_GPIO
#define PULL_WAKEUP_SRC_PD4	PM_PIN_PULLUP_10K

// LED
#define USE_BLINK_LED		1
#define LED_ON				0
#define LED_OFF				(!LED_ON)
#define GPIO_LED			GPIO_PC2
#define PC2_INPUT_ENABLE	1
#define PC2_DATA_OUT		1
#define PC2_OUTPUT_ENABLE	LED_OFF
#define PC2_FUNC			AS_GPIO

// I2C
#define	USE_I2C_DRV			I2C_DRV_SOFT
#define I2C_CLOCK 			400000 // 400 kHz
#define I2C_SCL 			GPIO_PC4
#define PC4_INPUT_ENABLE	1
#define PC4_DATA_OUT		0
#define PC4_OUTPUT_ENABLE	0
#define PULL_WAKEUP_SRC_PC4	PM_PIN_PULLUP_10K

#define I2C_SDA 			GPIO_PC3
#define PC3_INPUT_ENABLE	1
#define PC3_DATA_OUT		0
#define PC3_OUTPUT_ENABLE	0
#define PULL_WAKEUP_SRC_PC3	PM_PIN_PULLUP_10K

// PIR
#define DEF_OCCUPANCY_DELAY		35	// sec (PIR sensor)

#define PIR_ON				1
#define USE_SENSOR_XBR818	1

#if (BOARD == BOARD_ZG204ZV || BOARD == BOARD_ZG204ZV1)
#define GPIO_PIR			GPIO_PD7
#define PD7_INPUT_ENABLE	1
#define PD7_DATA_OUT		0
#define PD7_OUTPUT_ENABLE	0
#define PD7_FUNC			AS_GPIO

#define XBR818_SCL			GPIO_PA0
#define PA0_INPUT_ENABLE	1
#define PA0_DATA_OUT		0
#define PA0_OUTPUT_ENABLE	0
#define PA0_FUNC			AS_GPIO
#define PULL_WAKEUP_SRC_PA0 PM_PIN_PULLUP_10K

#define XBR818_SDA			GPIO_PA1
#define PA1_INPUT_ENABLE	1
#define PA1_DATA_OUT		0
#define PA1_OUTPUT_ENABLE	0
#define PA1_FUNC			AS_GPIO
#define PULL_WAKEUP_SRC_PA1 PM_PIN_PULLUP_10K

#define XBR818_OUT			GPIO_PD7

#elif (BOARD == BOARD_ZG204ZV2 || BOARD == BOARD_ZG204ZV2_TH)

#define GPIO_PIR			GPIO_PA1
#define PA1_INPUT_ENABLE	1
#define PA1_DATA_OUT		0
#define PA1_OUTPUT_ENABLE	0
#define PA1_FUNC			AS_GPIO

#define XBR818_SCL			GPIO_PD7
#define PD7_INPUT_ENABLE	1
#define PD7_DATA_OUT		0
#define PD7_OUTPUT_ENABLE	0
#define PD7_FUNC			AS_GPIO
#define PULL_WAKEUP_SRC_PD7 PM_PIN_PULLUP_10K

#define XBR818_SDA			GPIO_PA0
#define PA0_INPUT_ENABLE	1
#define PA0_DATA_OUT		0
#define PA0_OUTPUT_ENABLE	0
#define PA0_FUNC			AS_GPIO
#define PULL_WAKEUP_SRC_PA0 PM_PIN_PULLUP_10K

#define XBR818_OUT			GPIO_PA1
#else
#error "board!"
#endif

// illuminance sensor
#define USE_SENSOR_LX		2 // =1 - ADC = Ur, =2 - ADC = Us, =3 ZG-223Z

#define DEF_MIN_LEVEL_ZLX		13000 // ILLUMINANCE_LEVEL_SENSING ~20 lx
#define READ_SENSOR_TIMER_SEC 	15 // default, second

#if (BOARD == BOARD_ZG204ZV2_TH) // PB5 = lx sensor power, PB6 = ADC
#define USE_SENSOR_LX_UR	1 // USE_SENSOR_LX == 2 with ADC = Ur (as =1)
#define USE_SENSOR_LX_LINEAR	1 // lx = Ur/Ub * k (as in the stock firmware)
#define ADC_LX_COEF_DEF		3000

#define GPIO_ILLUMI_ADC		GPIO_PB6
#define SHL_ADC_ILLUMI		B6P // see in adc.h ADC_InputPchTypeDef
#define PB6_OUTPUT_ENABLE	0
#define PB6_INPUT_ENABLE	1
#define PB6_FUNC			AS_GPIO

#define GPIO_ILLUMI_ON		GPIO_PB5
#define ILLUMI_POWER_ON		1
#define PB5_DATA_OUT		(!ILLUMI_POWER_ON)
#define PB5_OUTPUT_ENABLE	0
#define PB5_INPUT_ENABLE	1
#define PB5_FUNC			AS_GPIO
#else
#define GPIO_ADC_PULL		PM_PIN_PULLUP_10K

#define GPIO_ILLUMI_ADC		GPIO_PB5
#define SHL_ADC_ILLUMI		B5P // see in adc.h ADC_InputPchTypeDef

#define GPIO_ILLUMI_ON		GPIO_PB6
#define ILLUMI_POWER_ON		0
#define PB6_DATA_OUT		ILLUMI_POWER_ON
#define PB6_OUTPUT_ENABLE	0
#define PB6_INPUT_ENABLE	1
#define PB6_FUNC			AS_GPIO
#endif

// VBAT
#define SHL_ADC_VBAT		1  // "B0P" in adc.h
#define GPIO_VBAT			GPIO_PB0 // missing pin on case TLSR8253F512ET32
#define PB0_INPUT_ENABLE	1
#define PB0_DATA_OUT		1
#define PB0_OUTPUT_ENABLE	1
#define PB0_FUNC			AS_GPIO

// UART
#if ZBHCI_UART
	#error please configurate uart PIN!!!!!!
#endif

// DEBUG
#if UART_PRINTF_MODE
	#define	DEBUG_INFO_TX_PIN	    GPIO_SWS //print
#endif


#endif // (BOARD == BOARD_ZG204ZV || BOARD == BOARD_ZG204ZV1 || BOARD == BOARD_ZG204ZV2 || BOARD == BOARD_ZG204ZV2_TH)
#endif // _BOARD_ZG204ZV_H_
