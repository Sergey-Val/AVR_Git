/*
 * TWI.h
 *
 * Created: 14.04.2025 21:27:45
 *  Author: New
 */ 


#ifndef TWI_H_
#define TWI_H_

#define F_CPU 1000000UL
#define ACK 1
#define NACK 0

#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

void TWI_settings(void);
void TWI_start(void);
void TWI_stop(void);
void TWI_write(unsigned char twi_command);
void TWI_read(char is_ACK);


#endif /* TWI_H_ */