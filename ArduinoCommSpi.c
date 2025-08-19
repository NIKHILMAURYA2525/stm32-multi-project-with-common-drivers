/*
 * ArduinoCommSpi.c
 *
 *  Created on: Jun 6, 2025
 *      Author: Nikhil
 */


#include "stm32f401.h"
#include <string.h>
//PB12->>SPI_NSS
//PB13->>SPI_SCKl
//PB14->>MISO
//PB15->>MOSI
/*
 * ALTERNATE FUNCTION AF05
 */

void SPI2_GPIO_InIt(void)
  {
  	GPIO_Handler_t SPIPins;
  	 SPIPins.pGPIO = GPIOB;


  	 SPIPins.pGPIO_PinConfg.GPIO_mode =GPIO_MODE_ALTFN;
  	 SPIPins.pGPIO_PinConfg.GPIO_ALT_functMode = 5 ;
  	 SPIPins.pGPIO_PinConfg.GPIO_Pullup_pulldown = GPIO_NO_PUPD;
  	 SPIPins.pGPIO_PinConfg.GPIO_speed =GPIO_SPEED_FAST;
  	 //sckl
  	 SPIPins.pGPIO_PinConfg.GPIO_Pin_number = Pin_No_13;
  	 GPIO_InIt(&SPIPins);
  	 //NSS
  	 SPIPins.pGPIO_PinConfg.GPIO_Pin_number = Pin_No_12;
  	 GPIO_InIt(&SPIPins);
  	//MOSI
  	 SPIPins.pGPIO_PinConfg.GPIO_Pin_number = Pin_No_15;
  	 GPIO_InIt(&SPIPins);
  	/*MISO
  	 SPIPins.pGPIO_PinConfg.GPIO_Pin_number = Pin_No_14;
       GPIO_InIt(&SPIPins);
*/
  }
  void SPI2_InIt(void)
  {
  	SPI_HANDLE_t SPIPins;
  	SPIPins.pSPIx =SPI2;
  	SPIPins.SPIconfig.SPI_BusConfig=SPI_BUS_CONFIG_FD;
  	SPIPins.SPIconfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
  	SPIPins.SPIconfig.SPI_SCLKSpeed = SPI_SCLK_SPEED_DIV8;//CLOCK SPEED IS 2MHZ
  	SPIPins.SPIconfig.SPI_DFF= SPI_DFF_8BITS;
  	SPIPins.SPIconfig.SPI_CPHA =SPI_CPHA_LOW;
  	SPIPins.SPIconfig.SPI_CPOL=SPI_CPOL_LOW;
  	SPIPins.SPIconfig.SPI_SSM = SPI_SOFTWARE_DISABLE;//ENABLE THE SOFTWARE SLAVE MANAGMENAT

  	SPI_Init( &SPIPins);


  }
  void GPIO_Button()
  {
	  GPIO_Handler_t  GPIOBtn;
	  	GPIOBtn.pGPIO = GPIOA;
	  	GPIOBtn.pGPIO_PinConfg.GPIO_Pin_number = Pin_No_5;
	  	GPIOBtn.pGPIO_PinConfg.GPIO_mode =GPIO_MODE_IN;
	  	GPIOBtn.pGPIO_PinConfg.GPIO_speed =GPIO_SPEED_MEDIUM;
	  	GPIOBtn.pGPIO_PinConfg.GPIO_outputtype=GPIO_OP_TYPE_OD;
	  	GPIOBtn.pGPIO_PinConfg.GPIO_Pullup_pulldown =GPIO_NO_PUPD;
	  //	GPIO_PeriClockControl(GPIOA, ENABLE);
	  	GPIO_InIt(&GPIOBtn);
  }


int main(void)
{
	char data[]="Hellow world";
	SPI2_GPIO_InIt();
	SPI2_InIt();
	//BUTTON
	GPIO_Button();
	//Enable the SSI mode for single slave
	//SPI_SSIControl(SPI2,ENABLE); //FOR HARDWARE SLAVE MANAGMENT NO NEED FOR SSI
	//Enable the peripheral clock
	 SPI_periClockControl(SPI2,ENABLE);
	 //SSOE (Slave Select Output Enable)
	 	SPI_SPIOControl(SPI2,ENABLE);


	 	while(1)
	 	{
	 		 while(!GPIO_ReadFromInputPin(GPIOA, Pin_No_0));
	 		//ENABLE SPE
	 		 SPI_peripheralControl(SPI2,ENABLE);
	 		 //first send the length of data transmitte
	 		 uint8_t data_len=strlen(data);
	 		SPI_SendData(SPI2,&data,1);
	 		//send the data

	 			SPI_SendData(SPI2,(uint8_t*) data,data_len);
	 			//DISABLE the Peripheral Clock
	 				while(SPI_GET_FLAGSTATUS(SPI2,SPI_BSY_FLAG));
	 				SPI_peripheralControl(SPI2,DISABLE);


	 	}

	return 0;

}
