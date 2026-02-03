/*
 * pwm.c
 *
 *  Created on: Oct 4, 2024
 *      Author: Asser El-Hossary
 */

#include"pwm.h"
#include<avr/io.h>
/**********************************************************
 * Description:
 * Initializes Timer0 in PWM mode
 *  Non-inverting mode
 *  Prescaler: F_CPU/1024
 **********************************************************/
void PWM_Timer0_Start(uint8 duty_cycle)
{
	TCNT0 = 0; /* Initialize timer with 0 */

	/*set compare value*/
	OCR0 = (duty_cycle * 255) / 100;

	/******************************************************
	 * *Initialization of pwm mode
     *Timer/Counter ControlRegister – TCCR0
     *FOC0: Force Output Compare=0 because we use pwm mode
     *WGM00 and WGM01 set to 1 to enable fast pwm mode
     *COM01=1 for non inverting mode
     *CS02 and CS00=1 for prescaler=1024
     ******************************************************/
	TCCR0|=(1<<WGM00) | (1 << WGM01) |(1<<COM01) |(1<<CS02) |(1<<CS00);
}
