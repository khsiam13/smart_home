/*
 * LM35.c
 *
 *  Created on: Sep 3, 2023
 *      Author: mahmo
 */

#include "LM35.h"




void LM35_voidInit(u8 copy_u8Channel)
{
	ADC_voidInit(copy_u8Channel,ADC_AVCC,ADC_DIV_8);
}


int LM35_u16GetTemp(u8 copy_u8Channel)
{
	u16 val = ADC_u16GetDigitalValue(copy_u8Channel);
	// int val = 102; 
	int temp = val * 0.48828125; 
	return temp;
}
