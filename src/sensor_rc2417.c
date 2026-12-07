/**
 * @file sensor_rc2417.c
 * @brief Driver implementation for Skyrelay RC2417FR 24GHz mmWave radar
 *        Features power gating via A19T P-MOSFET and UART AT commands.
 */

#include "tl_common.h"
#if USE_SENSOR_RC2417
#include "app_main.h"
#include "sensor_rc2417.h"

_attribute_data_retention_ static u8 s_rc2417_powered = 0;

static void rc2417_power_on_hw(void) {
	gpio_set_func(RC2417_PWR_PIN, AS_GPIO);
	gpio_set_output_en(RC2417_PWR_PIN, 1);
	gpio_set_input_en(RC2417_PWR_PIN, 0);
	gpio_write(RC2417_PWR_PIN, 0); // Active LOW: 0 = Radar ON
	gpio_setup_up_down_resistor(RC2417_PWR_PIN, PM_PIN_PULLDOWN_100K); // Maintain LOW across deep retention sleep
	s_rc2417_powered = 1;
	// the 150 ms for power stabilization & radar MCU boot are a state of the configuration below (non-blocking)
}

static void rc2417_power_off_hw(void) {
	gpio_set_func(RC2417_PWR_PIN, AS_GPIO);
	gpio_set_output_en(RC2417_PWR_PIN, 1);
	gpio_set_input_en(RC2417_PWR_PIN, 0);
	gpio_write(RC2417_PWR_PIN, 1); // Active LOW: 1 = Radar OFF
	gpio_setup_up_down_resistor(RC2417_PWR_PIN, PM_PIN_PULLUP_10K); // Maintain HIGH across deep retention sleep
	s_rc2417_powered = 0;
}

/* UART receive by DMA (drv_uart): the hardware FIFO holds only 4 bytes, and the main loop that reads the
 * replies can be busy for longer than 4 bytes take at 115200 baud (~0.35 ms). The DMA RX interrupt copies
 * each received burst into a ring buffer, which rc2417_task() reads at its leisure. */
#define RC2417_RX_DMA_LEN	64		// 4-byte length + data; radar lines are < 30 bytes
#define RC2417_RING_LEN		128		// power of 2
__attribute__((aligned(4))) static u8 s_rx_dma[RC2417_RX_DMA_LEN];
static u8 s_ring[RC2417_RING_LEN];
static volatile u8 s_ring_head, s_ring_tail;

static void rc2417_uart_rx_cb(void) {	// IRQ
	u32 n;
	memcpy(&n, s_rx_dma, 4);	// DMA writes the received length into the first 4 bytes
	if(n > RC2417_RX_DMA_LEN - 4)
		n = RC2417_RX_DMA_LEN - 4;
	for(u32 i = 0; i < n; i++) {
		u8 next = (s_ring_head + 1) & (RC2417_RING_LEN - 1);
		if(next == s_ring_tail)
			break;	// overflow: drop
		s_ring[s_ring_head] = s_rx_dma[4 + i];
		s_ring_head = next;
	}
	memset(s_rx_dma, 0, 4);
}

/* Next received byte, or -1 if none. */
static int rc2417_uart_getc(void) {
	if(s_ring_tail == s_ring_head)
		return -1;
	u8 c = s_ring[s_ring_tail];
	s_ring_tail = (s_ring_tail + 1) & (RC2417_RING_LEN - 1);
	return c;
}

static void rc2417_uart_flush_rx(void) {
	s_ring_tail = s_ring_head;
}

static void rc2417_uart_init(void) {
	reg_clk_en0 |= FLD_CLK0_UART_EN; // Enable UART peripheral clock
	uart_gpio_set((UART_TxPinDef)RC2417_UART_TX_PIN, (UART_RxPinDef)RC2417_UART_RX_PIN); // board pins
	s_ring_head = s_ring_tail = 0;
	drv_uart_init(115200, s_rx_dma, sizeof(s_rx_dma), rc2417_uart_rx_cb);	// RX and TX by DMA
}

static void rc2417_uart_deinit(void) {
	dma_chn_irq_enable(FLD_DMA_CHN_UART_RX | FLD_DMA_CHN_UART_TX, 0);
	dma_chn_irq_status_clr(FLD_DMA_CHN_UART_RX | FLD_DMA_CHN_UART_TX);
	uart_dma_enable(0, 0);
	uart_reset();
	reg_clk_en0 &= ~FLD_CLK0_UART_EN; // Disable UART peripheral clock to conserve power
	gpio_set_func(RC2417_UART_TX_PIN, AS_GPIO);
	gpio_set_output_en(RC2417_UART_TX_PIN, 0);
	gpio_set_input_en(RC2417_UART_TX_PIN, 1);
	gpio_setup_up_down_resistor(RC2417_UART_TX_PIN, PM_PIN_PULLUP_10K);
	gpio_set_func(RC2417_UART_RX_PIN, AS_GPIO);
	gpio_set_output_en(RC2417_UART_RX_PIN, 0);
	gpio_set_input_en(RC2417_UART_RX_PIN, 1);
	gpio_setup_up_down_resistor(RC2417_UART_RX_PIN, PM_PIN_PULLUP_10K);
}

