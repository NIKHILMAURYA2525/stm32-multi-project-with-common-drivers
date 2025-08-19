/*
 * stm32f401.h
 *
 *  Created on: Mar 6, 2025
 *      Author: ayush
 */

#ifndef INC_STM32F401_H_
#define INC_STM32F401_H_


#include<stdint.h>
#define __v   volatile
/**************************system related macros*****************************************/
/*
 * ARM CORTEX M4 processor side  NVIC RELATED MACROS
 */

#define NVIC_ISER0       ((__v  uint8_t*) 0xE000E100)//ISRO -INTERRUPT SET RESET ENABLE REGISTER
#define NVIC_ISER1       ((__v  uint8_t*) 0xE000E104)
#define NVIC_ISER2       ((__v  uint8_t*) 0xE000E108)
#define NVIC_ISER3       (__v  (uint8_t*) 0xE000E10c)
#define NVIC_ICER0       ((__v  uint8_t*) 0XE000E180)
#define NVIC_ICER1       ((__v  uint8_t*) 0XE000E184)
#define NVIC_ICER2       ((__v  uint8_t*) 0XE000E188)
#define NVIC_ICER3       ((__v  uint8_t*) 0XE000E18c)
/*
 * SET THE MICROS OF INTERRUPT MACROS
 */
#define NVIC_IRQ_PR0   0
#define NVIC_IRQ_PR1   1
#define NVIC_IRQ_PR2   2
#define NVIC_IRQ_PR3   3
#define NVIC_IRQ_PR4   4
#define NVIC_IRQ_PR5   5
#define NVIC_IRQ_PR6   6
#define NVIC_IRQ_PR7   7
#define NVIC_IRQ_PR8   8
#define NVIC_IRQ_PR9   9
#define NVIC_IRQ_PR10  10
#define NVIC_IRQ_PR11  11
#define NVIC_IRQ_PR12  12
#define NVIC_IRQ_PR13  13
#define NVIC_IRQ_PR14  14
#define NVIC_IRQ_PR15  15


//SET  THE ADDRESS OF PRIORITY NVIC
#define NVIC_PR_BASE_ADDR    ((__v  uint8_t*) 0xE000E400)
#define NO_PR_BITS            4
/*
 * base address of sram and flash memory
 */
#define FLASH_BASEADDR        0x08000000U
#define SRAM1_BASEADDR        0x02000000U
#define ROM                   0x1FFF0000U
#define SREM2_BASEADDR        0x0201c000U
#define SRAM                  SRAM1_BASEADDR

/*
 * DEFINING THE PHERIPHERAL BUSES
 */
#define PERIPH_BASE          0x40000000U
#define APB1PERIPH_BASE      PERIPH_BASE
#define APB2PERIPH_BASE      0x40010000U
#define AHB1PERIPH_BASE      0x40020000U
#define AHB2PERIPH_BASE      0x50000000U

/*
 * DEFINING THE BASE ADDRESS OF PERIPHERAL HANGING ON AHB1BUS
 */
#define GPIOA_BASEADDR        ( AHB1PERIPH_BASE +0x000)
#define GPIOB_BASEADDR        ( AHB1PERIPH_BASE +0x400)
#define GPIOC_BASEADDR        ( AHB1PERIPH_BASE +0x800)
#define GPIOD_BASEADDR        ( AHB1PERIPH_BASE +0xc00)
#define GPIOE_BASEADDR        ( AHB1PERIPH_BASE +0x1000)
#define GPIOF_BASEADDR        ( AHB1PERIPH_BASE +0x1400)
#define GPIOG_BASEADDR        ( AHB1PERIPH_BASE +0x1800)
#define GPIOH_BASEADDR        ( AHB1PERIPH_BASE +0x1c00)
#define GPIOI_BASEADDR        ( AHB1PERIPH_BASE +0x2000)
#define RCC_BASEADDR          ( AHB1PERIPH_BASE +0x3800)
/*
 * DEFINING THE BASE ADDRESS OF PERIPHERAL HANGING ON APB1BUS
 */
#define I2C1_BASEADDR       (APB1PERIPH_BASE+0X5400)
#define I2C2_BASEADDR       (APB1PERIPH_BASE+0X5800)
#define I2C3_BASEADDR       (APB1PERIPH_BASE+0X5C00)
#define SPI2_BASEADDR       (APB1PERIPH_BASE+0X3800)
#define SPI3_BASEADDR       (APB1PERIPH_BASE+0X3C00)
#define USART2_BASEADDR     (APB1PERIPH_BASE+0X4400)
#define USART3_BASEADDR     (APB1PERIPH_BASE+0X4800)
#define USART4_BASEADDR     (APB1PERIPH_BASE+0X4C00)
#define USART5_BASEADDR     (APB1PERIPH_BASE+0X5000)

