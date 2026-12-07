#include "hal_usb.h"
#include "inter_slave.h"
#include "misc_config.h"
#include "misc_assert.h"
#include "board.h"
#include "inter_objaccess.h"
//#include "app_alarm_clock.h"
//#include "hal_fram.h"
#include "hal_interface.h"

MISC_DEFINE_THIS_MODULE("INTER_SLAVE")

extern hal_device_ptr_t		gdev_group;

//inter_slave_t				ginter_slave;
inter_slave_data_t			ginter_slaves[2];
inter_save_param_t			gsave; 

static byte_queue_t         squeue[2];


inter_pdo_mapping_t			TPDO_MAPPING[TPDO_MAX_MAPPINGS];

__attribute__((section(".noncacheable"))) uint8_t tpdo_cache[64];
__attribute__((section(".noncacheable"))) uint8_t queue_cache[4096];

#define SDO_SEND_MAX_RETRY	(300)


static bool    _debug_sdo_is_ready(struct inter_slave_data *m_slave);
static int16_t _debug_sdo_receive(struct inter_slave_data *m_slave);
static int16_t _debug_sdo_respond(struct inter_slave_data *m_slave);

static int16_t _debug_tpdo_process(struct inter_slave_data *m_slave);
static int16_t _debug_tpdo_send(struct inter_slave_data *m_slave,uint8_t axis_id);

static inter_slave_ops_t _slave_ops[] = 
{
	{
		.sdo_is_ready = _debug_sdo_is_ready,
		.sdo_receive  = _debug_sdo_receive,
		.sdo_respond  = _debug_sdo_respond,

		.rpdo_process = NULL,
		.tpdo_process = _debug_tpdo_process,
		.tpdo_send    = _debug_tpdo_send,

	},
	{
		.sdo_is_ready = NULL,
		.sdo_receive  = NULL,
		.sdo_respond  = NULL,

		.rpdo_process = NULL,
		.tpdo_process = NULL,
		.tpdo_send    = NULL,

	},

};


static void _slave_frame_abort(inter_frame_t *m_in,inter_frame_t *m_out,uint8_t m_axis,uint16_t ecode)
{
	(void)m_in;
	m_out->head.axis_id			= m_axis;
	m_out->head.opcode			= INTER_OPCODE_ABORT;
	m_out->head.CO.all			= 0x0000;
	m_out->head.CO.bits.cotype	= 0x03;			//sdo reply
	m_out->date[0]				= (ecode & 0xFF);
	m_out->date[1]				= ((ecode >> 8 )& 0xFF);
	
	return;
}

//static int16_t _slave_send_sdo(inter_slave_t *m_slave)
//{
	
//	uint16_t retry = 0;

//	while (retry < SDO_SEND_MAX_RETRY) 
//	{
//		if(hal_usb_write_data(m_slave->p_usb, (uint8_t*)m_slave->p_sdo_out, m_slave->p_sdo_out->head.len) == SERVO_OK)
//		{
//			break;
//		}
//		else 
//		{
//			board_delay_us(1);
//			retry++;
//		}
//	}
	
//	return SERVO_OK;
//}

//static int16_t _slave_send_tpdo(void *m_slave)
//{
//	inter_slave_t *p_slave = (inter_slave_t *)m_slave;
//	uint16_t retry = 0;

//	while (retry < SDO_SEND_MAX_RETRY) 
//	{
//		if(hal_usb_write_data(p_slave->p_usb, (uint8_t*)p_slave->p_tpdo, p_slave->p_tpdo->head.len) == SERVO_OK)
//		{
//			return SERVO_OK;
//		}
//		else 
//		{
//			board_delay_us(1);
//			retry++;
//		}
//	}
	
//	return SERVO_NG;
//}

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
 * slave init
 *
 *
 * @param[in] m_slave     = slave
 * @return    rtn
 */
//int16_t inter_slave_init(inter_slave_t *m_slave)
//{

//	int16_t rtn;
//	MISC_ASSERT(m_slave != NULL);
	
//	m_slave->p_usb = hal_device_find(DEV_NAME_USB);
	
//	if(m_slave->p_usb == NULL)
//	{
//		return  SERVO_NG;
//	}

