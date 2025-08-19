/*
 * stm32f401re_SPI_driver.c
 *
 *  Created on: Apr 24, 2025
 *      Author: ayush
 */
#include "stm32f401re_SPI_driver.h"
/*
 * FLAG STATUS REGISTER
 */
 uint8_t  SPI_GET_FLAGSTATUS(SPI_RegDef_t *PSPIx,uint32_t FLAG)
 {
	 if(PSPIx->SR & FLAG )
		 return FLAG_SET;
	 else
	 return FLAG_RESET;

 }

void  SPI_periClockControl(SPI_RegDef_t *pSPIx,uint8_t EnorDi)
{
	if(EnorDi==ENABLE)
		{
		  if(pSPIx==SPI1)
		  {
			  SPI1_CLK_EN();
		  }
		  else if(pSPIx==SPI2)
		 	  {
			  SPI2_CLK_EN();
		 	  }
		  else  if(pSPIx==SPI3)
		 	  {
			  SPI3_CLK_EN();
		 	  }
		  else if(pSPIx==SPI4)
		 	  {
			  SPI4_CLK_EN();
		 	  }

}
		  else
		  	{
			  if(pSPIx==SPI1)
			  		  {
				        SPI1_CLK_DI();
			  		  }
			  		  else if(pSPIx==SPI2)
			  		 	  {
			  			SPI2_CLK_DI();
			  		 	  }
			  		  else  if(pSPIx==SPI3)
			  		 	  {
			  			SPI3_CLK_DI();
			  		 	  }
			  		  else if(pSPIx==SPI4)
			  		 	  {
			  			SPI4_CLK_DI();
			  		 	  }
		  	}


		  	}

  /*
   * INIT AND DEINT
   */
 void SPI_Init(SPI_HANDLE_t *pSPIHandle)
 {
	 uint32_t tempreg=0;
	 //CLOCK PERIPHERAL ENABLE
	 SPI_periClockControl(pSPIHandle->pSPIx,ENABLE);
	 // SET THE DEVICE MODE
	 tempreg|=pSPIHandle->SPIconfig.SPI_DeviceMode <<  SPI_CR1_MSTR;
	 if(pSPIHandle->SPIconfig.SPI_BusConfig == SPI_BUS_CONFIG_FD)
	 {
		 //RESET THE BIDI BIT
		 tempreg |=pSPIHandle->SPIconfig.SPI_BusConfig <<  SPI_CR1_BIDIMODE;
	 }
	 else if(pSPIHandle->SPIconfig.SPI_BusConfig == SPI_BUS_CONFIG_HD)
	 {
		 //RESET THE BIDI BIT
		 tempreg |=pSPIHandle->SPIconfig.SPI_BusConfig <<  SPI_CR1_BIDIMODE;
	 }
	 else if(pSPIHandle->SPIconfig.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_TXONLY)
	 	 {
	 		 //RESET THE BIDI BIT
		 tempreg |=pSPIHandle->SPIconfig.SPI_BusConfig <<  SPI_CR1_BIDIMODE;
		    //SET THE RXONLY BIT
		 tempreg |=pSPIHandle->SPIconfig.SPI_BusConfig <<SPI_CR1_RXONLY;

	 	 }
	 //configure the spi serial clock field
	 tempreg |=pSPIHandle->SPIconfig.SPI_SCLKSpeed <<SPI_CR1_BR;
	 //configure the spi data field
	 tempreg |=pSPIHandle->SPIconfig.SPI_SCLKSpeed <<SPI_CR1_DFF;
	 //configure the spi cpiol field
	 tempreg |=pSPIHandle->SPIconfig.SPI_SCLKSpeed <<SPI_CR1_CPol ;
	 	//configure the spi cpihl field
	 tempreg |=pSPIHandle->SPIconfig.SPI_SCLKSpeed << SPI_CR1_CPHA;
	 //set the value of tempreg at address of cr1
	pSPIHandle->pSPIx->CR1=tempreg;

 }

 void SPI_Deit(SPI_HANDLE_t *pSPIx);
 /*
  * Data Send (Write)from ptxBuffer to data register
  */
  void SPI_SendData(SPI_RegDef_t *PSPIx,uint8_t *pTxBuffer,uint32_t Len)
  {
	  while(Len>0)
	  {
		  while (SPI_GET_FLAGSTATUS(PSPIx, SPI_TX_FLAG) == FLAG_RESET)
		  {
			  //CHECK THE STAUS OF DFF AND LOAD THE DATA
			  if(PSPIx->CR1 == 1<<(SPI_CR1_DFF))
			  {
				  PSPIx->DR = *((uint16_t*) pTxBuffer);
				  Len--;
				  Len--;
				 ( uint16_t *)  pTxBuffer++;

			  }
			  else
			  {
				  PSPIx->DR = ( *pTxBuffer);
				  Len--;
			     pTxBuffer++;


			  }

		  }
	  }
  }
  /*
   *   Data Receive From pRx buffer to receiver
   */

  void SPI_ReceiveData(SPI_RegDef_t *PSPIx,uint8_t *pRxBuffer,uint32_t Len)
   {
 	  while(Len>0)
 	  {
 		  while (SPI_GET_FLAGSTATUS(PSPIx, SPI_RXNE_FLAG) == FLAG_SET)
 		  {
 			  //CHECK THE STAUS OF DFF AND Read THE DATA
 			  if(PSPIx->CR1 == 1<<(SPI_CR1_DFF))
 			  {
 				  *((uint16_t*) pRxBuffer)= PSPIx->DR;
 				  Len--;
 				  Len--;
 				 ( uint16_t *)  pRxBuffer++;

 			  }
 			  else
 			  {
 				 ( *pRxBuffer)= PSPIx->DR ;
 				  Len--;
 			     pRxBuffer++;


 			  }

 		  }
 	  }
   }

  //SPIperipheralEnableDisable
  void SPI_peripheralControl(SPI_RegDef_t *pSPIx,uint8_t EnDi)
  {
	  if(EnDi==ENABLE)
	  {
		  pSPIx->CR1|=(1<<SPI_CR1_SPE);

	  }
	  else  pSPIx->CR1 &= ~(1<<SPI_CR1_SPE);
  }

  void SPI_SSIControl(SPI_RegDef_t *pSPIx,uint8_t EnDi)
  {
	  if(EnDi==ENABLE)
	  	  {
	  		  pSPIx->CR1|=(1<<SPI_CR1_SSI);

	  	  }
	  	  else  pSPIx->CR1 &= ~(1<<SPI_CR1_SSI);

  }
//Enable the SSOE PIN
  void SPI_SPIOControl(SPI_RegDef_t *pSPIx,uint8_t EnDi)
  {
	  if(EnDi==ENABLE)
	 	  	  {
	 	  		  pSPIx->CRCPR|=(1<<SPI_CR2_SSOE);

	 	  	  }
	 	  	  else  pSPIx->CRCPR &= ~(1<<SPI_CR2_SSOE);


  }
  void SPI_ReceiveData(SPI_RegDef_t *PSPIx,uint8_t *pTxBuffer,uint32_t Len);

 /*
  *
  */
  //void SPI_IRQConfig(uint8_t IRQNumber,uint8_t IRQPriority,uint8_t EnDi);
  void SPI_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority);
  void SPI_IRQHandling(SPI_HANDLE_t *pHandle);
/*
 * spi2 configuration
 */
