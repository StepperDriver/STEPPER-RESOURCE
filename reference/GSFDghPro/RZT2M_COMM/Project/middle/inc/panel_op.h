#ifndef _PANEL_OP_H_
#define _PANEL_OP_H_

#include "d_bsp_api.h"
#include "objdef.h"
#include "d_common_data.h"

DRIVER_HEADER




#define PANEL_BTN_DITHERING_TIME			        15 //消抖30ms
#define PANEL_BTN_KEEP_ON_TIME_1s			        500 //长按1s
#define PANEL_BTN_KEEP_ON_TIME_2s			        1000 //长按2s
#define PANEL_BTN_KEEP_ON_TIME_4s			        1500 //长按3s
//#define PANEL_BTN_KEEP_ON_TIME_6s			        2000 //长按4s

#define PANEL_BTN_COUNT			                4

#define PANEL_BTN_LOGIC_MODE			0x0001
#define PANEL_BTN_LOGIC_MODE_MASK		0xFFFE

#define PANEL_BTN_LOGIC_SEL		2
#define PANEL_BTN_LOGIC_SEL_MASK	0xFFFD


#define PANEL_BTN_LOGIC_ADD		4
#define PANEL_BTN_LOGIC_ADD_MASK	0xFFFB

#define PANEL_BTN_LOGIC_RED		8
#define PANEL_BTN_LOGIC_RED_MASK	0xFFF7


#define PANEL_BTN_LOGIC_ENT		16
#define PANEL_BTN_LOGIC_ENT_MASK		0xFFEF

#define PANEL_BTN_LOGIC_ASSIGN	0x000F

//#define BTN_ENCODER_TIMER_INC	0x0100	
#define PANEL_BTN_LONG_TRING_BIT			8

#define PANEL_BTN_LOGIC_SHORTPRESS_FLAG	        0x1000
#define PANEL_BTN_LOGIC_LONGPRESS_FLAG	        0x2000
#define PANEL_BTN_LOGIC_LONG_LONGPRESS_FLAG	0x4000


#define PANEL_BTN_LOGIC_LONGPRESS_MASK	0xF000


#define PANEL_LED_STR_OFFET 0

#define PANEL_LED_0 0
#define PANEL_LED_1 1
#define PANEL_LED_2 2
#define PANEL_LED_3 3
#define PANEL_LED_4 4
#define PANEL_LED_5 5
#define PANEL_LED_6 6
#define PANEL_LED_7 7
#define PANEL_LED_8 8
#define PANEL_LED_9 9
#define PANEL_LED_A 10-PANEL_LED_STR_OFFET
#define PANEL_LED_B 11-PANEL_LED_STR_OFFET
#define PANEL_LED_C 12-PANEL_LED_STR_OFFET
#define PANEL_LED_D 13-PANEL_LED_STR_OFFET
#define PANEL_LED_E 14-PANEL_LED_STR_OFFET
#define PANEL_LED_F 15-PANEL_LED_STR_OFFET
#define PANEL_LED_G 16-PANEL_LED_STR_OFFET
#define PANEL_LED_H 17-PANEL_LED_STR_OFFET
#define PANEL_LED_I 18-PANEL_LED_STR_OFFET
#define PANEL_LED_J 19-PANEL_LED_STR_OFFET
#define PANEL_LED_K 20-PANEL_LED_STR_OFFET
#define PANEL_LED_L 21-PANEL_LED_STR_OFFET
#define PANEL_LED_M 22-PANEL_LED_STR_OFFET
#define PANEL_LED_N 23-PANEL_LED_STR_OFFET
#define PANEL_LED_O 24-PANEL_LED_STR_OFFET
#define PANEL_LED_P 25-PANEL_LED_STR_OFFET
#define PANEL_LED_Q 26-PANEL_LED_STR_OFFET
#define PANEL_LED_R 27-PANEL_LED_STR_OFFET
#define PANEL_LED_S 28-PANEL_LED_STR_OFFET
#define PANEL_LED_T 29-PANEL_LED_STR_OFFET
#define PANEL_LED_U 30-PANEL_LED_STR_OFFET
#define PANEL_LED_V 31-PANEL_LED_STR_OFFET
#define PANEL_LED_W 32-PANEL_LED_STR_OFFET
#define PANEL_LED_X 33-PANEL_LED_STR_OFFET
#define PANEL_LED_Y 34-PANEL_LED_STR_OFFET
#define PANEL_LED_Z 35-PANEL_LED_STR_OFFET
#define PANEL_LED_DOT 36-PANEL_LED_STR_OFFET

