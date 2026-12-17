/**
 * @file    inetr_slave.h
 * @brief   servo slave
 * @author  zhang.dechong(zhang.dechong@googoltech.com)
 * @date    2024-10-3
 *
 * @attention
 * All rights reserved.</center></h2>
 *
 */
#ifndef __INTER_SLAVE_H
#define __INTER_SLAVE_H

#include "hal_device.h"

#include "inter_table.h"
#include "misc_config.h"

#ifdef __cplusplus
extern "C" {
#endif


#define FRAME_MAX_LEN	(512)
#define FRAME_HEAD_LEN	(8)
#define FRAME_SDO_LEN   (8)

#define INTER_OPCODE_SDO_RAM			(0x00)
#define INTER_OPCODE_SDO_FRAM			(0x01)
#define INTER_OPCODE_TPDO_START			(0x02)
#define INTER_OPCODE_TPDO_STOP			(0x03)
#define INTER_OPCODE_TPDO_FRAME			(0x04)
#define INTER_OPCODE_RPDO_FRAME			(0x05)
#define INTER_OPCODE_CLOSE_INT			(0x06)
#define INTER_OPCODE_OPEN_INT			(0x07)
#define INTER_OPCODE_OPER_MEMORIZER		(0X08)
#define INTER_OPCODE_RESET_CORE         (0X09)


#define INTER_OPCODE_ABORT				(0XFF)

//operation code for INTER_OPCODE_OPER_MEMORIZER
#define INTER_MEMORIZER_OPER_ERASE		(0x01)
#define INTER_MEMORIZER_OPER_READ		(0x02)
#define INTER_MEMORIZER_OPER_WRITE		(0x03)

//operation type for INTER_OPCODE_OPER_MEMORIZER
#define INTER_MEMORIZER_TYPE_VM			(0x00)
#define INTER_MEMORIZER_TYPE_FLASH		(0x01)
#define INTER_MEMORIZER_TYPE_FRAM		(0x02)

typedef enum inter_ecode
{
	INTER_ECODE_SUCESS		        =	(uint16_t)0,


	INTER_ECODE_AXIS_NOT_MATCH		=	(uint16_t)-1,
	INTER_ECODE_FRAME_INCOMPELTE	=	(uint16_t)-2,
	INTER_ECODE_OPCODE_UNKNOWN		=	(uint16_t)-3,
	INTER_ECODE_NOT_IN_STATE		=	(uint16_t)-4,
	INTER_ECODE_OPCODE_FAIL			=	(uint16_t)-5,

}inter_ecode_t;

#pragma pack(1)         //just for iar

typedef struct inter_frame_head
{

	uint8_t opcode;						//operation code
	uint8_t axis_id;					//axis id

	union
	{
		struct
		{
			uint16_t pdo_index : 9;
			uint16_t rsvd      : 3;
			uint16_t cotype    : 4;

		}bits;
		uint16_t all;
	}CO;								//canopen type

	uint16_t len;						//frame length
	uint16_t rtn;						//return value

}inter_frame_head_t;

typedef struct inter_frame
{
	inter_frame_head_t head;

	uint8_t date[FRAME_MAX_LEN - FRAME_HEAD_LEN];

}inter_frame_t;



typedef struct inter_flash_cmd
{

	uint16_t  cmd;			//read write erase
	uint16_t  type;			//falsh fram
	uint32_t  addr;			//the addr 
	uint32_t  len;			//length

}inter_flash_cmd_t;

#pragma pack()         //end pack

typedef enum inter_slaves_status
{
    INTER_SLAVES_IDLE    = 0,
    INTER_SLAVES_PROCESS = 1,
    INTER_SLAVES_RSP     = 2,
    
    
    INTER_SLAVE_RSVD     = 0xFFFF,
  
  
}inter_slaves_status_t;

typedef struct inter_slave_data
{
	hal_device_t *p_dev;

	//sdo rx
	inter_frame_t *p_sdo_in;
	uint32_t rsdo_len;

	//sdo tx
	inter_frame_t *p_sdo_out;
	uint32_t tsdo_len;

	//pdo rx
	inter_frame_t *p_rpdo;
	uint32_t rpdo_len;

	//pdo tx
	inter_frame_t *p_tpdo;
	uint32_t tpdo_len;
	
	//queue pointer
	//byte_queue_t *p_queue;

	uint32_t tpdo_entry;
	uint32_t rpdo_entry;
	inter_pdo_mapping_t *p_tpdo_mapping;
	inter_pdo_mapping_t *p_rpdo_mapping;

	int16_t  tpdo_nmappings;	//max tpdo mapping
	uint16_t tpdo_size;			//one pack size
	uint16_t tpdo_pack_len;		//one pack * period
	uint16_t tpdo_maxpack;		//506/pdo_size

	int16_t  rpdo_nmappings;	//max rpdo mapping
	uint16_t rpdo_size;			//one pack size
	uint16_t rpdo_pack_len;		//one pack * period
	uint16_t rpdo_maxpack;		//506/pdo_size

	bool     tpdo_start;		//flag for start
	bool     tpdo_send;			//flag for send
	uint16_t tpdo_buffer_size;	//queue length
	uint16_t tpdo_status;		//status 0:close 1:open
	uint16_t tpdo_interval;		//Data needs to be spaced several cycles apart
	uint16_t tpdo_period;		//Store several cycles of data
	uint16_t tpdo_cnt_inter;
	uint16_t tpdo_cnt_per;
        
    //for glink2 
    int16_t slave_status;

	struct inter_slave_ops *ops;//the slave operation functions

}inter_slave_data_t;


typedef struct inter_slave_ops
{
	
	bool(*sdo_is_ready)(struct inter_slave_data *m_slave,uint8_t axis_id);
	int16_t(*sdo_receive)(struct inter_slave_data *m_slave,uint8_t axis_id);
	int16_t(*sdo_respond)(struct inter_slave_data *m_slave,uint8_t axis_id);

	int16_t(*rpdo_process)(struct inter_slave_data *m_slave,uint8_t axis_id);
	int16_t(*tpdo_process)(struct inter_slave_data *m_slave,uint8_t axis_id);
	int16_t(*tpdo_send)(struct inter_slave_data *m_slave,uint8_t axis_id);
	int16_t(*pdo_reset)(struct inter_slave_data *m_slave,uint8_t axis_id);

}inter_slave_ops_t;


typedef struct inter_slave_mem_ops
{

	int16_t(*mem_erase)(uint32_t addr,uint32_t len);
	int16_t(*mem_read)(uint32_t addr, uint8_t *data,uint32_t len);
	int16_t(*mem_write)(uint32_t addr, const uint8_t *data,uint32_t len);
	int16_t(*mem_write_erase)(uint32_t addr, const uint8_t *data,uint32_t len);

}inter_slave_mem_ops_t;



extern inter_slave_data_t ginter_slave_glink; 
extern inter_slave_data_t ginter_slave_core;

int16_t inter_slaves_init(void);
int16_t inter_slaves_sdo_process(inter_slave_data_t *m_slave,uint8_t axis_id);
int16_t inter_slaves_pdo_process(inter_slave_data_t *m_slave,uint8_t axis_id);
int16_t inter_slaves_tpdo_process(inter_slave_data_t *m_slave,uint8_t axis_id);
int16_t inter_slaves_rpdo_process(inter_slave_data_t *m_slave,uint8_t axis_id);
int16_t inter_slaves_pdo_send(inter_slave_data_t *m_slave,uint8_t axis_id);



#ifdef __cplusplus
}
#endif

#endif
