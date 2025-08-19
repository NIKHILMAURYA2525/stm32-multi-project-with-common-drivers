/*
 * 003_Button_Interrupt.c
 *
 *  Created on: Mar 24, 2025
 *      Author: ayush
 */
#include<string.h>
#include "stm32f401.h"
#include<stdint.h>
void delay(void)
{
	for(uint32_t i=0;i<500000/2;i++);

}
int main(void)

{
	//LED HANDLING
	GPIO_Handler_t  GPIOBtn,GPIOLED;
	memset (&GPIOLED,0,sizeof(GPIOLED));
	memset (&GPIOBtn,0,sizeof(GPIOBtn));
	GPIOLED.pGPIO = GPIOA;
	GPIOLED.pGPIO_PinConfg.GPIO_Pin_number = Pin_No_5;
	GPIOLED.pGPIO_PinConfg.GPIO_mode =GPIO_MODE_OUT;
	GPIOLED.pGPIO_PinConfg.GPIO_speed =GPIO_SPEED_MEDIUM;
	GPIOLED.pGPIO_PinConfg.GPIO_outputtype=GPIO_OP_TYPE_OD;
	GPIOLED.pGPIO_PinConfg.GPIO_Pullup_pulldown =GPIO_NO_PUPD;
		GPIO_PeriClockControl(GPIOA, ENABLE);
		GPIO_InIt(&GPIOLED);



	//INTERRUPT BUTTON HANDLING

	GPIOBtn.pGPIO = GPIOD;
	GPIOBtn.pGPIO_PinConfg.GPIO_Pin_number = Pin_No_5;
	GPIOBtn.pGPIO_PinConfg.GPIO_mode =GPIO_MODE_IT_FT;
	GPIOBtn.pGPIO_PinConfg.GPIO_speed =GPIO_SPEED_MEDIUM;
	GPIOBtn.pGPIO_PinConfg.GPIO_Pullup_pulldown =GPIO_PIN_PU;
	GPIO_PeriClockControl(GPIOA, ENABLE);
	GPIO_InIt(&GPIOBtn);
	//IRQ Configuration NVIC_IRQ_PR15)
	GPIO_IRQPriorityConfig(IRQ_NO_EXTI9_5,NVIC_IRQ_PR15);
	GPIO_IRQConfig(IRQ_NO_EXTI9_5, NVIC_IRQ_PR15, ENABLE);



return 0;

}
void EXTI9_5_IRQHandler(void)
   {
	   delay();
	   GPIO_IRQHandling(Pin_No_5);//CLEAR THE PENDING EVENT FROM EXTI LINE
	   GPIO_ToggleOutputPin(GPIOA, Pin_No_5);

   }




