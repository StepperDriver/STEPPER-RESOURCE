#ifndef INC_D_SHM_STRUCT_API_H_
#define INC_D_SHM_STRUCT_API_H_

#include "d_common_api.h"
#include "misc_queue.h"

DRIVER_HEADER

#define ECAT_AXIS_NUM           1

typedef union
{
  uint16_t ALL;
  struct
  {
    uint16_t SwitchOn:1;
    uint16_t EnVoltage:1;
    uint16_t QuickStop:1;
    uint16_t EnOperate:1;
    uint16_t ModeFun:3;
    uint16_t Reset:1;
    uint16_t Halt:1;
    uint16_t rsv:2;
    uint16_t MSpec:5;
  }BIT;
}ecat_ctl_word;

typedef union
{
  uint16_t ALL;
  struct
  {
    uint16_t RSwitchOn:1;
    uint16_t SwitchOn:1;
    uint16_t EnOperate:1;
    uint16_t Fault:1;
    uint16_t EnVoltage:1;
    uint16_t QuickStop:1;
    uint16_t DenSwitchOn:1;
    uint16_t Warning:1;
    uint16_t MSpec1:1;
    uint16_t Remote:1;
    uint16_t RTarPos:1;
    uint16_t InterLimitActive:1;
    uint16_t ModeFun:2;
    uint16_t run:1;
    uint16_t MSpec2:1;
  }BIT;
}ecat_sts_word;

typedef union
{
  uint32_t ALL;
  struct
  {
    uint32_t negLimitIo:1;
    uint32_t posLimitIo:1;
    uint32_t homeLimitIo:1;
    uint32_t FbIoSts:13;
    uint32_t IoSts:16;
  }BIT;
  
}st_ecat_input_io_sts;

typedef struct	st_ecat_ext_info
{
    
   
    uint16_t      save_flash    : 1;  
    uint16_t      rsv:15;                                                    // Z capture signal select | 0/main encoder, 1/aux encoder
}ecat_ext_info_t;

typedef union 
{
	uint16_t			all;
	ecat_ext_info_t                 bit; 
}u_ecat_ext_info;


typedef struct st_read_data_region
{
    uint16_t led1_data;
    uint16_t sev_sts_word;
    uint16_t sev_cur_mode;
    uint16_t usr_cur_mode;
    //pp
    int32_t ppcmd;
    //home
    uint16_t port_home_finish_flag;
    uint16_t port_fix_pos_flag;
    int16_t  port_home_type;
    //csv
    int32_t csv_fed_vel;
    
    int16_t cst_fed_tqr;
    //comm
    int32_t enc_fed_pos;
    uint16_t ObjErrorCode;
    uint16_t ObjWarnCode;
    st_ecat_input_io_sts input_io;
    int32_t enc_fed_pos_2;
    
    //modbus
    
}read_data_region_t;

typedef struct write_data_region_t
{
  uint16_t sev_ctl_word;
  uint16_t sev_set_mode;
  
  //pp
  uint16_t pp_tar_pos_online_update;
  int32_t pp_cmd;
  
  //csp
  int32_t csp_cmd;
  
  //csv
  int32_t csv_cmd;
  
  //cst
  int16_t cst_cmd;
  
  //home
  int16_t set_home_n35_en_flag;
  
  
  
  //observe
  int32_t obe_fieldbus_var1;
  int32_t obe_fieldbus_var2;
  int32_t obe_fieldbus_var3;
  int32_t obe_fieldbus_var4;
  int32_t obe_fieldbus_var5;
}write_data_region_t;

typedef struct st_dirct_access_data
{
    read_data_region_t rd_region;
    write_data_region_t wd_region;
}dirct_access_data_t;

typedef struct	st_home_ext_info
{
    
   
    uint16_t      ZSEL    : 1;  
    uint16_t      rsv:15;                                                    // Z capture signal select | 0/main encoder, 1/aux encoder
}home_ext_info_t;

typedef union
{
	uint16_t			all;
	home_ext_info_t	bit; 
}u_home_ext_info;

typedef struct st_read_cfg_data_region
{
    //pp
    uint16_t pcmd_dir;
    uint16_t pcmd_src;
    
    uint16_t modbusByteRev;
    
    
    uint16_t main_core_ready;
    
    //modbus
    uint16_t sf_mb_ad_or;
    uint16_t dip_switch;
  
    u_home_ext_info home_ext;
    uint16_t touch_probe_cfg_io;
        
    u_ecat_ext_info ecat_ext;

    uint16_t enc_sel_cfg;
   
    uint16_t pos_cmp1_num;
    uint16_t pos_cmp2_num;

    uint16_t sdo_flash;
}read_cfg_data_region_t;

