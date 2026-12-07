#include "hal_usb.h"
#include "inter_slave.h"
#include "misc_config.h"
#include "misc_assert.h"
#include "board.h"
#include "inter_objaccess.h"
#include "hal_interface.h"
#include "app_servo_driver.h"
#include "inter_firmware.h"
#include "app_virtual_memory.h"

//MISC_DEFINE_THIS_MODULE("INTER_SLAVE")

extern hal_device_ptr_t		gdev_group;
extern app_servo_driver_t gservo_driver;

#define SDO_SEND_MAX_RETRY	(300)

inter_slave_data_t			ginter_slaves[2];
inter_save_param_t			gsave; 

static byte_queue_t         squeue;

static inter_pdo_mapping_t	D_TPDO_MAPPING[TPDO_MAX_MAPPINGS];
static inter_pdo_mapping_t	D_RPDO_MAPPING[TPDO_MAX_MAPPINGS];
static inter_pdo_mapping_t	C_TPDO_MAPPING[TPDO_MAX_MAPPINGS];
static inter_pdo_mapping_t	C_RPDO_MAPPING[TPDO_MAX_MAPPINGS];

//for debug 
__attribute__((section(".noncacheable"))) uint8_t tpdo_cache[64];
__attribute__((section(".noncacheable"))) uint8_t queue_cache[4096];

//for core
//__attribute__((section(".noncacheable"))) uint8_t core_tpdo_cache[512];
//__attribute__((section(".noncacheable"))) uint8_t core_rpdo_cache[512];

static bool    _debug_sdo_is_ready(struct inter_slave_data *m_slave,uint8_t axis_id);
static int16_t _debug_sdo_receive(struct inter_slave_data *m_slave,uint8_t axis_id);
static int16_t _debug_sdo_respond(struct inter_slave_data *m_slave,uint8_t axis_id);
static int16_t _debug_tpdo_process(struct inter_slave_data *m_slave,uint8_t axis_id);
static int16_t _debug_tpdo_send(struct inter_slave_data *m_slave,uint8_t axis_id);
static int16_t _debug_pdo_reset(struct inter_slave_data *m_slave,uint8_t axis_id);

static bool    _core_sdo_is_ready(struct inter_slave_data *m_slave,uint8_t axis_id);
static int16_t _core_sdo_receive(struct inter_slave_data *m_slave,uint8_t axis_id);
static int16_t _core_sdo_respond(struct inter_slave_data *m_slave,uint8_t axis_id);
static int16_t _core_rpdo_process(struct inter_slave_data *m_slave,uint8_t axis_id);
static int16_t _core_tpdo_process(struct inter_slave_data *m_slave,uint8_t axis_id);
static int16_t _core_pdo_reset(struct inter_slave_data *m_slave,uint8_t axis_id);


//uint8_t rpdo_cache[64];


static inter_slave_ops_t _slave_ops[] = 
{
	{
		.sdo_is_ready = _debug_sdo_is_ready,
		.sdo_receive  = _debug_sdo_receive,
		.sdo_respond  = _debug_sdo_respond,

		.rpdo_process = NULL,
		.tpdo_process = _debug_tpdo_process,
		.tpdo_send    = _debug_tpdo_send,

		.pdo_reset    = _debug_pdo_reset,

	},
	{
		.sdo_is_ready = _core_sdo_is_ready,
		.sdo_receive  = _core_sdo_receive,
		.sdo_respond  = _core_sdo_respond,

		.rpdo_process = _core_rpdo_process,
		.tpdo_process = _core_tpdo_process,
		.tpdo_send    = NULL,
		.pdo_reset    = _core_pdo_reset,

	},

};


static void _slave_frame_abort(inter_frame_t *m_in,inter_frame_t *m_out,uint8_t m_axis,uint16_t ecode)
{
	(void)m_in;
	m_out->head.axis_id			= m_axis;
	m_out->head.opcode			= INTER_OPCODE_ABORT;
	m_out->head.CO.all			= 0x0000;
	m_out->head.CO.bits.cotype	= 0x03;			//sdo reply
	m_out->head.rtn             = ecode;

	
	return;
}

static void _slave_frame_success(inter_frame_t *m_in,inter_frame_t *m_out,uint8_t m_axis,uint8_t opcode)
{
	(void)m_in;
	m_out->head.axis_id			= m_axis;
	m_out->head.opcode			= opcode;
	m_out->head.CO.all			= 0x0000;
	m_out->head.CO.bits.cotype	= 0x03;			//sdo reply
	m_out->head.rtn             = INTER_ECODE_SUCESS;

	return;
}