/* One command line "<cmd><val>\r\n" (val RC2417_NO_VAL: none) by DMA. Returns 0 if the driver had no buffer. */
#define RC2417_NO_VAL	0xffffffff
static u8 rc2417_uart_send_line(const char *cmd, u32 val) {
	char line[32];
	u32 n = 0;
	while(*cmd && n < sizeof(line) - 13)
		line[n++] = *cmd++;
	if(val != RC2417_NO_VAL) {
		char digits[10];
		u32 d = 0;
		do {
			digits[d++] = '0' + (val % 10);
			val /= 10;
		} while(val);
		while(d)
			line[n++] = digits[--d];
	}
	line[n++] = '\r';
	line[n++] = '\n';
	return drv_uart_tx_start((u8 *)line, n);
}

/* ---- radar configuration as a state machine, driven by rc2417_task() from the main loop ----
 *
 * The radar answers each AT command with "OK" (or "STOP": try again) and ignores commands sent while it is
 * still busy with the previous one (pvvx/ZigbeeTLc#320). The configuration therefore waits for each reply,
 * which takes ~3.5 s in all. Every wait is a state here, so the main loop keeps running (the occupancy report
 * of the PIR event that powered the radar goes out at once). While a configuration runs the device does not
 * enter low power (rc2417_busy()); replies are received by DMA.
 *
 * Timing: power on, 150 ms; boot banner "SW=" (max 1 s), 500 ms; each command: send, wait for "OK" up to
 * 600 ms, then 100 ms; "STOP" or no reply: send again, 3 attempts; 500 ms extra after AT+RESET.
 * If AT+HOLD (the first command) gets no reply, the radar is silent (seen on ~1 in 4 power-ups): the rest is
 * sent without waiting (20 ms apart). A silent radar also ignores AT+START, and AT+START can fail on its own
 * (STOP 3 times); either way the radar is not tracking, so it is power-cycled and configured again,
 * CFG_TRIES configurations in all.
 * The command list is built after power-on, so a setting written during a power-cycle is included. */
#define CFG_MAX_CMDS	16
#define CFG_TRIES	3

typedef struct {
	const char *cmd;
	u32 val;
	u16 post_ms;	// extra pause after this command
} rc2417_cmd_t;

enum {
	CFG_IDLE = 0,
	CFG_OFF_WAIT,		// restart: radar off for 300 ms
	CFG_POWER_WAIT,		// 150 ms after power on
	CFG_BANNER,			// wait for "SW=" (max 1 s)
	CFG_PAUSE,			// fixed pause, then send the next command
	CFG_REPLY,			// wait for "OK" (max 600 ms)
};

static struct {
	u8 state;
	u8 n, idx, attempt, silent, tries, start_failed;
	u32 t0, wait_ms, w;
	rc2417_cmd_t cmds[CFG_MAX_CMDS];
} s_cfg;

static void cfg_wait(u8 state, u32 ms) {
	s_cfg.state = state;
	s_cfg.t0 = clock_time();
	s_cfg.wait_ms = ms;
	s_cfg.w = 0;
}

static void cfg_add(const char *cmd, u32 val, u16 post_ms) {
	if(s_cfg.n < CFG_MAX_CMDS)
		s_cfg.cmds[s_cfg.n++] = (rc2417_cmd_t){ cmd, val, post_ms };
}

/* Command list from the current settings, in the order of the stock firmware: parameters, AT+RESET, then
 * AT+OUTTRI and AT+START (AT+RESET before the parameters, as before, made the radar ignore the following
 * commands). */
