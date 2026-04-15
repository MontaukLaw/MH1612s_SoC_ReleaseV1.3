/************************ (C) COPYRIGHT Megahuntmicro *************************
 * File Name            : gpio.h
 * Author               : Megahuntmicro
 * Version              : V1.0.0
 * Date                 : 08/31/2016
 * Description          : GPIO wrapper.
 *****************************************************************************/
 
#ifndef __GPIO_H__
#define __GPIO_H__
 
 
#ifdef __cplusplus
extern "C" {
#endif

/* Include ------------------------------------------------------------------*/
#include "mhscpu.h"	

#define	NFC_PD_GPIOX          GPIOC
#define	NFC_PD_GPIO_PIN       GPIO_Pin_12
#define	NFC_INT_GPIOX         GPIOC
#define	NFC_INT_GPIO_PIN      GPIO_Pin_11
#define EXIT_LINE_NUM         (((uint32_t)NFC_INT_GPIOX-(uint32_t)GPIOA)/sizeof(GPIO_TypeDef))
#define intc_irq_handler      EXTI2_IRQHandler
#define EXIT_IRQ_NUM          EXTI2_IRQn          
#define NFC_SPI_CS_GPIOx      GPIOD
#define NFC_SPI_CS_PIN      	GPIO_Pin_9
#define NFC_SPI_CLK_GPIOx     GPIOD
#define NFC_SPI_CLK_PIN       GPIO_Pin_8
#define NFC_SPI_MISO_GPIOx    GPIOD
#define NFC_SPI_MISO_PIN      GPIO_Pin_11
#define NFC_SPI_MOSI_GPIOx    GPIOD
#define NFC_SPI_MOSI_PIN      GPIO_Pin_10
#define NFC_SPI_CONTROLER     SPIM1

#define LED_RED                 GPIO_Pin_6
#define LED_RED_GPIOx           GPIOB
#define LED_WHITE               GPIO_Pin_10
#define LED_WHITE_GPIOx         GPIOC
#define LED_BLUE                GPIO_Pin_9
#define LED_BLUE_GPIOx          GPIOC
/* Exported types -----------------------------------------------------------*/
/* Exported constants -------------------------------------------------------*/	
/* Exported macro -----------------------------------------------------------*/   
/* Exported variables -------------------------------------------------------*/	  
/* Exported functions -------------------------------------------------------*/	
void gpio_config(void);

void set_pcd_power(uint8_t status);
void led_succ_on(void);
void led_succ_off(void);
void led_fail_on(void);
void led_fail_off(void);
#ifdef __cplusplus
}
#endif	 

#endif	/* __GPIO_H__ */


/********************** (C) COPYRIGHT 2014 Megahuntmicro ********************/
