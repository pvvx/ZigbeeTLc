/********************************************************************************************************
 * @file    app_cfg.h
 *
 * @brief   This is the header file for app_cfg
 *
 *******************************************************************************************************/
#ifndef _APP_CFG_H_
#define _APP_CFG_H_

/**********************************************************************
 * Version configuration
 */
#include "version_cfg.h"

/**********************************************************************
 * Product Information
 */
/* Debug mode config */
#define	DEBUG_ENABLE					0 // lcd = DeviceSysException
//#define	GPIO_PRINTF_MODE			1 // sws_printf() GPIO 1Mbit
//#define	SWS_PRINTF_MODE				1 // sws_printf() SWS

#define USB_PRINTF_MODE         		0 // SDK, always = 0!

/* Flash protect module */
/* Only the firmware area will be locked, the NV data area will not be locked.
 * For details, please refer to drv_flash.c file.
 */
#define FLASH_PROTECT_ENABLE			0


/* HCI interface */
#define ZBHCI_BLE						0  // not used !

/* PM */
#define PM_ENABLE						1  // always = 1

/**********************************************************************
 * Clock & Power
 */
#define CLOCK_SYS_CLOCK_HZ  		24000000 //48000000

/**********************************************************************
 * I2C driver type
 */
#define I2C_DRV_NONE	0
#define I2C_DRV_HARD	1
#define I2C_DRV_SOFT	2

/**********************************************************************
 * Product services
 * Supported services by the device (bits)
 */
#define SERVICE_OTA			0x00000001	// OTA all enable!
#define SERVICE_OTA_EXT		0x00000002	// Compatible BigOTA/ZigbeeOTA
#define SERVICE_PINCODE 	0x00000004	// support pin-code
#define SERVICE_BINDKEY 	0x00000008	// support encryption beacon (bindkey)
#define SERVICE_HISTORY 	0x00000010	// flash logger enable
#define SERVICE_SCREEN		0x00000020	// screen
#define SERVICE_LE_LR		0x00000040	// support extension advertise + LE Long Range
#define SERVICE_THS			0x00000080	// T & H sensor
#define SERVICE_RDS			0x00000100	// wake up when the reed switch + pulse counter
#define SERVICE_KEY			0x00000200	// key "connect"
#define SERVICE_OUTS		0x00000400	// GPIO output
#define SERVICE_INS			0x00000800	// GPIO input
#define SERVICE_TIME_ADJUST 0x00001000	// time correction enabled
#define SERVICE_HARD_CLOCK	0x00002000	// RTC enabled
#define SERVICE_TH_TRG		0x00004000	// use TH trigger out
#define SERVICE_LED			0x00008000	// use led
#define SERVICE_MI_KEYS		0x00010000	// use mi keys
#define SERVICE_PRESSURE	0x00020000	// pressure sensor
#define SERVICE_18B20		0x00040000	// use sensor(s) MY18B20
#define SERVICE_IUS			0x00080000	// use I and U sensor (INA226)
#define SERVICE_PLM			0x00100000	// use PWM-RH and NTC
#define SERVICE_BUTTON		0x00200000	// брелок-кнопка
#define SERVICE_FINDMY		0x00400000	// FindMy
#define SERVICE_SCANTIM		0x00800000	// Scan Time (develop, test only!)
#define SERVICE_ZIGBEE		0x01000000	// ZB-version
#define SERVICE_PIR			0x02000000	// use PIR sensor
#define SERVICE_ILLUMI		0x04000000	// use Illuminance sensor
#define SERVICE_RNDS		0x10000000	// use Raindrop sensor
#define SERVICE_EXTENDED	0x80000000  //


/**********************************************************************
 *  Battery type
 */
#define BATTERY_CR2032		0
#define BATTERY_CR2430		1
#define BATTERY_CR2450		2
#define BATTERY_2AAA		3
#define BATTERY_CR123A		4

