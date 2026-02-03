/*
 * flame_sensor.h
 *
 *  Created on: Oct 4, 2024
 *      Author: Asser El-Hossary
 */

#ifndef FLAME_SENSOR_H_
#define FLAME_SENSOR_H_

#include "std_types.h"
#include "gpio.h"

/*--------------------------------------------type declaration----------------------------------------------*/
typedef enum
{
	NO_FIRE_DETECTED,
	FIRE_DETECTED
}DETECT_FIRE;

/*----------------------------------------------Definitions-------------------------------------------------*/
#define FLAME_SENSOR_PORT_ID      PORTD_ID
#define FLAME_SENSOR_PIN_ID       PIN2_ID


/*--------------------------------------------function definitions------------------------------------------*/

/*********************************************************
 * Description:
 * Initializes the flame sensor pin direction.
 * Function return: none
 * Function parameters: none
 *********************************************************/
void FlameSensor_init(void);

/*********************************************************
 * Description:
 * Reads the value from the flame sensor and returns it.
 * Returns 1 if no fire is detected, 0 if fire is detected.
 *********************************************************/
uint8 FlameSensor_getValue(void);

#endif /* FLAME_SENSOR_H_ */
