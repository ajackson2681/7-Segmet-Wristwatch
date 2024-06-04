/**
 * @file main.h
 * @author Adam Jackson (contact@adamjackson.dev)
 * @brief 
 * @version 0.1
 * @date 2024-05-05
 * 
 * @copyright Copyright (c) 2024
 * 
 */
#ifndef MAIN_H
#define MAIN_H

#include <stdbool.h>
#include <avr/pgmspace.h>
#include "hal.h"

/**
 * 7 seg display laid out like so:
 *               a
 *            -------
 *           |       |
 *          f|       |b
 *           |   g   |
 *            -------
 *           |       |
 *          e|       |c
 *           |       |
 *            -------   []dp
 *               d
 */
#define a  0b00000100 
#define b  0b10000000
#define c  0b00100000
#define d  0b00010000
#define e  0b00001000
#define f  0b00000010
#define g  0b00000001
#define dp 0b01000000 // decimal point
#define _  0b00000000 // placeholder for "not lit", that way all the lines can
// be the same size

// predefined bitmap for which segments to illuminate
uint8_t numerals[10] = {
    a | b | c | d | e | f | _ | _,
    b | _ | c | _ | _ | _ | _ | _,
    a | b | _ | d | e | _ | g | _,
    a | b | c | d | _ | _ | g | _,
    _ | b | c | _ | _ | f | g | _,
    a | _ | c | d | _ | f | g | _,
    a | _ | c | d | e | f | g | _,
    a | b | c | _ | _ | _ | _ | _,
    a | b | c | d | e | f | g | _,
    a | b | c | d | _ | f | g | _,
};

// shfit register info
const PIN_INFO SR_INPUT_2 = {
    .pin_number = _BV(PC3),
    .port_designator = PC
};

const PIN_INFO SR_INPUT_1 = {
    .pin_number = _BV(PB0),
    .port_designator = PB
};

const PIN_INFO SR_LATCH_2 = {
    .pin_number = _BV(PB6),
    .port_designator = PB
};

const PIN_INFO SR_LATCH_1 = {
    .pin_number = _BV(PD7),
    .port_designator = PD
};

const PIN_INFO SR_CLOCK = {
    .pin_number = _BV(PD6),
    .port_designator = PD
};

const PIN_INFO TILT = {
    .pin_number = _BV(PD2),
    .port_designator = PD
};

const PIN_INFO ADV = {
    .pin_number  = _BV(PD1),
    .port_designator = PD
};

const PIN_INFO SET = {
    .pin_number = _BV(PD3),
    .port_designator = PD
};

const PIN_INFO DIGITS = {
    .pin_number = _BV(PD4),
    .port_designator = PD
};

// why did i do this
const PIN_INFO ALRM = {
    .pin_number = _BV(PC6),
    .port_designator = PC
};

void display_hours();
void display_minutes();
void display_digits();
void handle_set_btn();
void handle_adv_btn();

#endif