static int16_t _slaves_send_tpdo(inter_slave_data_t *m_slave)
{

	uint16_t retry = 0;

	while (retry < SDO_SEND_MAX_RETRY) 
	{
		if(hal_usb_write_data(m_slave->p_dev, (uint8_t*)m_slave->p_tpdo, m_slave->p_tpdo->head.len) == SERVO_OK)
		{
			return SERVO_OK;
		}
		else 
		{
			board_delay_us(1);
			retry++;
		}
	}
	
	return SERVO_NG;
}

/**
 * This function init the driver slaves
 *
 * @param[in] void
 */
int16_t inter_slaves_init(void)
{
	int16_t rtn = SERVO_OK;

	//set the ops pointer
	for(uint16_t i = 0; i < MISC_ARRAY_NUM(ginter_slaves);i++)
	{
		ginter_slaves[i].ops = &_slave_ops[i];
	}

	//first debug slave,get usb dev
	ginter_slaves[0].p_dev = hal_device_find(DEV_NAME_USB);

	if(ginter_slaves[0].p_dev == NULL)
	{
		return  SERVO_NG;
	}
	
	rtn = hal_usb_get_write_ptr(ginter_slaves[0].p_dev,(uint8_t **)&ginter_slaves[0].p_sdo_out,\
									&ginter_slaves[0].tsdo_len, HAL_USB_BUF_TYPE_SDO);

	if(rtn != SERVO_OK)
	{
		goto exit;
	}

	rtn = hal_usb_get_write_ptr(ginter_slaves[0].p_dev,(uint8_t **)&ginter_slaves[0].p_tpdo, \
									&ginter_slaves[0].tpdo_len, HAL_USB_BUF_TYPE_PDO);
	if(rtn != SERVO_OK)
	{
		goto exit;
	}

	//queue
	ginter_slaves[0].p_queue = &squeue;
	queue_init(ginter_slaves[0].p_queue, queue_cache, sizeof(queue_cache),true);
	
	//default pdo entry
	ginter_slaves[0].tpdo_entry = D_TX_PDO_OBJIDX;
	ginter_slaves[0].rpdo_entry = D_RX_PDO_OBJIDX;
	ginter_slaves[0].p_tpdo_mapping = D_TPDO_MAPPING;
	ginter_slaves[0].p_rpdo_mapping = D_RPDO_MAPPING;
	//default len
	ginter_slaves[0].p_sdo_in = NULL;
	ginter_slaves[0].rsdo_len = 0;
	ginter_slaves[0].p_rpdo   = NULL;
	ginter_slaves[0].rpdo_len = 0;

	//tpdo parameters default
	ginter_slaves[0].tpdo_send       = false;
	ginter_slaves[0].tpdo_buffer_size= 0;
	ginter_slaves[0].tpdo_status     = 1;
	ginter_slaves[0].tpdo_interval   = 0;
	ginter_slaves[0].tpdo_period     = 10;
	ginter_slaves[0].tpdo_cnt_inter  = 0;
	ginter_slaves[0].tpdo_cnt_per    = 0;

	//secod debug slave,get core dev
	ginter_slaves[1].p_dev = hal_device_find(DEV_NAME_CORE_COM);

	if(ginter_slaves[1].p_dev == NULL)
	{
		return  SERVO_NG;
	}
	
	rtn = hal_core_get_region_ptr(ginter_slaves[1].p_dev, (uint8_t **)&ginter_slaves[1].p_sdo_out,\
									&ginter_slaves[1].tsdo_len, HAL_CORE_COM_PTR_SDO_TX);
	if(rtn != SERVO_OK)
	{
		goto exit;
	}

	memset(ginter_slaves[1].p_sdo_out,0,ginter_slaves[1].tsdo_len);

	rtn = hal_core_get_region_ptr(ginter_slaves[1].p_dev, (uint8_t **)&ginter_slaves[1].p_sdo_in,\
									&ginter_slaves[1].rsdo_len, HAL_CORE_COM_PTR_SDO_RX);
	if(rtn != SERVO_OK)
	{
		goto exit;
	}

	memset(ginter_slaves[1].p_sdo_in,0,ginter_slaves[1].rsdo_len);

	rtn = hal_core_get_region_ptr(ginter_slaves[1].p_dev,(uint8_t **)&ginter_slaves[1].p_tpdo, \
									&ginter_slaves[1].tpdo_len, HAL_CORE_COM_PTR_PDO_TX);
	if(rtn != SERVO_OK)
	{
		goto exit;
	}

	memset(ginter_slaves[1].p_tpdo,0,ginter_slaves[1].tpdo_len);

	rtn = hal_core_get_region_ptr(ginter_slaves[1].p_dev,(uint8_t **)&ginter_slaves[1].p_rpdo, \
									&ginter_slaves[1].rpdo_len, HAL_CORE_COM_PTR_PDO_RX);
	if(rtn != SERVO_OK)
	{
		goto exit;
	}

	memset(ginter_slaves[1].p_rpdo,0,ginter_slaves[1].rpdo_len);

	//default pdo entry
	ginter_slaves[1].tpdo_entry		= C_TX_PDO_OBJIDX;
	ginter_slaves[1].rpdo_entry		= C_RX_PDO_OBJIDX;
	ginter_slaves[1].p_tpdo_mapping = C_TPDO_MAPPING;
	ginter_slaves[1].p_rpdo_mapping = C_RPDO_MAPPING;

	//tpdo parameters default
	ginter_slaves[1].tpdo_send       = false;
	ginter_slaves[1].tpdo_buffer_size= 0;
	ginter_slaves[1].tpdo_status     = 1;
	ginter_slaves[1].tpdo_interval   = 0;
	ginter_slaves[1].tpdo_period     = 10;
	ginter_slaves[1].tpdo_cnt_inter  = 0;
	ginter_slaves[1].tpdo_cnt_per    = 0;

exit:
	return rtn;
}

