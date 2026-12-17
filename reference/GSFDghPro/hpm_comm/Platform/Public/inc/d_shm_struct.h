#ifndef INC_D_SHM_STRUCT_API_H_
#define INC_D_SHM_STRUCT_API_H_

#include "d_common_api.h"
#include <stddef.h>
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

typedef struct __attribute__((packed, aligned(4))) st_read_data_region
{
    uint16_t led1_data;               /* offset 0  */
    uint16_t sev_sts_word;            /* offset 2  */
    uint16_t sev_cur_mode;            /* offset 4  */
    uint16_t usr_cur_mode;            /* offset 6  */

    /* pp */
    int32_t  ppcmd;                   /* offset 8  */
    int32_t  pos_err;                 /* offset 12 */

    /* home */
    uint16_t port_home_finish_flag;   /* offset 16 */
    uint16_t port_fix_pos_flag;       /* offset 18 */
    int16_t  port_home_type;          /* offset 20 */
    //uint16_t rsv_align0;              /* offset 22, explicit padding */

    /* csv */
    int32_t  csv_fed_vel;             /* offset 24 */
    uint16_t vel_sts;
    /* cst */
    int16_t  cst_fed_tqr;             /* offset 28 */
    //uint16_t rsv_align1;              /* offset 30, explicit padding */

    /* comm */
    int32_t  enc_fed_pos;             /* offset 32 */

    uint16_t ObjErrorCode;            /* offset 36 */
    uint16_t ObjWarnCode;             /* offset 38 */


    uint16_t dev_run;
    /* st_ecat_input_io_sts input_io; */
    int32_t  enc_fed_pos_2;           /* offset 40 */

    int32_t  touch_pos;
    /* modbus */

} read_data_region_t;

typedef struct __attribute__((packed, aligned(4))) write_data_region_t
{
    uint16_t sev_ctl_word;                 /* offset 0  */
    uint16_t sev_set_mode;                 /* offset 2  */

    /* pp */
    uint16_t pp_tar_pos_online_update;     /* offset 4  */
    uint16_t rsv_align0;                   /* offset 6, explicit padding */
    int32_t  pp_cmd;                       /* offset 8  */

    /* csp */
    int32_t  csp_cmd;                      /* offset 12 */

    /* csv */
    int32_t  csv_cmd;                      /* offset 16 */

    /* cst */
    int16_t  cst_cmd;                      /* offset 20 */

    /* home */
    int16_t  set_home_n35_en_flag;         /* offset 22 */

    /* observe */
    int32_t  obe_fieldbus_var1;            /* offset 24 */
    int32_t  obe_fieldbus_var2;            /* offset 28 */
    int32_t  obe_fieldbus_var3;            /* offset 32 */
    int32_t  obe_fieldbus_var4;            /* offset 36 */
    int32_t  obe_fieldbus_var5;            /* offset 40 */

} write_data_region_t;

typedef struct __attribute__((packed, aligned(4))) st_dirct_access_data
{
    read_data_region_t rd_region;
    write_data_region_t wd_region;
}direct_access_data_t;

typedef struct	__attribute__((packed, aligned(4))) st_home_ext_info
{
    
   
    uint16_t      ZSEL    : 1;  
    uint16_t      rsv:15;                                                    // Z capture signal select | 0/main encoder, 1/aux encoder
}home_ext_info_t;

typedef union __attribute__((packed, aligned(4)))
{
	uint16_t			all;
	home_ext_info_t	bit; 
}u_home_ext_info;


typedef struct	__attribute__((packed, aligned(4))) st_ecat_ext_info
{
    
   
    uint32_t      save_flash    : 1;  
    uint32_t      cmd_esi       : 1;  /* 1: enable EtherCAT CSP command estimation (written by main core) */
    uint32_t      csp_pos_sync_en: 1;  /* 1: align CSP target to actual position on every servo enable */
    uint32_t      rsv:29;                                                    // Z capture signal select | 0/main encoder, 1/aux encoder
}ecat_ext_info_t;

typedef union __attribute__((packed, aligned(4)))//不知道是不是加了对齐，导致算出来大小是4字节
{
	uint32_t			all;
	ecat_ext_info_t                 bit; 
}u_ecat_ext_info;


