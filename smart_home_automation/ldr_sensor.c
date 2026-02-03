/*
 * ldr_sensor.c
 *
 *  Created on: Oct 4, 2024
 *      Author: Asser El-Hossary
 */

#include"ldr_sensor.h"
#include"adc.h"

/*****************************************************************
 * Description:
 *Reads the LDR sensor value and returns the light intensity
 ******************************************************************/
uint16 LDR_getLightIntensity(void)
{
	uint16 digital_value=0;
	uint16 light=0;
	/* Read ADC channel where the temperature sensor is connected */
	digital_value=ADC_readChannel(LDR_SENSOR_CHANNEL_ID);
	/* Calculate the temperature from the ADC value*/
	light=(uint16)(((uint32)digital_value*LDR_SENSOR_MAX_LIGHT_INTENSITY*ADC_REF_VOLT_VALUE)/(LDR_SENSOR_MAX_VOLT_VALUE*ADC_MAXIMUM_VALUE));
	return light;
}