/**
 *
 * This function is used to process sdo frame
 *
 * @param[in] m_slave   = interactive slaves pointer
 * @param[in] axis_id	= the id of axis
 */
int16_t inter_slaves_sdo_process(inter_slave_data_t *m_slave,uint8_t axis_id)
{
	int16_t rtn = SERVO_OK;
    int16_t len = 0;

	//FIXME:get the servo states
	uint16_t status = gservo_driver.servo_state[axis_id].status_word.all & SERVO_STATUS_SERVO_MASK;
	
	//check the operation function pointer
	if((!m_slave->ops->sdo_is_ready)||\
	   (!m_slave->ops->sdo_receive) ||\
	   (!m_slave->ops->sdo_respond))
	{
		return SERVO_NG;
	}
	
	//check the usb frame
	if(m_slave->ops->sdo_is_ready(m_slave,axis_id))
	{
		//get frame
		rtn = m_slave->ops->sdo_receive(m_slave,axis_id);
	
		if(rtn != SERVO_OK)
		{
			return rtn;
		}

		//axis id not match
		if(m_slave->p_sdo_in->head.axis_id != axis_id)
		{
			//If the protocol needs to support multi-axis,we should add processing function
			_slave_frame_abort(m_slave->p_sdo_in,m_slave->p_sdo_out,axis_id,INTER_ECODE_AXIS_NOT_MATCH);
			m_slave->p_sdo_out->head.len = 8;

			m_slave->ops->sdo_respond(m_slave,axis_id);

			return SERVO_OK;
		}

		//Frame data is incomplete
		if(m_slave->rsdo_len != m_slave->p_sdo_in->head.len)
		{
			_slave_frame_abort(m_slave->p_sdo_in,m_slave->p_sdo_out,axis_id,INTER_ECODE_FRAME_INCOMPELTE);
			m_slave->p_sdo_out->head.len = 8;

			m_slave->ops->sdo_respond(m_slave,axis_id);

			return SERVO_OK;
		}

		//get opcode
		switch(m_slave->p_sdo_in->head.opcode) 
		{
			case INTER_OPCODE_SDO_RAM:
			case INTER_OPCODE_SDO_FRAM:
			{
				uint8_t i;
				//get how many sdo and handle
				for(i = 0; \
					i < (m_slave->p_sdo_in->head.len - FRAME_HEAD_LEN) / FRAME_SDO_LEN;\
					i++)
				{
					//handle every sdo frame
					inter_sdo_process(m_slave->p_sdo_in->head.opcode,\
										(inter_sdo_structure_t*)&m_slave->p_sdo_in->date[0+i*FRAME_SDO_LEN],
										(inter_sdo_structure_t*)&m_slave->p_sdo_out->date[0+i*FRAME_SDO_LEN],status);
				}

				m_slave->p_sdo_out->head.axis_id = axis_id;
				m_slave->p_sdo_out->head.opcode  = m_slave->p_sdo_in->head.opcode;
				m_slave->p_sdo_out->head.CO.all  = 0x00;							//clear
				m_slave->p_sdo_out->head.CO.bits.cotype = 0x03;
				m_slave->p_sdo_out->head.len     = FRAME_HEAD_LEN + i *FRAME_SDO_LEN;

				m_slave->ops->sdo_respond(m_slave,axis_id);

			}
			break;
			case INTER_OPCODE_TPDO_START:
				
				//DONE:clear status reset pdo 
				if(m_slave->ops->pdo_reset != NULL)
				{
					m_slave->ops->pdo_reset(m_slave,axis_id);
				}
				
				
				//FIXME:check the servo state
#ifdef INTER_OPEN_STATE_PROTECT
				if((status == SERVO_STATUS_SERVO_ON) || (status == SERVO_STATUS_SERVO_OP))
				{
					_slave_frame_abort(m_slave->p_sdo_in,m_slave->p_sdo_out,axis_id,INTER_ECODE_NOT_IN_STATE);
					m_slave->p_sdo_out->head.len = 8;

					m_slave->ops->sdo_respond(m_slave,axis_id);

					return SERVO_OK;
				}
#endif
				//get tpdo mapping
				m_slave->tpdo_size = inter_sizeof_pdo(m_slave->tpdo_entry, &m_slave->tpdo_nmappings,\
														 m_slave->p_tpdo_mapping, TPDO_MAX_MAPPINGS);
				//get pdo send buffer length
				m_slave->tpdo_pack_len  = m_slave->tpdo_size * m_slave->tpdo_period;

				//get pdo max pack count
				m_slave->tpdo_maxpack = (FRAME_MAX_LEN - FRAME_HEAD_LEN) / m_slave->tpdo_pack_len;

				//get rpdo mapping
				m_slave->rpdo_size = inter_sizeof_pdo(m_slave->rpdo_entry, &m_slave->rpdo_nmappings,\
														 m_slave->p_rpdo_mapping, TPDO_MAX_MAPPINGS);

				//response
				m_slave->p_sdo_out->head.axis_id = axis_id;
				m_slave->p_sdo_out->head.opcode  = m_slave->p_sdo_in->head.opcode;
				m_slave->p_sdo_out->head.CO.all  = 0x00;							//clear
				m_slave->p_sdo_out->head.CO.bits.cotype = 0x03;
				m_slave->p_sdo_out->head.len     = FRAME_HEAD_LEN + 4;

				m_slave->p_sdo_out->date[0]      = m_slave->tpdo_nmappings & 0xFF;
				m_slave->p_sdo_out->date[1]      = (m_slave->tpdo_nmappings >> 8) & 0xFF;
				m_slave->p_sdo_out->date[2]      = m_slave->tpdo_size & 0xFF;
				m_slave->p_sdo_out->date[3]      = (m_slave->tpdo_size >> 8) & 0xFF;

				m_slave->ops->sdo_respond(m_slave,axis_id);

				if(((m_slave->tpdo_size != 0) && (m_slave->tpdo_nmappings != -1)) || 
				   ((m_slave->rpdo_size != 0) && (m_slave->rpdo_nmappings != -1)))
				{
					//clear 
					m_slave->p_tpdo->head.CO.all = 0;
					m_slave->tpdo_start = true;
				}



			break;

			case INTER_OPCODE_TPDO_STOP:

				//close pdo
				m_slave->tpdo_start = false;

				//response
				m_slave->p_sdo_out->head.axis_id = axis_id;
				m_slave->p_sdo_out->head.opcode  = INTER_OPCODE_TPDO_STOP;
				m_slave->p_sdo_out->head.CO.all  = 0x00;							//clear
				m_slave->p_sdo_out->head.CO.bits.cotype = 0x03;
				m_slave->p_sdo_out->head.len     = FRAME_HEAD_LEN + 4;

				m_slave->p_sdo_out->date[0]      = m_slave->tpdo_nmappings & 0xFF;
				m_slave->p_sdo_out->date[1]      = (m_slave->tpdo_nmappings >> 8) & 0xFF;
				m_slave->p_sdo_out->date[2]      = m_slave->tpdo_size & 0xFF;
				m_slave->p_sdo_out->date[3]      = (m_slave->tpdo_size >> 8) & 0xFF;

				m_slave->ops->sdo_respond(m_slave,axis_id);
				
				//DONE:clear status reset pdo 
				if(m_slave->ops->pdo_reset != NULL)
				{
					m_slave->ops->pdo_reset(m_slave,axis_id);
				}

			break;
			case INTER_OPCODE_CLOSE_INT:

				//TODO:ADD the close interrupt interface
				rtn = hal_sysctl_disable_interrupt(gdev_group.p_stsctrl);

				if(rtn != SERVO_OK)
				{
					_slave_frame_abort(m_slave->p_sdo_in,m_slave->p_sdo_out,axis_id,INTER_ECODE_OPCODE_FAIL);

				}
				else 
				{
					_slave_frame_success(m_slave->p_sdo_in,m_slave->p_sdo_out,axis_id,INTER_OPCODE_CLOSE_INT);
				}

				m_slave->p_sdo_out->head.len = 8;
				m_slave->ops->sdo_respond(m_slave,axis_id);

			break;
			case INTER_OPCODE_OPEN_INT:

				//TODO:ADD the open interrupt interface
				rtn = hal_sysctl_enable_interrupt(gdev_group.p_stsctrl);
				if(rtn != SERVO_OK)
				{
					_slave_frame_abort(m_slave->p_sdo_in,m_slave->p_sdo_out,axis_id,INTER_ECODE_OPCODE_FAIL);

				}
				else 
				{
					_slave_frame_success(m_slave->p_sdo_in,m_slave->p_sdo_out,axis_id,INTER_OPCODE_OPEN_INT);
				}

				m_slave->p_sdo_out->head.len = 8;
				m_slave->ops->sdo_respond(m_slave,axis_id);
			break;
			case INTER_OPCODE_OPER_MEMORIZER:
			{

				//TODO:erase write read
				inter_flash_cmd_t *p_cmd = (inter_flash_cmd_t *)&m_slave->p_sdo_in->date[0];

				if(p_cmd->type == INTER_MEMORIZER_TYPE_FLASH)
				{
					//Close all interrupt
					hal_sysctl_disable_interrupt(gdev_group.p_stsctrl);
				}
				
				switch (p_cmd->cmd) 
				{

					case INTER_MEMORIZER_OPER_ERASE:
						//if(p_cmd->type == INTER_MEMORIZER_TYPE_FLASH)
						//{
						//	//rtn = hal_sflash_erase_sector(gdev_group.p_flash, p_cmd->addr, p_cmd->len);
						//}
						//else
						//{
						//	rtn = SERVO_NG;
						//}
                        rtn = SERVO_OK;
					break;

					case INTER_MEMORIZER_OPER_READ:
                        if(p_cmd->type == INTER_MEMORIZER_TYPE_VM)
                        {
                            rtn = app_virtual_memory_read(p_cmd->addr,&m_slave->p_sdo_out->date[sizeof(inter_flash_cmd_t)],p_cmd->len);
                        }
                        else if(p_cmd->type == INTER_MEMORIZER_TYPE_FLASH)
						{
							rtn = hal_sflash_read(gdev_group.p_flash, p_cmd->addr,&m_slave->p_sdo_out->date[sizeof(inter_flash_cmd_t)],p_cmd->len);
						}
                        else  if (p_cmd->type == INTER_MEMORIZER_TYPE_FRAM) 
						{
							rtn = hal_fram_read(gdev_group.p_fram,p_cmd->addr,&m_slave->p_sdo_out->date[sizeof(inter_flash_cmd_t)],p_cmd->len,axis_id);
						}
                        else 
						{
							rtn = SERVO_NG;
						}
					break;

					case INTER_MEMORIZER_OPER_WRITE:
                        if(p_cmd->type == INTER_MEMORIZER_TYPE_VM)
						{
                            rtn = app_virtual_memory_write(p_cmd->addr,&m_slave->p_sdo_in->date[sizeof(inter_flash_cmd_t)],p_cmd->len);
						}
                        else if(p_cmd->type == INTER_MEMORIZER_TYPE_FLASH)
						{
							//rtn = hal_sflash_write(gdev_group.p_flash, p_cmd->addr,&m_slave->p_sdo_in->date[sizeof(inter_flash_cmd_t)],p_cmd->len);
                            rtn = hal_sflash_erase_write(gdev_group.p_flash, p_cmd->addr,&m_slave->p_sdo_in->date[sizeof(inter_flash_cmd_t)],p_cmd->len);
						}
                        else  if (p_cmd->type == INTER_MEMORIZER_TYPE_FRAM) 
						{
							rtn = hal_fram_write(gdev_group.p_fram,p_cmd->addr,&m_slave->p_sdo_in->date[sizeof(inter_flash_cmd_t)],p_cmd->len,axis_id);
						}
                        else 
						{
							rtn = SERVO_NG;
						}
					break;

					default:
						rtn = SERVO_NG;
					break;
				
				}
				
				if(p_cmd->type == INTER_MEMORIZER_TYPE_FLASH)
				{
					//Open all interrupt
					hal_sysctl_enable_interrupt(gdev_group.p_stsctrl);
				}

				if(rtn != SERVO_OK)
				{
					_slave_frame_abort(m_slave->p_sdo_in,m_slave->p_sdo_out,axis_id,INTER_ECODE_OPCODE_FAIL);

					m_slave->p_sdo_out->head.len = 8;
					m_slave->ops->sdo_respond(m_slave,axis_id);

				}
				else 
				{
					if(p_cmd->cmd == INTER_MEMORIZER_OPER_READ)
					{

						m_slave->p_sdo_out->head.axis_id = axis_id;
						m_slave->p_sdo_out->head.opcode  = m_slave->p_sdo_in->head.opcode;
						m_slave->p_sdo_out->head.CO.all  = 0x00;
						m_slave->p_sdo_out->head.CO.bits.cotype = 0x03;
						m_slave->p_sdo_out->head.len     = FRAME_HEAD_LEN + sizeof(inter_flash_cmd_t) + p_cmd->len;
						memcpy(m_slave->p_sdo_out->date,m_slave->p_sdo_in->date,sizeof(inter_flash_cmd_t));
						m_slave->ops->sdo_respond(m_slave,axis_id);

					}
					else 
					{
						_slave_frame_success(m_slave->p_sdo_in,m_slave->p_sdo_out,axis_id,INTER_OPCODE_OPER_MEMORIZER);
						m_slave->p_sdo_out->head.len = 8;
						m_slave->ops->sdo_respond(m_slave,axis_id);
					}

				}

			}

			break;

            case INTER_OPCODE_RESET_CORE:
                //TODO:reset core
				_slave_frame_success(m_slave->p_sdo_in,m_slave->p_sdo_out,axis_id,m_slave->p_sdo_in->head.opcode);
				m_slave->p_sdo_out->head.len = 8;
                m_slave->ops->sdo_respond(m_slave,axis_id);

                hal_sysctl_reset(gdev_group.p_stsctrl, 0);

            break;

            case INTER_OPCODE_READ_ATTR:
			{

                len = inter_read_attr(&m_slave->p_sdo_out->date[0],(FRAME_MAX_LEN - FRAME_HEAD_LEN));

				m_slave->p_sdo_out->head.axis_id = axis_id;
				m_slave->p_sdo_out->head.opcode  = m_slave->p_sdo_in->head.opcode;
				m_slave->p_sdo_out->head.CO.all  = 0x00;							//clear
				m_slave->p_sdo_out->head.CO.bits.cotype = 0x03;
				m_slave->p_sdo_out->head.len     = FRAME_HEAD_LEN + len;

				m_slave->ops->sdo_respond(m_slave,axis_id);

			}
            break;

			default:
				_slave_frame_abort(m_slave->p_sdo_in,m_slave->p_sdo_out,axis_id,INTER_ECODE_OPCODE_UNKNOWN);
				m_slave->p_sdo_out->head.len = 8;
				m_slave->ops->sdo_respond(m_slave,axis_id);

			break;
		
		}

	}

	return SERVO_OK;

}

