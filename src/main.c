/**
 * @file main.c
 * @author Adam Jackson (contact@adamjackson.dev)
 * @brief Main logic implementation for the watch. Handles display of digits and
 * button input.
 * @version 0.1
 * @date 2024-05-05
 * 
 * @copyright Copyright (c) 2024
 * 
 */
#include "main.h"
#include "clock.h"
#include "hal.h"
#include "twi.h"
#include <avr/interrupt.h>
#include <avr/sleep.h>
#include <util/delay.h>
#include <stdbool.h>

bool adv_pressed = false;
bool set_pressed = false;

uint32_t display_count = 0;
uint32_t tilted_count = 0;
uint32_t sleep_count = 0;
uint16_t deep_sleep_count = 0;
uint32_t wake_from_deep_sleep_count = 0;

ISR(WDT_vect) {
    sleep_count = 0;
    if (read_input_pin(TILT) == HIGH) {
        display_count = 0;
    }
    WDTCSR |= _BV(WDIE);
}

// ISR(PCINT2_vect) {
//     if (read_input_pin(ADV) == LOW || read_input_pin(SET) == LOW) {
//         g_sleeping = false;
//         deep_sleep_count = 0;
//     }
// }

void enter_sleep() {
    set_sleep_mode(SLEEP_MODE_PWR_DOWN);
    sleep_enable();
    sleep_mode();
    sleep_disable();    
}

void shift_out(PIN_INFO latch_pin, PIN_INFO data_pin, uint8_t val) {
    set_output_pin_value(latch_pin, LOW);
    
    uint8_t i;
    for (i = 0; i < 8; i++) {
        uint8_t should_set = val & (1 << i);

        if (should_set) {
            set_output_pin_value(data_pin, HIGH);
        }
        else {
            set_output_pin_value(data_pin, LOW);
        }

        set_output_pin_value(SR_CLOCK, HIGH);
        set_output_pin_value(SR_CLOCK, LOW);
    }

    set_output_pin_value(latch_pin, HIGH);
}

void display_hours() {
    uint8_t hoursOnes = numerals[hours.hours_ones];
    uint8_t hoursTens;

    if (g_time_format == TWENTY_FOUR_HOUR) {
        hoursTens = numerals[hours.hours24_tens] | dp;
        hoursOnes |= dp;
    }
    else {
        hoursTens = numerals[hours.hours12_tens];

        if (hours.am_pm == LOW) {
            hoursTens |= dp;
        }
        else {
            hoursOnes |= dp;
        }
    }

    shift_out(SR_LATCH_1, SR_INPUT_1, hoursTens);
    shift_out(SR_LATCH_2, SR_INPUT_2, hoursOnes);
}

void handle_set_btn() {
    switch (g_watch_mode) {
        case TIMEKEEPING:
            g_watch_mode = SET_HOUR;
            break;
        case SET_HOUR:
            g_watch_mode = SET_MINUTE;
            break;
        case SET_MINUTE:
            g_watch_mode = TIMEKEEPING;
            set_clock();
            break;
        case SLEEPING:
            deep_sleep_count = 0;
            g_watch_mode = TIMEKEEPING;
            break;
    }
}

void handle_adv_btn() {
    switch (g_watch_mode) {
        case TIMEKEEPING:
            switch_time_format();
            break;
        case SET_HOUR:
            adv_hour();
            break;
        case SET_MINUTE:
            adv_minute();
            break;
        case SLEEPING:
            deep_sleep_count = 0;
            g_watch_mode = TIMEKEEPING;
            break;

    }
}

void display_minutes() {
    shift_out(SR_LATCH_1, SR_INPUT_1, numerals[minutes.minutes_tens]);
    shift_out(SR_LATCH_2, SR_INPUT_2, numerals[minutes.minutes_ones]);
}


void display_digits() {
    switch (g_watch_mode) {
        case TIMEKEEPING:
            read_time();
            set_output_pin_value(DIGITS, LOW);

            if (display_count++ < 50) {
                display_hours();
            }
            else if (display_count < 100) {
                display_minutes();
            }
            else {
                display_count = 0;
            }
            goto END;
        case SET_HOUR:
            display_hours();
            goto FLASHING;
        case SET_MINUTE:
            display_minutes();
            goto FLASHING;
    }

    FLASHING:
        // blink the digits
        if (display_count++ < 125) {
            set_output_pin_value(DIGITS, LOW);
        }
        else if (display_count < 250) {

            set_output_pin_value(DIGITS, HIGH);
        }
        else {
            display_count = 0;
        }
    END:
        return;
}

