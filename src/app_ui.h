/********************************************************************************************************
 * @file    app_ui.h
 *
 * @brief   This is the header file for app_ui
 *
 *******************************************************************************************************/

#ifndef _APP_UI_H_
#define _APP_UI_H_

/**********************************************************************
 * CONSTANT
 */
#define BUTTON_ZIGBEE_RESET_MS		6900 // button hold time for Zigbee leave/reset (~7 s)

/**********************************************************************
 * TYPEDEFS
 */

/**********************************************************************
 * FUNCTIONS
 */
void light_blink_start(u8 times, u16 ledOnTime, u16 ledOffTime);
void light_blink_stop(void);

//void light_init(void); // = light_off();
void light_on(void);
void light_off(void);

void keys_init(void);
void task_keys(void);

void read_sensor_start(u16 delayTime);

#ifdef  GPIO_LED
static inline void led_on(void) {
	gpio_write(GPIO_LED, LED_ON);
	gpio_setup_up_down_resistor(GPIO_LED, (LED_ON)? PM_PIN_PULLUP_10K : PM_PIN_PULLDOWN_100K);
}

static inline void led_off(void) {
	gpio_write(GPIO_LED, !LED_ON);
	gpio_setup_up_down_resistor(GPIO_LED, (LED_ON)? PM_PIN_PULLDOWN_100K : PM_PIN_PULLUP_10K);
}
#endif //GPIO_LED


#endif	/* _APP_UI_H_ */
