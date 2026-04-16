/* ********** Includes ********** */
#include "../../LIB/STD_Types.h"
#include "../../LIB/BIT_Math.h"
#include <util/delay.h>
#include <avr/io.h>
#include "../../MCAL/DIO/DIO.h"
#include "../../MCAL/ICU/ICU.h"




/* ********** MACROS ********** */
#define ULTRASONIC_ICU_PRESCALAR ICU_PRESCALER_8
#define SINGLE_TICK_TIME (f32)(0.000001)


/* ********** Data types ********** */
u8 ultrasonic_triggerPin;
u8 ultrasonic_triggerPort;
u16 volatile tOn;
//u16 volatile d = 0;


/* ********** Functions ********** */
void ULTRASONIC_voidInit(u8 triggerPinPort,u8 triggerPin);
u16 ULTRASONIC_u16GetDistance();
