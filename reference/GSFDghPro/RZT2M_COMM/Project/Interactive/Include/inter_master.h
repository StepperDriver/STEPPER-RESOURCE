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

#include "misc_basic.h"
#include "hal_device.h"
#include "inter_objaccess.h"

#ifdef __cplusplus
extern "C" {
#endif

#define FRAME_MAX_LEN	(512)
#define FRAME_HEAD_LEN	(8)
#define FRAME_SDO_LEN   (8)

#define INTER_OPCODE_SDO_RAM			(0X00)
#define INTER_OPCODE_SDO_FRAM			(0X01)
#define INTER_OPCODE_TPDO_START			(0X02)
#define INTER_OPCODE_TPDO_STOP			(0X03)
#define INTER_OPCODE_TPDO_FRAME			(0X04)
#define INTER_OPCODE_RPDO_FRAME			(0x05)
#define INTER_OPCODE_CLOSE_INT			(0x06)
#define INTER_OPCODE_OPEN_INT			(0x07)
#define INTER_OPCODE_OPER_MEMORIZER		(0X08)
#define INTER_OPCODE_RESET_CORE         (0X09)

#define INTER_OPCODE_ABORT			(0XFF)

#define INTER_COTYPE_EMC			(0x01)
#define INTER_COTYPE_SDO_RE			(0x02)
#define INTER_COTYPE_SDO_RS			(0x03)
#define INTER_COTYPE_TXPDO			(0x04)
#define INTER_COTYPE_RXPDO			(0x05)
#define INTER_COTYPE_TXPDO_RE       (0x06)
#define INTER_COTYPE_RXPDO_RE       (0x07)
#define INTER_COTYPE_SDO_INFO       (0x08)


// #define INTER_MAX_DELAY_COUNT		(600)
#define INTER_MAX_DELAY_COUNT		(1000) // 600可能会超时，增加到1000

typedef enum inter_ecode
{
	INTER_ECODE_SUCESS              =	(uint16_t)0x0000,


	INTER_ECODE_AXIS_NOT_MATCH		=	(uint16_t)0x1000,
	INTER_ECODE_FRAME_INCOMPELTE    =	(uint16_t)0x1001,
	INTER_ECODE_OPCODE_UNKNOWN		=	(uint16_t)0x1002,
	INTER_ECODE_MAPING_WRONG		=	(uint16_t)0x1003,

}inter_ecode_t;


#pragma pack(1)

typedef struct inter_frame_head
{

	uint8_t opcode;
	uint8_t axis_id;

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

	uint16_t len;
	uint16_t rtn;

}inter_frame_head_t;

typedef struct inter_frame
{
	inter_frame_head_t head;

	uint8_t date[FRAME_MAX_LEN - FRAME_HEAD_LEN];

}inter_frame_t;


#pragma pack()         //end pack


typedef struct inter_master_data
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
	

	struct inter_master_ops *ops;

}inter_master_data_t;


typedef struct inter_master_ops
{

	bool(*sdo_is_ready)(struct inter_master_data *m_master,uint8_t axis_id);
	int16_t(*sdo_read)(struct inter_master_data *m_master,uint8_t axis_id);
	int16_t(*sdo_write)(struct inter_master_data *m_master,uint8_t axis_id);


}inter_master_ops_t;

extern inter_master_data_t ginter_master;


int16_t inter_master_init(void);
int16_t inter_master_sdo_ram_write(inter_master_data_t *m_master,inter_sdo_structure_t *sdo_cmd,uint8_t count,uint8_t axis_id);
int16_t inter_master_sdo_fram_write(inter_master_data_t *m_master,inter_sdo_structure_t *sdo_cmd,uint8_t count,uint8_t axis_id);

int16_t inter_master_sdo_read(inter_master_data_t *m_master,inter_sdo_structure_t **sdo_cmd,uint8_t *count,uint8_t axis_id);
int16_t inter_master_pdo_start(inter_master_data_t *m_master,uint8_t axis_id);
int16_t inter_master_pdo_stop(inter_master_data_t *m_master,uint8_t axis_id);
int16_t inter_master_pdo_mapping(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t slot_addr,uint8_t slot_size,uint8_t axis_id);


int16_t inter_master_write_one_bytes(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t data,uint8_t axis_id);
int16_t inter_master_write_two_bytes(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t data,uint8_t axis_id);
int16_t inter_master_write_four_bytes(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t data,uint8_t axis_id);

int16_t inter_master_write_one_bytes_fram(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t data,uint8_t axis_id);
int16_t inter_master_write_two_bytes_fram(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t data,uint8_t axis_id);
int16_t inter_master_write_four_bytes_fram(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t data,uint8_t axis_id);


int16_t inter_master_read_bytes(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t *data,uint8_t axis_id);
int16_t inter_master_read_bytes_fram(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t *data,uint8_t axis_id);


int16_t inter_master_txpdo(inter_master_data_t *m_master,uint8_t *p_data,uint32_t count,uint8_t axis_id);
int16_t inter_master_rxpdo(inter_master_data_t *m_master,uint8_t *p_data,uint32_t count,uint8_t axis_id);
int16_t inter_master_txpdo_offset(inter_master_data_t *m_master,uint8_t *p_data,uint32_t offset,uint32_t count,uint8_t axis_id);
int16_t inter_master_rxpdo_offset(inter_master_data_t *m_master,uint8_t *p_data,uint32_t offset,uint32_t count,uint8_t axis_id);


#ifdef __cplusplus
}
#endif

#endif

