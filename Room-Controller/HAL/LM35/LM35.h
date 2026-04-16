/*
 * LM35.h
 *
 *  Created on: Sep 3, 2023
 *      Author: mahmo
 */

#ifndef HAL_LM35_LM35_H_
#define HAL_LM35_LM35_H_


/* ********** Includes ********** */
#include "../../LIB/STD_Types.h"
#include "../../MCAL/ADC/ADC.h"


/* ********** MACROS definition ********** */
#define MAX_MILLI_VOLTAGE (u16)5000
#define MAX_ANALOG_VALUE (u16)1024


/* ********** Datatypes definition ********** */



/* ********** Functions Prototype ********** */

void LM35_voidInit(u8 copy_u8Channel);
int LM35_u16GetTemp(u8 copy_u8Channel);

#endif /* HAL_LM35_LM35_H_ */