/*
 * DEFINING THE BASE ADDRESS OF PERIPHERAL HANGING ON APB2BUS
 */
#define SYSCFG_BASEADDR    (APB2PERIPH_BASE+0X3800)
#define EXTI_BASEADDR     (APB2PERIPH_BASE+0X3C00)
#define SPI1_BASEADDR     (APB2PERIPH_BASE+0X3000)
#define SPI4_BASEADDR     (APB2PERIPH_BASE+0X3400)
#define USART1_BASEADDR     (APB2PERIPH_BASE+0X1000)
#define USART6_BASEADDR   (APB2PERIPH_BASE+0X1400)
/*
 * DEFINING  ADDRESS OF  PHERIPHERAL REGISTER OF SPI1
 */
#define SPI_CR1        (APB2PERIPH_BASE+0X3000)
#define SPI_SR          APB2PERIPH_BASE+0X3008
#define SPI_DR          (APB2PERIPH_BASE+0X300C)
#define SPI_CRCPR       (APB2PERIPH_BASE+0X3010)
#define SPI_RXCRCR      (APB2PERIPH_BASE+0X3014)
#define SPI_TXCRCR      (APB2PERIPH_BASE+0X3018)
#define SPI_12SCFGR     (APB2PERIPH_BASE+0X301C)
#define SPI_12SPR        (APB2PERIPH_BASE+0X3020)
/*
 *  CREATING STRUCTURE OF GPIO_X REGISTER
 */
typedef struct       //
{
__v uint32_t  MODER;     //GPIO port mode register (GPIOx_MODER)
__v uint32_t OTYPER;     //GPIO port output type register (GPIOx_OTYPER)
__v uint32_t OSPEEDR;    //GPIO port output speed register (GPIOx_OSPEEDR)
__v uint32_t PUPDR;      //GPIO port pull-up/pull-down register (GPIOx_PUPDR)
__v uint32_t IDR;        //GPIO port input data register (GPIOx_IDR
__v uint32_t ODR;        //GPIO port output data register (GPIOx_ODR)
__v uint32_t BSRR;       //GPIO port bit set/reset register (GPIOx_BSRR)
__v uint32_t LCKR;       //GPIO port configuration lock register (GPIOx_LCKR)
__v uint32_t AFR[2];       //GPIO alternate function low and higher register (GPIOx_AFRL)

}GPIO_RegDef_t;

//   GPIO_RegDef_t *pgpioa =(GPIO_RegDef_t *)GPIOA_BASEADDR;


/*
 *  CREATING STRUCT OF EXTI REGISTER
 */
typedef struct       //
{
__v uint32_t  IMR;     //EXTI IMR register
__v uint32_t EMR;     //EXTI EMR register
__v uint32_t RTSR;    //EXTI RTSR register
__v uint32_t FTSR;      //EXTI FTSR register
__v uint32_t SWIER;        //EXTI SWIER register
__v uint32_t PR;        //EXTI PR register

}EXTI_RegDef_t;

#define EXTI      ((EXTI_RegDef_t*)EXTI_BASEADDR)



/*
 *  CREATING STRUCT OF SYSCFG REGISTER
 */
typedef struct       //
{
__v uint32_t  MEMRMP;
__v uint32_t PMC;
__v uint32_t EXTICR[4];
__v uint32_t CMPCR;

}SYSCFG_RegDef_t;

#define  SYSCFG            ((SYSCFG_RegDef_t*)SYSCFG_BASEADDR)


