/**********************************************************************
 * INCLUDES
 */
#include "tl_common.h"
#include "app_main.h"
#include "app_utils.h"
#include "zb_api.h"
#include "zcl_include.h"
#include "bdb.h"
#include "ota.h"
#include "app_main.h"
#if ZBHCI_EN
#include "zbhci.h"
#endif

#include "app_ui.h"
#include "app_onoff.h"
#include "zcl_relative_humidity.h"
#include "zcl_illuminance_level_sensing.h"
#ifdef ZCL_DIHUMIDIFICATION_CONTROL
#include "zcl_dehumidification_control.h"
#endif
#include "chip_8258/timer.h"
#include "sensor_th.h"
#include "battery.h"
#include "lcd.h"
#include "reporting.h"
#include "ext_ota.h"
//#include "zcl_thermostat_ui_cfg.h"
#if USE_BLE
#include "ble_cfg.h"
#include "zigbee_ble_switch.h"
#endif
#if USE_TRIGGER
#include "trigger.h"
#endif
#if (DEV_SERVICES & SERVICE_PLM)
#include "sensor_rh.h"
#endif
#if USE_SENSOR_LX
#include "sensor_lx.h"
#endif
#if (DEV_SERVICES & SERVICE_PIR)
#include "sensor_pir.h"
#endif
#if USE_SENSOR_XBR818
#include "sensor_xbr818.h"
#endif
#if USE_SENSOR_RC2417
#include "sensor_rc2417.h"
#endif
#if (BOARD == BOARD_ZG223Z)
#include "sensors_zg223z.h"
#endif

/**********************************************************************
 * LOCAL CONSTANTS
 */


/**********************************************************************
 * TYPEDEFS
 */


/**********************************************************************
 * GLOBAL VARIABLES
 */
app_ctx_t g_sensorAppCtx;

/* Build fails if a timer handle in app_ctx_t is not 4-aligned (see app_main.h). */
#define APP_CTX_HANDLE_ALIGNED(m) \
	typedef char app_ctx_aligned_##m[(__builtin_offsetof(app_ctx_t, m) & 3) ? -1 : 1]
#if !USE_BLE
APP_CTX_HANDLE_ALIGNED(timerTaskEvt);
#endif
APP_CTX_HANDLE_ALIGNED(timerLedEvt);
APP_CTX_HANDLE_ALIGNED(timerKeyEvt);
APP_CTX_HANDLE_ALIGNED(timerSteerEvt);
APP_CTX_HANDLE_ALIGNED(timerRejoinBackoffEvt);
#ifdef ZCL_IDENTIFY
APP_CTX_HANDLE_ALIGNED(timerIdentifyEvt);
#endif

#if ZCL_OTA_SUPPORT
extern ota_callBack_t sensorDevice_otaCb;

//running code firmware information
ota_preamble_t sensorDevice_otaInfo = {
	.fileVer 			= FILE_VERSION,
	.imageType 			= IMAGE_TYPE,
	.manufacturerCode 	= MANUFACTURER_CODE_TELINK,
};
#endif


//Must declare the application call back function which used by ZDO layer
const zdo_appIndCb_t appCbLst = {
	bdb_zdoStartDevCnf,//start device cnf cb
	NULL,//reset cnf cb
	NULL,//device announce indication cb
	sensorDevice_leaveIndHandler,//leave ind cb
	sensorDevice_leaveCnfHandler,//leave cnf cb
	NULL,//nwk update ind cb
	NULL,//permit join ind cb
	NULL,//nlme sync cnf cb
	NULL,//tc join ind cb
	NULL,//tc detects that the frame counter is near limit
#if !USE_BLE
	sensorDevice_nwkStatusIndHandler //nwk status ind cb
#endif
};


/**
 *  @brief Definition for bdb commissioning setting
 */
