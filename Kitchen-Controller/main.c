#define F_CPU 8000000UL

#include "LIB/STD_Types.h"
#include "LIB/BIT_Math.h"
#include "MCAL/DIO/DIO.h"
#include "HAL/SERVO_MOTOR/SERVO.h"
#include "MCAL/TWI/TWI.h"
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#define KITCHEN_ADDRESS 3

u8 fire = 0;
u8 angle;



int main(void)
{
	TWI_voidSlaveInit(KITCHEN_ADDRESS);
	TWI_voidEnable();
	TWI_voidEnableInterrupt();

	SERVO_voidInit(SERVO_OC1A_PIN);

	DIO_voidSetPinDirection(DIO_PORTA,DIO_PIN0,DIO_INPUT);
	DIO_voidSetPinDirection(DIO_PORTA,DIO_PIN1,DIO_OUTPUT);

	DIO_voidSetPortDirection(DIO_PORTB, DIO_PORT_OUTPUT);

	angle = 180;
	while(1)
	{
		if(DIO_u8GetPinValue(DIO_PORTA,DIO_PIN0))
		{
			DIO_voidSetPinValue(DIO_PORTA,DIO_PIN1,DIO_HIGH);
			fire = 1;
		}
		else
		{
			DIO_voidSetPinValue(DIO_PORTA,DIO_PIN1,DIO_LOW);
			fire = 0;
		}


		SERVO_voidSetAngle(angle,SERVO_OC1A_PIN);
	}

	return 0;
}

ISR(TWI_vect)
{
	switch(TWI_u8GetStatus())
	{
		case TWI_SLAVE_SLA_W_ACK:
			/* handle */
			angle = TWI_u8SlaveReceiveData();
			break;
		case TWI_SLAVE_SLA_R_ACK:
			/* handle */
			TWI_voidSlaveSendData(fire);
			_delay_ms(10);
			break;
		default: /* do nothing */
			break;
	}
	SET_BIT(TWCR, TWINT);
}



