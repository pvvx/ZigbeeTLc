/*
 * sensor_lx.h
 *
 *  Created on: 3 апр. 2026 г.
 *      Author: pvvx
 */

#ifndef _SENSOR_LX_H_
#define _SENSOR_LX_H_

#define ZCL_CUSTOM_ATTRID_MEASURE_INTERVAL	0x5000
#define ZCL_CUSTOM_ATTRID_LX_SENSOR_ZERO	0x5001
#define ZCL_CUSTOM_ATTRID_LX_SENSOR_COEF	0x5002
#define ZCL_CUSTOM_ATTRID_LX_SENSOR_TAGET	0x5003

#if USE_SENSOR_LX == 2
#ifndef ADC_LX_ZERO_DEF
#define ADC_LX_ZERO_DEF	0
#endif
#ifndef ADC_LX_COEF_DEF
#define ADC_LX_COEF_DEF	5000  // = max 5000 lx
#endif
#else // USE_SENSOR_LX == 1
#ifndef ADC_LX_ZERO_DEF
#define ADC_LX_ZERO_DEF	29400
#endif
#ifndef ADC_LX_COEF_DEF
#define ADC_LX_COEF_DEF	3000  // = max 3000 lx
#endif
#endif

/**
 *  @brief Defined for Illuminance Measure cluster attributes
 */

typedef struct {
	u16 k; // coef
	u16 z; // zero
#ifndef ZCL_THERMOSTAT_UI_CFG
	u32 measureInterval;
#endif
} ilumi_cfg_t;

typedef struct {
	ilumi_cfg_t cfg;
	u16 measuredVal;
	u16 minMeasuredVal;

	u16 maxMeasuredVal;
#ifdef ZCL_ILLUMINANCE_LEVEL_SENSING
	u16 TargetLevelzLx; // zlx
	u32 lxTargetLevel; // lx
#endif
#ifdef ZCL_ATTR_TOLERANCE_ENABLE
	u16 tolerance;
#endif
#ifdef ZCL_ILLUMINANCE_LEVEL_SENSING
	u8 levelStatus;
#endif
#ifdef ZCL_ATTR_LIGHT_SENSOR_TYPE_ENABLE
	u8 lightSensorType;
#endif
} zcl_illuminanceAttr_t;

extern zcl_illuminanceAttr_t g_zcl_illuminanceAttrs;

u16 calk_10000_log10(u32 x);
u32 pow10_fixed(u16 x);

void init_sensor(void);

int read_illumi_sensor(void);

void zcl_illuminanceLevel_save(int init);
void zcl_illuminanceConfig_save(int init);

#endif /* _SENSOR_LX_H_ */
