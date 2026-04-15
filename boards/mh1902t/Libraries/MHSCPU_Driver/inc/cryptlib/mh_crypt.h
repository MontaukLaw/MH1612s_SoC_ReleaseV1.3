#ifndef __MH_CRYPT_H
#define __MH_CRYPT_H

#ifdef __cplusplus
 extern "C" {
#endif
     
#include <stdint.h>
//#include "mhscpu_conf.h"

#define MH_ASYMC_MEM_ITEM_SIZE_BIT          (8)     //256bit = 2^8
#define MH_ASYMC_MEM_TOTAL_SIZE_BIT         (15)    //4096bit = 2^12
#define MH_ASYMC_MEM_UNIT_SIZE_BIT          (6)     //64bit = 2^64

//Don't modify, this macro can automaticly match size.
#define MH_ASYMC_MEM_ITEM_BYTE_BIT      (MH_ASYMC_MEM_ITEM_SIZE_BIT - 3)
#define MH_ASYMC_MEM_ITEM_WORD_BIT      (MH_ASYMC_MEM_ITEM_SIZE_BIT - 5)
#define MH_ASYMC_MEM_TOTAL_ITEM_SIZE    (1UL<<(MH_ASYMC_MEM_TOTAL_SIZE_BIT - MH_ASYMC_MEM_ITEM_SIZE_BIT))
#define MH_ASYMC_MEM_ITEM_WORD_SIZE     (1UL<<(MH_ASYMC_MEM_ITEM_WORD_BIT))
#define MH_ASYMC_MEM_UNIT_BYTE_SIZE     (1UL<<(MH_ASYMC_MEM_UNIT_SIZE_BIT - 3))
#define MH_ASYMC_MEM_UNIT_WORD_SIZE     (1UL<<(MH_ASYMC_MEM_UNIT_SIZE_BIT - 5))
#define MH_ASYMC_MEM_ITEM_BYTE_SIZE     (1UL<<(MH_ASYMC_MEM_ITEM_SIZE_BIT - 3))

#define MH_ASYMC_MEM_ITEM_SIZE(byteLlen)        (((byteLlen) + MH_ASYMC_MEM_ITEM_BYTE_SIZE - 1 )>>MH_ASYMC_MEM_ITEM_BYTE_BIT)
#define MH_CRAM_BASE_EXT                        (0x40005000)
#define MH_ITEM_TO_MEM(u8Item)                  (uint8_t *)(MH_CRAM_BASE_EXT + u8Item * MH_ASYMC_MEM_ITEM_BYTE_SIZE)

#define MH_ROUND_DOWN(a,s)       ((uint32_t)(a)&~((s)-1))
#define MH_ROUND_UP(a,s)         (((uint32_t)(a)+((s)-1))&~((s)-1))



#define MH_CIRCLE_INIT               (0x46AC5B36)
#define MH_CMP_MAX_LEN               (0x0400)

//void MHCRYPT_Reset(void);
void MHCRYPT_SYMCITClear(void);
void MHCRYPT_ASYMCITClear(void);
//uint32_t MHRAND_Moduled(void *pvRand, uint32_t u32Byte, void *pvRng);
uint32_t MHCRYPT_SetBusKey(uint32_t pu32Key[2]);
uint32_t MHCRYPT_CramInit(void);

void MHCRYPT_SecureEnable(void);

void MHCRYPT_SecureDisable(void);

typedef struct
{
    uint8_t *pu8In;
    uint8_t *pu8Out;
    uint8_t *pu8IV;
    uint8_t *pu8IVout;
    uint8_t *pu8Key;
    uint32_t u32InLen;
    uint32_t u32OutLen;
    uint16_t u16Opt;
    uint32_t u32Crc;
} MH_SYM_CRYPT_CALL;

#ifdef __cplusplus
}
#endif

#endif // __MH_CRYPT_H
