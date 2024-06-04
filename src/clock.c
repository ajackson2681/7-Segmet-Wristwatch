/**
 * @file clock.c
 * @author Adam Jackson (contact@adamjackson.dev)
 * @brief Implementation for interface with DS3231 RTC. Also maintains an 
 * internal representation of minutes/hours so that it can be modified when
 * changing time.
 * @version 0.1
 * @date 2024-05-05
 * 
 * @copyright Copyright (c) 2024
 * 
 */
#include "clock.h"
#include "twi.h"
#include <avr/interrupt.h>
#include <avr/sleep.h>

SecondsRegister seconds;
MinutesRegister minutes;
HoursRegister hours;

WatchMode g_watch_mode;
TimeFormat g_time_format;

bool g_display_digits;
bool g_sleeping = false;

uint8_t base_addr = 0;

void switch_time_format() {
    switch (g_time_format) {
        case TWENTY_FOUR_HOUR:
            g_time_format = TWELVE_HOUR;
            break;
        case TWELVE_HOUR:
            g_time_format = TWENTY_FOUR_HOUR;
            break;
    }
}

void adv_minute() {
    uint8_t min = minutes.minutes_tens * 10 + minutes.minutes_ones;

    min++;
    if (min == 60) {
        min = 0;
    }

    minutes.minutes_tens = (min / 10);
    minutes.minutes_ones = (min % 10);
}

void adv_hour() {
    uint8_t hours_converted = (g_time_format == TWENTY_FOUR_HOUR) ? hours.hours24_tens : hours.hours12_tens;

    uint8_t l_hours = hours_converted * 10 + hours.hours_ones;
  	l_hours++;

    if (g_time_format == TWELVE_HOUR) {
        if (l_hours == 12) {
            hours.am_pm = !hours.am_pm;
        }
        
        if (l_hours == 13) {
            l_hours = 1;
        }

        hours.hours12_tens = (l_hours / 10);
    }
    else {
        hours.hours24_tens = (l_hours / 10);
    }

    hours.hours_ones = (l_hours % 10);
}

void init_clock() {
    tw_init(TW_FREQ_100K, DS3231_ADDR, true);
    
    g_watch_mode = SET_HOUR;
    g_time_format = TWELVE_HOUR;

    // set initial time to be 12:00 AM
    hours.hours12_tens = 1;
    hours.hours_ones = 2;
    hours.am_pm = 0;
    hours.time_setting = 1;

    minutes.minutes_ones = 0;
    minutes.minutes_tens = 0;

    set_clock();
}

void reset_clock() {
    // select base address
    tw_transmit(&base_addr, 1, false);

    uint8_t zeroes[] = {0,0,0};
    tw_transmit(zeroes, 3, false);
}

void read_time() {
    // select base address
    tw_transmit(&base_addr, 1, false);

    // read the first three bytes starting at address 0, this includes the
    // seconds, minutes, and hours, in that order
    uint8_t data[3];
    tw_receive(data, 3);
    // printf("%x %x %x\n", data[0], data[1], data[2]);
    seconds.raw = data[0];
    minutes.raw = data[1];
    hours.raw = data[2];
}

void set_clock() {
    uint8_t data[] = {
        base_addr, 
        0, // reset the seconds
        minutes.raw,
        hours.raw
    };

    tw_transmit(data, 4, false);
}