#define PANEL_LED_LLINE 37-PANEL_LED_STR_OFFET
#define PANEL_LED_MIDLINE 38-PANEL_LED_STR_OFFET
#define PANEL_LED_HLINE 39-PANEL_LED_STR_OFFET
#define PANEL_LED_BLANK 40-PANEL_LED_STR_OFFET
#define PANEL_LED_POSITIVE 41-PANEL_LED_STR_OFFET




#define TIMER_CYCLE_10MS	1
#define TIMER_CYCLE_50MS	2
#define TIMER_CYCLE_100MS	4

#define PANEL_BTN_FUNC_MODE		1
#define PANEL_BTN_FUNC_SEL		2
#define PANEL_BTN_FUNC_ADD		4
#define PANEL_BTN_FUNC_RED		8
#define PANEL_BTN_FUNC_ENT		16


#define PANEL_BTN_EVENT_NONE		0
#define PANEL_BTN_EVENT_MODE		1
#define PANEL_BTN_EVENT_NORMAL_ADD	2
#define PANEL_BTN_EVENT_FULL_ADD	3
#define PANEL_BTN_EVENT_QUICK_ADD	4
#define PANEL_BTN_EVENT_NORMAL_RED	5
#define PANEL_BTN_EVENT_FULL_RED	6
#define PANEL_BTN_EVENT_QUICK_RED	7
#define PANEL_BTN_EVENT_ACCESS	8
#define PANEL_BTN_EVENT_SEL	9
#define PANEL_BTN_EVENT_RESET	10
#define PANEL_BTN_EVENT_BTNCOMB_CHANGE	11




typedef enum en_hmi_para_area
{
	PANEL_PARA_AREA_SERVO_STS,
	PANEL_PARA_AREA_MONITORING,
	PANEL_PARA_AREA_MAINFUNC,
	PANEL_PARA_AREA_SUM
}hmi_para_area_e;

typedef enum en_hmi_display_code
{
  PANEL_PARA_DISPLAY_CMD_IDLE=0,
  PANEL_PARA_DISPLAY_CMD_CUR_MODE_STS,
  PANEL_PARA_DISPLAY_CMD_CUR_MODE_MAINFUNC,
  PANEL_PARA_DISPLAY_CMD_CUR_MODE_MONITORING,
  PANEL_PARA_DISPLAY_CMD_MAINFUNC_DATA_ID,
  PANEL_PARA_DISPLAY_CMD_MAINFUNC_DATA_SUB_ID,
  PANEL_PARA_DISPLAY_CMD_MAINFUNC_DATA_ID_SINGLE,
  PANEL_PARA_DISPLAY_CMD_MAINFUNC_DATA_SUB_ID_SINGLE,
  PANEL_PARA_DISPLAY_CMD_DATA_DEPTH_1,
  PANEL_PARA_DISPLAY_CMD_ERR,
  PANEL_PARA_DISPLAY_CMD_READ,
  PANEL_PARA_DISPLAY_CMD_WRITE_DONE,
}hmi_display_code_e;


#define PANEL_PARA_AREA_MONITORING_ID_SUM			65535

#define PANEL_PARA_AREA_SON_ID_SUM			255

