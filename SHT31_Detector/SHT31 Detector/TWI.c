/*
 * TWI.c
 *
 * Created: 14.04.2025 21:25:20
 *  Author: New
 */ 

#include "TWI.h"

void TWI_settings(void) //Division factor of the bit rate generator is 20. See the formula on page 164 in the datesheet for ATmega8
{
	TWBR = 2;
	TWSR &= ~((1<<TWPS1) | (1<<TWPS0));
}

void TWI_start(void)
{
	TWCR = (1<<TWINT) | (1<<TWSTA) | (1<<TWEN);
	while (!(TWCR & (1<<TWINT)))
	;
}

void TWI_stop(void)
{
	TWCR = (1<<TWINT) | (1<<TWSTO) | (1<<TWEN);
	_delay_ms(10);
}

void TWI_write(unsigned char twi_command)
{
	TWDR = twi_command; //The address of the sensor device + R or W
	TWCR = (1<<TWINT) | (1<<TWEN);
	while (!(TWCR & (1<<TWINT))) //Wait for bit TWINT to set. When TWINT is set, the cycle breaks.
	;
}

void TWI_read(char is_ACK)
{
	if (is_ACK)
	{
		TWCR = (1<<TWEA) | (1<<TWINT) | (1<<TWEN);
		while (!(TWCR & (1<<TWINT)))
		;
	}
	else
	{
		TWCR = (1<<TWINT) | (1<<TWEN);
		while (!(TWCR & (1<<TWINT)))
		;
	}
}