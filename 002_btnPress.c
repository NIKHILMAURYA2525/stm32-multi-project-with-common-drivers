/*
 * 002_btnPress.c
 *
 *  Created on: Mar 24, 2025
 *      Author: ayush
 */
#include "stm32f401.h"
#include<stdint.h>
int main(void)
{
	GPIO_Handler_t  GPIOBtn;
	GPIOBtn.pGPIO = GPIOD;
	GPIOBtn.pGPIO_PinConfg.GPIO_Pin_number = Pin_No_12;
	GPIOBtn.pGPIO_PinConfg.GPIO_mode =GPIO_MODE_OUT;
	GPIOBtn.pGPIO_PinConfg.GPIO_speed =GPIO_SPEED_MEDIUM;
	GPIOBtn.pGPIO_PinConfg.GPIO_outputtype=GPIO_OP_TYPE_OD;
	GPIOBtn.pGPIO_PinConfg.GPIO_Pullup_pulldown =GPIO_PIN_PU;
	GPIO_PeriClockControl(GPIOD, ENABLE);
	GPIO_InIt(&GPIOBtn);

	while(1)
	{

	}
}


