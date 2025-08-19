/*
 * stm32f401re_i2c_driver.c
 *
 *  Created on: Jun 8, 2025
 *      Author: ayush
 */
#include "stm32f401re_i2c_driver.h"
uint32_t AHB_PreScalar[8]={2,4,8,16,64,128,256,512};
uint32_t APB1_PreScalar[4]={2,4,8,16};


/*
 * Peripheral clock enable
 */
void I2C_periClockControl(I2C_RegDef_t *pI2Cx,uint8_t EnorDi)
{
	if(EnorDi==ENABLE)
	     {
			  if(pI2Cx==I2C1)
			  {
				  I2C1_CLK_EN();
			  }
			  else if(pI2Cx==I2C2)
			 	  {
				  I2C2_CLK_EN();
			 	  }
			  else  if(pI2Cx==I2C3)
			 	  {
				 I2C3_CLK_EN();
			 	  }


	      }
			  else
			  {
				  if(pI2Cx==I2C1)
				  		  {
					        I2C1_CLK_DI();
				  		  }
				  		  else if(pI2Cx==I2C2)
				  		 	  {
				  			I2C2_CLK_DI();
				  		 	  }
				  		  else  if(pI2Cx==I2C3)
				  		 	  {
				  			I2C3_CLK_DI();
				  		 	  }

			  	}
}
uint32_t RCC_GetPLLOutputClock();

/*
 * Get pclvalue
 */

static uint32_t Rcc_GetPCLK1Value(void)
{
    uint32_t systemclk = 0, pclk1;
    uint8_t clksrc, temp, temp2;
    uint16_t AHB_PreScalar[8]  = {2, 4, 8, 16, 64, 128, 256, 512};
    uint16_t APB1_PreScalar[4] = {2, 4, 8, 16};

    // 1. Get system clock source
    clksrc = (RCC->CFGR >> 2) & 0x3;

    if (clksrc == 0)
    {
        systemclk = 16000000; // HSI
    }
    else if (clksrc == 1)
    {
        systemclk = 8000000;  // HSE
    }
    /*else if (clksrc == 2)
    {
        systemclk = RCC_GetPLLOutputClock(); // PLL - user-defined function
    }
   */

    // 2. Get AHB prescaler
    temp = (RCC->CFGR >> 4) & 0xF;
    uint32_t ahb_prescaler = (temp < 8) ? 1 : AHB_PreScalar[temp - 8];

    // 3. Get APB1 prescaler
    temp2 = (RCC->CFGR >> 10) & 0x7;
    uint32_t apb1_prescaler = (temp2 < 4) ? 1 : APB1_PreScalar[temp2 - 4];

    // 4. Calculate PCLK1
    pclk1 = (systemclk / ahb_prescaler) / apb1_prescaler;

    return pclk1;
}



/*
 * InIt
 */

void I2C_Init(I2C_Handle_t* pI2CHandle)
{
    uint32_t temp_reg = 0;

    // 1. Enable peripheral clock
    I2C_periClockControl(pI2CHandle->pI2Cx, ENABLE);

    // 2. Configure ACK control (bit 10 in CR1)
    pI2CHandle->pI2Cx->I2C_CR1 |= pI2CHandle->I2C_Config.I2C_ACKControl << 10;

    // 3. Configure frequency in CR2 (in MHz)
    temp_reg = (Rcc_GetPCLK1Value() / 1000000) & 0x3F;
    pI2CHandle->pI2Cx->I2C_CR2 = temp_reg;

    // 4. Configure device own address in OAR1
    temp_reg = 0;
    temp_reg |= (1 << 14); // Bit 14 must be kept at 1
    pI2CHandle->pI2Cx->I2C_OAR1 = temp_reg;
    temp_reg=0;
    temp_reg |= pI2CHandle->I2C_Config.I2C_DeviceAdress << 1;

    pI2CHandle->pI2Cx->I2C_OAR1 = temp_reg;

    // 5. Configure CCR register
    temp_reg = 0;
    if (pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_Speed_SM)
    {
        // Standard mode
        temp_reg = (Rcc_GetPCLK1Value() / (2 * pI2CHandle->I2C_Config.I2C_SCLSpeed)) & 0xFFF;
    }
    else
    {
        // Fast mode
        temp_reg |= (1 << 15); // Set FM mode
        if (pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_FM_Duty_2)
        {
            temp_reg |= (Rcc_GetPCLK1Value() / (3 * pI2CHandle->I2C_Config.I2C_SCLSpeed)) & 0xFFF;
        }
        else if (pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_FM_Duty_16_9)
        {
            temp_reg |= (1 << 14); // Set DUTY bit for 16/9
            temp_reg |= (Rcc_GetPCLK1Value() / (25 * pI2CHandle->I2C_Config.I2C_SCLSpeed)) & 0xFFF;
        }
    }
    pI2CHandle->pI2Cx->I2C_CCR = temp_reg;

    // 6. Configure TRISE
    if (pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_Speed_SM)
    {
        pI2CHandle->pI2Cx->I2C_TRISE = (Rcc_GetPCLK1Value() / 1000000) + 1;
    }
    else
    {
        pI2CHandle->pI2Cx->I2C_TRISE = ((Rcc_GetPCLK1Value() * 300) / 1000000000) + 1;
    }

    // 7. Enable the I2C peripheral
    pI2CHandle->pI2Cx->I2C_CR1 |= (1 << 0); // PE bit
}

static uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2C, uint8_t I2C_FLAG) {
	uint32_t temp;
	temp=pI2C->I2C_SR1;
	//if((temp>>I2C_FLAG_BTF) & 0X1)  GenerateStopCond( pI2Cx);
    return ((temp >> I2C_FLAG)&0x1) ? 1 : 0; // Check if the flag is set
}
//Address Execution
static void I2C_ExecuteAddressPhaseRead(I2C_Handle_t*  pI2CHandle,uint8_t SlaveAddr)
{
	SlaveAddr=SlaveAddr<<1;
	SlaveAddr |= 1;
	pI2CHandle->pI2Cx->I2C_DR= SlaveAddr;

}
static void I2C_ExecuteAddressPhaseWrite(I2C_Handle_t*  pI2CHandle,uint8_t SlaveAddr)
{
	SlaveAddr=SlaveAddr<<1;
	SlaveAddr &= ~1;
	pI2CHandle->pI2Cx->I2C_DR= SlaveAddr;

}
//Clear ADDRESS bit
static void I2C_ClearADDRFlag(I2C_RegDef_t* pI2CX)
{
	uint32_t dummyRead=pI2CX->I2C_SR1;
	 dummyRead=pI2CX->I2C_SR2;
	(void)dummyRead;
}

static void  GenerateStopCond(I2C_RegDef_t*  pI2Cx)
{
	while(!I2C_GetFlagStatus(pI2Cx, I2C_FLAG_BTF));
	 pI2Cx->I2C_CR1 |=(1<<I2C_CR1_STOP);
}
/*
 * I2C_MasterSend API
 */
void I2C_MasterSendData(I2C_Handle_t*  pI2CHandle,uint8_t *Buffer,uint8_t SlaveAddr,uint32_t Len)
{
	//Set the START Bit
	pI2CHandle->pI2Cx->I2C_CR1|=(1<<8);
	//After set the SB EV5 occur and scl clock is pull to low during this time
	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_SB));
	 I2C_ExecuteAddressPhaseWrite(pI2CHandle,SlaveAddr);
	 //check the address bit
	 while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_ADDR));
	 I2C_ClearADDRFlag( pI2CHandle->pI2Cx);
	 while(Len !=0)
	 {
	 while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_TXE));
		 pI2CHandle->pI2Cx->I2C_DR = *Buffer;
		 Buffer++;
		 Len--;
	 }
	 GenerateStopCond(pI2CHandle->pI2Cx);


}


/*

 * I2C MasterReceive Data

 */
    //Master send a code to read length of data ready to send by slave
          uint8_t  I2C_MasterReadLength(I2C_Handle_t*  pI2CHandle,uint8_t SlaveAddr)

            {
        	  uint8_t Len=0;
            	//generate start bit
            	pI2CHandle->pI2Cx->I2C_CR1|=(1<<8);
            	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_SB));
            	//send the slave address
            	I2C_ExecuteAddressPhaseWrite(pI2CHandle, SlaveAddr);
            	//reset the address bit
            	//send a code 0x51 to find length of data ready to send by slave
            	pI2CHandle->pI2Cx->I2C_DR |=0x51;
            	//Wait till TXE data is set to 1
            	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_TXE));
            	//Regenrate start condition
            	pI2CHandle->pI2Cx->I2C_CR1|=(1<<8);
            	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_SB));

            	//Read a data
            	I2C_ExecuteAddressPhaseRead(pI2CHandle, SlaveAddr);
            	//set Nack to Receive Only 1 byte data
            	I2C_ManageAcking( pI2CHandle->pI2Cx,I2C_ACK_DISBLE);
            	//Wait to set RXNE flag
            	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_RXNE));
            	//calculate the length
            	Len=pI2CHandle->pI2Cx->I2C_DR;
            	//generate stop condition
            	 GenerateStopCond(pI2CHandle->pI2Cx);
            	 return Len;
            }

