#define F_CPU 8000000UL

#include "LIB/STD_Types.h"
#include "LIB/BIT_Math.h"
#include "MCAL/DIO/DIO.h"
#include "MCAL/TWI/TWI.h"
#include "HAL/KEYPAD/keypad.h"
#include "MCAL/TIMER0/TIMER0.h"
#include "HAL/LCD/LCD.h"
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#define DOOR_ADDRESS	1
#define ROOM_ADDRESS	2
#define KITCHEN_ADDRESS 3

#define AUTO_LED		1
#define MANUAL_LED_ON	2
#define MANUAL_LED_OFF	3

#define MANUAL_CLOSE	4
#define MANUAL_OPEN		5
#define PIN_CONTROL		6
#define CHANGE_PIN		7

#define SERVO_CONTROL	8

#define PIN_LEN			4

#define KEYPAD			DIO_PORTB

u8 keypad_keys[] = {
		0x07, 0x08, 0x09, 0x0a,
		0x04, 0x05, 0x06, 0x0b,
		0x01, 0x02, 0x03, 0x0c,
		0x0f, 0x00, 0x0e, 0x0d
};

u8 angle = 0;
u8 fire = 0;

void changePin(void);
void readAngle(void);
void timing(void);
void checkFire(void);

int main()
{
	TWI_voidMasterInit(TWI_PRESCALER_1, 200000);
	TWI_voidEnable();

	KEYPAD_voidInit(KEYPAD);

	LCD_voidInit(DIO_PORTA,DIO_PORTC,DIO_PIN2,DIO_PIN3,DIO_PIN4);
	DIO_voidSetPortDirection(DIO_PORTD, DIO_PORT_OUTPUT);
	DIO_voidSetPinDirection(DIO_PORTC, DIO_PIN7, DIO_OUTPUT);

	TIMER0_voidInit(TIMER0_NORMAL);
	TIMER0_voidOverflowINTControl(TIMER0_INT_ENABLE);
	TIMER0_voidOverflowCallback(&timing);
	TIMER0_voidSetPreValue(25);
	TIMER0_voidTimerStart(TIMER0_PRESCALER_8);

	u8 key;
	while(1)
	{
		key = KEYPAD_u8GetPressedKey(KEYPAD, keypad_keys);
		if(key != 0xff)
		{
			if(key < 4)
			{
				TWI_voidStartCondition();
				TWI_voidSlaveAddressWrite(ROOM_ADDRESS);
				_delay_ms(10);
				TWI_voidMasterSendData(key);
				TWI_voidStopCondition();
			}
			else if(key < 8)
			{
				TWI_voidStartCondition();
				TWI_voidSlaveAddressWrite(DOOR_ADDRESS);
				_delay_ms(10);
				TWI_voidMasterSendData(key);
				if(key == CHANGE_PIN)
					changePin();
				TWI_voidStopCondition();
			}
			else if (key == SERVO_CONTROL)
			{
				LCD_voidSendString("Enter Angle:");
				LCD_voidSetLocation(LCD_LINE_2, LCD_COLUMN_6);
				readAngle();
				TWI_voidStartCondition();
				TWI_voidSlaveAddressWrite(KITCHEN_ADDRESS);
				_delay_ms(10);
				TWI_voidMasterSendData(angle);
				TWI_voidStopCondition();
				}
			else
			{
				/* do nothing */
			}
		}
		if(fire)
		{
			DIO_voidSetPinValue(DIO_PORTC, DIO_PIN7, DIO_HIGH);
		}else
		{
			DIO_voidSetPinValue(DIO_PORTC, DIO_PIN7, DIO_LOW);
		}
	}
	return 0;
}

void changePin(void)
{
	TIMER0_voidTimerStop();
	LCD_voidSendString("Enter Pin:");
	LCD_voidSetLocation(LCD_LINE_2, LCD_COLUMN_6);
	u8 key;
	for(u8 i = 0;i < PIN_LEN; i++)
	{
		DIO_voidTogglePort(DIO_PORTD);
		do
		{
			key = KEYPAD_u8GetPressedKey(KEYPAD, keypad_keys);
			if( key != 0xff  )
				LCD_voidSendNumber(key);
		}while(key == 0xff);
		TWI_voidMasterSendData(key);
		_delay_ms(10);
	}
	LCD_voidSendCommand(CLEAR);
	_delay_ms(2);
	TIMER0_voidTimerStart(TIMER0_PRESCALER_8);
}

void readAngle(void)
{
	u8 key;
	angle = 0;
	while(1)
	{
		DIO_voidTogglePort(DIO_PORTD);
		do
		{
			key = KEYPAD_u8GetPressedKey(KEYPAD, keypad_keys);
			if( key != 0xff  )
				LCD_voidSendNumber(key);
		}while(key == 0xff);
		if(key == 0x0f)
		{
			LCD_voidSendCommand(CLEAR);
			break;
		}else
		{
			angle = (angle*10) + key;
		}
	}
}

void timing(void)
{
	static u16 count =0;
		if(count == 3907){
			TIMER0_voidTimerStop();
			count =0;
			checkFire();
			TIMER0_voidSetPreValue(25);
			TIMER0_voidTimerStart(TIMER0_PRESCALER_8);
		}
		count++;
}

void checkFire(void)
{
	TWI_voidStartCondition();
	TWI_voidSlaveAddressRead(KITCHEN_ADDRESS);
	_delay_ms(10);
	fire = TWI_u8MasterReceiveData();
	TWI_voidStopCondition();

}