/*
 * DC_motor.h
 *
 *  Created on: Oct 4, 2024
 *      Author: Asser El-Hossary
 */

#ifndef DC_MOTOR_H_
#define DC_MOTOR_H_

#include"std_types.h"
#include "gpio.h"
/*----------------------------------------------type declaration--------------------------------------------*/
typedef enum
{
	DC_MOTOR_CLOCKWISE_DIRECTION,
	DC_MOTOR_ANTI_CLOCKWISE_DIRECTION,
	DC_MOTOR_STOP
}DcMotor_State;


/*-----------------------------------------------definitions------------------------------------------------*/
/*definition for port of pins that is connected to H_bridge*/
#define MOTOR_IN1_PORT_ID            PORTB_ID
#define MOTOR_IN2_PORT_ID            PORTB_ID
/*controlled by PWM*/
#define MOTOR_ENABLE_PORT_ID         PORTB_ID
/*definition for pins that is connected to H_bridge*/
#define MOTOR_IN1_PIN_ID             PIN0_ID
#define MOTOR_IN2_PIN_ID             PIN1_ID
/*controlled by PWM*/
#define MOTOR_ENABLE_PIN_ID		     PIN3_ID
/*-------------------------------------------function prototype---------------------------------------------*/


/* ************************************************************************
 * Description:
 * Initializes the DC motor by setting the direction for the motor pins
 * and stopping the motor at the beginning.
 * function return:none
 * function parameters:none
 * *********************************************************************** */
void DcMotor_Init(void);

/***************************************************************************
 *Description:
 *Controls the motor's state (Clockwise/Anti-Clockwise/Stop)
 *and adjusts the speed based on the input duty cycle.
 *function return:none
 *function Parameters:
 *1)state: Enum or uint8 that indicates motor direction (CW, A-CW, Stop).
 *2)speed: Motor speed in percentage (0 to 100%).
 *************************************************************************/
void DcMotor_Rotate(DcMotor_State state, uint8 speed);



#endif /* DC_MOTOR_H_ */