//	rtn = hal_usb_get_write_ptr(m_slave->p_usb,(uint8_t **)&m_slave->p_sdo_out, \
//									&m_slave->sdo_buflen, HAL_USB_BUF_TYPE_SDO);
//	if(rtn != SERVO_OK)
//	{
//		goto exit;
//	}

//	rtn = hal_usb_get_write_ptr(m_slave->p_usb,(uint8_t **)&m_slave->p_tpdo, \
//									&m_slave->tpdo_buflen, HAL_USB_BUF_TYPE_PDO);
//	if(rtn != SERVO_OK)
//	{
//		goto exit;
//	}


//	m_slave->p_sdo_in = NULL;
//	m_slave->receive_len     = 0;

//	//ringbuf
//	//mr_ringbuf_init(&m_slave->ringbuf, ring_cache, FRAME_MAX_LEN);

//	//queue
//	queue_init(&m_slave->queue, queue_cache, sizeof(queue_cache),true);

//	//tpdo parameters default
//	m_slave->tpdo_send       = false;
//	m_slave->tpdo_buffer_size = 0;
//	m_slave->tpdo_status     = 1;
//	m_slave->tpdo_interval   = 0;
//	m_slave->tpdo_period     = 10;
//	m_slave->tpdo_cnt_inter  = 0;
//	m_slave->tpdo_cnt_per    = 0;

//	inter_save_init(&m_slave->save);

//	//rtn = app_alarm_clock_init(&m_slave->alarm);

//exit:
//	return rtn;

//}




//int16_t inter_slave_sdo_process(inter_slave_t *m_slave,uint8_t axis_id)
//{
//	int16_t rtn = SERVO_OK;
	
//	//check the usb frame
//	if(hal_usb_data_is_ready(m_slave->p_usb))
//	{
//		//get the frame from the usb module
//		rtn = hal_usb_read_data_ptr(m_slave->p_usb,(uint8_t **)&m_slave->p_sdo_in, &m_slave->receive_len);

//		if(rtn != SERVO_OK)
//		{
//			return rtn;
//		}
		
//		//axis id not match
//		if(m_slave->p_sdo_in->head.axis_id != axis_id)
//		{
//			//FIXME:if the protocol needs to support multi-axis,we should add processing function
//			_slave_frame_abort(m_slave->p_sdo_in,m_slave->p_sdo_out,axis_id,INTER_ECODE_AXIS_NOT_MATCH);
//			m_slave->p_sdo_out->head.len = 8;

//			//hal_usb_write_data(m_slave->p_usb, (uint8_t*)m_slave->p_sdo_out,m_slave->p_sdo_out->head.len);
//			_slave_send_sdo(m_slave);

//			return SERVO_OK;
//		}
		
//		//Frame data is incomplete
//		if(m_slave->receive_len != m_slave->p_sdo_in->head.len)
//		{
//			_slave_frame_abort(m_slave->p_sdo_in,m_slave->p_sdo_out,axis_id,INTER_ECODE_FRAME_INCOMPELTE);
//			m_slave->p_sdo_out->head.len = 8;

//			//hal_usb_write_data(m_slave->p_usb, (uint8_t*)m_slave->p_sdo_out,m_slave->p_sdo_out->head.len);
//			_slave_send_sdo(m_slave);

//			return SERVO_OK;
//		}
		

//		//get opcode
//		switch(m_slave->p_sdo_in->head.opcode) 
//		{
//			case INTER_OPCODE_SDO_RAM:
//			case INTER_OPCODE_SDO_FRAM:
//			{
//				uint8_t i;
//				//get how many sdo and handle
//				for(i = 0; \
//					i < (m_slave->p_sdo_in->head.len - FRAME_HEAD_LEN) / FRAME_SDO_LEN;\
//					i++)
//				{
//					//handle every sdo frame
//					inter_sdo_process(m_slave->p_sdo_in->head.opcode,\
//										(inter_sdo_structure_t*)&m_slave->p_sdo_in->date[0+i*FRAME_SDO_LEN],
//										(inter_sdo_structure_t*)&m_slave->p_sdo_out->date[0+i*FRAME_SDO_LEN]);
//				}

