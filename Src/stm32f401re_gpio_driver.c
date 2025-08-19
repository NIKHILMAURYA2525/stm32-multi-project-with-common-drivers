/*
 * stm32f401re_gpio_driver.c
 *
 *  Created on: Mar 9, 2025
 *      Author: ayush
 */

#include "stm32f401re_gpio_driver.h"
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx,uint8_t ENORDI)
	{
		if(ENORDI==ENABLE)
		{
		  if(pGPIOx==GPIOA)
		  {
			  GPIOA_CLK_EN();
		  }
		  else if(pGPIOx==GPIOB)
		 	  {
		 		  GPIOB_CLK_EN();
		 	  }
		  else  if(pGPIOx==GPIOC)
		 	  {
		 		  GPIOC_CLK_EN();
		 	  }
		  else if(pGPIOx==GPIOD)
		 	  {
		 		  GPIOD_CLK_EN();
		 	  }
		  else if(pGPIOx==GPIOE)
		 	  {
		 		  GPIOE_CLK_EN();
		 	  }
		  else if(pGPIOx==GPIOF)
		 	  {
			  GPIOF_CLK_EN();
		 	  }
		  else if(pGPIOx==GPIOG)
		 	  {
		 		  GPIOG_CLK_EN();
		 	  }
		  else if(pGPIOx==GPIOH)
		 	  {
		 		  GPIOH_CLK_EN();
		 	  }
		  else if(pGPIOx==GPIOI)
		 	  {
		 		  GPIOI_CLK_EN();
		 	  }
		}

		else
		{

				  if(pGPIOx==GPIOA)
				  {
					  GPIOA_CLK_DI();
				  }
				  if(pGPIOx==GPIOB)
				 	  {
				 		  GPIOB_CLK_DI();
				 	  }
				  if(pGPIOx==GPIOC)
				 	  {
				 		  GPIOC_CLK_DI();
				 	  }
				  if(pGPIOx==GPIOD)
				 	  {
				 		  GPIOD_CLK_DI();
				 	  }
				  if(pGPIOx==GPIOE)
				 	  {
				 		  GPIOE_CLK_DI();
				 	  }
				  if(pGPIOx==GPIOF)
				 	  {
					  GPIOF_CLK_DI();
				 	  }
				  if(pGPIOx==GPIOG)
				 	  {
				 		  GPIOG_CLK_DI();
				 	  }
				  if(pGPIOx==GPIOH)
				 	  {
				 		  GPIOH_CLK_DI();
				 	  }
				  if(pGPIOx==GPIOI)
				 	  {
				 		  GPIOI_CLK_DI();
				 	  }

		}
	}




/*
 * InIt and DeInt
 */
void GPIO_InIt(GPIO_Handler_t* pGPIOHandler)
{
	     uint32_t temp=0;//temp register
	     //clock perpheral enable
	     GPIO_PeriClockControl(pGPIOHandler->pGPIO,ENABLE);

		//configure the mode of gpio pin
		if(pGPIOHandler->pGPIO_PinConfg.GPIO_mode <= GPIO_MODE_ANALOG)
		{
			temp= pGPIOHandler->pGPIO_PinConfg.GPIO_mode << (2*pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number);
			pGPIOHandler->pGPIO->MODER &=~(0x03<<pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number);//clearing
			pGPIOHandler->pGPIO->MODER |=temp;

		}

		else
		{
			if(pGPIOHandler->pGPIO_PinConfg.GPIO_mode == GPIO_MODE_IT_FT)
			{
				//CONFIGURE FTRS
				EXTI->FTSR |=(1<<pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number);
				EXTI->RTSR &=~(1<<pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number);

			}
			else if(pGPIOHandler->pGPIO_PinConfg.GPIO_mode == GPIO_MODE_IT_RT)
			{
				//CONFIGURE RTRS
				EXTI->RTSR |=(1<<pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number);
				EXTI->FTSR &=~(1<<pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number);
			}
			else if(pGPIOHandler->pGPIO_PinConfg.GPIO_mode == GPIO_MODE_IT_RFT)
			{
				//CONFIGURE BOTH RTRS AND FTRS
				EXTI->FTSR |=(1<<pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number);
			  EXTI->RTSR |=(1<<pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number);
			}
			//CONFIGURE THE GPIO PORT SELECTION SYSCFG_EXITCR
			uint8_t temp1=pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number/4;
			uint8_t temp2=pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number%4;
			uint8_t portcode =GPIO_BASEADDR_TO_CODE(pGPIOHandler->pGPIO);
			SYSCFG_CLK_EN();
			SYSCFG->EXTICR[temp1]=portcode<<(temp2*4);
			//ENABLE THE EXTI INTERRUPT DELIVERY USING IMR
			EXTI->IMR |=(1<<pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number);

		}
		temp=0;
		//configure the speed of gpio pin

					temp= pGPIOHandler->pGPIO_PinConfg.GPIO_speed << (2*pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number);
					pGPIOHandler->pGPIO->OSPEEDR &=~(0x03<<pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number);//clearing
					pGPIOHandler->pGPIO->OSPEEDR |=temp;
					temp=0;
	    //configure the pupd setting
					temp= pGPIOHandler->pGPIO_PinConfg.GPIO_Pullup_pulldown<< (2*pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number);
					pGPIOHandler->pGPIO->PUPDR &=~(0x03<<pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number);//clearing
				    pGPIOHandler->pGPIO->PUPDR |=temp;
					temp=0;
		//configure the optype
					temp= pGPIOHandler->pGPIO_PinConfg.GPIO_outputtype << (1*pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number);
					pGPIOHandler->pGPIO->OTYPER &=~(0x01<<pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number);//clearing
					pGPIOHandler->pGPIO->OTYPER |=temp;
					temp=0;

		//configure the alt functionality
					uint16_t PinNumber=0;
					uint8_t temp1=0;
					uint8_t temp2=0;

		if(pGPIOHandler->pGPIO_PinConfg.GPIO_mode == GPIO_MODE_ALTFN  )
		{
			PinNumber = pGPIOHandler->pGPIO_PinConfg.GPIO_Pin_number;
			temp1=PinNumber/8;
			temp2=PinNumber%8;
			pGPIOHandler->pGPIO->AFR[temp1] &=~(0xF <<(4*temp2));//clearing
			pGPIOHandler->pGPIO->AFR[temp1] |=(pGPIOHandler->pGPIO_PinConfg.GPIO_ALT_functMode <<(4*temp2));


		}

}
void GPIO_DeInIt(GPIO_RegDef_t *pGPIOx)
{

		  if(pGPIOx==GPIOA)
		  {
			  GPIOA_REG_RESET();
		  }
		  else if(pGPIOx==GPIOB)
		 	  {
			  GPIOB_REG_RESET();
		 	  }
		  else if(pGPIOx==GPIOC)
		 	  {
			  GPIOC_REG_RESET();
		 	  }
		  else if(pGPIOx==GPIOD)
		 	  {
			  GPIOD_REG_RESET();
		 	  }
		  else if(pGPIOx==GPIOE)
		 	  {
			  GPIOE_REG_RESET();
		 	  }

		  else if(pGPIOx==GPIOH)
		 	  {
			  GPIOH_REG_RESET();
		 	  }

		}


