/*
 * 17th ADC Homework.c
 *
 * Created: 14.06.2023 15:34:34
 * Author : Сергей
 */ 

#define F_CPU 1000000UL

#include <avr/io.h>


int main(void)
{
    DDRB |= (1<<0) | (1<<1) | (1<<2) | (1<<3); //Making these pins outputs for the LEDs
	PORTB &= ~((1<<0) | (1<<1) | (1<<2) | (1<<3)); //Turning the LEDs off as default

	DDRC &= ~(1<<2); //Making this pin input for ADC
	
	ADCSRA |= (1<<ADEN); //Enable ADC
	ADCSRA |= (1<<ADFR); //Set up the free running mode

	//Set up the frequency for discretization 125 kHz (division factor 8)
	ADCSRA &= ~(1<<ADPS2);
	ADCSRA |= (1<<ADPS1) | (1<<ADPS0);

	ADMUX |= (1<<REFS1) | (1<<REFS0); //External 2.56V voltage reference with external capacitor at AREF pin
	ADMUX &= ~(1<<ADLAR); //The result is RIGHT adjusted

	//Enable the 2rd channel (ADC2) - PC2
	ADMUX &= ~((1<<MUX3) | (1<<MUX2) | (1<<MUX0));
	ADMUX |= (1<<MUX1);

	ADCSRA |= (1<<ADSC); //Start conversion

    while (1) 
    {
	  if (ADCSRA & (1<<ADIF))
	  {
	    if (ADC <= 200) //<0.5V
		{
		  //Turning on the red LED
		  PORTB |= (1<<3);
		  PORTB &= ~(1<<2);
		  PORTB &= ~(1<<1);
		  PORTB &= ~(1<<0);
		}
		else if((ADC > 200) && (ADC <= 600)) //0.5 < V <= 1.5
		{
		  //Turning on the blue LED
		  PORTB |= (1<<2);
		  PORTB &= ~(1<<3);
		  PORTB &= ~(1<<1);
		  PORTB &= ~(1<<0);
		}
		else if ((ADC > 600) && (ADC <= 800)) //1.5 < V <= 2
		{
		  //Turning on the yellow LED
		  PORTB |= (1<<1);
		  PORTB &= ~(1<<2);
		  PORTB &= ~(1<<3);
		  PORTB &= ~(1<<0);
		}
		else //V > 2
		{
		  //Turning on the green LED
		  PORTB |= (1<<0);
		  PORTB &= ~(1<<3);
		  PORTB &= ~(1<<2);
		  PORTB &= ~(1<<1);
		}
		ADCSRA |= (1<<ADIF);
	  }
    }
}