//				m_slave->p_sdo_out->head.axis_id = axis_id;
//				m_slave->p_sdo_out->head.opcode  = m_slave->p_sdo_in->head.opcode;
//				m_slave->p_sdo_out->head.CO.all  = 0x00;							//clear
//				m_slave->p_sdo_out->head.CO.bits.cotype = 0x03;
//				m_slave->p_sdo_out->head.len     = FRAME_HEAD_LEN + i *FRAME_SDO_LEN;

//				_slave_send_sdo(m_slave);

//			}
//			break;
//			case INTER_OPCODE_TPDO_START:
				
//				//get tpdo mapping
//				m_slave->tpdo_size = inter_sizeof_pdo(TX_PDO_OBJIDX, &m_slave->tpdo_nmappings,\
//														 TPDO_MAPPING, TPDO_MAX_MAPPINGS);
//				//get pdo send buffer length
//				m_slave->tpdo_len  = m_slave->tpdo_size * m_slave->tpdo_period;

//				//get pdo max pack count
//				m_slave->tpdo_maxpack = (FRAME_MAX_LEN - FRAME_HEAD_LEN) / m_slave->tpdo_len;

//				//response
//				m_slave->p_sdo_out->head.axis_id = axis_id;
//				m_slave->p_sdo_out->head.opcode  = m_slave->p_sdo_in->head.opcode;
//				m_slave->p_sdo_out->head.CO.all  = 0x00;							//clear
//				m_slave->p_sdo_out->head.CO.bits.cotype = 0x03;
//				m_slave->p_sdo_out->head.len     = FRAME_HEAD_LEN + 4;

//				m_slave->p_sdo_out->date[0]      = m_slave->tpdo_nmappings & 0xFF;
//				m_slave->p_sdo_out->date[1]      = (m_slave->tpdo_nmappings >> 8) & 0xFF;
//				m_slave->p_sdo_out->date[2]      = m_slave->tpdo_size & 0xFF;
//				m_slave->p_sdo_out->date[3]      = (m_slave->tpdo_size >> 8) & 0xFF;

//				_slave_send_sdo(m_slave);

//				if((m_slave->tpdo_size != 0) && (m_slave->tpdo_nmappings != -1))
//				{
//					//clear 
//					m_slave->p_tpdo->head.CO.all = 0;
//					m_slave->tpdo_start = true;
//				}

//			break;

//			case INTER_OPCODE_TPDO_STOP:
				
//				//close pdo
//				m_slave->tpdo_start = false;

//				//response
//				m_slave->p_sdo_out->head.axis_id = axis_id;
//				m_slave->p_sdo_out->head.opcode  = m_slave->p_sdo_in->head.opcode;
//				m_slave->p_sdo_out->head.CO.all  = 0x00;							//clear
//				m_slave->p_sdo_out->head.CO.bits.cotype = 0x03;
//				m_slave->p_sdo_out->head.len     = FRAME_HEAD_LEN + 4;

//				m_slave->p_sdo_out->date[0]      = m_slave->tpdo_nmappings & 0xFF;
//				m_slave->p_sdo_out->date[1]      = (m_slave->tpdo_nmappings >> 8) & 0xFF;
//				m_slave->p_sdo_out->date[2]      = m_slave->tpdo_size & 0xFF;
//				m_slave->p_sdo_out->date[3]      = (m_slave->tpdo_size >> 8) & 0xFF;

//				_slave_send_sdo(m_slave);
				
//				//clear status
//				m_slave->tpdo_cnt_inter = 0;
//				m_slave->tpdo_cnt_per   = 0;
//				//mr_ringbuf_reset(&m_slave->ringbuf);
//				reset_queue(&m_slave->queue);	//clear all data

//			break;
			
//			default:
//				_slave_frame_abort(m_slave->p_sdo_in,m_slave->p_sdo_out,axis_id,INTER_ECODE_OPCODE_UNKNOWN);
//				m_slave->p_sdo_out->head.len = 8;
//				_slave_send_sdo(m_slave);

//			break;
		
//		}

//	}

//	return SERVO_OK;

//}



