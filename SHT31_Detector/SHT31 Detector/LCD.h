/*
 * LCD.h
 *
 * Created: 10.04.2025 12:00:05
 *  Author: Сергей
 */ 


#ifndef LCD_H_
#define LCD_H_

#define F_CPU 1000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h> //For using function "itoa"
#include <stdio.h> //For using function sprintf

#define RS1 PORTD |= (1<<2) //Sending data
#define RS0 PORTD &= ~(1<<2) //Sending commands

#define E1 PORTD |= (1<<3) //High potential at pin E of the LCD as default
#define E0 PORTD &= ~(1<<3) //0 volt at pin E of the LCD enables to display the data

//Parameters to control what we're sending
#define COMMAND 0
#define DATA 1

//Prototypes of the functions
void SendLowNibble(unsigned char data);
void SendByte(unsigned char byte, uint8_t mode);
void Line(uint8_t line, uint8_t position);
void string(char sentence[]);
void DisplayInit(void);

#endif /* LCD_H_ */