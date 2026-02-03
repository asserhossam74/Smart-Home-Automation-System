/*/*
 * flame_sensor.c
 *
 *  Created on: Oct 4, 2024
 *      Author: Asser El-Hossary
 */

#include "flame_sensor.h"

/*********************************************************
 * Description:
 * Initializes the flame sensor pin direction.
 *********************************************************/
void FlameSensor_init(void)
{
    /* Set the flame sensor pin as input */
    GPIO_setupPinDirection(FLAME_SENSOR_PORT_ID, FLAME_SENSOR_PIN_ID, PIN_INPUT);

}

/*********************************************************
 * Description:
 * Reads the value from the flame sensor and returns it.
 * Returns FIRE_DETECTED if fire is detected, NO_FIRE_DETECTED if no fire is detected.
 *********************************************************/
uint8 FlameSensor_getValue(void)
{
    /* Check for fire detection */
	if (GPIO_readPin(FLAME_SENSOR_PORT_ID, FLAME_SENSOR_PIN_ID)==LOGIC_LOW)
	{
	    return NO_FIRE_DETECTED; /* No fire detected*/
	}
	else
	{
	    return  FIRE_DETECTED; /*fire detected*/
	}
}


