/*
 * 001_led_blink.c
 *
 *  Created on: Mar 12, 2025
 *      Author: Nikhil
 */
#include "stm32f401.h"
#include<stdint.h>
void delay(void)
{
	for(uint32_t i=0;i<500000;i++);

}
int main(void)
{
	GPIO_Handler_t  GPIOBtn;
	GPIOBtn.pGPIO = GPIOA;
	GPIOBtn.pGPIO_PinConfg.GPIO_Pin_number = Pin_No_5;
	GPIOBtn.pGPIO_PinConfg.GPIO_mode =GPIO_MODE_OUT;
	GPIOBtn.pGPIO_PinConfg.GPIO_speed =GPIO_SPEED_MEDIUM;
	GPIOBtn.pGPIO_PinConfg.GPIO_outputtype=GPIO_OP_TYPE_OD;
	GPIOBtn.pGPIO_PinConfg.GPIO_Pullup_pulldown =GPIO_NO_PUPD;
	GPIO_PeriClockControl(GPIOA, ENABLE);
	GPIO_InIt(&GPIOBtn);

	while(1)
	{


      GPIO_ToggleOutputPin(GPIOA, Pin_No_5);
       delay();

     }

}


