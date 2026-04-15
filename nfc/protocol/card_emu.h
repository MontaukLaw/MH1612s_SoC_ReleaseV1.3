#ifndef	__CARD_EMU_H__
#define __CARD_EMU_H__
#include "nfc_hal_config.h"

typedef enum
{
    PICC_TimeIEn = 0x01,
    PICC_ErrIEn = 0x02,
    PICC_LoAlertIEn = 0x04,
    PICC_HiAlertIEn = 0x08,
    PICC_IdleIEn = 0x10,
    PICC_RxIEn = 0x20,
    PICC_TxIEn = 0x40,
    PICC_IRQInv = 0x80,
} ComIEnReg;

typedef enum
{
    PICC_TimeIrq = 0x01,
    PICC_ErrIrq = 0x02,
    PICC_LoAlertIrq = 0x04,
    PICC_HiAlertIrq = 0x08,
    PICC_IdleIrq = 0x10,
    PICC_RxIrq = 0x20,
    PICC_TxIrq = 0x40,
    PICC_Set1 = 0x80,
} ComIrqReg;

//typedef enum
//{

//}Div;
//picc state,match digital state
typedef enum
{
    PICC_STATE_INIT = 0,
    PICC_STATE_STOP,
    PICC_STATE_START,
    PICC_STATE_WAIT,
    PICC_STATE_IDLE,
    PICC_STATE_HALT,
    PICC_STATE_ACTIVE,
    PICC_STATE_T2T,
    PICC_STATE_RATS,
    PICC_STATE_PPS,
    PICC_STATE_DESELECT,
    PICC_STATE_RECV_BLOCK,
    PICC_STATE_SEND,
    PICC_STATE_SEND_HALF_BYTE,

} picc_state_e;

enum
{
    PICC_MODE_DISABLE = 0,
    PICC_MODE_ENABLE,
};

typedef enum
{
    TIMER_EVENT = 0,
    ERR_EVENT,
    LOALERT_EVENT,
    HIALERT_EVENT,
    IDLE_EVENT = 4,
    RX_EVENT,
    TX_EVENT,
    PICC_ACTIVE_EVENT,
    PICC_INACTIVE_EVENT = 8,
    PICC_FIELD_IN_EVENT,
    PICC_FIELD_OUT_EVENT,
    EVENT_NUM,
} intc_event_e;

#define PCD_CMD_I_BLOCK_Msk   0xe2
#define PCD_CMD_I_BLOCK       0x02

#define PCD_CMD_R_BLOCK_Msk   0xe6
#define PCD_CMD_R_BLOCK       0xa2
#define PCD_CMD_R_CID_Msk     0x08

#define PCD_CMD_S_BLOCK_Msk   0xc7
#define PCD_CMD_S_BLOCK       0xc2
struct picc_ats
{
    uint8_t TL;
    union
    {
        uint8_t val;
        struct
        {
            uint8_t FSCI: 4;
            uint8_t Y1: 3;
            uint8_t res: 1;
        } bitmap;
    } T0;
    union
    {
        uint8_t val;
        struct
        {
            uint8_t DR: 3;
            uint8_t res: 1;
            uint8_t DS: 3;
            uint8_t same: 1;
        } bitmap;
    } TA;
    union
    {
        uint8_t val;
        struct
        {
            uint8_t SFGI: 4;
            uint8_t FWI: 4;
        } bitmap;
    } TB;
    union
    {
        uint8_t val;
        struct
        {
            uint8_t NAD_EN: 1;
            uint8_t CID_EN: 1;
            uint8_t res: 6;
        } bitmap;
    } TC;
};

struct picc_rats
{
    uint8_t cid;
    uint16_t fsdi;
};

typedef void (*picc_event)(uint32_t);
struct picc_config_t
{
    uint8_t uid[7];
    uint8_t coll_level;
    uint8_t enable_14443_4;
    uint16_t atqa;
    struct picc_ats ats;
		void (*app)(void);
    picc_event event[EVENT_NUM];
};