/* Board include */
#if defined(BOARD)
#if BOARD == BOARD_CGG1
#include "board_cgg1.h"
#elif BOARD == BOARD_CGG1N
#include "board_cgg1n.h"
#elif BOARD == BOARD_LYWSD03MMC
#include "board_lyws03mmc.h"
#elif BOARD == BOARD_CGDK2
#include "board_cgdk2.h"
#elif BOARD == BOARD_MHO_C122
#include "board_mho_c122.h"
#elif BOARD == BOARD_MHO_C401
#include "board_mho_c401.h"
#elif BOARD == BOARD_MHO_C401N
#include "board_mho_c401n.h"
#elif BOARD == BOARD_TS0201_TZ3000
#include "board_ts0201_tz3000.h"
#elif BOARD == BOARD_TH03Z
#include "board_th03z.h"
#elif (BOARD == BOARD_ZTH01 || BOARD == BOARD_ZTH02)
#include "board_zth01_02.h"
#elif BOARD == BOARD_ZTH03
#include "board_zth03.h"
#elif BOARD == BOARD_ZTH05
#include "board_zth05.h"
#elif BOARD == BOARD_LKTMZL02
#include "board_lktmzl02.h"
#elif BOARD == BOARD_CB3S
#include "board_cb3s.h"
#elif BOARD == BOARD_ZYZTH02
#include "board_zyzth02.h"
#elif BOARD == BOARD_ZYZTH01
#include "board_zyzth02pro.h"
#elif BOARD == BOARD_ZG_227Z
#include "board_zg_227z.h"
#elif (BOARD == BOARD_TS0202_PIR1) || (BOARD == BOARD_TS0202_PIR2) || (BOARD == BOARD_TS0202_PIR3)
#include "board_ts202.h"
#elif BOARD == BOARD_MJWSD06MMC
#include "board_mjwsd06mmc.h"
#elif (BOARD == BOARD_ZG303Z) || (BOARD == BOARD_ZG303Z_ZBEACON)
#include "board_zg303z.h"
#elif BOARD == BOARD_ZBEACON_TH01
#include "board_zbeacon_th01.h"
#elif BOARD == BOARD_ZB_MC
#include "board_zb_mc.h"
#elif BOARD == BOARD_ZBEACON2_TH01
#include "board_zbeacon2_th01.h"
#elif BOARD == BOARD_ZBEACON2_TH01_SHTC3
#include "board_zbeacon2_th01_shtc3.h"
#elif BOARD == BOARD_RSH_HS03
#include "board_rsh_hs03.h"
#elif (BOARD == BOARD_ZG204ZL) || (BOARD == BOARD_ZG204Z)
#include "board_zg204zl.h"
#elif (BOARD == BOARD_ZG204ZV || BOARD == BOARD_ZG204ZV1 || BOARD == BOARD_ZG204ZV2 || BOARD == BOARD_ZG204ZV2_TH)
#include "board_zg204zv.h"
#elif (BOARD == BOARD_ZG204ZS) || (BOARD == BOARD_ZG204ZS_V52)
#include "board_zg204zs.h"
#elif BOARD == BOARD_TS0201WING
#include "board_ts0201_wing.h"
#elif BOARD == BOARD_ZG223Z
#include "board_zg223z.h"
#elif BOARD == BOARD_TH03_ZBPS
#include "board_th03_zbps.h"
#elif BOARD == BOARD_KCTW1Z
#include "board_kctw1z.h"
#else
#error "Define BOARD!"
#endif
#else
#error "Define BOARD!"
#endif

#ifndef USE_TRIGGER
#define USE_TRIGGER				0 // develop
#endif

/**********************************************************************
 * Battery & RF Power
 */
#ifndef USE_BATTERY
#define USE_BATTERY 	BATTERY_CR2032
#endif

/* PA */
#ifndef PA_ENABLE

#if USE_BATTERY == BATTERY_CR2032

#define ZB_TX_POWER_IDX_DEF				RF_POWER_INDEX_P1p99dBm	// TX 8 mA
#define	BLE_TX_POWER_DEF				RF_POWER_P1p99dBm		// TX 8 mA

#elif USE_BATTERY == BATTERY_CR2430

#define ZB_TX_POWER_IDX_DEF				RF_POWER_INDEX_P2p39dBm
#define	BLE_TX_POWER_DEF				RF_POWER_P2p39dBm

#elif USE_BATTERY == BATTERY_CR2450

#define ZB_TX_POWER_IDX_DEF				RF_POWER_INDEX_P2p61dBm
#define	BLE_TX_POWER_DEF				RF_POWER_P2p61dBm

#elif USE_BATTERY == BATTERY_2AAA

#define ZB_TX_POWER_IDX_DEF				RF_POWER_INDEX_P3p01dBm
#define	BLE_TX_POWER_DEF				RF_POWER_P3p01dBm

#elif USE_BATTERY == BATTERY_CR123A