bdb_commissionSetting_t g_bdbCommissionSetting = {
	.linkKey.tcLinkKey.keyType = SS_GLOBAL_LINK_KEY,
	.linkKey.tcLinkKey.key = (u8 *)tcLinkKeyCentralDefault,       		//can use unique link key stored in NV

	.linkKey.distributeLinkKey.keyType = MASTER_KEY,
	.linkKey.distributeLinkKey.key = (u8 *)linkKeyDistributedMaster,  	//use linkKeyDistributedCertification before testing

	.linkKey.touchLinkKey.keyType = MASTER_KEY,
	.linkKey.touchLinkKey.key = (u8 *)touchLinkKeyMaster,   			//use touchLinkKeyCertification before testing

#if TOUCHLINK_SUPPORT
	.touchlinkEnable = 1,												/* enable touch-link */
#else
	.touchlinkEnable = 0,												/* disable touch-link */
#endif
	.touchlinkChannel = DEFAULT_CHANNEL, 								/* touch-link default operation channel for target */
	.touchlinkLqiThreshold = 0xA0,			   							/* threshold for touch-link scan req/resp command */
};

/**********************************************************************
 * LOCAL VARIABLES
 */

/**********************************************************************
 * FUNCTIONS
 */

void populate_date_code(void) {
	u8 month;
	if (__DATE__[0] == 'J' && __DATE__[1] == 'a' && __DATE__[2] == 'n') month = 1;
	else if (__DATE__[0] == 'F') month = 2;
	else if (__DATE__[0] == 'M' && __DATE__[1] == 'a' && __DATE__[2] == 'r') month = 3;
	else if (__DATE__[0] == 'A' && __DATE__[1] == 'p') month = 4;
	else if (__DATE__[0] == 'M' && __DATE__[1] == 'a' && __DATE__[2] == 'y') month = 5;
	else if (__DATE__[0] == 'J' && __DATE__[1] == 'u' && __DATE__[2] == 'n') month = 6;
	else if (__DATE__[0] == 'J' && __DATE__[1] == 'u' && __DATE__[2] == 'l') month = 7;
	else if (__DATE__[0] == 'A' && __DATE__[1] == 'u') month = 8;
	else if (__DATE__[0] == 'S') month = 9;
	else if (__DATE__[0] == 'O') month = 10;
	else if (__DATE__[0] == 'N') month = 11;
	else if (__DATE__[0] == 'D') month = 12;

	g_zcl_basicAttrs.dateCode[1] = __DATE__[7];
	g_zcl_basicAttrs.dateCode[2] = __DATE__[8];
	g_zcl_basicAttrs.dateCode[3] = __DATE__[9];
	g_zcl_basicAttrs.dateCode[4] = __DATE__[10];
	g_zcl_basicAttrs.dateCode[5] = '0' + month / 10;
	g_zcl_basicAttrs.dateCode[6] = '0' + month % 10;
	g_zcl_basicAttrs.dateCode[7] = __DATE__[4] >= '0' ? (__DATE__[4]) : '0';
	g_zcl_basicAttrs.dateCode[8] = __DATE__[5];
}


