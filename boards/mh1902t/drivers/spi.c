#include "spi.h"

static SPI_TypeDef *NFC_SPI = NFC_SPI_CONTROLER;

void spi_config(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    // NFC CSN
    GPIO_InitStruct.GPIO_Pin = NFC_SPI_CS_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Remap = GPIO_Remap_1;
    GPIO_Init(NFC_SPI_CS_GPIOx, &GPIO_InitStruct);     
    GPIO_SetBits(NFC_SPI_CS_GPIOx, NFC_SPI_CS_PIN);

    SPI_InitTypeDef SPI_InitStructure;

    GPIO_PinRemapConfig(NFC_SPI_CLK_GPIOx, NFC_SPI_CLK_PIN, GPIO_Remap_0);
    GPIO_PinRemapConfig(NFC_SPI_MOSI_GPIOx, NFC_SPI_MOSI_PIN, GPIO_Remap_0); 
    GPIO_PinRemapConfig(NFC_SPI_MISO_GPIOx, NFC_SPI_MISO_PIN, GPIO_Remap_0); 

    SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
    SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
    SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;

    SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;
    SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;

    SPI_InitStructure.SPI_NSS = SPI_NSS_0;

    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_8;       //9M
    SPI_InitStructure.SPI_RXFIFOFullThreshold = SPI_RXFIFOFullThreshold_1;
    SPI_InitStructure.SPI_TXFIFOEmptyThreshold = SPI_TXFIFOEmptyThreshold_0;

    SPI_Init(NFC_SPI, &SPI_InitStructure);    
    SPI_Cmd(NFC_SPI, ENABLE);
}

int spi_transceive(uint8_t *tx, int tx_len, uint8_t *rx, int *rx_len)
{
    uint8_t *sp = tx;
    int index = 0;
    uint16_t u16_time_out_counter = 200;
    SPI_CS_LOW();
    while (tx_len > 0)
    {
        SPI_SendData(NFC_SPI, *sp);
        sp++;
        tx_len--;
        u16_time_out_counter = 200;
        while((RESET == SPI_GetFlagStatus(NFC_SPI, SPI_FLAG_RXNE)) && u16_time_out_counter)
        {
            u16_time_out_counter--;
        }
        
        if (!u16_time_out_counter)
        {
					SPI_CS_HIGH();
          return -1;
        }
        
        rx[index++] = SPI_ReceiveData(NFC_SPI);        
    }
    SPI_CS_HIGH();
    *rx_len = index;
    return 0;
}
