
#ifndef _RFID_H_
#define _RFID_H_
#include "define.h"

#define UID_4 4
#define UID_7 7
#define UID_10 10

#define PICC_CID 0x00 // 0~14 随意指定

typedef struct tag_info
{
    u8 uncoded_key_is_a:1;
    u8 opt_step;
    u8 uid_length;
    u8 tag_type;
    u8 tag_type_bytes[2];
    u8 serial_num[8];
    u8 uncoded_key[6];
    struct block {
        u8 num;
        u8 block_data[16];
    } block;
} tag_info;

typedef struct statistics_t
{
    u32 reqa_cnt;
    u32 reqa_fail;
    u32 cosa_cnt;
    u32 cosa_fail;

    u32 reqb_cnt;
    u32 reqb_fail;
    u32 cosb_cnt;
    u32 cosb_fail;

    u32 felica_cnt;
    u32 felica_fail;

    u32 inv_cnt;
    u32 inv_fail;
    u32 inv_check_fail;
    u32 inv_write_fail;
  
  
    
    u32 m1_cnt;
    u32 m1_fail;


    u32 authenticate_fail;

    u32 lpcd_cnt;
    u32 lpcd_fail;


} statistics_t;


typedef struct lpcd_config_s
{
    u32     delta;
    u32     t_inactivity_ms;  //休眠时间
    u32     skip_times;        //跳过时间
    u8      skip_cnt;
    u32     t_detect_us;
    u8      g_lpcd_config_test_start;
    u32     detect_way;
    u8      card_to_enter;
    u8      PICC_CFG;
} lpcd_config_t;



typedef struct polling_15693_s
{
  u8        blocknum;
  u8        blocksize;
  u8        flag;
  
  
} polling_15693_s;



extern statistics_t g_statistics;
extern u8 g_statistic_refreshed;

extern tag_info g_tag_info;
extern u32   g_cos_loop_times;//extern u32 g_cos_loop_times;
extern u8 g_loop_buf[60];
extern u8 g_cos_loop;
extern U8 OperateState;
extern u8 g_auto_read_write;
extern u8 g_auto_read_typeB_id;
extern u32  g_cos_loop_times;


void init_rfid(void);
void card_operation(u8 *pcmd);
char com_reqa(u8 *pcmd);
char com_reqb(u8 *pcmd);
int com_typeb_attrib(void);
void statistic_print(void);
void statistic_cleared(void);
void com_exchange(u8 * pcmd);
int com_reqc(u8 *pcmd);
u8 com_iso15693_inventory(u8 *pcmd);
void rfid_cmd_process(void *pkt);
int com_inventory(u8 *pcmd);
void rfid_task(void);
void com_mf1_value_block(u8 *pcmd);



/*lpcd*/
void pcd_lpcd_config_start(lpcd_config_t lpcd_config);
void pcd_lpcd_end(void);
u8   pcd_lpcd_check(void);




#endif