/*
 * CREATING STRUCT OF RCC REGISTER
 */
 typedef struct
 {
	 __v uint32_t  CR;
	 __v uint32_t  PLLCFGR;
	 __v uint32_t  CFGR;
	 __v uint32_t  CIR;
	 __v uint32_t  AHB1RSTR;
	 __v uint32_t  AHB2RSTR;
	  uint32_t  Reserved1[2];
	 __v uint32_t  APB1RST;
	 __v uint32_t  APB2RSTR;
	  uint32_t  Reserved2[2];
	 __v uint32_t  AHB1ENR;
	 __v uint32_t  AHB2ENR;
	  uint32_t  Reserved3[2];
	 __v uint32_t APB1ENR;
	 __v uint32_t APB2ENR;
	  uint32_t Reserved4[2];
	 __v uint32_t AHB1LPENR;
	 __v uint32_t AHB2LPENR;
	 __v uint32_t APB1LPENR;
	 __v uint32_t APB2LPENR;
	  uint32_t Reserved5[2];
	 __v uint32_t BDCR;
	 __v uint32_t CS;
	  uint32_t Reserved6[2];
	 __v uint32_t SSCGR;
	 __v uint32_t PLLI2SCFGR;
	 __v uint32_t DCKCFGR;

}RCC_RegDef_t;

 // RCC_RegDef_t* pGPIO = (RCC_RegDef_t *) (AHB1PERIPH_BASE +(0X3800U));
/*
 * I2C Register defination
 */
typedef struct
{
	__v uint32_t   I2C_CR1;
	__v uint32_t   I2C_CR2;
	__v uint32_t   I2C_OAR1;
	__v uint32_t   I2C_OAR2;
	__v uint32_t   I2C_DR;
	__v uint32_t   I2C_SR1;
	__v uint32_t   I2C_SR2;
	__v uint32_t   I2C_CCR;
	__v uint32_t   I2C_TRISE;
	__v uint32_t   I2C_FLTR;

}I2C_RegDef_t;


#define RCC   ((RCC_RegDef_t *)RCC_BASEADDR)


/*
 * pheripheral typcasted value of GPIOx register
 */

#define GPIOA     ((GPIO_RegDef_t *)GPIOA_BASEADDR)
#define GPIOB     ((GPIO_RegDef_t *)GPIOB_BASEADDR)
#define GPIOC     ((GPIO_RegDef_t *)GPIOC_BASEADDR)
#define GPIOD     ((GPIO_RegDef_t *)GPIOD_BASEADDR)
#define GPIOE     ((GPIO_RegDef_t *)GPIOE_BASEADDR)
#define GPIOF     ((GPIO_RegDef_t *)GPIOF_BASEADDR)
#define GPIOG     ((GPIO_RegDef_t *)GPIOG_BASEADDR)
#define GPIOH     ((GPIO_RegDef_t *)GPIOH_BASEADDR)
#define GPIOI     ((GPIO_RegDef_t *)GPIOI_BASEADDR)




 /*
  * CLOCK ENABLE MACROS FOR I2Cx
  */
#define I2C1_CLK_EN()      RCC->APB1ENR |=(1<<21)
#define I2C2_CLK_EN()      RCC->APB1ENR |=(1<<22)
#define I2C3_CLK_EN()      RCC->APB1ENR |=(1<<23)


 /*
  * CLOCK ENABLE MACROS FOR GPIOx
  */
#define GPIOA_CLK_EN() (RCC->AHB1ENR |= (1 << 0))
#define GPIOB_CLK_EN() (RCC->AHB1ENR |= (1 << 1))
#define GPIOC_CLK_EN() (RCC->AHB1ENR |= (1 << 2))
#define GPIOD_CLK_EN() (RCC->AHB1ENR |= (1 << 3))
#define GPIOE_CLK_EN() (RCC->AHB1ENR |= (1 << 4))
#define GPIOF_CLK_EN() (RCC->AHB1ENR &= ~(1 << 5))
#define GPIOG_CLK_EN() (RCC->AHB1ENR &= ~(1 << 6))
#define GPIOH_CLK_EN() (RCC->AHB1ENR |= (1 << 7))
#define GPIOI_CLK_EN() (RCC->AHB1ENR &= ~(1 << 8))

 /*
  * CLOCK ENABLE MACROS FOR SPIx
  */
#define SPI1_CLK_EN()      RCC->APB2ENR |=(1<<12)
#define SPI2_CLK_EN()      RCC->APB1ENR |=(1<<14)
#define SPI3_CLK_EN()      RCC->APB1ENR |=(1<<15)
#define SPI4_CLK_EN()      RCC->APB2ENR |=(1 << 16)

 /*
  * CLOCK ENABLE MACROS FOR USARTx
  */
#define USART2_CLK_EN()      RCC->APB1ENR |=(1<<17)
#define USART1_CLK_EN()      RCC->APB2ENR |=(1<<4)
#define USART3_CLK_EN()      RCC->APB5ENR |=(1<<5)



 /*
  * CLOCK ENABLE MACROS FOR SYSCFG
  */
