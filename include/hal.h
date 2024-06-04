/**
 * @file hal.h
 * @author Adam Jackson (contact@adamjackson.dev)
 * @brief Hardware Abstraction Layer definitions
 * @version 0.1
 * @date 2024-05-06
 * 
 * @copyright Copyright (c) 2024
 * 
 */
#ifndef HAL_H
#define HAL_H

#include <stdint.h>
#include <stdbool.h>

typedef enum _PORT_DESIGNATOR {
    PB,
    PC,
    PD
} PORT_DESIGNATOR;

typedef enum _LOGIC_LEVEL {
    LOW,
    HIGH
} LOGIC_LEVEL;

// struct that lets us store the port and the pin within the port for each pin 
// on the MCU
typedef struct _PIN_INFO {
    uint8_t pin_number;
    uint8_t port_designator;
} PIN_INFO;

typedef enum _PIN_MODE {
    OUTPUT,
    INPUT,
    INPUT_PULLUP
} PIN_MODE;

void set_pin_mode(PIN_INFO pin, PIN_MODE mode);
void set_output_pin_value(PIN_INFO pin, LOGIC_LEVEL logic_level);
void shift_out(PIN_INFO latch_pin, PIN_INFO data_pin, uint8_t val);
void enable_pcir(PIN_INFO pin);
LOGIC_LEVEL read_input_pin(PIN_INFO pin);

#endif