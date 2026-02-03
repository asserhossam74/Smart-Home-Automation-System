/*
 * lm35_sensor.c
 *
 *  Created on: Oct 4, 2024
 *      Author: Asser El-Hossary
 */

#include"lm35_sensor.h"
#include"adc.h"
/*
 * Description :
 * Function responsible for calculate the temperature from the ADC digital value.
 */
uint8 LM35_getTemperature(void)
{
	uint16 digital_value=0;
	uint8 temp=0;
	/* Read ADC channel where the temperature sensor is connected */
	digital_value=ADC_readChannel(LM35_SENSOR_CHANNEL_ID);
	/* Calculate the temperature from the ADC value*/
	temp=(uint8)(((uint32)digital_value*LM35_SENSOR_MAX_TEMPERATURE*ADC_REF_VOLT_VALUE)/(LM35_SENSOR_MAX_VOLT_VALUE*ADC_MAXIMUM_VALUE));
	return temp;
}
