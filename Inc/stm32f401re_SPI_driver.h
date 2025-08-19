/*
 * stm32f401re_SPI_driver.h
 *
 *  Created on: Apr 24, 2025
 *      Author: ayush
 */

#ifndef INC_STM32F401RE_SPI_DRIVER_H_
#define INC_STM32F401RE_SPI_DRIVER_H_
#include "stm32f401.h"
//Register defination of SPIx
 typedef struct
{
	 __v uint32_t   CR1;
	__v uint32_t   SR;
	__v uint32_t   DR;
	__v uint32_t   CRCPR;
	__v uint32_t   RXCRCR;
	__v uint32_t   TXCRCR;
	__v uint32_t   I2SCFGR;
	__v uint32_t   I2SPR;

}SPI_RegDef_t;

// spi configuration
typedef struct
{
	uint8_t SPI_DeviceMode; //defined in  @SPI_DeviceMode
	uint8_t SPI_BusConfig;  //defined in  @SPI_BusConfig
	uint8_t SPI_SCLKSpeed;  //defined in  @SPI_SCLKSpeed
	uint8_t SPI_DFF;        //defined in  @SPI_DFF
	uint8_t SPI_CPOL;       //defined in  @SPI_CPOL
	uint8_t SPI_CPHA;       //defined in  @SPI_CPHA
	uint8_t SPI_SSM;        //defined in  @SPI_SSM

}SPI_config_t;

//HANDLE STRUCTURE FOR SPIX PERIPHERIAL
 typedef struct
 {
	 SPI_RegDef_t  *pSPIx;
	 SPI_config_t  SPIconfig;

 } SPI_HANDLE_t;

 /*
  *  SPI_DeviceMode
  */
#define SPI_DEVICE_MODE_MASTER  1
#define SPI_DEVICE_MODE_SLAVE  0
 /*
  * @SPI_BusConfig
  */

#define SPI_BUS_CONFIG_FD                   0
#define SPI_BUS_CONFIG_HD                   1
#define SPI_BUS_CONFIG_SIMPLEX_TXONLY       2
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY       3


 /*
   * @SPI STATUS REGISTER
   */

#define SPI_SR_TX   1

 /*
  *  @SPI_SCLKSpeed
  */

#define SPI_SCLK_SPEED_DIV2    0
#define SPI_SCLK_SPEED_DIV4    1
#define SPI_SCLK_SPEED_DIV8    2
#define SPI_SCLK_SPEED_DIV16   3
#define SPI_SCLK_SPEED_DIV32   4
#define SPI_SCLK_SPEED_DIV64   5
#define SPI_SCLK_SPEED_DIV128  6
#define SPI_SCLK_SPEED_DIV256  7
 /*
   *  @SPI_DFF
   */
 #define SPI_DFF_8BITS     0
 #define SPI_DFF_16BITS    1
 /*
  *  @SPI_CPOL
  */
#define SPI_CPOL_HIGH  1
#define SPI_CPOL_LOW   0
 /*
   *  @SPI_CPHA
   */
#define SPI_CPHA_HIGH   1
#define SPI_CPHA_LOW    0
 /*
  * @SPI_SSM
  *
  */

#define SPI_SOFTWARE_ENABLE   1
#define SPI_SOFTWARE_DISABLE  0
 /*
  * Macros Related to flags
  */
#define SPI_TX_FLAG  1
#define SPE  6 //SPE BIT IN CR1 REGISTER


 /******************************************************************************************
  *								APIs supported by this driver
  *		 For more information about the APIs check the function definitions
  ******************************************************************************************/

 /*
  * Peripherial clock setup
  */
 void  SPI_periClockControl(SPI_RegDef_t *pSPIx,uint8_t EnorDi);
  /*
   * INIT AND DEINT
   */
 void SPI_Init(SPI_HANDLE_t *pSPIHandle);
 void SPI_Deit(SPI_HANDLE_t *pSPIx);
 /*
  * Data Send and Receive
  */
  void SPI_SendData(SPI_RegDef_t *PSPIx,uint8_t *pTxBuffer,uint32_t Len);
  void SPI_ReceiveData(SPI_RegDef_t *PSPIx,uint8_t *pRxBuffer,uint32_t Len);

 /*
  *
  */

  void SPI_IRQConfig(uint8_t IRQNumber,uint8_t IRQPriority,uint8_t EnDi);
  void SPI_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority);
  void SPI_IRQHandling(SPI_HANDLE_t *pHandle);
  //spIPeripheral EnableOrDisable
  void SPI_peripheralControl(SPI_RegDef_t *pSPIx,uint8_t EnDi);
  //SPI ENABLE SSI MODE
  void SPI_SSIControl(SPI_RegDef_t *pSPIx,uint8_t EnDi);
  //Enable SSOE pin
  void SPI_SPIOControl(SPI_RegDef_t *pSPIx,uint8_t EnDi);
#endif /* INC_STM32F401RE_SPI_DRIVER_H_ */
