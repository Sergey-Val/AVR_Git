/*
 * Lesson 18 (Interrupts from ADC).c
 *
 * Created: 20.06.2023 16:34:10
 * Author : Сергей
 */ 

#define F_CPU 1000000UL

#include <avr/io.h>
#include <avr/interrupt.h>

#define LEDS PORTD
#define driver PORTB
#define V_REF 5.0
#define DIV_COEF 10.0
//=================================================
//Переменные для разрядов и их начальные значения
int hundreds = 0;
int decades = 0;
int units = 0;
//----------------------------------------------------------
int z = 0; //Переменная для засвечивания разрядов чисел
float voltage = 0;
int ShiftDot;
unsigned int it = 0;
long ADC_10 = 0;
//============================================================
int digits[10] =
{
	0b00111111, //0
	0b00000110, //1
	0b01011011, //2
	0b01001111, //3
	0b01100110, //4
	0b01101101, //5
	0b01111101, //6
	0b00000111, //7
	0b01111111, //8
	0b01101111 //9
};
//=================================================
void DisplayNumber(unsigned int number)
{
  hundreds = number / 100;
  decades = number % 100 / 10;
  units = number % 10;
}
//=================================================
ISR(TIMER0_OVF_vect)
{
	z++;
	if (z > 3) z = 1;

	if (z == 1)
	{
		driver |= (1<<1) | (1<<2);
		driver &= ~(1<<0);
		LEDS = digits[hundreds];
		if (voltage < 10) PORTD |= (1<<7);
		else PORTD &= ~(1<<7);
	}
	else if (z == 2)
	{
		driver |= (1<<0) | (1<<2);
		driver &= ~(1<<1);
		LEDS = digits[decades];
		if (voltage >= 10) PORTD |= (1<<7);
		else PORTD &= ~(1<<7);
	}
	else if (z == 3)
	{
		driver |= (1<<0) | (1<<1);
		driver &= ~(1<<2);
		LEDS = digits[units];
	}
}
//=================================================
void ADC_settings(void)
{
   DDRC &= ~(1<<PC3); //Making input on the third channel of the ADC

   ADCSRA |= (1<<ADEN); //Turning ADC on
   //ADCSRA |= (1<<ADFR); //Free running mode. Measurement performs continuously

   //Set up the frequency of discretization 125 kHz. Prescaler 8
   ADCSRA &= ~(1<<ADPS2);
   ADCSRA |= (1<<ADPS1) | (1<<ADPS0);

   //External source of voltage reference 5V with external capacitor at AREF pin
   ADMUX &= ~(1<<REFS1);
   ADMUX |= (1<<REFS0);

   ADCSRA |= (1<<ADIE); //Enable interrupts from ADC

   ADMUX &= ~(1<<ADLAR); //The result of the ADC register is RIGHT adjusted
   
   //Enable the 3rd channel (ADC3) - PC3
   ADMUX &= ~((1<<MUX3) | (1<<MUX2));
   ADMUX |= (1<<MUX1) | (1<<MUX0);

   ADCSRA |= (1<<ADSC); //Start conversion
}
//=================================================
ISR(ADC_vect)
{
  it++;
  ADC_10 += ADC;
  if (it == 10)
  {
    ADC_10 = ADC_10 / 10;
	voltage = ADC_10*V_REF/1024*DIV_COEF;
    ShiftDot = (voltage < 10) ? 100 : 10;

    if (voltage > 45) PORTB &= ~(1<<7);
    if (voltage < 40) PORTB |= (1<<7);

    DisplayNumber(voltage*ShiftDot);

	it = 0;
	ADC_10 = 0;
  }

  ADCSRA |= (1<<ADSC); //Start a new conversion
}
//=================================================
int main(void)
{
	DDRB |= (1<<7);
	PORTB &= ~(1<<7);

	DDRD = 0xff;
	LEDS = 0x00;

	DDRB |= (1<<2) | (1<<1) | (1<<0);
	driver |= (1<<2) | (1<<1) | (1<<0);

	TCCR0 = 0b00000010; //Prescaler 8 for Timer/Counter0
	TIMSK |= 1; //Enable interrupts from overflow

	ADC_settings();

	sei();

	while (1)
	{
		
	}
}