void populate_hw_version(void) {
#if BOARD == BOARD_LYWSD03MMC
/*
 HW  | LCD I2C addr | SHTxxx I2C addr | Note
-----|--------------|-----------------|---------
B1.4 | 0x3C         | 0x70   (SHTC3)  |
B1.5 | UART!        | 0x70   (SHTC3)  |
B1.6 | UART!        | 0x44   (SHT4x)  |
B1.7 | 0x3C         | 0x44   (SHT4x)  | Test   original string HW
B1.9 | 0x3E         | 0x44   (SHT4x)  |
B2.0 | 0x3C         | 0x44   (SHT4x)  | Test   original string HW
*/
#if USE_BLE
    ble_attr.my_HardStr[0] = 'B';
    ble_attr.my_HardStr[1] = '1';
    ble_attr.my_HardStr[2] = '.';
#endif
    if (scr.i2c_address == B14_I2C_ADDR << 1) {
        if (sensor_ht.sensor_type == TH_SENSOR_SHTC3) { // sensor_version == 0)
            g_zcl_basicAttrs.hwVersion = BOARD_LYWSD03MMC_B14; // B1.4
#if USE_BLE
            ble_attr.my_HardStr[3] = '4';
#endif
        } else {
            g_zcl_basicAttrs.hwVersion = BOARD_LYWSD03MMC_B20; // B2.0 or B1.7
#if USE_BLE
            ble_attr.my_HardStr[1] = '2';
            ble_attr.my_HardStr[3] = '0';
#endif
        }
    } else if (scr.i2c_address == (B16_I2C_ADDR << 1)) {
        if (sensor_ht.sensor_type == TH_SENSOR_SHTC3) { // (sensor_version == 0)
            g_zcl_basicAttrs.hwVersion = BOARD_LYWSD03MMC_B15; // B1.5
#if USE_BLE
            ble_attr.my_HardStr[3] = '5';
#endif
        } else if (scr.i2c_address == N16_I2C_ADDR) {
            g_zcl_basicAttrs.hwVersion = BOARD_LYWSD03MMC_N16; // N1.6
#if USE_BLE
            ble_attr.my_HardStr[3] = '1';
#endif
        } else {
            g_zcl_basicAttrs.hwVersion = BOARD_LYWSD03MMC_B16; // B1.6
#if USE_BLE
            ble_attr.my_HardStr[3] = '6';
#endif
        }
    } else if (scr.i2c_address == (B19_I2C_ADDR << 1)) {
        g_zcl_basicAttrs.hwVersion = BOARD_LYWSD03MMC_B19; // B1.9
#if USE_BLE
        ble_attr.my_HardStr[3] = '9';
#endif
    }
#else // BOARD != BOARD_LYWSD03MMC
    g_zcl_basicAttrs.hwVersion = BOARD;
#if USE_BLE
    ble_attr.my_HardStr[0] = 'V';
    ble_attr.my_HardStr[1] = '0';
    ble_attr.my_HardStr[2] = '0' + BOARD / 10;
    ble_attr.my_HardStr[3] = '0' + BOARD % 10;
#endif
#endif
}

#if SHOW_SMILEY

u8 is_comfort(s16 t, u16 h) {
	u8 ret = 0;
	if (t >= g_zcl_thermostatUICfgAttrs.temp_comfort_min
		&& t <= g_zcl_thermostatUICfgAttrs.temp_comfort_max
		&& h >= g_zcl_thermostatUICfgAttrs.humi_comfort_min
		&& h <= g_zcl_thermostatUICfgAttrs.humi_comfort_max)
		ret = 1;
	return ret;
}
#endif

#if	USE_DISPLAY
void show_th(void) {
#ifdef ZCL_THERMOSTAT_UI_CFG
    		if (g_zcl_thermostatUICfgAttrs.TemperatureDisplayMode) {
    			// (°F) = (Temperature in degrees Celsius (°C) * 9/5) + 32.
    			show_big_number_x10(((sensor_ht.temp * 9 + 25) / 50) + 320, TEMP_SYMBOL_F); // convert C to F
    		} else {
    			show_big_number_x10((sensor_ht.temp + 5) / 10, TEMP_SYMBOL_C);
    		}
#else // !ZCL_THERMOSTAT_UI_CFG
    		show_big_number_x10((sensor_ht.temp  + 5) / 10, TEMP_SYMBOL_C);
#endif // ZCL_THERMOSTAT_UI_CFG

#ifdef USE_DISPLAY_SMALL_NUMBER_X10
    		show_small_number_x10((sensor_ht.humi + 5)/ 10, 1);
#else
    		show_small_number((sensor_ht.humi + 50) / 100, 1);
#endif
#ifdef USE_DISPLAY_BATTERY_LEVEL
    		show_battery_symbol(true, g_zcl_powerAttrs.batteryPercentage);
#else
    		show_battery_symbol(g_zcl_powerAttrs.batteryPercentage < 25);
#endif
#if SHOW_SMILEY
#ifdef ZCL_THERMOSTAT_UI_CFG
    		if(g_zcl_thermostatUICfgAttrs.showSmiley == 0)
    			show_smiley(is_comfort(sensor_ht.temp, sensor_ht.humi) ? SMILE_HAPPY : SMILE_SAD);
    		else
    			show_smiley(SMILE_NONE);
#else
    		show_smiley(is_comfort(sensor_ht.temp, sensor_ht.humi) ? SMILE_HAPPY : SMILE_SAD);
#endif // ZCL_THERMOSTAT_UI_CFG
#endif // SHOW_SMILEY
}
#endif // USE_DISPLAY


