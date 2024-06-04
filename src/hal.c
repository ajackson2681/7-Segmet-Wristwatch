#include "hal.h"
#include <avr/interrupt.h>

volatile uint8_t* get_port(PIN_INFO pin) {
    switch (pin.port_designator) {
        case PB:
            return &PORTB;
        case PC:
            return &PORTC;
        case PD:
            return &PORTD;
    }
}

volatile uint8_t* get_pin(PIN_INFO pin) {
    switch (pin.port_designator) {
        case PB:
            return &PINB;
        case PC:
            return &PINC;
        case PD:
            return &PIND;
    }
}

volatile uint8_t* get_ddr(PIN_INFO pin) {
    switch (pin.port_designator) {
        case PB:
            return &DDRB;
        case PC:
            return &DDRC;
        case PD:
            return &DDRD;
    }
}

uint8_t get_pcint(PIN_INFO pin) {
    switch (pin.port_designator) {
        case PB:
            return _BV(PCINT0);
        case PC:
            return _BV(PCINT1);
        case PD:
            return _BV(PCINT2);
    }
}

volatile uint8_t* get_pcmsk(PIN_INFO pin) {
    switch (pin.port_designator) {
        case PB:
            return &PCMSK0;
        case PC:
            return &PCMSK1;
        case PD:
            return &PCMSK2;
    }
}

void set_pin_mode(PIN_INFO pin, PIN_MODE mode) {
    volatile uint8_t* p_ddr = get_ddr(pin);
    volatile uint8_t* p_port = get_port(pin);

    switch (mode) {
        case OUTPUT:
            *p_ddr |= pin.pin_number;
            break;
        case INPUT:
        case INPUT_PULLUP:
            *p_ddr &= ~pin.pin_number;
            
            if (mode == INPUT_PULLUP) {
                *p_port |= pin.pin_number;
            }
            break;
    }
}

LOGIC_LEVEL read_input_pin(PIN_INFO pin) {
    return ((*get_pin(pin) & pin.pin_number) == 0) ? LOW : HIGH;
}

void enable_pcir(PIN_INFO pin) {
    cli();

    PCICR |= get_pcint(pin);
    *get_pcmsk(pin) |= pin.pin_number;

    sei();
}

void set_output_pin_value(PIN_INFO pin, LOGIC_LEVEL logic_level) {
    volatile uint8_t *p_port = get_port(pin);

    switch (logic_level) {
        case LOW:
            *p_port &= ~pin.pin_number;
            break;
        case HIGH:
            *p_port |= pin.pin_number;
            break;
    }
}