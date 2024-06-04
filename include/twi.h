/*
* twi.h
*
* Created: 09-Jun-19 11:20:04 AM
*  Author: TEP SOVICHEA
*
* Modified: 30-Apr-24 
*  Author: Adam Jackson
*  Purpose: shorten function names to exclude _master to have less to type, also
*  set slave address at init so that the address doesn't need to be passed as a
*  parameter. For this application, it will only ever interface with one i2c
*  device.
*/


#ifndef TWI_H_
#define TWI_H_

#include <avr/io.h>
#include <util/twi.h>
#include <stdbool.h>

#define DEBUG_LOG			0
#define SUCCESS				0

#define TW_SCL_PIN			PORTC5
#define TW_SDA_PIN			PORTC4

#define TW_SLA_W(ADDR)		((ADDR << 1) | TW_WRITE)
#define TW_SLA_R(ADDR)		((ADDR << 1) | TW_READ)
#define TW_READ_ACK			1
#define TW_READ_NACK		0

typedef uint16_t ret_code_t;

typedef enum {
	TW_FREQ_100K,
	TW_FREQ_250K,
	TW_FREQ_400K
} twi_freq_mode_t;

void tw_init(twi_freq_mode_t twi_freq, uint8_t slave_addr, bool pullup_en);
ret_code_t tw_transmit(uint8_t* p_data, uint8_t len, bool repeat_start);
ret_code_t tw_receive(uint8_t* p_data, uint8_t len);

#endif /* TWI_H_ */