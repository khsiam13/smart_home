#include "ULTRASONIC.h"


static void ULTRASONIC_voidMeasureDistance()
{
    //we have two trials
	u8 static ICU_signalDetectCounter = 0; 
	//u16 static tOn,tOff;
	if(ICU_signalDetectCounter == 0)
	{
		//first rising edge
		//clear timer 2 register
		TCNT1 = 0;
		//set falling edge
		ICU_voidChangeTrigger(ICU_FALLING_EDGE);
		//increment the signalDetectCounter 
		ICU_signalDetectCounter++;
	}
	else if(ICU_signalDetectCounter == 1)
	{
		//read icu register update the ton
		tOn = ICU_u16ReadValue();
		//clear timer 1 register
		TCNT1 = 0;
		//set rising edge
		ICU_voidChangeTrigger(ICU_RISING_EDGE);
		//increment the signalDetectCounter
		ICU_signalDetectCounter = 0;		
	}
}


void ULTRASONIC_voidInit(u8 triggerPinPort,u8 triggerPin)
{
    //define trigger and echo pins
    ultrasonic_triggerPin = triggerPin;
    ultrasonic_triggerPort = triggerPinPort;
    DIO_voidSetPinDirection(ultrasonic_triggerPort,ultrasonic_triggerPin,DIO_OUTPUT);
    //init the ICU unit 
    ICU_voidInit(ULTRASONIC_ICU_PRESCALAR,ICU_EXT_RISING);
    ICU_voidSetCallback(ULTRASONIC_voidMeasureDistance);
}

u16 ULTRASONIC_u16GetDistance() 
{
	u16 d =0;
    DIO_voidSetPinValue(ultrasonic_triggerPort,ultrasonic_triggerPin,DIO_HIGH);
    _delay_us(15);
    DIO_voidSetPinValue(ultrasonic_triggerPort,ultrasonic_triggerPin,DIO_LOW);
    if(tOn)
    {
        d = tOn * (34300) * (0.000001) * (0.5);
    }
    return d;
    //set icu as rising edge
    //repeat
}