/**
 *
 * This function is used to process pdo frame
 *
 * @param[in] m_slave   = interactive slaves pointer
 * @param[in] axis_id	= the id of axis
 */
int16_t inter_slaves_pdo_process(inter_slave_data_t *m_slave,uint8_t axis_id)
{

	(void)axis_id;
	int16_t rtn = SERVO_OK;

	if(m_slave->ops->rpdo_process)
	{
		rtn = m_slave->ops->rpdo_process(m_slave,axis_id);
	}

	if(m_slave->ops->tpdo_process)
	{
		rtn = m_slave->ops->tpdo_process(m_slave,axis_id);
	}
	return rtn;
}


/**
 *
 * This function is used to process rpdo frame
 *
 * @param[in] m_slave   = interactive slaves pointer
 * @param[in] axis_id	= the id of axis
 */
int16_t inter_slaves_rpdo_process(inter_slave_data_t *m_slave,uint8_t axis_id)
{

	(void)axis_id;

	if(m_slave->ops->rpdo_process)
	{
		return m_slave->ops->rpdo_process(m_slave,axis_id);
	}
	
	return SERVO_OK;
}

/**
 *
 * This function is used to process tpdo frame
 *
 * @param[in] m_slave   = interactive slaves pointer
 * @param[in] axis_id	= the id of axis
 */