struct picc_run_t
{
    uint8_t en;
    picc_state_e state;
    uint8_t rx_buf[256];
    uint16_t rx_len;
    uint8_t tx_buf[256];
    uint16_t tx_len;
    uint8_t rate;
    tick time;
    struct picc_rats rats;
    uint8_t local_blk_num;
};

typedef struct
{
  union
  {
    uint8_t val;
    struct
    {
        uint8_t blk_num: 1;
        uint8_t fixed1  : 1;
        uint8_t nad_flw : 1;
        uint8_t cid_flw : 1;
        uint8_t chain_flg : 1;
        uint8_t fixed0  : 1;
        uint8_t blk_t   : 2;
    } i_pcb;
    struct
    {
        uint8_t blk_num: 1;
        uint8_t fixed1_  : 1;
        uint8_t fixed0 : 1;
        uint8_t cid_flw : 1;
        uint8_t nak_flg : 1;
        uint8_t fixed1  : 1;
        uint8_t blk_t   : 2;
    } r_pcb;
    struct
    {
        uint8_t fixed0_  : 1;
        uint8_t fixed1  : 1;
        uint8_t fixed0  : 1;
        uint8_t cid_flw : 1;
        uint8_t func    : 2;//00DESELECT;11WTX;01PPS
        uint8_t blk_t   : 2;
    } s_pcb;
  } PCB;
  uint8_t cid;
	uint8_t nad;
}block_prologue_field_t;

typedef struct pps
{
    union
    {
        uint8_t val;
        struct
        {
            uint8_t cid :4;
            uint8_t cmd :4;
        } bitmap;
    } PPSS;
    uint8_t pps0;
    uint8_t pps1;
}pps_t;

typedef struct block_info_field
{
    uint8_t cla;
    uint8_t ins;
    uint8_t p1;
    uint8_t p2;
    // Lc类型：0-无Lc，1-短Lc（1字节），2-扩展Lc（3字节）
    uint8_t lc_type;      
    union {
        uint8_t short_lc;  // 短Lc（1字节，范围1-255）
        uint16_t ext_lc;   // 扩展Lc（3字节，格式0x00+2字节长度，范围0-65535）
    }lc;
    
    const uint8_t *data;        // 数据域指针
    
    // Le类型：0-无Le，1-短Le（1字节），2-短Lc扩展Le（3字节），3-扩展Lc扩展Le（2字节）
    uint8_t le_type;       
    union {
        uint8_t short_le;  // 短Le（1字节，0表示256）
        uint16_t ext_le;   // 扩展Le（3字节，格式0x00+2字节长度）
    }le;

}c_apdu_t;

typedef struct
{
    uint8_t *data; // 响应数据
    uint16_t len; // 实际数据长度
    uint16_t sw; // 状态码
}r_apdu_t;

typedef struct
{
	uint8_t valid;//0:no recv 1:recv and ok  2:recv but err 
	block_prologue_field_t prologue;
	uint8_t *data;
	uint8_t data_len;
}block_preprocess_t;

typedef struct {
    uint16_t fid;           // 文件ID（如0xE103为CC文件）
    uint8_t  type;          // 文件类型：1=目录，2=数据文件
    uint32_t size;          // 文件大小
    uint16_t start_block;   // 起始存储块号
    uint8_t  access_mode;   // 访问权限（0x01=读，0x02=写）
}file_entry;

typedef struct {
	uint8_t file_count;
  file_entry* cur_file;    
  file_entry files[4];     // 文件系统（包含CC文件+NDEF文件+预留）
  uint8_t ndef_data[1024]; // NDEF数据存储区（含网页URI）
}t4t_entity;

#pragma pack(push, 1)
typedef struct {
	uint16_t ndef_len;
  uint8_t header;        // 0xD1（MB=1, ME=1, TNF=0x01）
  uint8_t type_len;      // 类型长度=1
  uint8_t uri_len;   // 载荷长度
  uint8_t type;          // 'U'（URI类型）
  uint8_t uri_prefix;    // URI前缀（0x01=http://www.）
  char    uri[249];      // 网页地址（最大251字节）
}ndef_uri_record;
#pragma pack(pop)

void picc_init(void);
void picc_event_process(void);
#endif	//__CARD_EMU_H__