void read_sensor_and_show(void) {
#if (USE_SENSOR_LX == 1) || ((USE_SENSOR_LX == 2) && !USE_SENSOR_TH) || (USE_SENSOR_RND)
#if (USE_SENSOR_RND)
	read_sensors();
#else
	read_illumi_sensor();
#endif
#ifdef ZCL_POWER_CFG
	g_zcl_powerAttrs.batteryVoltage = (u8)((measured_battery.average_mv + 50) / 100);
	g_zcl_powerAttrs.batteryPercentage = (u8)measured_battery.level;
#endif
#elif USE_SENSOR_TH
	if(sensor_ht.read_callback)
		sensor_ht.read_callback();
	else read_sensor();
#else
	battery_detect(0);
#ifdef ZCL_POWER_CFG
	g_zcl_powerAttrs.batteryVoltage = (u8)((measured_battery.average_mv + 50) / 100);
	g_zcl_powerAttrs.batteryPercentage = (u8)measured_battery.level;
#endif
#endif
#if USE_SENSOR_TH && USE_TRIGGER
	if(sensor_ht.flag & FLG_MEASURE_HT_TRG) {
		sensor_ht.flag &= ~FLG_MEASURE_HT_TRG;
		set_trigger_out();
	}
#endif
#if	USE_DISPLAY
#ifdef ZCL_THERMOSTAT_UI_CFG
    if(!g_zcl_thermostatUICfgAttrs.display_off
    	// no redraw over the reset screen while the button is held
    	&& !(g_sensorAppCtx.keyPressed && clock_time_exceed(g_sensorAppCtx.keyPressedTime, BUTTON_ZIGBEE_RESET_MS * 1000))) {
#endif // ZCL_THERMOSTAT_UI_CFG
    	if(sensor_ht.flag & FLG_MEASURE_HT_LCD) {
    		sensor_ht.flag &= ~FLG_MEASURE_HT_LCD;
    		show_th();
    	} else {
    		show_err_sensors();
    	}
#if USE_BLE
extern u8 blt_state;
		show_ble_symbol(blt_state);
#endif
		update_lcd();
#ifdef ZCL_THERMOSTAT_UI_CFG
    }
#endif
#endif // USE_DISPLAY
	while(clock_time() - g_sensorAppCtx.secTimeTik >= CLOCK_16M_SYS_TIMER_CLK_1S) {
		g_sensorAppCtx.secTimeTik += CLOCK_16M_SYS_TIMER_CLK_1S;
		g_sensorAppCtx.reportUpSec++; // + 1 sec
	}
}


/**********************************************************************
 * FUNCTIONS
 */
void sensors_task(void) {
#if USE_SENSOR_TH
	if(sensor_ht.read_callback)
		sensor_ht.read_callback();
	else
#endif
	{
		u32 tt = clock_time();
		if(tt - g_sensorAppCtx.readSensorTime >= g_sensorAppCtx.measureInterval) {
			g_sensorAppCtx.readSensorTime = tt;
			read_sensor_and_show();
#if (USE_SENSOR_LX == 1) || ((USE_SENSOR_LX == 2) && !USE_SENSOR_TH)
			g_sensorAppCtx.reportFlg = FLG_CHECK_REPORT; // check report table
#endif
		}
	}
#ifdef USE_EPD
	task_lcd();
#endif
}

