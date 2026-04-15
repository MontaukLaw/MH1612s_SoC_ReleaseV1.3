#include <stdio.h>
#include <stdint.h>

#include "uart.h"
#include "nfc_hal_transfer.h"
#include "mhscpu_sysctrl.h"
#include "iso14443a.h"
#include "nfc_hal_config.h"
#include "nfc_hal_debug.h"
#include "emv_contectless.h"
#include "rfid.h"
#include "fusion.h"

void NVIC_Configuration(void)
{
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_SetPriorityGrouping(NVIC_PriorityGroup_3);

	NVIC_InitStructure.NVIC_IRQChannel = UART0_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);	
}

int main()
{
    SYSCTRL_PLLConfig(SYSCTRL_PLL_144MHz);
    SYSCTRL_HCLKConfig(SYSCTRL_HCLK_Div_None);
    SYSCTRL_PCLKConfig(SYSCTRL_PCLK_Div2);

    SYSCTRL_APBPeriphClockCmd(SYSCTRL_APBPeriph_I2C0 |SYSCTRL_APBPeriph_UART0 | SYSCTRL_APBPeriph_UART2 | SYSCTRL_APBPeriph_SPI0 | SYSCTRL_APBPeriph_SPI1 | SYSCTRL_APBPeriph_TIMM0 | SYSCTRL_APBPeriph_GPIO, ENABLE);
    SYSCTRL_APBPeriphResetCmd(SYSCTRL_APBPeriph_I2C0 |SYSCTRL_APBPeriph_UART0 | SYSCTRL_APBPeriph_UART2 | SYSCTRL_APBPeriph_SPI0 | SYSCTRL_APBPeriph_SPI1| SYSCTRL_APBPeriph_TIMM0, ENABLE);

    uart_Config(115200, UART_Parity_No);
    hal_nfc_init();


    NVIC_Configuration();
    printf(VERSION);
    ModePrint(&RunMode);
    
    while (1)
    {
      hal_debug_cmd_read(FuncAll_cmd_process);
      TaskALL();      
    }
}

void HardFault_Handler()
{
  while(1);
  
}

#ifdef  USE_FULL_ASSERT

/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t* file, uint32_t line)
{ 
    /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */

    /* Infinite loop */
    while (1)
    {
    }
}
#endif