void I2C_MasterReceiveData(I2C_Handle_t*  pI2CHandle,uint8_t *Buffer,uint8_t SlaveAddr,uint32_t Len)
{
   //Generate the start condition by the master
	pI2CHandle->pI2Cx->I2C_CR1|=(1<<8);
	//Chek The start bit is set or not
		while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_SB));
		//Load the address of slave to the data register
		 I2C_ExecuteAddressPhaseWrite(pI2CHandle,SlaveAddr);
		 //wait until TXE set
		 while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_TXE));
     	//send a code 0x52 to Receive data ready to send by slave
     	pI2CHandle->pI2Cx->I2C_DR =0x52;
     	 while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_TXE));
     	 //Regenerate Start Bit
     	pI2CHandle->pI2Cx->I2C_CR1|=(1<<8);
    	//Chek The start bit is set or not
    	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_SB));
		//Load the address of slave to the data register
		 I2C_ExecuteAddressPhaseRead(pI2CHandle,SlaveAddr);
		 while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_TXE));
		 //start Data Reading
		 if(Len == 1)
		 {
			 //Disable Acking
			 I2C_ManageAcking( pI2CHandle->pI2Cx,I2C_ACK_DISBLE);

			 //Generate stop condition
			 GenerateStopCond(pI2CHandle->pI2Cx);

			 //Clear the address flag
			 I2C_ClearADDRFlag( pI2CHandle->pI2Cx);

			 //Wait until RXNE become 1
			 while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_RXNE));
			 //Read data into Buffer
			 *Buffer= pI2CHandle->pI2Cx->I2C_DR;
			 return;
		 }
		 if(Len>1)
		 {
			 //Clear the address flag
			I2C_ClearADDRFlag( pI2CHandle->pI2Cx);
			while(Len!=0)
			{
				//Check RXNE Flag
				 while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_RXNE));
				 if(Len==2)
				 {
					 //Disable Acking
					 I2C_ManageAcking( pI2CHandle->pI2Cx,I2C_ACK_DISBLE);
					 //Generate stop condition
					  GenerateStopCond(pI2CHandle->pI2Cx);


				 }
				 //load data in buffer
				 *Buffer = pI2CHandle->pI2Cx->I2C_DR;
				 Buffer++;
				 Len--;
			}
		 }
		 //Enable the Acknowledgment
		 I2C_ManageAcking( pI2CHandle->pI2Cx,ENABLE);

}




/*
 * I2C PeripheralControl
 */
void I2C_peripheralControl(I2C_RegDef_t *pI2Cx,uint8_t EnorDi)
{
	if(EnorDi==ENABLE)
	{
		pI2Cx->I2C_CR1 |=(1<<I2C_CR1_PE);
	}
	else
	{
		pI2Cx->I2C_CR1 &=~(1<<I2C_CR1_PE);
	}
}

/*
 * Interrupt handling
 */
	void I2C_IRQConfig(uint8_t IRQNumber,uint8_t IRQPriority,uint8_t EnDi)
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
	 * SET THE PRIORITY OF NVIC REGISTER
	 */
	void I2C_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority)
	{
	   uint8_t IPRNx =IRQNumber/4;
	   uint8_t IPCNx =IRQNumber%4;
	   uint8_t shift_vlaue =(8*IPCNx)+(8 - NO_PR_BITS);
	   *(NVIC_PR_BASE_ADDR+IPRNx*4) |=(IRQPriority<<shift_vlaue);
	}

	//Another Peripheral Function
	 void I2C_ManageAcking( I2C_RegDef_t *I2cx,uint8_t EnorDi)
	 {
		 if(EnorDi == I2C_ACK_ENABLE)
			 I2cx->I2C_CR1 |= 1 << I2C_CR1_ACK;
		 else
		 {
			 I2cx->I2C_CR1 &= ~(1 << I2C_CR1_ACK);
		 }

	 }