void setup() {
    // set up watchdog timer on interrupt every 500ms for power saving
    cli();
    WDTCSR = _BV(WDCE) | _BV(WDE);
    WDTCSR = _BV(WDIE) | _BV(WDP2) | _BV(WDP0);
    sei();

    init_clock();
    

    set_pin_mode(SR_INPUT_1, OUTPUT);
    set_pin_mode(SR_INPUT_2, OUTPUT);
    set_pin_mode(SR_LATCH_1, OUTPUT);
    set_pin_mode(SR_LATCH_2, OUTPUT);
    set_pin_mode(SR_CLOCK, OUTPUT);
    set_pin_mode(DIGITS, OUTPUT);

    set_pin_mode(TILT, INPUT_PULLUP);
    set_pin_mode(ADV, INPUT_PULLUP);
    set_pin_mode(SET, INPUT_PULLUP);
    set_pin_mode(ALRM, INPUT_PULLUP);
    
    shift_out(SR_LATCH_1, SR_INPUT_1, numerals[hours.hours12_tens] | dp);
    shift_out(SR_LATCH_2, SR_INPUT_2, numerals[hours.hours_ones]);

    // turn digits off
    set_output_pin_value(DIGITS, LOW);

    // enable_pcir(ADV);
    // enable_pcir(SET);

}

void read_inputs() {

    uint8_t set_read = read_input_pin(SET);
    uint8_t adv_read = read_input_pin(ADV);

    if (set_read == LOW && !set_pressed) {
        set_pressed = true;
        handle_set_btn();
    }
    else if (set_read == HIGH) {
        set_pressed = false;
    }

    if (adv_read == LOW && !adv_pressed) {
        adv_pressed = true;
        handle_adv_btn();
    }
    else if (adv_read == HIGH) {
        adv_pressed = false;
    }
}

int main() {
    setup();

    while(1) {
        read_inputs();
        
        // if (g_watch_mode == SLEEPING) {
        //     enter_sleep();
        //     continue;
        // }        
        
        if (g_watch_mode == TIMEKEEPING) {
            read_time();

            if (read_input_pin(TILT) == LOW) {
                if (tilted_count++ > 50) {
                    display_digits();

                    if (deep_sleep_count++ > 275) {
                        g_watch_mode = SLEEPING;
                        tilted_count = 0;
                        display_count = 0;
                        set_output_pin_value(DIGITS, HIGH);
                        enter_sleep();  
                    }
                }
            } 
            else {
                // go to sleep if the watch isn't being looked at
                if (sleep_count++ > 50) {
                    g_sleeping = true;
                    tilted_count = 0;
                    display_count = 0;
                    deep_sleep_count = 0;
                    set_output_pin_value(DIGITS, HIGH);   
                    enter_sleep(); 
                }
            }
        }
        else if (g_watch_mode == SET_HOUR || g_watch_mode == SET_MINUTE) {
            display_digits();
        }
        else {
            if (read_input_pin(TILT) == HIGH) {
                if (wake_from_deep_sleep_count++ > 50) {
                    g_watch_mode = TIMEKEEPING;
                    deep_sleep_count = 0;
                    wake_from_deep_sleep_count = 0;
                }
            }
        }

        // if (g_watch_mode == TIMEKEEPING) {
        //     read_time();
        // }

        // if (g_watch_mode != TIMEKEEPING || read_input_pin(TILT) == LOW) {
        //     if (tilted_count++ > 50) {
        //         display_digits();

        //         if (deep_sleep_count++ == 1500) {
        //             g_watch_mode = SLEEPING;
        //             tilted_count = 0;
        //             display_count = 0;
        //             set_output_pin_value(DIGITS, HIGH);
        //             enter_sleep();  
        //         }
        //     }
        // }
        // else {
        //     if (g_watch_mode == SLEEPING && read_input_pin(TILT) == HIGH) {
        //         deep_sleep_count = 0;
        //         g_watch_mode = TIMEKEEPING;
        //     }

        //     // go to sleep if the watch isn't being looked at
        //     if (sleep_count++ > 50) {
        //         g_sleeping = true;
        //         tilted_count = 0;
        //         display_count = 0;
        //         set_output_pin_value(DIGITS, HIGH);   
        //         enter_sleep(); 
        //     }
        // }
    }
}