static void cfg_build(void) {
	s_cfg.n = 0;
	cfg_add("AT+HOLD=", zcl_occupAttr.delay ? zcl_occupAttr.delay : DEF_OCCUPANCY_DELAY, 0);
	cfg_add("AT+MR1TH=", 1000, 0);
	cfg_add("AT+MR2TH=", zcl_occupAttr.zone2_m_thres ? zcl_occupAttr.zone2_m_thres : DEF_RC2417_ZONE2_M_THRES, 0);
	cfg_add("AT+MR3TH=", zcl_occupAttr.zone3_m_thres ? zcl_occupAttr.zone3_m_thres : DEF_RC2417_ZONE3_M_THRES, 0);
	cfg_add("AT+R1TH=", zcl_occupAttr.zone1_s_thres ? zcl_occupAttr.zone1_s_thres : DEF_RC2417_ZONE1_S_THRES, 0);
	cfg_add("AT+R2TH=", zcl_occupAttr.zone2_s_thres ? zcl_occupAttr.zone2_s_thres : DEF_RC2417_ZONE2_S_THRES, 0);
	cfg_add("AT+R3TH=", zcl_occupAttr.zone3_s_thres ? zcl_occupAttr.zone3_s_thres : DEF_RC2417_ZONE3_S_THRES, 0);
	cfg_add("AT+TAGOUT=", 0, 0);	// no UART streaming
	cfg_add("AT+RESET", RC2417_NO_VAL, 500);
	cfg_add("AT+OUTTRI=", 1, 0);	// hardware output on pin O (PB6)
	cfg_add("AT+START", RC2417_NO_VAL, 0);
}

static void cfg_send_current(void) {
	const rc2417_cmd_t *c = &s_cfg.cmds[s_cfg.idx];
	rc2417_uart_flush_rx();
	if(!rc2417_uart_send_line(c->cmd, c->val)) {
		cfg_wait(CFG_PAUSE, 2);	// UART driver still busy: send the same command again shortly
		return;
	}
	if(s_cfg.silent) {
		// no reply expected: next command after 20 ms
		s_cfg.idx++;
		cfg_wait(CFG_PAUSE, 20 + c->post_ms);
	} else {
		cfg_wait(CFG_REPLY, 600);
	}
}

/* The current command is finished (acknowledged or given up): pause, then the next one or the end. */
static void cfg_next(u8 ok) {
	const rc2417_cmd_t *c = &s_cfg.cmds[s_cfg.idx];
	if(!ok) {
		if(s_cfg.idx == 0)
			s_cfg.silent = 1;	// AT+HOLD unanswered: don't wait 3 x 600 ms per command
		if(s_cfg.idx == s_cfg.n - 1)
			s_cfg.start_failed = 1;	// AT+START (last command) not acknowledged: radar not tracking
	}
	s_cfg.idx++;
	s_cfg.attempt = 0;
	cfg_wait(CFG_PAUSE, (ok ? 100 : 0) + c->post_ms);
}

static void cfg_start(u8 restart);

static void cfg_done(void) {
	rc2417_uart_deinit();
	if((s_cfg.silent || s_cfg.start_failed) && ++s_cfg.tries < CFG_TRIES) {
		cfg_start(1);	// silent radar: power-cycle and configure again
		return;
	}
	s_cfg.state = CFG_IDLE;
}

/* Start configuring a powered radar (or power-cycle first when restart != 0). s_cfg.tries is not touched:
 * callers outside the silent retry use cfg_begin(). */
static void cfg_start(u8 restart) {
	s_cfg.idx = s_cfg.attempt = s_cfg.silent = s_cfg.start_failed = 0;
	if(restart) {
		rc2417_uart_deinit();
		rc2417_power_off_hw();
		cfg_wait(CFG_OFF_WAIT, 300);
	} else {
		cfg_wait(CFG_POWER_WAIT, 150);
	}
}

static void cfg_begin(u8 restart) {
	s_cfg.tries = 0;
	cfg_start(restart);
}

/* Main loop: advance the configuration. Never blocks longer than one command string (~2 ms at 115200). */
void rc2417_task(void) {
	if(s_cfg.state == CFG_IDLE)
		return;
	if(s_cfg.state == CFG_BANNER || s_cfg.state == CFG_REPLY) {
		int c;
		while((c = rc2417_uart_getc()) >= 0) {
			s_cfg.w = (s_cfg.w << 8) | (u8)c;
			if(s_cfg.state == CFG_BANNER) {
				if((s_cfg.w & 0xffffff) == (('S' << 16) | ('W' << 8) | '=')) {
					cfg_wait(CFG_PAUSE, 500);
					return;
				}
			} else if((s_cfg.w & 0xffff) == (('O' << 8) | 'K')) {
				cfg_next(1);
				return;
			} else if(s_cfg.w == (((u32)'S' << 24) | ('T' << 16) | ('O' << 8) | 'P')) {
				s_cfg.wait_ms = 0;	// answer "STOP" = try again now
				break;
			}
		}
	}
	if(!clock_time_exceed(s_cfg.t0, s_cfg.wait_ms * 1000))
		return;
	switch(s_cfg.state) {
	case CFG_OFF_WAIT:
		rc2417_power_on_hw();
		cfg_wait(CFG_POWER_WAIT, 150);
		break;
	case CFG_POWER_WAIT:
		cfg_build();	// current settings (also those written while the radar was off)
		rc2417_uart_init();
		cfg_wait(CFG_BANNER, 1000);
		break;
	case CFG_BANNER:	// no banner within 1 s: go on after the usual 500 ms
		cfg_wait(CFG_PAUSE, 500);
		break;
	case CFG_PAUSE:
		if(s_cfg.idx >= s_cfg.n)
			cfg_done();
		else
			cfg_send_current();
		break;
	case CFG_REPLY:		// timeout or "STOP"
		if(++s_cfg.attempt < 3)
			cfg_send_current();
		else
			cfg_next(0);
		break;
	}
}

