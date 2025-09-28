/*
 * LCD.c
 *
 * Created: 13.08.2022 22:01:01
 *  Author: Сергей
 */

#include "LCD.h"

void SendLowNibble(unsigned char data)
{
	data <<= 4; //By shifting to the left we nullify the rest bits thus they don't affect the pins from 0 to 3 of the microcontroller (MC)
	E1; //set Enable
	_delay_us(50);
	PORTD &= 0b00001111; //Erase the previous data at HIGH bits and remain the low ones
	PORTD |= data; //Low bits will NOT change since we have nullified low bits in data
	E0; //reset Enable to display the data
	_delay_us(50);
}
//---------------------------------------------------------
void SendByte(unsigned char byte, uint8_t mode)
{
	if (mode == 0) RS0; //Sending a command
	else RS1; //Sending data

	unsigned char HighNibble = byte >> 4; //High bits become low
	SendLowNibble(HighNibble); //As the title suggests we can only send low bits. But since we have made high bits low, we can now send them with this function
	SendLowNibble(byte); //Only low bits get sent
}
//---------------------------------------------------------
void Line(uint8_t line, uint8_t position)
{
	switch(line)
	{
		case 1: SendByte(position | 0b10000000, COMMAND); break;
		case 2: SendByte((position + 0x40) | 0b10000000, COMMAND); break;
	}
}
//---------------------------------------------------------
void string(char sentence[])
{
	uint8_t i;
	uint8_t q = 0;
	for (i = 0; sentence[i] != '\0'; ++i)
	{
		++q;
	}

	if (q > 16)
	{
		SendByte('O', DATA);
		SendByte('V', DATA);
		SendByte('E', DATA);
		SendByte('R', DATA);
		SendByte('L', DATA);
		SendByte('O', DATA);
		SendByte('A', DATA);
		SendByte('D', DATA);
	}
	else
	{
		for (i = 0; sentence[i] != '\0'; ++i)
		{
			SendByte(sentence[i], DATA);
		}
	}
}
//---------------------------------------------------------
void DisplayInit(void)
{
	//All the commands below applied in accordance to the datasheet of the LCD
	_delay_ms(15);
	SendByte(0b00110000, COMMAND);
	_delay_ms(5);
	SendByte(0b00110000, COMMAND);
	_delay_us(100);
	SendByte(0b00110000, COMMAND);
	//SendByte(0b00000011, COMMAND); This is another implication of the command above, and it also works

	SendByte(0b00000010, COMMAND);
	//SendByte(0b00100000, COMMAND); DOES NOT WORK! Find out why

	SendByte(0b00101000, COMMAND); //4 bits mode, 2 strings, font 5x8
	_delay_us(40); //See the table of initializing commands in the datasheet (it recommends 38 us)

	SendByte(0b00001100, COMMAND); //Turn on the LCD with NO cursor
	_delay_us(40); //In the datasheet it is recommended 38 us

	SendByte(0b00000001, COMMAND); //Clear the LCD
	_delay_ms(2); //In the datasheet it is recommended 1.58 ms

	//SendByte(01100000, COMMAND); This is another implication of the command below, and it also works
	SendByte(0b00000110, COMMAND); //Increment and shifting the cursor to the right
	_delay_us(40);
}