int16_t inter_slaves_tpdo_process(inter_slave_data_t *m_slave,uint8_t axis_id)
{

	(void)axis_id;

	if(m_slave->ops->tpdo_process)
	{
		return m_slave->ops->tpdo_process(m_slave,axis_id);
	}
	
	return SERVO_OK;
}

/**
 *
 * This function is used to send pdo frame
 *
 * @param[in] m_slave   = interactive slaves pointer
 * @param[in] axis_id	= the id of axis
 */
int16_t inter_slaves_pdo_send(inter_slave_data_t *m_slave,uint8_t axis_id)
{
	int16_t rtn = SERVO_OK;

	if(m_slave->ops->tpdo_send)
	{
		rtn = m_slave->ops->tpdo_send(m_slave,axis_id);
	}

	return rtn;
}

//debug usb communcation---------------------------------------------------------
static bool _debug_sdo_is_ready(struct inter_slave_data *m_slave,uint8_t axis_id)
{
	
	(void)axis_id;
	return hal_usb_data_is_ready(m_slave->p_dev);

}


static int16_t _debug_sdo_receive(struct inter_slave_data *m_slave,uint8_t axis_id)
{
	(void)axis_id;
	return hal_usb_read_data_ptr(m_slave->p_dev,(uint8_t **)&m_slave->p_sdo_in, &m_slave->rsdo_len);

}