/* A configuration is running: the main loop must not enter low power. */
u8 rc2417_busy(void) {
	return s_cfg.state != CFG_IDLE;
}

/* Power-cycle a running radar and configure it again. */
static void rc2417_restart(void) {
	if(s_rc2417_powered)
		cfg_begin(1);
}

/* A setting changed: running radar -> restart after 3 s without further changes (a slider or several
 * writes cause one restart); radar off -> applied at its next wake. */
static ev_timer_event_t *s_restart_timer;
static s32 rc2417_restart_timer_cb(void *arg) {
	s_restart_timer = NULL;
	rc2417_restart();
	return -1;
}

void rc2417_cfg_changed(void) {
	if(!s_rc2417_powered)
		return;
	if(s_restart_timer)
		TL_ZB_TIMER_CANCEL(&s_restart_timer);
	s_restart_timer = TL_ZB_TIMER_SCHEDULE(rc2417_restart_timer_cb, NULL, 3000);
}

void rc2417_wake_and_start(void) {
	if(!zcl_occupAttr.radar_en)	// radar off: PIR only
		return;
	if(!s_rc2417_powered && !rc2417_busy()) {	// (busy and unpowered: a power-cycle, which powers it on itself)
		rc2417_power_on_hw();
		cfg_begin(0);
#if PM_ENABLE
		cpu_set_gpio_wakeup(RC2417_OUT_PIN, Level_High, 1);
#endif
	}
}

void rc2417_go_sleep(void) {
	s_cfg.state = CFG_IDLE;	// abort a running configuration
	if(s_restart_timer)
		TL_ZB_TIMER_CANCEL(&s_restart_timer);
	if(s_rc2417_powered) {
		rc2417_uart_init();
		rc2417_uart_send_line("AT+SLEEP", RC2417_NO_VAL);
		sleep_ms(5);	// let the last byte leave the UART
		rc2417_uart_deinit();
		rc2417_power_off_hw();
#if PM_ENABLE
		cpu_set_gpio_wakeup(RC2417_OUT_PIN, 0, 0);
#endif
	}
}

/* Radar enable attribute written */
void rc2417_set_enable(void) {
	if(zcl_occupAttr.radar_en) {
		if(s_rc2417_powered)	// already on: apply the current settings
			rc2417_cfg_changed();
		else if(zcl_occupAttr.timerEvt)	// occupied: radar on at once
			rc2417_wake_and_start();
	} else {
		rc2417_go_sleep();
		if(zcl_occupAttr.occupancy & 0x04) {
			zcl_occupAttr.occupancy &= ~0x04; // occupancy ends with the hold timer
			g_sensorAppCtx.reportFlg = FLG_CHECK_REPORT; // check report table
		}
	}
}

u8 rc2417_read_out(void) {
	if(!s_rc2417_powered)
		return 0;
	return gpio_read(RC2417_OUT_PIN) ? 1 : 0; // Active HIGH: 1 = presence detected
}

u8 rc2417_is_powered(void) {
	return s_rc2417_powered;
}

void rc2417_init(void) {
	// Configure power gate pin (PB5) as output, set HIGH (OFF)
	gpio_set_func(RC2417_PWR_PIN, AS_GPIO);
	gpio_set_input_en(RC2417_PWR_PIN, 0);
	gpio_set_output_en(RC2417_PWR_PIN, 1);
	gpio_write(RC2417_PWR_PIN, 1); // Radar unpowered at cold boot
	gpio_setup_up_down_resistor(RC2417_PWR_PIN, PM_PIN_PULLUP_10K);

	// Configure radar digital detection output pin (PB6) as input
	gpio_set_func(RC2417_OUT_PIN, AS_GPIO);
	gpio_set_output_en(RC2417_OUT_PIN, 0);
	gpio_set_input_en(RC2417_OUT_PIN, 1);
	gpio_setup_up_down_resistor(RC2417_OUT_PIN, PM_PIN_PULLDOWN_100K);

	// Configure UART pins into safe low-power state
	rc2417_uart_deinit();

	s_rc2417_powered = 0;
}

#endif // USE_SENSOR_RC2417
