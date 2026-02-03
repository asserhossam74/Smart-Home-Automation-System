/*
 * DC_motor.c
 *
 *  Created on: Oct 4, 2024
 *      Author: Asser El-Hossary
 */

#include "DC_motor.h"
#include "pwm.h"
/* ************************************************************************
 * Description:
 * Initializes the DC motor by setting the direction for the motor pins
 * and stopping the motor at the beginning.
 * function return:none
 * function parameters:none
 * *********************************************************************** */
void DcMotor_Init(void)
{
	/*Configure pins connected to H_BRIDGE as output pins*/
	GPIO_setupPinDirection(MOTOR_IN1_PORT_ID,MOTOR_IN1_PIN_ID,PIN_OUTPUT);
	GPIO_setupPinDirection(MOTOR_IN2_PORT_ID,MOTOR_IN2_PIN_ID,PIN_OUTPUT);
	/*enable of the motor
	 * connected to PWM to control its speed*/
	GPIO_setupPinDirection(MOTOR_ENABLE_PORT_ID,MOTOR_ENABLE_PIN_ID,PIN_OUTPUT);

	/*at first make motor stop*/
	GPIO_writePin(MOTOR_IN1_PORT_ID,MOTOR_IN1_PIN_ID,LOGIC_LOW);
	GPIO_writePin(MOTOR_IN2_PORT_ID,MOTOR_IN2_PIN_ID,LOGIC_LOW);
}

/***************************************************************************
 *Description:
 *Controls the motor's state (Clockwise/Anti-Clockwise/Stop)
 *and adjusts the speed based on the input duty cycle.
 *function return:none
 *function Parameters:
 *1)state: Enum or uint8 that indicates motor direction (CW, A-CW, Stop).
 *2)speed: Motor speed in percentage (0 to 100%).
 *************************************************************************/
void DcMotor_Rotate(DcMotor_State state, uint8 speed)
{
	switch(state)
	{
	case DC_MOTOR_CLOCKWISE_DIRECTION:
		/*make motor rotates in clockwise direction */
		GPIO_writePin(MOTOR_IN1_PORT_ID,MOTOR_IN1_PIN_ID,LOGIC_LOW);
		GPIO_writePin(MOTOR_IN2_PORT_ID,MOTOR_IN2_PIN_ID,LOGIC_HIGH);
		break;
	case DC_MOTOR_ANTI_CLOCKWISE_DIRECTION:
		/*make motor rotates in anti-clockwise direction */
		GPIO_writePin(MOTOR_IN1_PORT_ID,MOTOR_IN1_PIN_ID,LOGIC_HIGH);
		GPIO_writePin(MOTOR_IN2_PORT_ID,MOTOR_IN2_PIN_ID,LOGIC_LOW);
		break;
	case DC_MOTOR_STOP:
		/*stop_motor*/
		GPIO_writePin(MOTOR_IN1_PORT_ID,MOTOR_IN1_PIN_ID,LOGIC_LOW);
		GPIO_writePin(MOTOR_IN2_PORT_ID,MOTOR_IN2_PIN_ID,LOGIC_LOW);
	}
	PWM_Timer0_Start(speed);
}