static int16_t _debug_sdo_respond(struct inter_slave_data *m_slave,uint8_t axis_id)
{
	(void)axis_id;
	uint16_t retry = 0;

	while (retry < SDO_SEND_MAX_RETRY) 
	{
		if(hal_usb_write_data(m_slave->p_dev, (uint8_t*)m_slave->p_sdo_out, m_slave->p_sdo_out->head.len) == SERVO_OK)
		{
			break;
		}
		else 
		{
			board_delay_us(1);
			retry++;
		}
	}
	
	return SERVO_OK;
}


//volatile uint8_t test1 = 0;
static int16_t _debug_tpdo_process(struct inter_slave_data *m_slave,uint8_t axis_id)
{
	(void)axis_id;
	uint16_t count = 0;
	if((m_slave->tpdo_status == 0x01) && (m_slave->tpdo_start == true))
	{
		m_slave->tpdo_cnt_inter++;
		if(m_slave->tpdo_cnt_inter > m_slave->tpdo_interval)
		{
			m_slave->tpdo_cnt_inter = 0;
			
			//fill the pdobuf
			inter_tpdo_pack(tpdo_cache,m_slave->tpdo_nmappings,m_slave->p_tpdo_mapping);
	
			//availabe count > pdo pack size
			if(get_queue_available_count(m_slave->p_queue) >= m_slave->tpdo_size)
			{	
				m_slave->p_queue->bMutex = false;
				enqueue(m_slave->p_queue, tpdo_cache,m_slave->tpdo_size);
			}

			//idle && period end
			if(!m_slave->tpdo_send)
			{
				
				m_slave->tpdo_buffer_size = get_queue_count(m_slave->p_queue);
				
				count = m_slave->tpdo_buffer_size/m_slave->tpdo_pack_len;
				if(count >= m_slave->tpdo_maxpack)
				{
					m_slave->tpdo_buffer_size = m_slave->tpdo_maxpack * m_slave->tpdo_pack_len;
				}

				m_slave->tpdo_send = true;
				m_slave->tpdo_cnt_per = 0;
			}
			
			m_slave->tpdo_cnt_per++;

		}
		
	}

	return SERVO_OK;
}


