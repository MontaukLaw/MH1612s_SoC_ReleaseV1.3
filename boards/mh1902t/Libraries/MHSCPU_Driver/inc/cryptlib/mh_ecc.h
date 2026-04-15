#ifndef __MH_ECC_H
#define __MH_ECC_H

#ifdef __cplusplus
extern "C" {
#endif
#include "mh_bignum.h"
#include "mh_crypt.h"

typedef struct
{
    uint16_t u16BitLen;			  //
    uint16_t u16Byte;           
    uint16_t u16AlignByte;        //
    uint16_t u16Word;
    uint16_t u16Item;             //
    uint16_t u16IsSm2;
    uint16_t u16LenPm;
    uint8_t  u8WinLen;
    uint8_t  u8Affine;
    uint8_t *pu8A;                //
    uint8_t *pu8AM;               //mont domain A
    uint8_t *pu8B;                //
                                 
    uint8_t *pu8Gx;               //
    uint8_t *pu8Gy;               //
                                 
    uint8_t *pu8N;                //
    uint32_t *pu32NC;               //
    uint8_t *pu8ND;               //MontMul Domain R^2%N
                                 
    uint8_t *pu8P;                //
    uint32_t *pu32PC;               //
    uint8_t *pu8PD;               //MontMul Domain R^2%P
    uint32_t u32Crc;                            
} MHECC_PARAM;

typedef struct
{
    uint16_t u16Bits;
    uint8_t *pu8PubX;
    uint8_t *pu8PubY;   
    uint8_t *pu8D;
    uint32_t u32Crc;
} MHECC_KEY;

#if 0
typedef struct 
{
	uint16_t u16WordLen;
    uint8_t *pu8PubKey;
    uint8_t *pu8PriKey;
    uint32_t u32Crc;          
} MHECC_CALL_KEY;
#else
typedef struct 
{
	uint16_t u16WordLen;
    uint8_t u8PubKey;
    uint8_t u8PriKey;
    uint32_t u32Crc;          
} MHECC_CALL_KEY;
#endif

typedef struct
{
    //Call parameters
    uint8_t *pu8Input;
    uint8_t *pu8Output;
    uint8_t *pu8SharedMsg1;
    uint8_t *pu8SharedMsg2;
    uint32_t u32InLen;
    uint32_t u32OutLen;
    uint16_t u16M1Len;
    uint16_t u16M2Len;
    uint16_t u16MackeyLen;
    MHECC_CALL_KEY callKey;
    MHECC_PARAM *pParam;
    uint32_t u32Crc;
} MHECC_ENC_DEC_CALL;

typedef struct
{
    uint8_t *pu8SignR;
    uint8_t *pu8SignS;
}MHECC_SIGN;


typedef struct
{
    //Call parameters
    uint8_t *pu8Msg;
    uint8_t *pu8E;
    uint32_t u32MLen;
    uint16_t u16ELen;
    MHECC_SIGN *pu8Sign;
    MHECC_CALL_KEY callKey;
    MHECC_PARAM *pParam;
//    MHECC_KEY  eccKey;
    uint32_t u32Crc;
} MHECC_SIG_VER_CALL;

typedef struct
{
    //Call parameters
    uint8_t *pu8KeyOut;
    uint8_t *pu8Du;
    uint8_t  *pu8Pubv;
    MHECC_PARAM *pParam;
    uint32_t u32Crc;
} MHECC_ECDH_CALL;

    
#define MH_RET_ECC_INIT                      (0x81c2d3e4UL)      
#define MH_RET_ECC_PARAM_ERR                 (MH_RET_ECC_INIT + 0x01)
#define MH_RET_ECC_VERIFY_POINT_FAILURE      (MH_RET_ECC_INIT + 0x02)
#define MH_RET_ECC_VERIFY_KEY_FAILURE        (MH_RET_ECC_INIT + 0x03)
#define MH_RET_ECC_VERIFY_CURVE_FAILURE      (MH_RET_ECC_INIT + 0x04)
#define MH_RET_ECC_PONIT_RANG_CHECK_FAILURE  (MH_RET_ECC_INIT + 0x05) 
#define MH_RET_ECC_INFI_FAR_VERIFY_FAILURE   (MH_RET_ECC_INIT + 0x06)
#define MH_RET_ECC_VERIFY_SIGN_FAILURE       (MH_RET_ECC_INIT + 0x07)
#define MH_RET_ECC_CRC_ERR                   (MH_RET_ECC_INIT + 0x08)
#define MH_RET_ECC_FAILURE                   (MH_RET_ECC_INIT + 0x09)
#define MH_RET_ECC_ERR                       (MH_RET_ECC_INIT + 0x0A)
#define MH_RET_ECC_DFA_LOCK                  (MH_RET_ECC_INIT + 0x0B)
#define MH_RET_ECC_SHA_PARAM_ERR             (MH_RET_ECC_INIT + 0x0C)
#define MH_RET_ECC_SHA_BUSY                  (MH_RET_ECC_INIT + 0x0D)
#define MH_RET_ECC_POINT_INIT                (MH_RET_ECC_INIT + 0x0E)
#define MH_RET_ECC_VERIFY_SUCCESS            (MH_RET_ECC_INIT + 0x0F)
#define MH_RET_ECC_POINT_SUCCESS             (MH_RET_ECC_INIT + 0x10)  
#define MH_RET_ECC_KDF_SUCCESS               (MH_RET_ECC_INIT + 0x11)
#define MH_RET_ECC_VERIFY_KEYPAIR_SUCCESS    (MH_RET_ECC_INIT + 0x12)
#define MH_RET_ECC_VERIFY_CURVE_SUCCESS      (MH_RET_ECC_INIT + 0x13)
#define MH_RET_ECC_SUCCESS                   (MH_RET_ECC_INIT + 0x0100)
    
uint32_t MHECC_MontJ2A(uint8_t u8Ax, uint8_t u8Jx, uint8_t u8Sp, MHBN_MOD *pBnMod, const MHECC_PARAM *eccPara);
uint32_t MHECC_A2MontJ(uint8_t u8Jx, uint8_t u8Ax, uint8_t u8Sp, MHBN_MOD *pBnMod, const MHECC_PARAM *eccPara);
uint32_t MHECC_MontPMul(uint8_t u8R, uint8_t u8A, uint8_t u8PAndAM, uint8_t u8K, uint32_t u32KWordlen, MHECC_PARAM *pEccPara);
uint32_t MHECC_SMontPMul(uint8_t u8R, uint8_t u8Sp, uint8_t u8A, uint8_t u8PAndAM, uint8_t u8K, uint32_t u32KWordlen, MHECC_PARAM *pEccPara);
uint32_t MHECC_MontPAdd(uint8_t u8R, uint8_t u8A, uint8_t u8B, uint8_t u8PAndAM, MHECC_PARAM *pEccPara);
uint32_t MHECC_VerifyPoint(uint8_t u8G, uint8_t u8SP, MHBN_MOD *pBnMod, MHECC_PARAM *pEccPara);
uint32_t MHECC_VerifyPub(uint8_t u8G, uint8_t u8Sp, MHBN_MOD *pBnMod, MHECC_PARAM *pEccPara);
uint32_t MHECC_ParamInit(MHECC_PARAM *pEccPara);
uint32_t MHECC_SetKey(MHECC_KEY *pKeySrc, MHECC_CALL_KEY *pCallKey, uint8_t *pu8Base, MHECC_PARAM *pEccPara);
uint32_t MHECC_HashE(MHECC_SIG_VER_CALL *pCall);
uint32_t MHECC_EcdsaSign(MHECC_SIG_VER_CALL *pCall);
uint32_t MHECC_EcdsaVerify(MHECC_SIG_VER_CALL *pCall);
uint32_t MHECC_ECDH(MHECC_ECDH_CALL *pCall);
uint32_t MHECC_EciesEnc(MHECC_ENC_DEC_CALL *pCall);
uint32_t MHECC_EciesDec(MHECC_ENC_DEC_CALL *pCall);
uint32_t MHECC_GenKey(MHECC_KEY *pKey, MHECC_PARAM *pEccPara);
uint32_t MHECC_CompleteKey(MHECC_KEY *pKey,  MHECC_PARAM *pEccPara);
uint32_t MHECC_VerifyKeyPair(MHECC_KEY *pKey, MHECC_PARAM *pEccPara);
uint32_t MHECC_VerifyCurve(MHECC_PARAM *pEccPara);
#ifdef __cplusplus
}
#endif

#endif

