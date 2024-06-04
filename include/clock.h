/**
 * @file clock.h
 * @author Adam Jackson (adam.jackson.2681@outlook.com)
 * @brief Header for DS3231 interface.
 * @version 0.1
 * @date 2024-04-30
 * 
 * @copyright Copyright (c) 2024
 * 
 */
#ifndef CLOCK_H
#define CLOCK_H

#include <stdint.h>
#include <stdbool.h>
#include "hal.h"

#define DS3231_ADDR 0x68

extern bool g_sleeping;

typedef enum {
    TWELVE_HOUR, 
    TWENTY_FOUR_HOUR
} TimeFormat;

typedef enum {
    TIMEKEEPING,
    SET_HOUR,
    SET_MINUTE,
    SLEEPING
} WatchMode;

typedef union _SECONDS {
    uint8_t raw;
    struct {
        uint8_t seconds_ones : 4;
        uint8_t seconds_tens : 3;
        uint8_t msb : 1;
    };
} SecondsRegister;

typedef union _MINUTES {
    uint8_t raw;
    struct {
        uint8_t minutes_ones : 4;
        uint8_t minutes_tens : 3;
        uint8_t msb : 1;
    };
} MinutesRegister;

typedef union _HOURS {
    uint8_t raw;

    // all these structs represent the same bits, but just provide different
    // ways to access/modify them
    struct { // shared fields
        uint8_t hours_ones : 4;
        uint8_t : 2;
        uint8_t time_setting : 1;
        uint8_t : 1; // msb, does nothing
    };

    struct {
        uint8_t : 4;
        uint8_t hours12_tens : 1;
        uint8_t : 3;
    };

    struct {
        uint8_t : 4;
        uint8_t hours24_tens : 2; // in 24 hour mode, the am_pm bit is for the
        // 20-23 hour marker
        uint8_t : 2;
    };

    // this struct just lets us access bit 5 (0-based), as AM/PM in the event
    // that time_settin is for 12 hour. Otherwise, this bit is hours 20-23 for
    // 24 hour time
    struct {
        uint8_t : 5; // hours_ones and hours_tens for 12 hour
        uint8_t am_pm : 1; // logic low is am, logic high is pm
        uint8_t : 2; // time_setting and msb
    };
    
} HoursRegister;

extern SecondsRegister seconds;
extern MinutesRegister minutes;
extern HoursRegister hours;
extern TimeFormat g_time_format;
extern WatchMode g_watch_mode;
extern bool g_display_digits;
extern uint8_t g_minutes;
extern uint8_t g_hours;

void switch_time_format();
void adv_minute();
void adv_hour();
void init_clock();
void reset_clock();
void set_clock();
void read_time();

#endif