static int16_t _debug_tpdo_send(struct inter_slave_data *m_slave,uint8_t axis_id)
{
	(void)axis_id;
	int16_t rtn = SERVO_OK;

	if(m_slave->tpdo_send)
	{

		m_slave->p_tpdo->head.axis_id = axis_id;
		m_slave->p_tpdo->head.opcode  = INTER_OPCODE_TPDO_FRAME;
		m_slave->p_tpdo->head.CO.bits.pdo_index++;
		m_slave->p_tpdo->head.CO.bits.cotype = 0x04;
		m_slave->p_tpdo->head.len     = FRAME_HEAD_LEN + m_slave->tpdo_buffer_size;

		if(m_slave->p_tpdo->head.len > FRAME_MAX_LEN)
		{
			rtn = SERVO_NG;
		}
	
		//get data
		dequeue(m_slave->p_queue,&m_slave->p_tpdo->date[0],m_slave->tpdo_buffer_size);
		
		//send
		rtn = _slaves_send_tpdo(m_slave);

		m_slave->tpdo_send = false;
	}
	
	return rtn; 

}

static int16_t _debug_pdo_reset(struct inter_slave_data *m_slave,uint8_t axis_id)
{
	(void)axis_id;
	m_slave->tpdo_cnt_inter = 0;
	m_slave->tpdo_cnt_per   = 0;
	if(m_slave->p_queue != NULL)
	{
		reset_queue(m_slave->p_queue);	//clear all data
	}
	
	m_slave->tpdo_nmappings = 0;
	m_slave->rpdo_nmappings = 0;
	memset(m_slave->p_tpdo,0,m_slave->tpdo_len);
	memset(m_slave->p_rpdo,0,m_slave->rpdo_len);

	return SERVO_OK;
}


