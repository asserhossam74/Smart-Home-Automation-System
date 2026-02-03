/*
 * smart_home_automation.c
 *
 *  Created on: Oct 4, 2024
 *      Author: Asser El-Hossary
 */

#include "adc.h"
#include "ldr_sensor.h"
#include "lm35_sensor.h"
#include "led.h"
#include "lcd.h"
#include "flame_sensor.h"
#include "dc_motor.h"
#include "buzzer.h"

/*------------------------------------------type Declaration-----------------------------------------------*/
typedef enum
{
	FAN_IS_OFF,
	FAN_IS_ON
}fan_state;

/*------------------------------------------function prototype-------------------------------------------- */

void driversInitialization(void);           /*to initialize all driver needed */
void lightingControl(void);                /*control LEDs based on light intensity */
void displayLightIntenisty(void);         /*Responsible for displaying light intensity percentage on screen*/
uint8 AutomaticFanSpeedControl(void);    /*it control the speed of fan and pwm signal*/
void displayFanSpeed(void);             /*Responsible for displaying temperature on screen*/

/*------------------------------------------global variables-----------------------------------------------*/

static uint8 g_temp = 0;                /*global variable to hold Temperature value */
static uint16 g_lightIntensity = 0;     /*global variable to hold light intensity  value*/

/*-------------------------------------------main function-------------------------------------------------*/
int main()
{
	uint8 fireDetection;   /*local variable to hold the result of  function( FlameSensor_getValue )
	                         it controls LCD if fire is detected it makes LCD prints critical alert
	                         if no fire detected it makes LCD prints the state of fan,TEMP,LDR */

	uint8 fanMode;        /*local variable to hold the result of  function( AutomaticFanSpeedControl )
	                        it determine whether the fan is off or on*/

    driversInitialization();/*Initialize all driver needed*/

    while (1)
    {
        g_lightIntensity = LDR_getLightIntensity();
    	fireDetection=FlameSensor_getValue();
    	fanMode=AutomaticFanSpeedControl();

    	if(fireDetection==NO_FIRE_DETECTED)       /*in case no fire detected*/
    	{                                         /*display fan,temperature,light intensity state*/
    		if(fanMode==FAN_IS_OFF)
    		{
   	    	    LCD_moveCursor(0, 4);
   	    	    LCD_displayString("fan is off");
    		}
        	else if(fanMode==FAN_IS_ON)
        	{
        	    LCD_moveCursor(0, 4);
        	    LCD_displayString("fan is on");
        	    LCD_displayCharacter(' ');
        	}
    	}
    	else if(fireDetection==FIRE_DETECTED)      /*in case fire is detected*/
    	{
            LCD_clearScreen();                      /* Clear screen only for the alert display*/
            LCD_moveCursor(0, 0);
            LCD_displayString("Critical alert!");   /*display Critical alert!*/
            Buzzer_on();                           /*Turn on buzzer*/

            /* Keep checking for fire until it's gone*/
            /*keep Critical alert! and buzzer on until fire is off*/
            while (FlameSensor_getValue() == FIRE_DETECTED)
            {

            }

            /* After fire is no longer detected*/
            Buzzer_off(); /* Turn off buzzer*/
            LCD_clearScreen(); /* Clear screen before returning to normal state*/
    	}


    	/*functions calling*/
        lightingControl();
        displayFanSpeed();
        displayLightIntenisty();

    }
}
/*------------------------------------------functions definitions------------------------------------------*/

/**********************************************************************************
 * Description:
 * function to initialize drivers
 * function return :none
 * function argument: none
 **********************************************************************************/
void driversInitialization(void)
{
    ADC_init();                   /*Initialize ADC*/
    DcMotor_Init();              /*Initialize DC motor*/
    FlameSensor_init();         /*Initialize flame sensor*/
    LCD_init();                /*Initialize LCD*/
    LEDS_init();              /*Initialize LEDs*/
    Buzzer_init();           /*Initialize buzzer*/
}
/**********************************************************************************
 * Description:
 * function to control LEDs deepens on light Intensity
 * function return :none
 * function argument: none
 **********************************************************************************/
