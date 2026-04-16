#define F_CPU 8000000UL

#include <util/delay.h>
#include <avr/interrupt.h>
#include "LIB/STD_Types.h"
#include "MCAL/DIO/DIO.h"
#include "HAL/LM35/LM35.h"
#include "MCAL/TWI/TWI.h"
#include "HAL/7SEGMENT/sevenSegment.h"
#include "HAL/ULTRASONIC/ULTRASONIC.h"

#define TEMP_ADC_CHANNEL ADC_CHANNEL_0
#define ROOM_LIGHT_PORT DIO_PORTA
#define ROOM_LIGHT_PIN DIO_PIN1
#define PERSON_DISTANCE 100

#define AUTOMATIC_CONTROL 0x01
#define MANUAL_CONTROL_ON 0x02
#define MANUAL_CONTROL_OFF 0x03

#define ROOM_ADDRESS 0x02

//define temp and distance
u16 volatile distance = 0;
u16 volatile temp = 0;

//control code
u16 volatile control_code = AUTOMATIC_CONTROL;
u16 volatile dataToReceive;

int main(void)
{
	//set pin direction for light
	DIO_voidSetPinDirection(ROOM_LIGHT_PORT,ROOM_LIGHT_PIN,DIO_OUTPUT);
	//init temp sensor
	LM35_voidInit(TEMP_ADC_CHANNEL);
	//init 7-segment display module
	SEVENSEGMENT_voidInit(DIO_PORTB);
	//init ultrasonic sensor
	ULTRASONIC_voidInit(DIO_PORTD,DIO_PIN5);
	//init slave device
	TWI_voidSlaveInit(ROOM_ADDRESS);
	TWI_voidEnable();
	TWI_voidEnableInterrupt();

	while(1)
	{
		//get temperature
		temp = LM35_u16GetTemp(TEMP_ADC_CHANNEL);
		//get distance
		distance = ULTRASONIC_u16GetDistance();
		//check for person's distance in room
		switch(control_code)
		{
			case AUTOMATIC_CONTROL:
			if(distance < PERSON_DISTANCE)
			{
				//light on lights
				DIO_voidSetPinValue(ROOM_LIGHT_PORT,ROOM_LIGHT_PIN,DIO_HIGH);
			}
			else
			{
				//turn off lights
				DIO_voidSetPinValue(ROOM_LIGHT_PORT,ROOM_LIGHT_PIN,DIO_LOW);
			}
			break;
			case MANUAL_CONTROL_ON:
			DIO_voidSetPinValue(ROOM_LIGHT_PORT,ROOM_LIGHT_PIN,DIO_HIGH);
			break;
			case MANUAL_CONTROL_OFF:
			DIO_voidSetPinValue(ROOM_LIGHT_PORT,ROOM_LIGHT_PIN,DIO_LOW);
			break;
			default:
			break;
		}
		//display temp
		SEVENSEGMENT_voidDisplayDirectDigit(DIO_PORTB,(u8)(temp%10)<<4 | (u8)(temp/10));
		_delay_ms(100);
	}	
}


ISR(TWI_vect)
{
	switch(TWI_u8GetStatus())
	{
		case TWI_SLAVE_SLA_W_ACK:
			/* handle */
            control_code = TWI_u8SlaveReceiveData();

			break;
		case TWI_SLAVE_SLA_R_ACK:
			/* handle */

			break;
		default: /* do nothing */
			break;
	}
	SET_BIT(TWCR, TWINT);
}
