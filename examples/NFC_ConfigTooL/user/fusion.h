#ifndef __FUSION_H
#define __FUSION_H


#ifdef __cplusplus
extern "C" {
#endif //endif CPP


#include "nfc_hal_config.h"
#include "nfc_hal_debug.h"
#include "emv_contectless.h"
#include "rfid.h"
#include "card_emu.h"
#include "nfc_hal_dpo.h"

extern bool PCD_Mode;


typedef struct RunMode{
    
    bool PCD_Mode;
    bool Single_EMV;
    bool Single_POS;
    bool EMV_POS;
    bool Card_EMU;
    
}Mode,*Mode_t;



extern Mode  RunMode;

void ModePrint(Mode_t runmode);
void ModeEnable(Mode_t runmode,bool mode);
void FuncAll_cmd_process(void *pkt);
void TaskALL(void);




#endif //define __FUSION_H
