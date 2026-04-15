/* Include ------------------------------------------------------------------*/
#include "mhscpu.h"
#include "gpio.h"
#include "spi.h"
#include "mhscpu_exti.h"

void gpio_config(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
    
    /// NRSTPD
	GPIO_InitStruct.GPIO_Pin = NFC_PD_GPIO_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Remap = GPIO_Remap_1;
	GPIO_Init(NFC_PD_GPIOX, &GPIO_InitStruct);

    /// NFC INT
	GPIO_InitStruct.GPIO_Pin = NFC_INT_GPIO_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStruct.GPIO_Remap = GPIO_Remap_1;
	GPIO_Init(NFC_INT_GPIOX, &GPIO_InitStruct);
  EXTI_LineConfig(EXIT_LINE_NUM, NFC_INT_GPIO_PIN, EXTI_Trigger_Rising);   
    ///LED
	GPIO_InitStruct.GPIO_Pin = LED_WHITE;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Remap = GPIO_Remap_1;
	GPIO_Init(LED_WHITE_GPIOx, &GPIO_InitStruct);
  GPIO_ResetBits(LED_WHITE_GPIOx, LED_WHITE);

	GPIO_InitStruct.GPIO_Pin = LED_RED;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Remap = GPIO_Remap_1;
	GPIO_Init(LED_RED_GPIOx, &GPIO_InitStruct);
  GPIO_ResetBits(LED_RED_GPIOx, LED_RED);
    
	GPIO_InitStruct.GPIO_Pin = LED_BLUE;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Remap = GPIO_Remap_1;
	GPIO_Init(LED_WHITE_GPIOx, &GPIO_InitStruct);
  GPIO_ResetBits(LED_BLUE_GPIOx, LED_BLUE);    
  
  //rfclk
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Remap = GPIO_Remap_1;
	GPIO_Init(GPIOB, &GPIO_InitStruct);
  GPIO_SetBits(GPIOB, GPIO_Pin_1);      
     
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_5;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStruct.GPIO_Remap = GPIO_Remap_1;
	GPIO_Init(GPIOB, &GPIO_InitStruct);     
}

void led_succ_on(void)
{
  GPIO_SetBits(LED_BLUE_GPIOx, LED_BLUE);
}

void led_succ_off(void)
{
  GPIO_ResetBits(LED_BLUE_GPIOx, LED_BLUE);
}

void led_fail_on(void)
{
  GPIO_SetBits(LED_RED_GPIOx, LED_RED);
}

void led_fail_off(void)
{
  GPIO_ResetBits(LED_RED_GPIOx, LED_RED);
}

void set_pcd_power(uint8_t status)
{
  if (status)
  {
    GPIO_SetBits(NFC_PD_GPIOX, NFC_PD_GPIO_PIN);
  }
  else
  {
    GPIO_ResetBits(NFC_PD_GPIOX, NFC_PD_GPIO_PIN); 
  }
}
