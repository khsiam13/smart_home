#define F_CPU 8000000UL

#include "LIB/STD_Types.h"
#include "LIB/BIT_Math.h"
#include "MCAL/DIO/DIO.h"
#include "MCAL/TWI/TWI.h"
#include "MCAL/INT/INT.h"
#include "HAL/LCD/LCD.h"
#include "HAL/KEYPAD/keypad.h"
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#define DOOR_ADDRESS	1

#define MANUAL_CLOSE	4
#define MANUAL_OPEN		5
#define PIN_CONTROL		6
#define CHANGE_PIN		7

#define DOOR_OPEN		0
#define DOOR_CLOSED		1
#define DOOR_PIN		2

#define LCD_OPEN		0
#define LCD_CLOSED		1
#define LCD_PIN			2

#define MAX_LEN			4

#define LCD_DATA		DIO_PORTA

#define CONTROL			DIO_PORTD
#define RS				DIO_PIN0
#define RW				DIO_PIN1
#define EN				DIO_PIN2

#define IR				DIO_PIN3
#define CLOCKWISE		DIO_PIN4
#define ANTICLOCKWISE	DIO_PIN5

#define KEYPAD			DIO_PORTB

u8 star[8] = {
		0b00000,
		0b00000,
		0b01010,
		0b00100,
		0b11111,
		0b00100,
		0b01010,
		0b00000
};

u8 keypad_keys[] = {
		0x07, 0x08, 0x09, 0x0a,
		0x04, 0x05, 0x06, 0x0b,
		0x01, 0x02, 0x03, 0x0c,
		0x0f, 0x00, 0x0e, 0x0d
};

u8  door_option = DOOR_PIN;
u8  door_state  = DOOR_CLOSED;
u8  lcd_state   = LCD_PIN;
u8  int_occured = 0;
u8* pin = "1234";

void closeDoor(void);
void openDoor(void);
void readInput(u8* input);
u8   checkInput(u8* input);
void IRSensor(void);
void changePin(void);

int main()
{
	TWI_voidSlaveInit(DOOR_ADDRESS);
	TWI_voidEnable();
	TWI_voidEnableInterrupt();

	LCD_voidInit(LCD_DATA, CONTROL, RS, RW, EN);
	LCD_voidDrawSpecialChar(0, star);
	KEYPAD_voidInit(KEYPAD);

	INT_voidSetCallback(INT_INT1, &IRSensor);

	DIO_voidSetPinDirection(CONTROL, CLOCKWISE, DIO_OUTPUT);
	DIO_voidSetPinDirection(CONTROL, ANTICLOCKWISE, DIO_OUTPUT);

	DIO_voidSetPinDirection(CONTROL, DIO_PIN7, DIO_OUTPUT);

	while(1)
	{
		if(door_option == DOOR_OPEN)
		{
			INT_voidDisable(INT_INT1);
			if(door_state == DOOR_CLOSED)
				openDoor();
			if(lcd_state != LCD_OPEN)
			{
				LCD_voidSendCommand(CLEAR);
				_delay_ms(2);
				LCD_voidSetLocation(LCD_LINE_1, LCD_COLUMN_6);
				LCD_voidSendString("OPEN");
				lcd_state = LCD_OPEN;
			}
		}
		else if(door_option == DOOR_CLOSED)
		{
			INT_voidDisable(INT_INT1);
			if(door_state == DOOR_OPEN)
				closeDoor();
			if(lcd_state != LCD_CLOSED)
			{
				LCD_voidSendCommand(CLEAR);
				_delay_ms(2);
				LCD_voidSetLocation(LCD_LINE_1, LCD_COLUMN_5);
				LCD_voidSendString("CLOSED");
				lcd_state = LCD_CLOSED;
			}
		}
		else
		{
			INT_voidEnable(INT_INT1, INT_ANY_CHANGE);
			LCD_voidSendCommand(CLEAR);
			_delay_ms(2);
			LCD_voidSetLocation(LCD_LINE_1, LCD_COLUMN_1);
			LCD_voidSendString("Enter Password:");
			LCD_voidSetLocation(LCD_LINE_2, LCD_COLUMN_4);
			lcd_state = LCD_PIN;

			u8* input = (u8*)malloc(MAX_LEN * sizeof(u8));
			readInput(input);
			if(!int_occured)
			{
				if(checkInput(input))
				{
					if(door_state != DOOR_OPEN)
						openDoor();

					LCD_voidSendCommand(CLEAR);
					_delay_ms(2);
					LCD_voidSetLocation(LCD_LINE_1, LCD_COLUMN_6);
					LCD_voidSendString("OPEN");
					lcd_state = LCD_OPEN;
				}
				else
				{
					LCD_voidSendCommand(CLEAR);
					_delay_ms(2);
					LCD_voidSetLocation(LCD_LINE_1, LCD_COLUMN_3);
					LCD_voidSendString("INCORRECT");
					_delay_ms(1000);
				}
			}
		}
	}
	return 0;
}

void closeDoor(void)
{
	DIO_voidSetPinValue(CONTROL, ANTICLOCKWISE, DIO_HIGH);
	_delay_ms(1000);
	DIO_voidSetPinValue(CONTROL, ANTICLOCKWISE, DIO_LOW);

	door_state = DOOR_CLOSED;
}

void openDoor(void)
{
	DIO_voidSetPinValue(CONTROL, CLOCKWISE, DIO_HIGH);
	_delay_ms(1000);
	DIO_voidSetPinValue(CONTROL, CLOCKWISE, DIO_LOW);

	door_state = DOOR_OPEN;
}

void readInput(u8* input)
{
	u8 count = 0, value;
	int_occured = 0;
	while(1)
	{
		value = KEYPAD_u8GetPressedKey(KEYPAD, keypad_keys);
		if(value != 0xff)
		{
			if(value == 0x0f)
			{
				count = 0;
				break;
			}
			else
			{
				if(count == MAX_LEN)
					break;
				input[count++] = value + '0';
				LCD_voidSendSpecialChar(0);
			}
		}
		if(int_occured)
			break;
	}
}

u8 checkInput(u8* input)
{
	u8 i= 0;
	while((pin[i] != '\0') && (input[i] != '\0') && (pin[i] == input[i]))
		i++;
	if(pin[i] == '\0' && input[i] == '\0')
		return 1;
	else
		return 0;
}

void IRSensor(void)
{
	if(DIO_u8GetPinValue(CONTROL, IR))
		door_state = DOOR_CLOSED;
	else
		door_state = DOOR_OPEN;
}

void changePin(void)
{
	for(u8 i = 0; i < MAX_LEN; i++)
		pin[i] = TWI_u8SlaveReceiveData() + '0';
}

ISR(TWI_vect)
{
	u8 value;
	switch(TWI_u8GetStatus())
	{
		case TWI_SLAVE_SLA_W_ACK:
			/* handle */
			value = TWI_u8SlaveReceiveData();
			if(value == MANUAL_CLOSE)
				door_option = DOOR_CLOSED;
			else if(value == MANUAL_OPEN)
				door_option = DOOR_OPEN;
			else if(value == PIN_CONTROL)
				door_option = DOOR_PIN;
			else if(value == CHANGE_PIN)
				changePin();
			else { /* do nothing */ }
			break;
		case TWI_SLAVE_SLA_R_ACK:
			/* handle */
			break;
		default: /* do nothing */
			break;
	}
	int_occured = 1;
	SET_BIT(TWCR, TWINT);
}
