/*
 * SHT31 Detector.c
 *
 * Created: 10.04.2025 12:25:30
 * Author : New
 */ 

#include "LCD.h"
#include "TWI.h"

//Variables to store temperature
unsigned char TH = 0; //High byte
unsigned char TL = 0; //Low byte
uint16_t T_16 = 0; //Two bytes in the variable
float T_div = 0; //A variable for division
float temperature = 0;

//Variables to store humidity
unsigned char HH = 0; //High byte
unsigned char HL = 0; //Low byte
uint16_t H_16 = 0; //Two bytes in the variable
float humidity = 0;

char str[16];


int main(void)
{
    DDRD |= 0b11111100;
	DisplayInit();
	
	TWI_settings();
	_delay_ms(11); //Time for the sensor to wake up.
	
    while (1) 
    {
		TWI_start(); //First start condition

		TWI_write(0b10001000); //The address of the sensor device + W (write) command.
		_delay_ms(2); //Delay for at least 1 ms is required for the sensor to process the command, according to the datasheet.
//---------------------------------------------------------------------------------------------------------------------------------------------
		//Send the command to set repeatability of measurement with two bytes: MSB and LSB. See the datasheet for the specific values.
		//SINGLE SHOT MODE
		
		TWI_write(0x24); //Writing MSB to the command register: Clock stretching disabled.
		_delay_ms(2);

		TWI_write(0x16); //Writing LSB to the command register: Low repeatability.
		_delay_ms(2);
//------------------------------------------------------------------------------------
		TWI_start(); //A repeated start
		
		TWI_write(0b10001001); //The address of the sensor device + R
		_delay_ms(2);

		//TEMPERATURE
		//Receiving data
		TWI_read(ACK);
		TH = TWDR; //Receiving high byte of the temperature
		
		TWI_read(ACK);
		TL = TWDR; //Receiving low byte of the temperature
		
		TWI_read(ACK); //Receiving the checksum of the temperature without storing
		//------------------------------------------------------
		//HUMIDITY
		
		//Receiving high byte of the humidity
		TWI_read(ACK);
		HH = TWDR;
		
		//Receiving low byte of the humidity
		TWI_read(NACK);
		HL = TWDR;
		
		TWI_stop();
		
		//See the formula for calculating temperature in the datasheet of the sensor
		T_16 = (TH<<8) | TL;
		T_div = (float)T_16 * 175.0 / 65535;
		temperature = T_div - 45; //Degree celsius
		//---------------------------------------------------------------------------------------
		//See the formula for calculating humidity in the datasheet of the sensor
		H_16 = (HH<<8) | HL;
		humidity = (float)H_16 / 655.35;
		
		Line(1,0);
		sprintf(str, "T=%.1f", temperature);
		string(str);
		
		Line(2,0);
		sprintf(str, "H=%.2f", humidity);
		string(str);
		
		_delay_ms(5000); //The sensor has to measure temperature and humidity each 5 seconds.
    }
}

