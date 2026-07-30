/*
 * config.h - System Configuration
 */

#ifndef CONFIG_H
#define CONFIG_H

/* ===================== MCU ===================== */
#define F_CPU                   8000000UL
#define MCU_TARGET              atmega32

/* ===================== Timer Tick ===================== */
#define TICK_MS                 10
#define TICK_FREQ               (1000 / TICK_MS)   /* 100 Hz */

/* ===================== Timer0 (10 ms tick) ===================== */
#define TIMER0_PRESCALER        1024
#define TIMER0_OCR              77     /* 8MHz / 1024 / 77 ≈ 101 Hz -> ~10 ms */

/* ===================== Timer1 (Input Capture) ===================== */
#define TIMER1_PRESCALER        256
#define TIMER1_TICK_US          32     /* (1 / (8e6 / 256)) * 1e6 = 32 µs */

/* ===================== Heart Rate ===================== */
#define HR_NUM                  1875000   /* bpm = HR_NUM / interval_ticks */
#define ASYSTOLE_TICKS          400       /* 4 seconds without capture */
#define HRV_WINDOW              8
#define HR_UPDATE_INTERVAL_MS   500       /* 2 Hz */

/* ===================== Alarm Timing ===================== */
#define SILENCE_DEFAULT         120       /* seconds */
#define SILENCE_MIN             60
#define SILENCE_MAX             300
#define ESCALATE_DEFAULT        60        /* seconds */
#define ESCALATE_MIN            30
#define ESCALATE_MAX            180

/* ===================== Trends ===================== */
#define TREND_RAM_DEPTH         60        /* 10 minutes at 10s interval */
#define TREND_EEP_DEPTH         24        /* 4 hours at 10min interval */
#define TREND_PERIOD_TICKS      1000      /* 10 seconds (100 ticks/s) */
#define EEPROM_HISTORY_INTERVAL 60000     /* 10 minutes (in ticks) */

/* ===================== NIBP Cycle ===================== */
#define NIBP_CYCLE_DURATION     300       /* 30 seconds */
#define NIBP_INFLATE            50
#define NIBP_HOLD               20
#define NIBP_DEFLATE            200
#define NIBP_RESULT             30

/* ===================== Alarm Patterns ===================== */
#define HIGH_BURST_PULSES       10
#define MED_BURST_PULSES        3
#define LOW_BURST_PULSES        2

#define HIGH_FLASH_HZ           2
#define MED_FLASH_HZ            0.6
#define LOW_FLASH_HZ            0

#define HIGH_TONE_FREQ          960       /* Hz */
#define MED_TONE_FREQ           640
#define LOW_TONE_FREQ           480

/* ===================== EEPROM (25LC256) ===================== */
#define EEPROM_PAGE_SIZE        64
#define EEPROM_SIZE             32768

/* ===================== UART ===================== */
#define UART_BAUD               9600
#define UART_BUFFER_SIZE        64

/* ===================== Patient Profile Magic ===================== */
#define PAT_MAGIC               0x504D    /* 'P','M' */
#define PAT_VERSION             0x01

#endif /* CONFIG_H */