#define SYSCFG_CLK_EN()      RCC->APB2ENR |=(1<<14)


#define GPIO_BASEADDR_TO_CODE(x)         ((x==GPIOA)?0:\
		                                 (x==GPIOB)?1:\
		                                 (x==GPIOC)?2:\
                                         (x==GPIOD)?3:\
                                         (x==GPIOE)?4:\
                                         (x==GPIOH)?7:0)


/*
 * set the priority value of EXTI in IRQ
 */
#define IRQ_NO_EXTI0       6
#define IRQ_NO_EXTI1       7
#define IRQ_NO_EXTI2       8
#define IRQ_NO_EXTI3       9
#define IRQ_NO_EXTI4       10
#define IRQ_NO_EXTI9_5     23
#define IRQ_NO_EXTI15_10   40


 /*
  * CLOCK DISABLE MACROS FOR I2Cx
  */
#define I2C1_CLK_DI()      RCC->APB1ENR &=~(1<<21)
#define I2C2_CLK_DI()      RCC->APB1ENR &=~(1<<22)
#define I2C3_CLK_DI()      RCC->APB1ENR &=~(1<<23)

 /*
  * CLOCK DISABLE MACROS FOR SPIx
  */
#define SPI1_CLK_DI()      RCC->APB2ENR &=~(1<<12)
#define SPI2_CLK_DI()      RCC->APB1ENR &=~(1<<14)
#define SPI3_CLK_DI()      RCC->APB1ENR &=~(1<<15)
#define SPI4_CLK_DI()      RCC->APB2ENR &=~(1<<16)

 /*
  * CLOCK DISABLE MACROS FOR USARTx
  */
#define USART2_CLK_DI()      RCC->APB1ENR &=~(1<<17)
#define USART1_CLK_DI()      RCC->APB2ENR &=~(1<<4)
#define USART3_CLK_DI()      RCC->APB5ENR &=~(1<<5)



 /*
  * CLOCK DISABLE MACROS FOR SYSCFG
  */
#define SYSCFG_CLK_DI()      RCC->APB2ENR &=~(1<<14)
 /*
  * clock disable macro for GPIO
  */

#define GPIOA_CLK_DI()   RCC->AHB1ENR &= ~(1<<0)
#define GPIOB_CLK_DI()   RCC->AHB1ENR &= ~(1<<1)
#define GPIOC_CLK_DI()   RCC->AHB1ENR &= ~(1<<2)
#define GPIOD_CLK_DI()   RCC->AHB1ENR &= ~(1<<3)
#define GPIOE_CLK_DI()   RCC->AHB1ENR &= ~(1<<4)
#define GPIOF_CLK_DI()   RCC->AHB1ENR &= ~(1<<5)
#define GPIOG_CLK_DI()   RCC->AHB1ENR &= ~(1<<6)
#define GPIOH_CLK_DI()   RCC->AHB1ENR &= ~(1<<7)
#define GPIOI_CLK_DI()   RCC->AHB1ENR &= ~(1<<8)



//some other macro
#define ENABLE          1
#define DISABLE         0
#define SET             ENABLE
#define RESET           DISABLE
#define GPIO_PIN_SET    SET
#define GPIO_PIN_RESET   RESET
#define FLAG_RESET      RESET
#define FLAG_SET         SET
 //RESET MACROS FOR GPIO
#define GPIOA_REG_RESET()     do{ RCC->APB1ENR |=(1<<0);    RCC->APB1ENR &=~(1<<0);  }while(0)
#define GPIOB_REG_RESET()     do{ RCC->APB1ENR |=(1<<1);    RCC->APB1ENR &=~(1<<1);  }while(0)
#define GPIOC_REG_RESET()     do{ RCC->APB1ENR |=(1<<2);    RCC->APB1ENR &=~(1<<2);  }while(0)
#define GPIOD_REG_RESET()     do{ RCC->APB1ENR |=(1<<3);    RCC->APB1ENR &=~(1<<3);  }while(0)
#define GPIOE_REG_RESET()     do{ RCC->APB1ENR |=(1<<5);    RCC->APB1ENR &=~(1<<5);  }while(0)
#define GPIOH_REG_RESET()     do{ RCC->APB1ENR |=(1<<8);    RCC->APB1ENR &=~(1<<8);  }while(0)


//SPI SPECIFIC DRIVE


