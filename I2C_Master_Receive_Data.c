/*
 * I2C_Master_Receive_Data.c
 *
 *  Created on: Aug 7, 2025
 *      Author: ayush
 */

#include "stm32f401.h"
#include <string.h>
//GPIO PIN ALTERNATIVE FUNCTION INFORMATION
//PB8- I2C1_SCL
//PB9- I2C1_SDA
/*
 * ALTERNATE FUNCTION AF04
 */

void delay(void)
{
	for(uint32_t i=0;i<500000;i++);

}
void I2C1_GPIO_InIt(void)
  {
  	GPIO_Handler_t  I2CPins;
  	I2CPins.pGPIO = GPIOB;


  	I2CPins.pGPIO_PinConfg.GPIO_mode =GPIO_MODE_ALTFN;

  	I2CPins.pGPIO_PinConfg.GPIO_outputtype = GPIO_OP_TYPE_OD;
  	I2CPins.pGPIO_PinConfg.GPIO_Pullup_pulldown = GPIO_PIN_PU;
  	I2CPins.pGPIO_PinConfg.GPIO_ALT_functMode = 4 ;
  	I2CPins.pGPIO_PinConfg.GPIO_speed =GPIO_SPEED_FAST;
  	 //scL
  	I2CPins.pGPIO_PinConfg.GPIO_Pin_number = Pin_No_6;
  	 GPIO_InIt(&I2CPins);
  	 //SDA
  	I2CPins.pGPIO_PinConfg.GPIO_Pin_number = Pin_No_9;
  	 GPIO_InIt(&I2CPins);

  }
  void I2C1_InIt(I2C_Handle_t *I2CPins)
  {
	  //I2C_periClockControl(I2C1, ENABLE);
	  I2C_peripheralControl(I2C1, ENABLE);
  	I2CPins->pI2Cx =I2C1;
  	I2CPins->I2C_Config.I2C_ACKControl = I2C_ACK_ENABLE;
  	I2CPins->I2C_Config.I2C_DeviceAdress= 0X61;
  I2CPins->I2C_Config.I2C_FMDutyCycle = I2C_FM_Duty_2 ;
  I2CPins->I2C_Config.I2C_SCLSpeed = I2C_SCL_Speed_SM ;

  	//I2C_Init( &I2CPins);


  }
  void GPIO_Button()
  {
	  GPIO_Handler_t  GPIOBtn;
	  	GPIOBtn.pGPIO = GPIOC;
	  	GPIOBtn.pGPIO_PinConfg.GPIO_Pin_number = Pin_No_13;
	  	GPIOBtn.pGPIO_PinConfg.GPIO_mode =GPIO_MODE_IN;
	  	GPIOBtn.pGPIO_PinConfg.GPIO_speed =GPIO_SPEED_MEDIUM;
	   //GPIOBtn.pGPIO_PinConfg.GPIO_outputtype=GPIO_OP_TYPE_OD;
	  	GPIOBtn.pGPIO_PinConfg.GPIO_Pullup_pulldown =GPIO_PIN_PU;
	  //	GPIO_PeriClockControl(GPIOA, ENABLE);
	  	GPIO_InIt(&GPIOBtn);
  }


int main(void)
{
	I2C_Handle_t I2C1Handle;
	uint8_t SlaveAddr=0x68;
	char data[32];
	uint8_t Len;

	GPIO_Button();

	I2C1_GPIO_InIt();

	I2C1_InIt(&I2C1Handle);
	//Enable the peripheral clock

	I2C_Init(& I2C1Handle);


	//BUTTON
	//GPIO_Button();



	 	while(1)
	 	{
	 		 while(GPIO_ReadFromInputPin(GPIOC, Pin_No_13));

	 		 //Send data
	 	Len = I2C_MasterReadLength(&I2C1Handle, SlaveAddr);
	 	I2C_MasterReceiveData(&I2C1Handle, data, SlaveAddr,Len);


	 	}

	return 0;

}
