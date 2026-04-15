#ifndef __OPTIMIZE_H_
#define __OPTIMIZE_H_
#include <stdint.h>

#define SPI_CS_BSRR_ADDR                        ((volatile uint32_t *)(0x4001D034))
#define SPI_CS_PIN                              (0x00000200)
#define SPI_DR                                  ((volatile uint32_t *)(0x40018060))
#define SPI_SR                                  ((volatile uint32_t *)(0x40018028))
#define SPI_RXNE                                (0x00000008)

struct opt_hw_match
{
  volatile uint32_t*  spi_cs_bsrr;
  uint32_t            spi_cs_pin;
  volatile uint32_t*  spi_dr;
  volatile uint32_t*  spi_sr;
  uint32_t            spi_rxne;
};

//IRQ中断处理,第一个uint32_t为卡模拟当前工作状态，第二个为延时
void mh1612s_card_emu_optimize_irq_callback(struct opt_hw_match, uint32_t,uint32_t,uint8_t);

//离场中断处理
void mh1612s_card_emu_optimize_out_carrier_callback(struct opt_hw_match);

#endif  //__OPTIMIZE_H_

