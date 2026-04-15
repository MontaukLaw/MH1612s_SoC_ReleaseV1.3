/************************ (C) COPYRIGHT Megahuntmicro *************************
 * File Name            : spi.h
 * Author               : Megahuntmicro
 * Version              : V1.0.0
 * Date                 : 08/30/2016
 * Description          : SPI wrapper.
 *****************************************************************************/
 
#ifndef __SPI_H__
#define __SPI_H__
 
#ifdef __cplusplus
extern "C" {
#endif
/* Include ------------------------------------------------------------------*/
#include "mhscpu.h"	
#include "gpio.h"

#define SPI_CS_LOW()	      GPIO_ResetBits(NFC_SPI_CS_GPIOx, NFC_SPI_CS_PIN)
#define SPI_CS_HIGH() 	    GPIO_SetBits(NFC_SPI_CS_GPIOx, NFC_SPI_CS_PIN)	

/* Exported functions -------------------------------------------------------*/	
void spi_config(void);
int spi_transceive(uint8_t *tx, int tx_len, uint8_t *rx, int *rx_len);

#ifdef __cplusplus
}
#endif	 

#endif	/* __SPI_H__ */


/********************* (C) COPYRIGHT 2014 Megahuntmicro *********************/