#define ZB_TX_POWER_IDX_DEF				RF_POWER_INDEX_P10p46dBm
#define	BLE_TX_POWER_DEF				RF_POWER_P10p46dBm

#endif // USE_BATTERY
#define PA_ENABLE						0
#else // PA_ENABLE
// PA enabled:
#define ZB_TX_POWER_IDX_DEF				RF_POWER_INDEX_P0p04dBm
#define	BLE_TX_POWER_DEF				RF_POWER_P0p04dBm
#endif

#if USE_BLE
#define	ZB_DEFAULT_TX_POWER_IDX		BLE_TX_POWER_DEF
#define	BLE_DEFAULT_TX_POWER		BLE_TX_POWER_DEF
#else
#define	ZB_DEFAULT_TX_POWER_IDX		ZB_TX_POWER_IDX_DEF
#define	BLE_DEFAULT_TX_POWER		ZB_TX_POWER_IDX_DEF
#endif

/* Voltage detect module */
#define VOLTAGE_DETECT_ENABLE		0 // always = 0!
#define VOLTAGE_DETECT_ADC_PIN 		GPIO_VBAT

/**********************************************************************
 * Sensor configuration
 */
#ifndef USE_SENSOR_TH
#if (DEV_SERVICES & SERVICE_THS)
#define USE_SENSOR_TH  (USE_SENSOR_CHT8305 || USE_SENSOR_CHT8215 || USE_SENSOR_AHT20_30 || USE_SENSOR_SHT4X || USE_SENSOR_SHTC3 || USE_SENSOR_SHT30)
#else
#define USE_SENSOR_TH 0
#endif
#endif

#if (DEV_SERVICES & SERVICE_LED)
#ifndef GPIO_LED
#error "Set GPIO_LED!"
#endif
#else
#ifdef GPIO_LED
#error "Set SERVICE_LED!"
#endif
#endif

#if (DEV_SERVICES & SERVICE_SCREEN)
#if !USE_DISPLAY
#error "Set USE_DISPLAY!"
#endif
#else
#if USE_DISPLAY
#error "Set SERVICE_SCREEN!"
#endif
#endif

#define READ_SENSOR_TIMER_MIN_SEC 	3 // second

#ifndef READ_SENSOR_TIMER_SEC
#define READ_SENSOR_TIMER_SEC 		20 // default, second
#endif

#ifndef READ_SENSOR_TIMER_MAX_SEC
 #if READ_SENSOR_TIMER_SEC < 20
 #define READ_SENSOR_TIMER_MAX_SEC 	40 // second
 #else
 #define READ_SENSOR_TIMER_MAX_SEC 	60 // second
 #endif
#endif

#if READ_SENSOR_TIMER_MAX_SEC > 240
#warning "READ_SENSOR_TIMER_MAX_SEC max 240 second!"
#endif

#define REPORTABLE_SENSOR_TIMER_MIN_SEC 	READ_SENSOR_TIMER_SEC // second
#define REPORTABLE_SENSOR_TIMER_MAX_SEC 	(5*60) // 300 second

#define READ_SENSOR_TIMER_MS 		(READ_SENSOR_TIMER_SEC*1000) // msecond

/**********************************************************************
 * NVM configuration
 */
// ID compatible NV: (0x3D000000 | (APP_RELEASE<<16) | (APP_BUILD<<8) | DEVICE)
// Used NV_MODULE_APP Flash: 0x7a000 - 0x7c000
#define USE_NV_APP	(0x3D012400 | BOARD)	// ID, not change!

typedef enum{
	NV_ITEM_APP_DEV_VER	= 0x60,
	NV_ITEM_APP_DEV_NAME,
	NV_ITEM_APP_MAN_NAME,
	NV_ITEM_APP_THERMOSTAT_UI_CFG,
	NV_ITEM_APP_PIR_CFG,
	NV_ITEM_APP_ILLUMI_LEVEL,
	NV_ITEM_APP_ILLUMI_CFG,
	NV_ITEM_APP_TRIGGER_UI_CFG,
	NV_ITEM_APP_ONOFF_CFG,
	NV_ITEM_APP_DHUM_CFG
} nv_item_app_t;

/**********************************************************************
 * ZCL cluster support setting
 */
#ifndef USE_REMOTE_ONOFF
#define USE_REMOTE_ONOFF		0
#endif

