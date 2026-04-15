#ifndef __MH_BIGNUM_H
#define __MH_BIGNUM_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh_crypt.h"
 
#define MH_RET_CRYPT_INIT                       (0xCF043028)    
#define MH_RET_CRYPT_FUNCTION_ID_ERR            (MH_RET_CRYPT_INIT+1)
#define MH_RET_CRYPT_LENGTH_ERR                 (MH_RET_CRYPT_INIT+2)
#define MH_RET_GCD_ISNOT_ONE                    (MH_RET_CRYPT_INIT+3)
#define MH_RET_PARAM_ERR                        (MH_RET_CRYPT_INIT+4)    
#define MH_RET_CRYPT_SUCCESS_WITH_OVERFLOW      (MH_RET_CRYPT_INIT+5)
#define MH_RET_CRYPT_SUCCESS                    (MH_RET_CRYPT_INIT + 0x0100) 
typedef struct
{
    uint8_t u8P;
    uint8_t u8PD;
    uint32_t * pu32PC;
}MHBN_MOD;


uint32_t MHBN_ItemCmpIntEfc(uint8_t u8A, uint32_t u32B, uint32_t u32WordLen);
uint32_t MHBN_ItemCmpEfc(uint8_t u8A, uint8_t u8B, uint32_t u32WordLen);
uint32_t MHBN_ItemCmpInt(uint8_t u8A, uint32_t u32B, uint32_t u32WordLen);
uint32_t MHBN_Add(uint8_t u8R, uint8_t u8A, uint8_t u8B, uint32_t u32WordLen);
uint32_t MHBN_AddOne(uint8_t u8R, uint8_t u8A, uint32_t u32WordLen);
uint32_t MHBN_AddU32(uint8_t u8R, uint8_t u8A, uint32_t u32B, uint32_t u32WordLen);
uint32_t MHBN_ModAdd(uint8_t u8R,  uint8_t u8A, uint8_t u8B, uint8_t u8P, uint32_t u32WordLen);
uint32_t MHBN_Sub(uint8_t u8R, uint8_t u8A, uint8_t u8B, uint32_t u32WordLen);
uint32_t MHBN_SubOne(uint8_t u8R, uint8_t u8A, uint32_t u32WordLen);
uint32_t MHBN_SubU32(uint8_t u8R, uint8_t u8A, uint32_t u32B, uint32_t u32WordLen);
uint32_t MHBN_ModSub(uint8_t u8R, uint8_t u8A, uint8_t u8B, uint8_t u8P, uint32_t u32WordLen);
uint32_t MHBN_Neg(uint8_t u8R, uint8_t u8A, uint32_t u32WordLen);
uint32_t MHBN_Mul(uint8_t u8R, uint8_t u8A, uint8_t u8B, uint32_t u32WordLen);
uint32_t MHBN_Div(uint8_t u8Q, uint8_t u8R, uint8_t u8A, uint8_t u8B, uint32_t u32WordLen);
uint32_t MHBN_ModInvSoft(uint8_t u8R, uint8_t u8A, uint8_t u8P, uint32_t u32WordLen);
uint32_t MHBN_ModInv(uint8_t u8R, uint8_t u8A, uint8_t u8P, uint32_t u32WordLen);
uint32_t MHBN_GetModMulConst(uint32_t *pu32R, uint8_t u8P, uint32_t u32WordLen);
uint32_t MHBN_GetDomainConst(uint8_t u8R, uint8_t u8P, uint32_t *pu32PC, uint32_t u32WordLen, uint8_t u8Sp);
uint32_t MHBN_MontModMul(uint8_t u8R,uint8_t u8A, uint8_t u8B, uint8_t u8P, uint32_t *pu32PC, uint32_t u32WordLen, uint8_t u8Sp);
uint32_t MHBN_MontModMulEfc(uint8_t u8R,uint8_t u8A, uint8_t u8B, uint8_t u8P, uint32_t *pu32PC, uint32_t u32WordLen, uint8_t u8Sp);
uint32_t MHBN_ModMul(uint8_t u8R, uint8_t u8A, uint8_t u8B, MHBN_MOD *pModP, uint32_t u32WordLen);
uint32_t MHBN_MontModExp(uint8_t u8R, uint8_t u8A, uint8_t u8B, uint8_t u8P, uint32_t *pu32PC, uint32_t u32WordLenB, uint32_t u32WordLenP);
uint32_t MHBN_ModExp(uint8_t u8R, uint8_t u8A, uint8_t u8B, MHBN_MOD *pModP, uint32_t u32WordLenB, uint32_t u32WordLenP);
uint32_t MHBN_MontMod(uint8_t u8R, uint8_t u8A, MHBN_MOD *pModP, uint32_t u32WordLenA, uint32_t u32WordLenP, uint8_t u8Sp);
uint32_t MHBN_HalfLenMul(uint8_t u8R, uint8_t u8A, uint8_t u8B, uint32_t u32WordLenA, uint32_t u32WordLenB, uint8_t u8Sp);
uint32_t MHBN_LSB(uint32_t *pu32A, uint32_t u32WordLen);
uint32_t MHBN_MSB(uint32_t *pu32A, uint32_t u32WordLen);
uint32_t MHBN_ShiftRH(uint8_t u8R, uint8_t u8A, uint32_t u32WordLen, uint32_t u32Bits);
uint32_t MHBN_ShiftLH(uint8_t u8R, uint8_t u8A, uint32_t u32WordLen, uint32_t u32Bits);
#ifdef __cplusplus
}
#endif

#endif

