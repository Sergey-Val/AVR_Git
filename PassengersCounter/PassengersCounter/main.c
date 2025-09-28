/*
 * PassengersCounter.c
 *
 * Created: 08.08.2025 11:24:52
 * Author : Sergey
 */ 

#include "LCD.h"
//#include <avr/io.h> It's already included in file "LCD.h"
#include <stdbool.h>

#define MASK 0b00000110

bool isFirst = true; //Is it the first time when a detector has gone off
int NumPas = 0; //Quantity of passengers
uint8_t state = 0; //Variable to store values of Port B. 2 means PB1 = 0. 4 means PB2 = 0.
char str[16]; //Array of symbols to display on LCD

int main(void)
{
	DDRB &= ~(1<<2) | (1<<1); //Pins PB1 and PB2 are inputs
	DDRC |= 0b00111111; //Pins PC0 - PC5 are outputs
	PORTC |= 0b00000000; //Pins PC0 - PC5 are off as default
	DDRD |= 0b11111100; //Making outputs at the pins PD2 - PD7
	
	void DisplayInit();
	sprintf(str, "Passengers: %d", NumPas); //Display the default quantity of passengers
	
    while (1) 
    {
		if (~PINB & MASK) //One of the two detectors has gone off
		{
			if (isFirst)
			{
				state = ~PINB & MASK;
				isFirst = false;
				switch (state)
				{
					case 2:
					{
						PORTC |= (1<<5) | (1<<1) | (1<<0);
						while (~PINB & MASK); //Wait until the passenger goes further
					}
					break;
					
					case 4:
					{
						PORTC |= (1<<5) | (1<<4) | (1<<0);
						while (~PINB & MASK);
					}
					break;
				}
			}
			else
			{
				switch (state)
				{
					case 2:
					{
						PORTC |= (1<<3);
						while (~PINB & MASK);
						++NumPas;
						sprintf(str, "Passengers: %d", NumPas);
						isFirst = true;
						PORTC &= 0b00000000;
					}
					break;
					
					case 4:
					{
						PORTC |= (1<<2);
						while (~PINB & MASK);
						--NumPas;
						sprintf(str, "Passengers: %d", NumPas);
						isFirst = true;
						PORTC &= 0b00000000;
					}
				}
			}
		}
    }
}