#if !USE_BLE
#if USE_DISPLAY
#define SENSORS_TIMER_MS	(g_zcl_pollCtrlAttrs.longPollInterval * POLL_RATE_QUARTERSECONDS)
#else
#define SENSORS_TIMER_MS	(600 * 1000) // only keeps a wake-up timer
#endif

/* Clears the handle before the timer is deleted: the timer slot can be reused */
s32 sensors_timer_cb(void *arg) {
	sensors_task();
	if(zb_isDeviceJoinedNwk() && !g_sensorAppCtx.linkDown) {
		g_sensorAppCtx.timerTaskEvt = NULL;
		return -1; // delete timer
	}
	return 0;
}
#endif

/**********************************************************************
 * FUNCTIONS
 */
void app_task(void)
{
	u16 rep_uptime_sec;
#if !USE_BLE
	sensors_task();
	task_keys();
#endif
#if (DEV_SERVICES & SERVICE_PIR)
	task_pir();
#endif
	if(bdb_isIdle()) {
		// report handler
		if(zb_isDeviceJoinedNwk()) {
#if	USE_DISPLAY
			if(!g_zcl_thermostatUICfgAttrs.display_off) {
				if(!g_sensorAppCtx.timerLedEvt) {
					show_connected_symbol(true);
					update_lcd();
				}
			}
#endif // USE_DISPLAY
#if USE_BLINK_LED
			if(!g_sensorAppCtx.timerLedEvt)
				light_off();
#endif // USE_BLINK_LED
#if USE_RETRY_ONOFF
			taskRetryOnOff();
#endif
			rep_uptime_sec = g_sensorAppCtx.reportUpSec;
			if(rep_uptime_sec || g_sensorAppCtx.reportFlg) {
				g_sensorAppCtx.reportUpSec = 0;
				if(app_chk_report(rep_uptime_sec) == ZCL_STA_SUCCESS)
					g_sensorAppCtx.reportFlg = 0;
				else
					g_sensorAppCtx.reportFlg = FLG_REPEAT_REPORT;
#if USE_TRIGGER
				send_onoff();
#endif
			}
		} else { // Device not Joined
#if	USE_DISPLAY
			if(!g_zcl_thermostatUICfgAttrs.display_off) {
				if(!g_sensorAppCtx.timerLedEvt) {
					show_connected_symbol(false);
					update_lcd();
				}
			}
#endif // USE_DISPLAY
#if USE_BLINK_LED
			if(!g_sensorAppCtx.timerLedEvt)
				light_blink_start(1, 50, 15000);
#endif // USE_BLINK_LED
		}
#if PM_ENABLE
#ifdef USE_EPD
		task_lcd();
#endif
#if !USE_BLE
#if	USE_SENSOR_TH
		if(sensor_ht.read_callback) {
			sensor_ht.read_callback();
		} else
#endif // USE_SENSOR_TH
		{
			// no timer: the device would sleep until a button press
			if(!g_sensorAppCtx.timerTaskEvt) {
				ev_timer_event_t *n = ev_timer_nearestGet();
				if(!n || n->timeout > SENSORS_TIMER_MS + 1000)
					g_sensorAppCtx.timerTaskEvt = TL_ZB_TIMER_SCHEDULE(sensors_timer_cb, NULL, SENSORS_TIMER_MS);
			}
			sws_buffer_flush();
			drv_pm_lowPowerEnter();
		}
#endif // !USE_BLE
#endif // PM_ENABLE
	}
}