typedef enum en_hmi_operation_sts
{
	PANEL_OPERATION_NONE = 0,
	PANEL_OPERATION_DISPLAY_PARA,
	PANEL_OPERATION_MAIN_FUNC,
        PANEL_OPERATION_MAIN_SEC_FUNC,
}hmi_operation_sts_e;


#define PANEL_SLOW_ADD_WINDOWS						1



#define PANEL_LED_LOGIC_A					0
#define PANEL_LED_LOGIC_B					1
#define PANEL_LED_LOGIC_C					2
#define PANEL_LED_LOGIC_D					3
#define PANEL_LED_LOGIC_E					4

#define PANEL_LED_CMD_A					0
#define PANEL_LED_CMD_B					1
#define PANEL_LED_CMD_C					2
#define PANEL_LED_CMD_D					3
#define PANEL_LED_CMD_E					4


#define PANEL_LED_DISPLAY_CMD_SUM			10

#define PANEL_LED_DIVIDE_DATA_SUM			11


#define PANEL_BTN_QUICK_ADD_STEP			10

#define PANEL_LED_BLINK_BIT0				0x0001
#define PANEL_LED_BLINK_BIT1				0x0002
#define PANEL_LED_BLINK_BIT2				0x0004
#define PANEL_LED_BLINK_BIT3				0x0008
#define PANEL_LED_BLINK_BIT4				0x0010

#define PANEL_LED_MAX_VALUE					9
#define PANEL_LED_MIN_VALUE					0

#define PANEL_LED_COUNT			                5
#define PANEL_LED_CURSYMBOL			                4

#define PANEL_SYMBOL_MINUS                              11
#define PANEL_SYMBOL_POSITIVE                           10


#define PANEL_LED_BLINK_TIMER			3

#define PANEL_DATA_WHOLE_ARR_CNT                12

#define PANEL_MIN_SEL_BIT                       1


#define PANEL_BTN_COUNT			                4

#define PANEL_USE_TIME_ADD_BASE                         2

typedef struct st_panel_api
{
     void (*pbtnCheckOut)(void *p_ctl);
}btn_api_t;


typedef struct st_panel_ctl
{
   uint16_t btn_logic_input;
   uint16_t btn_time_input;
   uint16_t keyInputTimer[PANEL_BTN_COUNT]; 
   uint16_t timer_flag;
   btn_api_t btn_api;
   void *p_middle_handle;
}btn_ctl_t;

typedef enum en_hmi_machine_state
{
  PANEL_BTN_ACCESS_DATA_DEPTH_0,//确认选择模式阶段
  PANEL_BTN_ACCESS_DEPTH_ID,//ID修改阶段
  PANEL_BTN_ACCESS_DATA_DEPTH_1,//数据索引1阶段
  PANEL_BTN_ACCESS_DATA_DEPTH_2,//数据索引2阶段，当然有才会显示出来
  PANEL_BTN_WRITE_DATA,
  PANEL_BTN_ACCESS_DATA_DEPTH_STS_ERROR,//显示状态阶段
  PANEL_BTN_ACCESS_DATA_ONLY_READ,//只读显示
  PANEL_BTN_ACCESS_DATA_WRITE_DONE,
  PANEL_BTN_MONITORING_DATA,
  PANEL_BTN_ACCESS_DATA_DEPTH_1_1//二段数据写完后进入
}hmi_machine_state_e;

typedef enum en_hmi_page_cnt
{
  HMI_PAFE_CNT_1,
  HMI_PAFE_CNT_2,
  HMI_PAFE_CNT_3
}hmi_page_cnt_e;

typedef enum en_hmi_btn_op
{
  PANEL_BTN_OP_SINGLE,
  PANEL_BTN_OP_MULTI,
}hmi_btn_op_e;

typedef struct st_min_hmi_cfg
{
	int16_t display_format;
        uint16_t time_clk_cnt;
}min_hmi_cfg_t;