//PERIPHERAL DEFINATION OF SPI
#define SPI1   (SPI_RegDef_t*)SPI1_BASEADDR
#define SPI2   (SPI_RegDef_t*)SPI2_BASEADDR
#define SPI3   (SPI_RegDef_t*)SPI3_BASEADDR
#define SPI4   (SPI_RegDef_t*)SPI4_BASEADDR


//Peripheral definationof I2C

#define I2C1   (I2C_RegDef_t*)I2C1_BASEADDR
#define I2C2   (I2C_RegDef_t*)I2C2_BASEADDR
#define I2C3   (I2C_RegDef_t*)I2C3_BASEADDR


//Macros of bit position of spi register CR1

#define  SPI_CR1_CPHA          0
#define  SPI_CR1_CPol          1
#define  SPI_CR1_MSTR          2
#define  SPI_CR1_BR            3
#define  SPI_CR1_SPE           6
#define  SPI_CR1_LSBFIRST      7
#define  SPI_CR1_SSI           8
#define  SPI_CR1_SSM           9
#define  SPI_CR1_RXONLY        10
#define  SPI_CR1_DFF           11
#define  SPI_CR1_CRCNEXT       12
#define  SPI_CR1_CRCEN         13
#define  SPI_CR1_BIDIOE        14
#define  SPI_CR1_BIDIMODE      15
//Macros of bit position of spi register CR2

#define SPI_CR2_RXDMAEN       0
#define SPI_CR2_TXDMAEN       1
#define SPI_CR2_SSOE          2
#define SPI_CR2_Res           3
#define SPI_CR2_FRF           4
#define SPI_CR2_ERRIE         5
#define SPI_CR2_RXNEIE        6
#define SPI_CR2_TXEIE         7

 //Macros of bit position of spi register SR

#define SPI_RXNE_FLAG       0
#define SPI_TXE_FLAG        1
#define SPI_CHSIDE_FLAG     2
#define SPI_UDR_FLAG        3
#define SPI_CRCERR_FLAG     4
#define SPI_MODF_FLAG       5
#define SPI_OVR_FLAG        6
#define SPI_BSY_FLAG        7
#define SPI_FRE_FLAG        8
/*
 * Bit position defination of I2C_CR1
 */
#define I2C_CR1_PE           0
#define I2C_CR1_NOSTRETCH    7
#define I2C_CR1_START        8
#define I2C_CR1_STOP         9
#define I2C_CR1_ACK          10
#define I2C_CR1_SWRST        15
/*
 * Bit position defination of I2C_CR2
 */
#define I2C_CR2_ITERREN       8
#define I2C_CR2_ITEVTEN       9
#define I2C_CR2_ITBUFEN      10
#define I2C_CR2_DMAEN        11
#define I2C_CR2_LAST         12
/*
 * Bit position defination of I2C_SR1
 */
#define I2C_SR1_SB        0
#define I2C_SR1_ADDR      1
#define I2C_SR1_BTF       2
#define I2C_SR1_ADD10     3
#define I2C_SR1_STOPF     4
#define I2C_SR1_RxNE      6
#define I2C_SR1_TxE       7
#define I2C_SR1_BERR      8
#define I2C_SR1_ARLO      9
#define I2C_SR1_AF       10
#define I2C_SR1_OVR      11
#define I2C_SR1_PECERR   12
#define I2C_SR1_TIMEOUT  14
#define I2C_SR1_SMBALERT 15
/*
 * Bit position defination of I2C_SR2
 */
#define I2C_SR2_MSL             0
#define I2C_SR2_BUSY            1
#define I2C_SR2_TRA             2
#define I2C_SR2_GENCALL         4
#define I2C_SR2_SMBDEFAULT      5
#define I2C_SR2_SMBHOST         6
#define I2C_SR2_DULF            7
/*
 * Bit position defination of I2C_SR2
 */
#define I2C_CCR_DUTY   14
#define I2C_CCR_FS     15
/*
 * I2C Flag Register
 */
#define I2C_FLAG_SB       0
#define I2C_FLAG_ADDR     1
#define I2C_FLAG_BTF      2
#define I2C_FLAG_ADD10    3
#define I2C_FLAG_STOPF    4
#define I2C_FLAG_RXNE     6
#define I2C_FLAG_TXE      7
#define I2C_FLAG_BERR     8
#define I2C_FLAG_ARLO     9
#define I2C_FLAG_AF       10









#include "stm32f401re_gpio_driver.h"
#include "stm32f401re_SPI_driver.h"
#include "stm32f401re_i2c_driver.h"


#endif /* INC_STM32F401_H_ */