typedef struct st_direct_access_cfg_data
{
    read_cfg_data_region_t rd_region;
}direct_access_cfg_data_t;

#define         EVENT_PT_BUF_SIZE                            64

typedef struct st_pos_time_buffer
{
    byte_queue_t queue;
    uint16_t     buf_sts;
    int32_t      pos_cmd[EVENT_PT_BUF_SIZE];
} pos_time_buffer_t; /* Sequential queue only. Do not insert into middle. */


#define MAX_EN_PKT_QUEUE_SIZE               8
#define	EN_MAX_PACKET_LEN                 512						// buf

#define MAX_EN_MBX_QUEUE_SIZE             MAX_EN_PKT_QUEUE_SIZE
#define MAX_EN_PDU_QUEUE_SIZE             MAX_EN_PKT_QUEUE_SIZE

typedef union
{
  uint16_t ALL;
  struct 
  {
    uint16_t Region:4;
    uint16_t Len:12;
  }BIT;
}RN_DEBUGINFO;


typedef struct
{
  RN_DEBUGINFO Info;
  int8_t Data[EN_MAX_PACKET_LEN];
}ST_RNDEBUGDATA;

typedef struct
{
    byte_queue_t   queue;
    uint16_t       item_size;
    uint16_t       item_capacity;
    
    uint8_t    firstInQueue; /**< \brief First in Queue*/
    uint8_t    lastInQueue; /**< \brief Last in Queue*/
    uint16_t    maxQueueSize; 

    ST_RNDEBUGDATA St_Data[MAX_EN_PKT_QUEUE_SIZE];
}ST_PACKETBUF_INFO;

typedef struct
{
    ST_PACKETBUF_INFO Pkt_Info;
}ST_RNMAILBOX_HDL;

typedef struct
{
    ST_PACKETBUF_INFO Pkt_Info;
}ST_RNPDU_HDL;

typedef enum
{
  UDP_NONE=0,
  UDP_MBX_REG,
  UDP_MBX_RESET_REG,
  UDP_PDU_REG,
  UART_PKT_REG
}RN_REGION;

void PacketQueue_Init(ST_PACKETBUF_INFO *pQueue, uint16_t item_capacity);

uint16_t PacketQueue_Count(const ST_PACKETBUF_INFO *pQueue);

uint16_t PacketQueue_FreeBytes(const ST_PACKETBUF_INFO *pQueue);

uint8_t PacketQueue_Push(ST_PACKETBUF_INFO *pQueue, const int8_t *pData, int8_t region, uint16_t len);

uint8_t PacketQueue_Pop(ST_PACKETBUF_INFO *pQueue, ST_RNDEBUGDATA *pOut);

void RNMailbox_Init(ST_RNMAILBOX_HDL *pMailbox);

void RNPdu_Init(ST_RNPDU_HDL *pPdu);

int16_t QueueByteSize(ST_PACKETBUF_INFO *pQueue, int16_t Que_Size);

uint8_t PutInPduQueByte(int8_t *pPdu, int8_t Region, uint16_t len, ST_PACKETBUF_INFO *pQueue);

ST_RNDEBUGDATA * GetOutOfPduQueueByte(ST_PACKETBUF_INFO *pQueue);

const ST_RNMAILBOX_HDL* getMbxRxBufCtl();
const ST_RNMAILBOX_HDL* getMbxTxBufCtl();
const ST_RNPDU_HDL* getPlotPdoCtl();

const ST_PACKETBUF_INFO* getMbxTxBufInfo();
const ST_PACKETBUF_INFO* getMbxRxBufInfo();
const ST_PACKETBUF_INFO* getPlotPdoInfo();

ST_RNDEBUGDATA * PacketQueue_GetFreeItem(ST_PACKETBUF_INFO *pQueue);
uint8_t PacketQueue_CommitFreeItem(ST_PACKETBUF_INFO *pQueue);

ST_RNDEBUGDATA * GetOutOfPduQueue(ST_PACKETBUF_INFO * pQueue);
uint8_t PutInPduQue(int8_t *pPdu, int8_t Region,uint16_t len,ST_PACKETBUF_INFO *pQueue);

ST_RNDEBUGDATA * GetFreeInPduQue(ST_PACKETBUF_INFO *pQueue);
uint8_t CommitInPduQue(int8_t Region,uint16_t len,ST_PACKETBUF_INFO *pQueue);
DRIVER_FOOTER

#endif