typedef union un_data_context
{
  int8_t field[PANEL_DATA_WHOLE_ARR_CNT];
  int64_t all;
}data_context_u;

typedef struct st_hmi_data_info
{
        uint16_t m_index;
	data_context_u data_whole;
        data_context_u data_field;
	uint16_t ObjAccess;
	uint16_t dataType;
	uint8_t dataPage;
        uint8_t curSymbol;
        uint8_t changeSymbolBit;
        int8_t curSymbolBit;//从0开始
        uint16_t m_subindex;
        //OBJCONST TOBJECT OBJMEM * volatile pObjEntry;
        volatile void MBXMEM  *pVarPtr;
        volatile data_all_type tmpData;
        
        OBJCONST TOBJECT OBJMEM * volatile pObjEntry;
}hmi_data_info_t;

typedef union un_cur_obj_id
{
	struct {
		uint32_t array[8];
	}bit;

	int32_t all;
}cur_obj_id_u;

typedef struct st_min_hmi_api
{
  void (*hmi_display)(uint8_t *tx_buf);
}min_hmi_api_t;

typedef struct st_min_hmi_ctl
{
	const min_hmi_cfg_t *p_min_hmi_cfg;
        const min_hmi_api_t *p_min_hmi_api;
        
	uint16_t btn_time_input_post_process;
        
	uint16_t btn_click_flag;
	uint16_t btn_sel_click_flag;
        uint16_t btn_comb_click_flag;
        uint16_t btn_sel_combine;
	uint16_t btn_event;

	uint16_t operateSts;
	uint16_t accessAction;
        uint16_t accessActionOld;
        uint16_t accessErrCode;
	uint16_t cur_para_area;
	

	uint16_t slow_add_buffer;
	uint16_t slow_red_buffer;
        
	cur_obj_id_u mot_para_id;
	cur_obj_id_u main_para_id;
        cur_obj_id_u main_para_id_buf;
        
        cur_obj_id_u subindex_para_id;
        cur_obj_id_u subindex_para_id_buf;
        
	hmi_data_info_t dataInfo;

	uint16_t selValid;
	uint16_t selCurBit;
	uint16_t selCount;
	uint16_t displayCmd[PANEL_LED_DISPLAY_CMD_SUM];
        uint16_t dataIdSelOp;
        uint16_t timer_distributor;
        
        uint16_t blink_count;
        uint16_t blink_flag;
        uint32_t dataDivide[PANEL_LED_DIVIDE_DATA_SUM];
        
        int16_t axisId;
        
        uint16_t time_cnt[2];
        
        
        uint8_t timer_flag_2ms;
        uint8_t timer_flag_2ms_action;
        uint8_t timer_flag_100ms;
        uint8_t timer_flag_100m_action;
        uint8_t ledSegment8[PANEL_LED_COUNT+1];
        uint8_t curPage;
        
        btn_ctl_t btn_ctl;
}min_hmi_ctl_t;

typedef struct st_hmi_instance
{
    res_device_t com_dev;
    void * m_hmi_ctl;
    min_hmi_cfg_t m_hmi_cfg;
    min_hmi_api_t m_hmi_api;
}hmi_instance_t;


extern min_hmi_ctl_t ghmi_ctl;

void btnCheckOut(void *);
void btnCheckOutIdle(void *);

void btnEventProvide(min_hmi_ctl_t *p_ctl);
void btnEventConsumer(min_hmi_ctl_t *p_ctl);

void hmi_process(min_hmi_ctl_t *p_ctl);
void hmi_runtime_bind(hmi_instance_t *p_instance);
void hmi_init(hmi_instance_t *p_instance);
void panelLedDisplay(min_hmi_ctl_t *p_ctl);
void decToSeg(min_hmi_ctl_t *p_ctl, int32_t dec);
void led1SegDisPlay(uint8_t * tx_buf);
void led5SegDisPlay(uint8_t * tx_buf);
DRIVER_FOOTER

#endif
