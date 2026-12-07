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
//#include "app_alarm_clock.h"
//#include "misc_ringbuffer.h"
#include "misc_queue.h"
#include "inter_save_param.h"

#ifdef __cplusplus
extern "C" {
#endif


#define FRAME_MAX_LEN	(512)
#define FRAME_HEAD_LEN	(6)
#define FRAME_SDO_LEN   (8)

#define INTER_OPCODE_SDO_RAM		(0X00)
#define INTER_OPCODE_SDO_FRAM		(0X01)
#define INTER_OPCODE_TPDO_START		(0X02)
#define INTER_OPCODE_TPDO_STOP		(0X03)
#define INTER_OPCODE_TPDO_FRAME		(0X04)


#define INTER_OPCODE_ABORT			(0XFF)


typedef enum inter_ecode
{
	INTER_ECODE_SUCESS				=	(uint16_t)0x0000,


	INTER_ECODE_AXIS_NOT_MATCH		=	(uint16_t)0x1000,
	INTER_ECODE_FRAME_INCOMPELTE	=	(uint16_t)0x1001,
	INTER_ECODE_OPCODE_UNKNOWN		=	(uint16_t)0x1002,


}inter_ecode_t;

#pragma pack(1)

typedef struct inter_frame_head
{
	uint8_t axis_id;
	uint8_t opcode;

	uint16_t len;

	union
	{
		struct
		{
			uint16_t pdo_index : 9;
			uint16_t rsvd      : 3;
			uint16_t cotype    : 4;

		}bits;
		uint16_t all;
	}CO;

}inter_frame_head_t;

typedef struct inter_frame
{
	inter_frame_head_t head;

	uint8_t date[FRAME_MAX_LEN - FRAME_HEAD_LEN];

}inter_frame_t;


#pragma pack()         //end pack


//typedef struct inter_slave
//{
	
//	hal_device_t *p_usb;

//	//app_alarm_clock_t alarm;
	
//	//sdo in
//	inter_frame_t *p_sdo_in;
//	uint32_t receive_len;
	
//	//sdo out
//	inter_frame_t *p_sdo_out;
//	uint32_t sdo_buflen;
	
//	//pdo out
//	inter_frame_t *p_tpdo;
//	uint32_t tpdo_buflen;

//	//queue
//	byte_queue_t queue;
	
//	bool     tpdo_start;		//flag for start
//	uint16_t tpdo_buffer_size;	//queue length
//	bool     tpdo_send;			//flag for send
//	uint16_t tpdo_status;		//status 0:close 1:open
//	uint16_t tpdo_interval;		//Data needs to be spaced several cycles apart
//	uint16_t tpdo_period;		//Store several cycles of data
//	uint16_t tpdo_cnt_inter;
//	uint16_t tpdo_cnt_per;

//	int16_t  tpdo_nmappings;	//max tpdo mapping
//	uint16_t tpdo_size;			//one pack size
//	uint16_t tpdo_len;			//one pack * period
//	uint16_t tpdo_maxpack;		//506/pdo_size
	
//	inter_save_param_t save;	//save the parameters
	
//}inter_slave_t;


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
	byte_queue_t *p_queue;

	bool     tpdo_start;		//flag for start
	bool     tpdo_send;			//flag for send
	uint16_t tpdo_buffer_size;	//queue length
	uint16_t tpdo_status;		//status 0:close 1:open
	uint16_t tpdo_interval;		//Data needs to be spaced several cycles apart
	uint16_t tpdo_period;		//Store several cycles of data
	uint16_t tpdo_cnt_inter;
	uint16_t tpdo_cnt_per;

	int16_t  tpdo_nmappings;	//max tpdo mapping
	uint16_t tpdo_size;			//one pack size
	uint16_t tpdo_pack_len;		//one pack * period
	uint16_t tpdo_maxpack;		//506/pdo_size

	struct inter_slave_ops *ops;//the slave operation functions

}inter_slave_data_t;


typedef struct inter_slave_ops
{
	
	bool(*sdo_is_ready)(struct inter_slave_data *m_slave);
	int16_t(*sdo_receive)(struct inter_slave_data *m_slave);
	int16_t(*sdo_respond)(struct inter_slave_data *m_slave);

	int16_t(*rpdo_process)(struct inter_slave_data *m_slave);
	int16_t(*tpdo_process)(struct inter_slave_data *m_slave);
	int16_t(*tpdo_send)(struct inter_slave_data *m_slave,uint8_t axis_id);

}inter_slave_ops_t;

//extern inter_slave_t ginter_slave;
extern inter_slave_data_t ginter_slaves[2];
extern inter_save_param_t gsave; 

int16_t inter_slaves_init(void);
int16_t inter_slaves_sdo_process(inter_slave_data_t *m_slave,uint8_t axis_id);
int16_t inter_slaves_pdo_process(inter_slave_data_t *m_slave,uint8_t axis_id);
int16_t inter_slaves_pdo_send(inter_slave_data_t *m_slave,uint8_t axis_id);



#ifdef __cplusplus
}
#endif

#endif