typedef struct __attribute__((packed, aligned(4))) st_read_cfg_data_region
{
    //pp
    uint16_t pcmd_dir;
    uint16_t pcmd_src;
    
    uint16_t modbusByteRev;
    
    
    uint16_t main_core_ready;
    
    //modbus
    uint16_t sf_mb_ad_or;
    uint16_t dip_switch;
  
    //home
    u_home_ext_info home_ext;

    //touch: [7:0]=probe1 IO position, [15:8]=probe2 IO position, 0xFF=invalid
    uint16_t touch_probe_cfg_io;

    u_ecat_ext_info ecat_ext;

    uint16_t enc_sel_cfg;
    uint16_t pos_cmp1_num;
    uint16_t pos_cmp2_num;

    //uint16_t sdo_flash;
}read_cfg_data_region_t;

typedef struct __attribute__((packed, aligned(4))) st_direct_access_cfg_data
{
    read_cfg_data_region_t rd_region;
}direct_access_cfg_data_t;

/*-----------------------------------------------------------------------------
 *  -> 
 *
 * 
 *
 * err  32 bit
 * " + " seqlock
 *
 * 
 *---------------------------------------------------------------------------*/
typedef struct st_fieldbus_shm_status
{
    uint16_t err;          /* offset 0  : [31:16]=, [15:0]= */
    //uint16_t link_state;   /* offset 4  : 0= 1= 2= */
    //uint16_t err_cnt;      /* offset 6  :  */
    //uint16_t bus_type;     /* offset 8  : fieldbus_type_en/ */
    //uint16_t heartbeat;    /* offset 10 :  publish  */
} fieldbus_shm_status_t;

#define         EVENT_PT_BUF_SIZE                            64

typedef struct __attribute__((packed, aligned(4)))  st_pos_time_buffer
{
    byte_queue_t queue;
    uint16_t     buf_sts;
    int32_t      pos_cmd[EVENT_PT_BUF_SIZE];
} pos_time_buffer_t; /* Sequential queue only. Do not insert into middle. */


#define MAX_EN_PKT_QUEUE_SIZE               8
#define	EN_MAX_PACKET_LEN                 512						// buf

#define MAX_EN_MBX_QUEUE_SIZE             MAX_EN_PKT_QUEUE_SIZE
#define MAX_EN_PDU_QUEUE_SIZE             MAX_EN_PKT_QUEUE_SIZE

typedef union __attribute__((packed, aligned(4)))
{
  uint16_t ALL;
  struct 
  {
    uint16_t Region:4;
    uint16_t Len:12;
  }BIT;
}RN_DEBUGINFO;


typedef struct __attribute__((packed, aligned(4)))
{
  RN_DEBUGINFO Info;
  int8_t Data[EN_MAX_PACKET_LEN];
}ST_RNDEBUGDATA;

typedef struct __attribute__((packed, aligned(4))) 
{
    byte_queue_t   queue;
    uint16_t       item_size;
    uint16_t       item_capacity;
    
    uint8_t    firstInQueue; /**< \brief First in Queue*/
    uint8_t    lastInQueue; /**< \brief Last in Queue*/
    uint16_t    maxQueueSize; 

    ST_RNDEBUGDATA St_Data[MAX_EN_PKT_QUEUE_SIZE];
}ST_PACKETBUF_INFO;

typedef struct __attribute__((packed, aligned(4))) 
{
    ST_PACKETBUF_INFO Pkt_Info;
}ST_RNMAILBOX_HDL;

typedef struct __attribute__((packed, aligned(4))) 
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

const volatile ST_RNMAILBOX_HDL* getMbxRxBufCtl();
const volatile ST_RNMAILBOX_HDL* getMbxTxBufCtl();
const volatile ST_RNPDU_HDL* getPlotPdoCtl();

const volatile ST_PACKETBUF_INFO* getMbxTxBufInfo();
const volatile ST_PACKETBUF_INFO* getMbxRxBufInfo();
const volatile ST_PACKETBUF_INFO* getPlotPdoInfo();

ST_RNDEBUGDATA * PacketQueue_GetFreeItem(ST_PACKETBUF_INFO *pQueue);
uint8_t PacketQueue_CommitFreeItem(ST_PACKETBUF_INFO *pQueue);

ST_RNDEBUGDATA * GetOutOfPduQueue(ST_PACKETBUF_INFO * pQueue);
uint8_t PutInPduQue(int8_t *pPdu, int8_t Region,uint16_t len,ST_PACKETBUF_INFO *pQueue);

ST_RNDEBUGDATA * GetFreeInPduQue(ST_PACKETBUF_INFO *pQueue);
uint8_t CommitInPduQue(int8_t Region,uint16_t len,ST_PACKETBUF_INFO *pQueue);
DRIVER_FOOTER

#endif