#define ZCL_ON_OFF_SUPPORT				(USE_TRIGGER || USE_REMOTE_ONOFF)
#define ZCL_LEVEL_CTRL_SUPPORT			0 // =0 (!)
#define ZCL_LIGHT_COLOR_CONTROL_SUPPORT	0 // =0 (!)
#define ZCL_POWER_CFG_SUPPORT						1
//#define ZCL_IAS_ZONE_SUPPORT						1
#if (DEV_SERVICES & SERVICE_THS)
#define ZCL_TEMPERATURE_MEASUREMENT_SUPPORT			1
#define ZCL_RELATIVE_HUMIDITY_SUPPORT   			1
#define ZCL_THERMOSTAT_UI_CFG_SUPPORT				1
#endif
#if (DEV_SERVICES & SERVICE_ILLUMI)
#define ZCL_ILLUMINANCE_MEASUREMENT_SUPPORT			1
#define ZCL_ILLUMINANCE_LEVEL_SENSING_SUPPORT		1
#endif
#if (DEV_SERVICES & SERVICE_PIR)
#define ZCL_OCCUPANCY_SENSING_SUPPORT				1
#endif
#define ZCL_POLL_CTRL_SUPPORT						1
#define ZCL_GROUP_SUPPORT							USE_TRIGGER
#define ZCL_OTA_SUPPORT								1
#ifndef OTA_QUERY_INTERVAL
#define OTA_QUERY_INTERVAL							(6*60*60) // sec (u16): zigbee2mqtt checks for an update at most once a day
#endif
#define TOUCHLINK_SUPPORT							0
#define FIND_AND_BIND_SUPPORT						0
#if TOUCHLINK_SUPPORT
#define ZCL_ZLL_COMMISSIONING_SUPPORT				1
#endif
#define USE_CHG_NAME								0

// for consistency
#if ZCL_RELATIVE_HUMIDITY_SUPPORT
#define ZCL_RELATIVE_HUMIDITY
#define ZCL_RELATIVE_HUMIDITY_MEASUREMENT
#endif
#if ZCL_THERMOSTAT_UI_CFG_SUPPORT
#define ZCL_THERMOSTAT_UI_CFG				1
#endif
#if ZCL_DIHUMIDIFICATION_CONTROL_SUPPORT
#define ZCL_DIHUMIDIFICATION_CONTROL		1
#endif
/**********************************************************************
 * BLE configuration
 */
#define APP_SECURITY_ENABLE      			0
#define APP_DIRECT_ADV_ENABLE				1
#define BLE_APP_PM_ENABLE					PM_ENABLE
#define PM_DEEPSLEEP_RETENTION_ENABLE		PM_ENABLE

#define USE_DEVICE_INFO_CHR_UUID			1
#define USE_FLASH_SERIAL_UID				1
#define USE_BLE_OTA							ZCL_OTA_SUPPORT

/**********************************************************************
 * Modules configuration
 */

/* Configure startup */
#define STARTUP_IN_BLE		1	// always =1 (if BLE)!

/* Watch dog module */
#define MODULE_WATCHDOG_ENABLE						0

#if (ZBHCI_USB_PRINT || ZBHCI_USB_CDC || ZBHCI_USB_HID || ZBHCI_UART)
	#define ZBHCI_EN								1
#endif

#if USE_REMOTE_ONOFF && (!USE_BLE)
#ifndef USE_RETRY_ONOFF
#define USE_RETRY_ONOFF		240 // sec, =0 Off
#endif
#endif
/**********************************************************************
 * EV configuration
 */
typedef enum{
	EV_POLL_ED_DETECT,
	EV_POLL_HCI,
    EV_POLL_IDLE,
	EV_POLL_MAX,
}ev_poll_e;

/**********************************************************************
 * Stack configuration
 */
#include "includes/zb_config.h"
#include "stack_cfg.h"

//#define USE_DEBUG_PRINTF (SWS_PRINTF_MODE)
#include "sws_printf.h"

#if USE_DISPLAY_SIGNAL_LEVEL

/* RSSI of the last MAC ACK received while waiting for one: for an end device the parent's answer (LCD signal level) */
typedef struct {
	// updated by the ACKs of polls and reports - no extra radio traffic
	signed char rssi; // current ack rssi, from mac_phy.c rf_rx_irq_handler()
	unsigned char cnt; // current ack count, from mac_phy.c rf_rx_irq_handler()
} g_ack_t;

extern g_ack_t g_ack;

#endif

#endif // _APP_CFG_H_
