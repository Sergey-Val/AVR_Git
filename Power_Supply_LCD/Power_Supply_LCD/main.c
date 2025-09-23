/*
 * Power_Supply_LCD.c
 *
 * Created: 03.08.2025 20:20:09
 * Author : Sergey
 */ 

#include "LCD.h"
#include <avr/interrupt.h>
#include <stdbool.h>
#include <string.h> //For using "strcat"

#define VREF 5.00 //Voltage reference
#define R 1 //Resistance which the current is measured through

uint8_t n = 0; //The variable to count how many times ADC has been calculated
float voltage = 0;
float current = 0;
unsigned int comp = 993;

 char str[16]; //Array of symbols to display on LCD
 char buffer[5];
 bool data_ready = false;
//---------------------------------------------------------
void ADC_settings()
{
	ADCSRA |= (1<<ADEN); //Enable ADC
	ADCSRA &= ~(1<<ADFR); //Single conversion
	ADCSRA |= (1<<ADPS1); //Division factor 4
	ADCSRA |= (1<<ADIE); //Enable interrupts from ADC
	ADMUX |= (1<<REFS0); //External source of voltage reference 5V with external capacitor 100 nF at AREF pin

	//Channel ADC_1 as default
	ADMUX &= ~((1<<MUX3) | (1<<MUX2) | (1<<MUX1));
	ADMUX |= (1<<MUX0);
	ADMUX &= ~(1<<ADLAR); //The result of conversion is RIGHT adjusted

	ADCSRA |= (1<<ADSC); //Start the first conversion
}
//---------------------------------------------------------
void PWM_settings(void)
{
	//Settings for Phase Correct PWM on TimerCounter1
	TCCR1B |= (1<<CS10); //No prescaler (division factor is 1). Frequency of the Phase Correct PWM is 3910.07 Hz
	TCCR1A |= (1<<COM1A1); //Non-inverting mode
	
	//10-bit Phase Correct PWM
	TCCR1A |= (1<<WGM11) | (1<<WGM10);

	OCR1A = comp; //Compare Register. ќпредел€ет величину задающего напр€жени€

	//Settings for Fast PWM on TimerCounter2
	TCCR2 |= (1<<CS21); //Prescaler 8 for TimerCounter2. Frequency of the Fast PWM is 3906.25 Hz.
	TCCR2 |= (1<<COM21); //Non-inverting PWM
	TCCR2 |= (1<<WGM21) | (1<<WGM20); //Fast PWM
	//Fast PWM is used to run DC-DC Buck converter for 4 volts to feed the microcontroller when is has loaded.
}
//----------------------------------------------------------------------------------------------------------------
ISR(ADC_vect)
{
	voltage = ADC*VREF/1024;
	data_ready = true;
	ADCSRA |= (1<<ADSC); //Start a new conversion
}
//================================================================================================================
int main(void)
{
    DDRD |= 0b11111100; //Making outputs at the pins PD2 - PD7
	DDRB |= (1<<3) | (1<<1); //Outputs for PWM
	
    DisplayInit();
    ADC_settings();
	PWM_settings();
	
	sei(); //Enable global interrupts
	
	//Signal indicating that MC is working
	DDRB |= (1<<PB4);
	PORTB |= (1<<PB4);
	
	//Buttons
	DDRB &= ~((1<<0) | (1<<2));
	PORTB |= (1<<0) | (1<<2);
	
    while (1) 
    {
		if (data_ready)
		{
			dtostrf(voltage, 3, 2, str);
			Line(1,5);
			string("U=");
			string(str);
			string("V");
			data_ready = false;
		}

		if (~PINB & (1<<0))
		{
			comp += 30;
			_delay_ms(1);
			if (comp > 993) comp = 993;
			OCR1A = comp;
		}

		if (~PINB & (1<<2))
		{
			comp -= 30;
			_delay_ms(1);
			if (comp < 42) comp = 42;
			OCR1A = comp;
		}
    }
}