#if USE_PRINTF || DEBUG_ENABLE
void sensorDeviceSysException(void)
{
	extern volatile u16 T_evtExcept[4];
	sws_printf("SysException: %d, %04x\n", T_evtExcept[0], T_evtExcept[1]);
 #if USE_DISPLAY
	show_big_number_x10(T_evtExcept[0], 0);
  #ifdef USE_DISPLAY_SMALL_NUMBER_X10
	show_small_number_x10(T_evtExcept[1], TEMP_SYMBOL_E);
  #else
	show_small_number(T_evtExcept[1], TEMP_SYMBOL_E);
  #endif
	update_lcd();
  #ifdef USE_EPD
	while(task_lcd()) sleep_us(USE_EPD*1000);
  #endif
 #endif
	sws_buffer_flush();
	// zb_resetDevice();
	drv_pm_longSleep(PM_SLEEP_MODE_DEEPSLEEP, PM_WAKEUP_SRC_TIMER, 20*1000);
}
#endif

#if !USE_BLE
/**
 *  @brief Definition for BDB finding and binding cluster
 */
u16 bdb_findBindClusterList[] =
{
#ifdef ZCL_ON_OFF
	ZCL_CLUSTER_GEN_ON_OFF,
#endif
};

/**
 *  @brief Definition for BDB finding and binding cluster number
 */
#define FIND_AND_BIND_CLUSTER_NUM		(sizeof(bdb_findBindClusterList)/sizeof(bdb_findBindClusterList[0]))
#endif

/*********************************************************************
 * @fn      user_app_init
 *
 * @brief   This function initialize the application
 *
 * @param   None
 *
 * @return  None
 */