//int16_t inter_slave_pdo_process(inter_slave_t *m_slave,uint8_t axis_id)
//{
//	(void)axis_id;
//	uint16_t count = 0;
//	if((m_slave->tpdo_status == 0x01) && (m_slave->tpdo_start == true))
//	{
//		m_slave->tpdo_cnt_inter++;
//		if(m_slave->tpdo_cnt_inter > m_slave->tpdo_interval)
//		{
//			m_slave->tpdo_cnt_inter = 0;
			

//			//fill the pdobuf
//			inter_tpdo_pack(tpdo_cache,m_slave->tpdo_nmappings,TPDO_MAPPING);

//			//push the pdo data into ringbuffer
//			//mr_ringbuf_write(&m_slave->ringbuf, tpdo_cache, m_slave->tpdo_size);
			
//			//availabe count > pdo pack size
//			if(get_queue_available_count(&m_slave->queue) >= m_slave->tpdo_size)
//			{	
//				enqueue(&m_slave->queue, tpdo_cache,m_slave->tpdo_size);
//			}

//			//idle && period end
//			if(!m_slave->tpdo_send)
//			{
				
//				m_slave->tpdo_buffer_size = get_queue_count(&m_slave->queue);
				
//				count = m_slave->tpdo_buffer_size/m_slave->tpdo_len;
//				if(count >= m_slave->tpdo_maxpack)
//				{
//					m_slave->tpdo_buffer_size = m_slave->tpdo_maxpack * m_slave->tpdo_len;
//				}

//				m_slave->tpdo_send = true;
//				m_slave->tpdo_cnt_per = 0;
//			}
			
//			/*
//			if(m_slave->tpdo_cnt_per >= m_slave->tpdo_period)
//			{
//				m_slave->tpdo_cnt_per = 0;
				
//				//pdo frame head information set
//				m_slave->p_tpdo->head.axis_id = axis_id;
//				m_slave->p_tpdo->head.opcode  = INTER_OPCODE_TPDO_FRAME;
//				m_slave->p_tpdo->head.CO.bits.pdo_index++;
//				m_slave->p_tpdo->head.CO.bits.cotype = 0x04;
//				//m_slave->p_tpdo->head.len     = FRAME_HEAD_LEN + m_slave->tpdo_size * m_slave->tpdo_period;
//				m_slave->p_tpdo->head.len     = FRAME_HEAD_LEN + m_slave->tpdo_len;

//				//pop the data from ringbuffer
//				//mr_ringbuf_read(&m_slave->ringbuf, &m_slave->p_tpdo->date[0], (m_slave->tpdo_size * m_slave->tpdo_period));
//				//dequeue(&m_slave->queue, &m_slave->p_tpdo->date[0], (m_slave->tpdo_size * m_slave->tpdo_period));
//				dequeue(&m_slave->queue, &m_slave->p_tpdo->date[0], m_slave->tpdo_len);
				
//				//send pdo after 10us
//				//app_set_alarm(&m_slave->alarm, m_slave, _slave_send_tpdo,US_TO_TIMEVAL(20),0);
				
//			}
//			*/

//			m_slave->tpdo_cnt_per++;

//		}
		
//	}
//#if 0
//	//else 
//	//{
//	//	//remain bytes handle
//	//	if(mr_ringbuf_get_data_size(&m_slave->ringbuf))
//	//	{
//	//		uint16_t remain_bytes = mr_ringbuf_get_data_size(&m_slave->ringbuf);
//	//		m_slave->p_tpdo->head.axis_id = axis_id;
//	//		m_slave->p_tpdo->head.opcode  = INTER_OPCODE_TPDO_FRAME;
//	//		m_slave->p_tpdo->head.CO.bits.pdo_index++;
//	//		m_slave->p_tpdo->head.CO.bits.cotype = 0x04;
//	//		m_slave->p_tpdo->head.len     = FRAME_HEAD_LEN + remain_bytes;

//	//		//FIXME:pop the data from ringbuffer
//	//		mr_ringbuf_read(&m_slave->ringbuf, &m_slave->p_tpdo->date[0], remain_bytes);
			
