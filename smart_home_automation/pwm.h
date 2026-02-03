/*
 * pwm.h
 *
 *  Created on: Oct 4, 2024
 *      Author: Asser El-Hossary
 */

#ifndef PWM_H_
#define PWM_H_

#include"std_types.h"

/*-------------------------------------------function prototype---------------------------------------------*/

/**********************************************************
 * Description:
 * Initializes Timer0 in PWM mode
 *  Non-inverting mode
 *  Prescaler: F_CPU/1024
 **********************************************************/
void PWM_Timer0_Start(uint8 duty_cycle);


#endif /* PWM_H_ */