void lightingControl(void)
{


    uint8 counter;                 /* Declare a counter variable for LED control */

    /* Check if light intensity is less than 15 */
    if (g_lightIntensity < 15)
    {
    	/** Turn on all LEDs */
        for (counter = 0; counter <= 2; counter++)
        {
            LED_on(counter);
        }
    }
    /* Check if light intensity is between 16 and 49 */
    else if (g_lightIntensity >= 16 && g_lightIntensity < 50)
    {
        LED_off(BLUE_LED);              /* Turn off the blue LED */
        LED_on(RED_LED);               /* Turn on the red LED */
        LED_on(GREEN_LED);            /* Turn on the green LED */
    }
    /* Check if light intensity is between 51 and 69 */
     else if (g_lightIntensity >= 51 && g_lightIntensity < 70)
     {
         LED_off(BLUE_LED);         /* Turn off the blue LED */
         LED_off(GREEN_LED);       /* Turn off the green LED */
         LED_on(RED_LED);         /* Turn on the red LED */
     }
    /* If light intensity is 70 or above */
    else
    {
        /* Turn off all LEDs */
        for (counter = 0; counter <= 2; counter++)
        {
            LED_off(counter);
        }
    }
}
/**********************************************************************************
 * Description:
 * function to display light Intensity on LCD
 * function return :none
 * function argument: none
 **********************************************************************************/
void displayLightIntenisty(void)
{
    LCD_moveCursor(1,8);
	LCD_displayString("LDR=");
    LCD_moveCursor(1, 12);
    if(g_lightIntensity>=100)
    {
    	LCD_intgerToString(g_lightIntensity);
    	LCD_displayCharacter('%');
    }
    else
    {
    	LCD_intgerToString(g_lightIntensity);
    	LCD_displayCharacter('%');
        LCD_displayCharacter(' '); /* Clear next digit if necessary*/
    }
}
/**********************************************************************************
 * Description:
 * Function to control the speed of the fan and PWM signal based on temperature.
 * Function return: fan state
 * Function argument: none
 **********************************************************************************/
uint8 AutomaticFanSpeedControl(void)
{
    static uint8 fan_state;                    /* Variable to store the current state of the fan */
    static uint8 pwmSignal = 0;               /* Variable to store the current PWM signal level */

    g_temp = LM35_getTemperature();         /* Get the temperature again for fan control */

    /* Fan speed control logic */
    if (g_temp >= 40)
    {
        if (pwmSignal != 100)
        {
            DcMotor_Rotate(DC_MOTOR_CLOCKWISE_DIRECTION, 100);          /* Set fan speed to 100% */
            fan_state = FAN_IS_ON;                                     /* Update fan state to ON */
            pwmSignal = 100;                                          /* Update PWM signal to 100 */
        }
    }
    else if (g_temp >= 35 && g_temp < 40)
    {
        if (pwmSignal != 75)
        {
            DcMotor_Rotate(DC_MOTOR_CLOCKWISE_DIRECTION, 75);         /* Set fan speed to 75% */
            fan_state = FAN_IS_ON;                                   /* Update fan state to ON */
            pwmSignal = 75;                                         /* Update PWM signal to 75 */
        }
    }
    else if (g_temp >= 30 && g_temp < 35)
    {
        if (pwmSignal != 50)
        {
            DcMotor_Rotate(DC_MOTOR_CLOCKWISE_DIRECTION, 50);            /* Set fan speed to 50% */
            fan_state = FAN_IS_ON;                                      /* Update fan state to ON */
            pwmSignal = 50;                                            /* Update PWM signal to 50 */
        }
    }
    else if (g_temp >= 25 && g_temp < 30)
    {
        if (pwmSignal != 25)
        {
            DcMotor_Rotate(DC_MOTOR_CLOCKWISE_DIRECTION, 25);            /* Set fan speed to 25% */
            fan_state = FAN_IS_ON;                                      /* Update fan state to ON */
            pwmSignal = 25;                                            /* Update PWM signal to 25 */
        }
    }
    else
    {
        if (pwmSignal != 0)
        {
            DcMotor_Rotate(DC_MOTOR_STOP, 0);                        /* Stop the fan */
            fan_state = FAN_IS_OFF;                                 /* Update fan state to OFF */
            pwmSignal = 0;                                         /* Update PWM signal to 0 */
        }
    }

    return fan_state;                          /* Return the current state of the fan */
}
/**********************************************************************************
 * Description:
 * Function to display temperature on LCD.
 * Function return: none
 * Function argument: none
 **********************************************************************************/
void displayFanSpeed(void)
{
	LCD_moveCursor(1, 0);
    LCD_displayString("TEMP=");
    g_temp = LM35_getTemperature();

    // Display the temperature value every time at the same position
    LCD_moveCursor(1, 5);
    if (g_temp >= 100)
    {
        LCD_intgerToString(g_temp);
    }
    else
    {
        LCD_intgerToString(g_temp);
        // Clear the next digit place if necessary
        LCD_displayCharacter(' ');
    }
}