//	//		//send pdo after 10us
//	//		app_set_alarm(&m_slave->alarm, m_slave, _slave_send_tpdo,US_TO_TIMEVAL(10),0);

//	//		mr_ringbuf_reset(&m_slave->ringbuf);
//	//	}
//	//	return SERVO_OK;
//	//}
//#endif
//	return SERVO_OK;
//}


//int16_t inter_slave_pdo_send(inter_slave_t *m_slave,uint8_t axis_id)
//{

//	int16_t rtn = SERVO_OK;
	
//	if(m_slave->tpdo_send)
//	{

//		m_slave->p_tpdo->head.axis_id = axis_id;
//		m_slave->p_tpdo->head.opcode  = INTER_OPCODE_TPDO_FRAME;
//		m_slave->p_tpdo->head.CO.bits.pdo_index++;
//		m_slave->p_tpdo->head.CO.bits.cotype = 0x04;
//		m_slave->p_tpdo->head.len     = FRAME_HEAD_LEN + m_slave->tpdo_buffer_size;

//		if(m_slave->p_tpdo->head.len > 512)
//		{
//			rtn = SERVO_NG;
//		}
	
//		//get data
//		dequeue(&m_slave->queue,&m_slave->p_tpdo->date[0],m_slave->tpdo_buffer_size);
		
//		//send
//		rtn = _slave_send_tpdo(m_slave);
	
//		m_slave->tpdo_send = false;
//	}
	
//	return rtn; 
//}


//////////////////////////////////////////////////////new////////////////////////////////////////////////////////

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
	ginter_slaves[0].p_queue = &squeue[0];
	queue_init(ginter_slaves[0].p_queue, queue_cache, sizeof(queue_cache),true);
	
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


exit:
	return rtn;
}


int16_t inter_slaves_sdo_process(inter_slave_data_t *m_slave,uint8_t axis_id)
{
	int16_t rtn = SERVO_OK;
	
	//check the operation function pointer
	if((!m_slave->ops->sdo_is_ready)||\
	   (!m_slave->ops->sdo_receive) ||\
	   (!m_slave->ops->sdo_respond))
	{
		return SERVO_NG;
	}
	
	//check the usb frame
	if(m_slave->ops->sdo_is_ready(m_slave))
	{
		//get frame
		rtn = m_slave->ops->sdo_receive(m_slave);
	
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

			m_slave->ops->sdo_respond(m_slave);

			return SERVO_OK;
		}

		//Frame data is incomplete
		if(m_slave->rsdo_len != m_slave->p_sdo_in->head.len)
		{
			_slave_frame_abort(m_slave->p_sdo_in,m_slave->p_sdo_out,axis_id,INTER_ECODE_FRAME_INCOMPELTE);
			m_slave->p_sdo_out->head.len = 8;

			m_slave->ops->sdo_respond(m_slave);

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
										(inter_sdo_structure_t*)&m_slave->p_sdo_out->date[0+i*FRAME_SDO_LEN]);
				}

				m_slave->p_sdo_out->head.axis_id = axis_id;
				m_slave->p_sdo_out->head.opcode  = m_slave->p_sdo_in->head.opcode;
				m_slave->p_sdo_out->head.CO.all  = 0x00;							//clear
				m_slave->p_sdo_out->head.CO.bits.cotype = 0x03;
				m_slave->p_sdo_out->head.len     = FRAME_HEAD_LEN + i *FRAME_SDO_LEN;

				m_slave->ops->sdo_respond(m_slave);

			}
			break;
			case INTER_OPCODE_TPDO_START:
				
				//get tpdo mapping
				m_slave->tpdo_size = inter_sizeof_pdo(TX_PDO_OBJIDX, &m_slave->tpdo_nmappings,\
														 TPDO_MAPPING, TPDO_MAX_MAPPINGS);
				//get pdo send buffer length
				m_slave->tpdo_pack_len  = m_slave->tpdo_size * m_slave->tpdo_period;

				//get pdo max pack count
				m_slave->tpdo_maxpack = (FRAME_MAX_LEN - FRAME_HEAD_LEN) / m_slave->tpdo_pack_len;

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

				m_slave->ops->sdo_respond(m_slave);

				if((m_slave->tpdo_size != 0) && (m_slave->tpdo_nmappings != -1))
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
				m_slave->p_sdo_out->head.opcode  = m_slave->p_sdo_in->head.opcode;
				m_slave->p_sdo_out->head.CO.all  = 0x00;							//clear
				m_slave->p_sdo_out->head.CO.bits.cotype = 0x03;
				m_slave->p_sdo_out->head.len     = FRAME_HEAD_LEN + 4;

				m_slave->p_sdo_out->date[0]      = m_slave->tpdo_nmappings & 0xFF;
				m_slave->p_sdo_out->date[1]      = (m_slave->tpdo_nmappings >> 8) & 0xFF;
				m_slave->p_sdo_out->date[2]      = m_slave->tpdo_size & 0xFF;
				m_slave->p_sdo_out->date[3]      = (m_slave->tpdo_size >> 8) & 0xFF;

				m_slave->ops->sdo_respond(m_slave);
				
				//clear status
				m_slave->tpdo_cnt_inter = 0;
				m_slave->tpdo_cnt_per   = 0;
				reset_queue(m_slave->p_queue);	//clear all data

			break;
			
			default:
				_slave_frame_abort(m_slave->p_sdo_in,m_slave->p_sdo_out,axis_id,INTER_ECODE_OPCODE_UNKNOWN);
				m_slave->p_sdo_out->head.len = 8;
				m_slave->ops->sdo_respond(m_slave);

			break;
		
		}

	}

	return SERVO_OK;

}