void user_app_init(void)
{
	u32 reportableChange;

	sws_init();
	sws_puts("Init..\n");

	/* Populate properties with compiled-in values */
	// populate_sw_build();
	populate_date_code();

#if USE_BLE
	blc_initMacAddress(CFG_MAC_ADDRESS, mac_public, mac_random_static);
#endif

#if 1 // (ZCL_THERMOSTAT_UI_CFG_SUPPORT || USE_CHG_NAME)
	init_nv_app();
#endif

	//TODO: set bool AUTO_QUICK_DATA_POLL_ENABLE = FALSE ? -> zb_config.c
#if QUICK_POLL_DISABLE
	AUTO_QUICK_DATA_POLL_ENABLE = FALSE; // look zb_config.c
#endif
	/* Initialize ZB stack */
	zb_init();
	/* Register stack CB */
	zb_zdoCbRegister((zdo_appIndCb_t *)&appCbLst);

#if	USE_DISPLAY
	LCD_INIT_DELAY();
#endif

#if USE_SENSOR_XBR818
	xbr818_init();
#endif
#if USE_SENSOR_RC2417
	rc2417_init();
#endif
	init_sensor();

#if	USE_DISPLAY
	init_lcd();
	show_connected_symbol(false);
#endif
#if USE_PRINTF || DEBUG_ENABLE
	/* Register except handler for test */
	sys_exceptHandlerRegister(sensorDeviceSysException);
#endif


	populate_hw_version();


#if ZCL_POLL_CTRL_SUPPORT
	af_powerDescPowerModeUpdate(POWER_MODE_RECEIVER_COMES_PERIODICALLY);
#else
	af_powerDescPowerModeUpdate(POWER_MODE_RECEIVER_COMES_WHEN_STIMULATED);
#endif
    /* Initialize ZCL layer */
	/* Register Incoming ZCL Foundation command/response messages */
	zcl_init(sensorDevice_zclProcessIncomingMsg);

	/* Register endPoint */
	af_endpointRegister(SENSOR_DEVICE_ENDPOINT, (af_simple_descriptor_t *)&sensorDevice_simpleDesc, zcl_rx_handler, afTestOnOffCb);
#if (DEV_SERVICES & SERVICE_PLM)
	af_endpointRegister(SENSOR_DEVICE_ENDPOINT2, (af_simple_descriptor_t *)&sensorDevice_simpleDesc2, zcl_rx_handler, NULL);
#endif
	zcl_reportingTabInit();

	/* Register ZCL specific cluster information */
	zcl_register(SENSOR_DEVICE_ENDPOINT, SENSOR_DEVICE_CB_CLUSTER_NUM, (zcl_specClusterInfo_t *)g_sensorDeviceClusterList);
#if (DEV_SERVICES & SERVICE_PLM)
	zcl_register(SENSOR_DEVICE_ENDPOINT2, SENSOR_DEVICE_CB_CLUSTER_NUM2, (zcl_specClusterInfo_t *)g_sensorDeviceClusterList2);
#endif

#if ZCL_OTA_SUPPORT
    ota_init(OTA_TYPE_CLIENT, (af_simple_descriptor_t *)&sensorDevice_simpleDesc, &sensorDevice_otaInfo, &sensorDevice_otaCb);
#endif

    // read sensors
	read_sensor_and_show();

    light_off();

	// keys init
	keys_init();

	/* User's Task */
#if ZBHCI_EN
	ev_on_poll(EV_POLL_HCI, zbhciTask);
#endif
	ev_on_poll(EV_POLL_IDLE, app_task);

	/* Load the pre-install code from flash */
	if(bdb_preInstallCodeLoad(&g_sensorAppCtx.tcLinkKey.keyType, g_sensorAppCtx.tcLinkKey.key) == RET_OK){
		g_bdbCommissionSetting.linkKey.tcLinkKey.keyType = g_sensorAppCtx.tcLinkKey.keyType;
		g_bdbCommissionSetting.linkKey.tcLinkKey.key = g_sensorAppCtx.tcLinkKey.key;
	}
	/* Set default reporting configuration */
	reportableChange = 0;
#ifdef ZCL_POWER_CFG
    bdb_defaultReportingCfg(
		SENSOR_DEVICE_ENDPOINT,
		HA_PROFILE_ID,
		ZCL_CLUSTER_GEN_POWER_CFG,
		ZCL_ATTRID_BATTERY_VOLTAGE,
		360,
		3600,
		(u8 *)&reportableChange
	);
    bdb_defaultReportingCfg(
		SENSOR_DEVICE_ENDPOINT,
		HA_PROFILE_ID,
		ZCL_CLUSTER_GEN_POWER_CFG,
		ZCL_ATTRID_BATTERY_PERCENTAGE_REMAINING,
		360,
		3600,
		(u8 *)&reportableChange
	);
#endif
#ifdef ZCL_ON_OFF
#if !NOT_INPYT_ONOFF
    reportableChange = 0;
    bdb_defaultReportingCfg(
    	SENSOR_DEVICE_ENDPOINT,
		HA_PROFILE_ID,
		ZCL_CLUSTER_GEN_ON_OFF,
		ZCL_ATTRID_ONOFF,
        0, 3600,
		(u8 *)&reportableChange);
#endif
#endif
#ifdef ZCL_ILLUMINANCE_MEASUREMENT
        reportableChange = 10;
		bdb_defaultReportingCfg(
			SENSOR_DEVICE_ENDPOINT,
			HA_PROFILE_ID,
			ZCL_CLUSTER_MS_ILLUMINANCE_MEASUREMENT,
			ZCL_ATTRID_MEASURED_VALUE,
			REPORTABLE_SENSOR_TIMER_MIN_SEC,
			REPORTABLE_SENSOR_TIMER_MAX_SEC,
			(u8 *)&reportableChange
		);
#ifdef ZCL_ILLUMINANCE_LEVEL_SENSING
    	reportableChange = 0;
		bdb_defaultReportingCfg(
			SENSOR_DEVICE_ENDPOINT,
			HA_PROFILE_ID,
			ZCL_CLUSTER_MS_ILLUMINANCE_LEVEL_SENSING_CONFIG,
			ZCL_ATTRID_ILSC_LEVEL_STATUS,
			0,
			3600,
			(u8 *)&reportableChange
		);
#endif // ZCL_ILLUMINANCE_LEVEL_SENSING
#endif // ZCL_ILLUMINANCE_MEASUREMENT
#ifdef ZCL_TEMPERATURE_MEASUREMENT
    reportableChange = 10;
	bdb_defaultReportingCfg(
		SENSOR_DEVICE_ENDPOINT,
		HA_PROFILE_ID,
		ZCL_CLUSTER_MS_TEMPERATURE_MEASUREMENT,
		ZCL_TEMPERATURE_MEASUREMENT_ATTRID_MEASUREDVALUE,
		REPORTABLE_SENSOR_TIMER_MIN_SEC,
		REPORTABLE_SENSOR_TIMER_MAX_SEC,
		(u8 *)&reportableChange
	);
#endif
#if (DEV_SERVICES & SERVICE_PLM)
    reportableChange = 50;
	bdb_defaultReportingCfg(
		SENSOR_DEVICE_ENDPOINT2,
		HA_PROFILE_ID,
		ZCL_CLUSTER_MS_RELATIVE_HUMIDITY,
		ZCL_RELATIVE_HUMIDITY_ATTRID_MEASUREDVALUE,
		REPORTABLE_SENSOR_TIMER_MIN_SEC,
		REPORTABLE_SENSOR_TIMER_MAX_SEC,
		(u8 *)&reportableChange
	);
#endif
#ifdef ZCL_RELATIVE_HUMIDITY_MEASUREMENT
    reportableChange = 50;
	bdb_defaultReportingCfg(
		SENSOR_DEVICE_ENDPOINT,
		HA_PROFILE_ID,
		ZCL_CLUSTER_MS_RELATIVE_HUMIDITY,
		ZCL_RELATIVE_HUMIDITY_ATTRID_MEASUREDVALUE,
		REPORTABLE_SENSOR_TIMER_MIN_SEC,
		REPORTABLE_SENSOR_TIMER_MAX_SEC,
		(u8 *)&reportableChange
	);
#endif
#ifdef ZCL_OCCUPANCY_SENSING
    	reportableChange = 0;
		bdb_defaultReportingCfg(
			SENSOR_DEVICE_ENDPOINT,
			HA_PROFILE_ID,
			ZCL_CLUSTER_MS_OCCUPANCY_SENSING,
			ZCL_ATTRID_OCCUPANCY,
			0,
			3600,
			(u8 *)&reportableChange
		);
#endif
#ifdef ZCL_DIHUMIDIFICATION_CONTROL
    	reportableChange = 0;
		bdb_defaultReportingCfg(
			SENSOR_DEVICE_ENDPOINT,
			HA_PROFILE_ID,
			ZCL_CLUSTER_HAVC_DIHUMIDIFICATION_CONTROL,
			ZCL_ATTRID_DHUM_COOLING,
			0,
			3600,
			(u8 *)&reportableChange
		);
#endif

//#if !USE_BLE
//	bdb_findBindMatchClusterSet(FIND_AND_BIND_CLUSTER_NUM, bdb_findBindClusterList);
//#endif
	/* Initialize BDB */
	bdb_init((af_simple_descriptor_t *)&sensorDevice_simpleDesc,
			&g_bdbCommissionSetting, &g_zbDemoBdbCb, drv_pm_deepSleep_flag_get() ? 0 : 1);

#if USE_BLE && defined(STARTUP_IN_BLE) && (!STARTUP_IN_BLE) // Startup in Zigbee ?
	u32 r = drv_disable_irq();
	switch_to_zb_context();
	drv_restore_irq(r);
#endif
}

/*********************************************************************
 * @fn      user_init
 *
 * @brief   User level initialization code.
 *
 * @param   isRetention - if it is waking up with ram retention.
 *
 * @return  None
 */
void user_init(bool isRetention)
{

#if ZBHCI_EN
	zbhciInit();
#endif

	if(!isRetention){

		/* Initialize user application */
		user_app_init();

	} else {
		/* Re-config phy when system recovery from deep sleep with retention */
		mac_phyReconfig();
	}
}
