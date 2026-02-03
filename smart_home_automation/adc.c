/*
 * adc.c
 *
 *  Created on: Oct 3, 2024
 *      Author: Asser El-Hossary
 */

#include"common_macros.h"
#include"adc.h"
#include<avr/io.h>

void ADC_init(void)
{
	/* ADMUX Register Bits Description:
	 * REFS1:1 = 11 to choose AVCC = 2.5v as reference voltage
	 * ADLAR   = 0 right adjusted
	 * MUX4:0  = 00000 to choose channel 0 as initialization
	 */
	SET_BIT(ADMUX,REFS0);
	SET_BIT(ADMUX,REFS1);
	/* ADCSRA Register Bits Description:
	 * ADEN    = 1 Enable ADC
	 * ADIE    = 0 Disable ADC Interrupt
	 * ADATE   = 0 Disable Auto Trigger
	 * ADPS2:0 = 111 to choose ADC_Clock = F_CPU/128 = 16Mhz/128 = 125Khz --> ADC must operate in range 50-200Khz
	 */
	ADCSRA = (1<<ADEN) | (1<<ADPS2) | (1<<ADPS1) | (1<<ADPS0);
}
/*while using polling technique this is sync function
 * else while using interrupt this is async function */
uint16 ADC_readChannel(uint8 channel_num)
{
	/*clear 1st 5 bits of ADMUX to start inserting
	 * Inserting must be between 0to7 so we do channel_num&0x07*/
	ADMUX=(ADMUX&0XE0)|(channel_num&0x07);
	/*to start conversion from analog to digital*/
	ADCSRA|=(1<<ADSC);
	/* polling Waits for conversion to complete, ADIF becomes '1'
	 * bit is clear checks whether bit=0 or not
	 * it is = zero stay in the loop else go out */
	while(BIT_IS_CLEAR(ADCSRA,ADIF));
	/*clear interrupt flag for the next time*/
	/*ADIF is cleared by writing a logical one to the flag*/
	ADCSRA|=(1<<ADIF);
	/*return ADC
	 * When an ADC conversion is complete, the result is found in*/
	return ADC;
}