/*
 * Read And Write Port
 */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber)
{
	uint8_t value;

	value = ((pGPIOx->IDR >> PinNumber) & 0x01);
	return value;

}
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx)
{
	uint16_t value;
    value =(uint16_t) pGPIOx->IDR;
    return value;

	}
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber,uint8_t Value)
{
	if(Value == GPIO_PIN_SET)
	{
		//write the output register corresponding to bit position of given pin

		pGPIOx->IDR |=1<<PinNumber;

	}
	else
	{
		//RESET  output register corresponding to bit position of given pin
		pGPIOx->IDR &=~(1<<PinNumber);

	}
}

void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx,uint16_t Value)
{
	pGPIOx->ODR =Value;

}
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber)
{
	pGPIOx->ODR ^=(1<< PinNumber);
	}
/*
 * Intrupt Handling
 *
 */
void GPIO_IRQConfig(uint8_t IRQNumber,uint8_t IRQPriority,uint8_t EnDi)
{
	if(EnDi == ENABLE)
	{
		//PROGRAM FOR ISR0 REGISTER
		if(IRQNumber <= 31)
		{
			*NVIC_ISER0 |=(1<<IRQNumber);
		}
		else if(IRQNumber >31 && IRQNumber <= 64)
			{
			//PROGRAM FOR ISR1 REGISTER
			*NVIC_ISER1 |=(1<<IRQNumber%32);
			}
		else if(IRQNumber >64 && IRQNumber <= 96)
					{
			//PROGRAM FOR ISR2 REGISTER
			*NVIC_ISER2 |=(1<<IRQNumber%64);
					}


	}
	else
	{
		//PROGRAM FOR ICR0 REGISTER
				if(IRQNumber <= 31)
				{
					*NVIC_ICER0 |=(1<<IRQNumber);
				}
				else if(IRQNumber >31 && IRQNumber <= 64)
					{
					//PROGRAM FOR ICR1 REGISTER
					*NVIC_ICER1 |=(1<<IRQNumber%32);
					}
				else if(IRQNumber >64 && IRQNumber <= 96)
							{
					//PROGRAM FOR ICR2 REGISTER
					*NVIC_ICER2 |=(1<<IRQNumber%64);
							}


	}

}
/*
 * SER THE PRIORITY OF NVIC REGISTER
 */
void GPIO_IRQPriorityConfig(uint8_t IRQNumber,uint8_t IRQPriority)
{
   uint8_t IPRNx =IRQNumber/4;
   uint8_t IPCNx =IRQNumber%4;
   uint8_t shift_vlaue =(8*IPCNx)+(8 - NO_PR_BITS);
   *(NVIC_PR_BASE_ADDR+IPRNx*4) |=(IRQPriority<<shift_vlaue);
}




void GPIO_IRQHandling(uint8_t PinNumber)
{
//clear the exti pr register corresponding to the pin number
	if(EXTI->PR & (1<<PinNumber))
		{
		//clear
		EXTI->PR |=(1<<PinNumber);
		}
}





