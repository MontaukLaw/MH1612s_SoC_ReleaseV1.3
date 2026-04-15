#include "fusion.h"
#include <stdio.h>

extern uint8_t EMV_TEST;
extern uint8_t NFC_DEBUG_LOG;
extern void RegTable_Init(void);


Mode  RunMode={
    .PCD_Mode           =false,
    .Single_EMV         =false,
    .Single_POS         =false,
    .Card_EMU           =true,
};

void FuncAll_cmd_process(void *pkt)
{
    pc_tx_pkt *ppkt =(pc_tx_pkt *)pkt;

    switch(ppkt->cmd)
    {
//PICC PCD模式切换 
        case COM_PKT_CMD_PCD_ENABLE:
          NVIC_DisableIRQ(EXIT_IRQ_NUM);
            hal_nfc_pcd_reset();
            printf("\npcd reset for PCD\n");
            RunMode.PCD_Mode=true;
            RunMode.EMV_POS=false;
            RunMode.Single_EMV=false;
            RunMode.Single_POS=false;
            RunMode.Card_EMU=false;
            ModePrint(&RunMode);
            break;
        case COM_PKT_CMD_PICC_ENABLE:
            NVIC_DisableIRQ(EXIT_IRQ_NUM);
            hal_nfc_pcd_reset();
            printf("\npcd reset for PICC\n");
            RunMode.PCD_Mode=false;
            RunMode.EMV_POS=false;
            RunMode.Single_EMV=false;
            RunMode.Single_POS=false;
            RunMode.Card_EMU=true;
            picc_init();
            ModePrint(&RunMode);
            break;
        case COM_PKT_CMD_SINGLE_EMV:
            RunMode.Single_EMV=true;
            EMV_TEST=1;
            NFC_DEBUG_LOG=0;
            RegTable_Init();
            rfalDpoInitialize();
            break;
        case COM_PKT_CMD_SINGLE_COS:
            RunMode.Single_POS=true;
            EMV_TEST=0;
            NFC_DEBUG_LOG=1;
            printf("Single POS\r\n");
            break;
        default:
            rfid_cmd_process(pkt);//卡操作
            emv_cmd_process(pkt);//emv操作
            break;
    }
}

#if 1
void ModePrint(Mode_t runmode)
{
    printf("current Mode: %s\r\n",runmode->Card_EMU>0?"Card_EMU":(runmode->EMV_POS>0?"EMV_POS":(runmode->PCD_Mode>0?"PCD_Mode":(runmode->Single_EMV>0?"Single_EMV":(runmode->Single_POS>0?"Single_POS":"")))));
	if(runmode->Card_EMU)picc_init();
}
#else
void ModePrint(Mode_t runmode)
{
  void typea_init(void);  
  if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_3))
  {
    NVIC_DisableIRQ(EXIT_IRQ_NUM);
    hal_nfc_pcd_reset();
    printf("\npcd reset for PICC\n");
    RunMode.PCD_Mode=false;
    RunMode.EMV_POS=false;
    RunMode.Single_EMV=false;
    RunMode.Single_POS=false;
    RunMode.Card_EMU=true;
    picc_init();
  }
  else
  {
    extern uint8_t g_typa_poll;
    extern uint8_t g_need_reconfig;
    extern uint32_t g_polling_cnt;
    NVIC_DisableIRQ(EXIT_IRQ_NUM);
    hal_nfc_pcd_reset();
    printf("\npcd reset for PCD\n");
    RunMode.PCD_Mode=true;
    RunMode.EMV_POS=false;
    RunMode.Single_EMV=false;
    RunMode.Single_POS=true;
    RunMode.Card_EMU=false;
    g_typa_poll = TRUE;
    g_need_reconfig = FALSE;
    g_polling_cnt = 0xffffffff;
    typea_init();
  }
  printf("current Mode: %s\r\n",runmode->Card_EMU>0?"Card_EMU":(runmode->EMV_POS>0?"EMV_POS":(runmode->PCD_Mode>0?"PCD_Mode":(runmode->Single_EMV>0?"Single_EMV":(runmode->Single_POS>0?"Single_POS":"")))));
}
#endif
void TaskALL(void)
{
    if(RunMode.PCD_Mode)
    {
        if(RunMode.Single_EMV)
        {
            emv_task();
        }
        if(RunMode.Single_POS)
        {
            rfid_task();
        }
    }
}
