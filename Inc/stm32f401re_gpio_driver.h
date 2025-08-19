/*
 * stm32f401re_gpio_driver.h
 *
 *  Created on: Mar 9, 2025
 *      Author: ayush
 */

#ifndef INC_STM32F401RE_GPIO_DRIVER_H_
#define INC_STM32F401RE_GPIO_DRIVER_H_
#include "stm32f401.h"

typedef struct
{
    uint8_t GPIO_mode;               /*<possible value from @GPIO_mode>*/
    uint8_t GPIO_speed;              /*<possible value from @GPIO_speed>*/
    uint8_t GPIO_Pullup_pulldown;    /*<possible value from @GPIO_Pullup_pulldown>*/
    uint8_t GPIO_outputtype;         /*<possible value from @GPIO_outputtype>*/
    uint8_t GPIO_Pin_number;         /*<possible value from @GPIO_Pin_Num>*/
    uint8_t GPIO_Port_Name;          /*<possible value from @GPIO_Port_Name>*/
    uint8_t GPIO_ALT_functMode;      /*<possible value from @GPIO_ALT_functMode>*/

}GPIO_PinConfg_t;

/*
 *  handle struct define for GIOPIN
 */
typedef struct
{
	GPIO_RegDef_t* pGPIO ;
	GPIO_PinConfg_t pGPIO_PinConfg;

	}GPIO_Handler_t;



	/* @GPIO_Pin_Num
	 * GPIO PIN NUMBER CONFG
	 */
#define  Pin_No_0     0
#define  Pin_No_1     1
#define  Pin_No_2     2
#define  Pin_No_3     3
#define Pin_No_4      4
#define  Pin_No_5     5
#define  Pin_No_6     6
#define  Pin_No_7     7
#define  Pin_No_8     8
#define  Pin_No_9     9
#define  Pin_No_10    10
#define  Pin_No_11    11
#define  Pin_No_12    12
#define  Pin_No_13    13
#define  Pin_No_14    14
#define  Pin_No_15    15


	/* @GPIO_mode
	 * GPIO pin possible modes
	 */
#define GPIO_MODE_IN         0
#define GPIO_MODE_OUT        1
#define GPIO_MODE_ALTFN      2
#define GPIO_MODE_ANALOG     3
#define GPIO_MODE_IT_FT      4
#define GPIO_MODE_IT_RT      5
#define GPIO_MODE_IT_RFT     6



	/*@GPIO_outputtype
	 * GPIO OUTPUT PIN
	 */
#define GPIO_OP_TYPE_PP   0//PUSH_PULL
#define GPIO_OP_TYPE_OD   1//OPEN DRAIN


	/*   @GPIO_seed
	 * GPIO PIN POSSIBLE OUTPUT SPEEDS
	 */
#define GPIO_SPEED_LOW       0
#define GPIO_SPEED_MEDIUM    1
#define GPIO_SPEED_FAST      2
#define GPIO_SPEED_HIGH      3
	/* @GPIO_Pullup_pulldown
	 * GPIO PIN PULL UP PULL DOWN CONFIGURATION MACROS
	 */
#define GPIO_NO_PUPD        0
#define GPIO_PIN_PU         1
#define GPIO_PIN_PD         2


/*
 * API Support by Driver
 * ---------------------
 * This driver provides a robust set of APIs to enable seamless interaction
 * between the operating system, user applications, and the hardware device.
 * The APIs abstract the complexity of hardware operations, ensuring:
 *
 * - Simplified access to hardware features for developers.
 * - Controlled and secure communication to prevent unauthorized access or errors.
 * - Consistent and standardized interfaces for cross-platform compatibility.
 * - Enhanced reusability for integration across multiple systems and applications.
 *
 * These APIs form the foundation for reliable and efficient hardware-software integration.
 */
	/*
	 * PeriClk control
	 */
	void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx,uint8_t ENORDI);
	void GPIO_InIt(GPIO_Handler_t* pGPIOHandler);
	void GPIO_DeInIt(GPIO_RegDef_t *pGPIOx);
	uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber);
	uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);
	void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber,uint8_t Value);
	void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx,uint16_t Value);
	void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber);
	void GPIO_IRQConfig(uint8_t IRQNumber,uint8_t IRQPriority,uint8_t EnDi);
	void GPIO_IRQPriorityConfig(uint8_t IRQNumber,uint8_t IRQPriority);
	void GPIO_IRQHandling(uint8_t PinNumber);


#endif /* INC_STM32F401RE_GPIO_DRIVER_H_ */