//core communcation--------------------------------------------------------

static bool _core_sdo_is_ready(struct inter_slave_data *m_slave,uint8_t axis_id)
{
	(void)axis_id;
	return hal_core_data_is_ready(m_slave->p_dev);
}


static int16_t _core_sdo_receive(struct inter_slave_data *m_slave,uint8_t axis_id)
{
	(void)axis_id;
	return hal_core_read_data_ptr(m_slave->p_dev,(uint8_t **)&m_slave->p_sdo_in, &m_slave->rsdo_len);
}


static int16_t _core_sdo_respond(struct inter_slave_data *m_slave,uint8_t axis_id)
{
	(void)axis_id;
	hal_core_write_data(m_slave->p_dev, (uint8_t*)m_slave->p_sdo_out, m_slave->p_sdo_out->head.len);
	hal_core_set_sdo_vaild(m_slave->p_dev);

	return SERVO_OK;
}

static int16_t _core_tpdo_process(struct inter_slave_data *m_slave,uint8_t axis_id)
{


	if((m_slave->tpdo_status == 0x01) && (m_slave->tpdo_start == true))
	{
		m_slave->p_tpdo->head.axis_id = axis_id;
		m_slave->p_tpdo->head.opcode  = INTER_OPCODE_TPDO_FRAME;
		m_slave->p_tpdo->head.CO.bits.pdo_index++;
		m_slave->p_tpdo->head.CO.bits.cotype = 0x04;
		m_slave->p_tpdo->head.len     = FRAME_HEAD_LEN + m_slave->tpdo_buffer_size;

		//fill the pdobuf
		inter_tpdo_pack(m_slave->p_tpdo->date,m_slave->tpdo_nmappings,m_slave->p_tpdo_mapping);
	}

	return SERVO_OK;
}

static int16_t _core_rpdo_process(struct inter_slave_data *m_slave,uint8_t axis_id)
{

	(void)axis_id;
	
	if((m_slave->tpdo_status == 0x01) && (m_slave->tpdo_start == true))
	{
		inter_rpdo_unpack(m_slave->p_rpdo->date,m_slave->rpdo_nmappings,m_slave->p_rpdo_mapping);
	}

	return SERVO_OK;
}

static int16_t _core_pdo_reset(struct inter_slave_data *m_slave,uint8_t axis_id)
{
	(void)axis_id;
	m_slave->tpdo_cnt_inter = 0;
	m_slave->tpdo_cnt_per   = 0;
	if(m_slave->p_queue != NULL)
	{
		reset_queue(m_slave->p_queue);	//clear all data
	}

	m_slave->tpdo_nmappings = 0;
	m_slave->rpdo_nmappings = 0;

	memset(m_slave->p_tpdo,0,m_slave->tpdo_len);
	memset(m_slave->p_rpdo,0,m_slave->rpdo_len);

	return SERVO_OK;
}