int16_t inter_slaves_pdo_process(inter_slave_data_t *m_slave,uint8_t axis_id)
{

	(void)axis_id;
	int16_t rtn = SERVO_OK;
	if(m_slave->ops->tpdo_process)
	{
		rtn = m_slave->ops->tpdo_process(m_slave);
	}

	if(m_slave->ops->rpdo_process)
	{
		rtn = m_slave->ops->rpdo_process(m_slave);
	}
	
	return rtn;
}

int16_t inter_slaves_pdo_send(inter_slave_data_t *m_slave,uint8_t axis_id)
{
	int16_t rtn = SERVO_OK;

	if(m_slave->ops->tpdo_send)
	{
		rtn = m_slave->ops->tpdo_send(m_slave,axis_id);
	}

	return rtn;
}


static bool _debug_sdo_is_ready(struct inter_slave_data *m_slave)
{
	

	return hal_usb_data_is_ready(m_slave->p_dev);

}


static int16_t _debug_sdo_receive(struct inter_slave_data *m_slave)
{
	
	return hal_usb_read_data_ptr(m_slave->p_dev,(uint8_t **)&m_slave->p_sdo_in, &m_slave->rsdo_len);

}

static int16_t _debug_sdo_respond(struct inter_slave_data *m_slave)
{
	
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



static int16_t _debug_tpdo_process(struct inter_slave_data *m_slave)
{

	uint16_t count = 0;
	if((m_slave->tpdo_status == 0x01) && (m_slave->tpdo_start == true))
	{
		m_slave->tpdo_cnt_inter++;
		if(m_slave->tpdo_cnt_inter > m_slave->tpdo_interval)
		{
			m_slave->tpdo_cnt_inter = 0;
			
			//fill the pdobuf
			inter_tpdo_pack(tpdo_cache,m_slave->tpdo_nmappings,TPDO_MAPPING);
	
			//availabe count > pdo pack size
			if(get_queue_available_count(m_slave->p_queue) >= m_slave->tpdo_size)
			{	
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

	int16_t rtn = SERVO_OK;
	
	if(m_slave->tpdo_send)
	{

		m_slave->p_tpdo->head.axis_id = axis_id;
		m_slave->p_tpdo->head.opcode  = INTER_OPCODE_TPDO_FRAME;
		m_slave->p_tpdo->head.CO.bits.pdo_index++;
		m_slave->p_tpdo->head.CO.bits.cotype = 0x04;
		m_slave->p_tpdo->head.len     = FRAME_HEAD_LEN + m_slave->tpdo_buffer_size;

		if(m_slave->p_tpdo->head.len > 512)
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








