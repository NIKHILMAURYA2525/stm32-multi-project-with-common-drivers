/*
 * stm32f401re_i2c_driver.h
 *
 *  Created on: Jun 8, 2025
 *      Author: ayush
 */

#ifndef INC_STM32F401RE_I2C_DRIVER_H_
#define INC_STM32F401RE_I2C_DRIVER_H_
#include "stm32f401.h"

typedef struct
{
	uint32_t I2C_SCLSpeed;       //@I2C_SCLSpeed
	uint8_t I2C_DeviceAdress;
	uint8_t I2C_ACKControl;     //@I2C_ACKControl
	uint16_t I2C_FMDutyCycle;   // @I2C_FMDutyCycle
}I2C_Config_t;


typedef struct
{
	I2C_RegDef_t *pI2Cx;
	I2C_Config_t I2C_Config;
}I2C_Handle_t;


/*
 * @I2C_SCLSpeed
 */
#define I2C_SCL_Speed_SM    100000
#define I2C_SCL_Speed_FM2K  200000
#define I2C_SCL_Speed_FM4K  400000
/*
 * @I2C_ACKControl
 */
#define I2C_ACK_ENABLE   1
#define I2C_ACK_DISBLE   0

/*
 * @I2C_FMDutyCycle
 */
#define I2C_FM_Duty_2      0
#define I2C_FM_Duty_16_9   1
/******************************************************************************************
  *								APIs supported by this driver
  *		 For more information about the APIs check the function definitions
  ******************************************************************************************/

 /*
  * Peripherial clock setup
  */
 void I2C_periClockControl(I2C_RegDef_t  *pI2CHandle,uint8_t EnorDi);

  /*
   * INIT AND DEINT
   */
 void I2C_Init(I2C_Handle_t* I2CHandle);
 void I2C_Deit(I2C_Handle_t* I2CPIx);


  void I2C_IRQConfig(uint8_t IRQNumber,uint8_t IRQPriority,uint8_t EnDi);
  void I2C_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority);
  //I2C Peripheral EnableOrDisable
  void I2C_peripheralControl(I2C_RegDef_t *pSPIx,uint8_t EnorDi);
  //i2cReceive Data
    void I2C_MasterReceiveData(I2C_Handle_t*  pI2CHandle,uint8_t *Buffer,uint8_t SlaveAddr,uint32_t Len);
    uint8_t I2C_MasterReadLength(I2C_Handle_t*  pI2CHandle,uint8_t SlaveAddr);
    void I2C_MasterReceive(I2C_Handle_t*  pI2CHandle,uint8_t SlaveAddr);
  //i2cSend Data
  void I2C_MasterSendData(I2C_Handle_t*  pI2CHandle,uint8_t *Buffer,uint8_t SlaveAddr,uint32_t Len);

  void I2C_ManageAcking( I2C_RegDef_t *I2cx,uint8_t EnorDi);

#endif /* INC_STM32F401RE_I2C_DRIVER_H_ */
