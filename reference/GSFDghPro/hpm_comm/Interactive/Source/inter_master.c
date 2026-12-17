#include "inter_master.h"
#include "misc_config.h"
#include "hal_core_com.h"

//the example 
//inter_sdo_structure_t sdo_buffer;

//sdo_buffer.command.all = 0x40;
//sdo_buffer.index.all   = 0x2000;
//sdo_buffer.subindex    = 0x01;
//sdo_buffer.data.all    = 0;

//inter_master_sdo_ram_send(&ginter_master,&sdo_buffer,1,0);
//inter_sdo_structure_t *psdo_buffer = NULL;
//uint8_t count = 0;
	
//while(inter_master_sdo_read(&ginter_master,&psdo_buffer, &count, 0) != SERVO_OK) 
//{
//	;
//}

#define MTX_INTERLOCK_ENABLE (0)

#if MTX_INTERLOCK_ENABLE
#include "su_mutex.h"
static struct mtx s_mtx_inter;
#define MTX_INTERNAL_INIT() mtx_init(&s_mtx_inter, NULL, MUTEX_TYPE_BINARY, 10)
#define MTX_INTERNAL_LOCK() mtx_lock(&s_mtx_inter)
#define MTX_INTERNAL_UNLOCK() mtx_unlock(&s_mtx_inter)
#else
#define MTX_INTERNAL_INIT() 
#define MTX_INTERNAL_LOCK() 
#define MTX_INTERNAL_UNLOCK() 
#endif

inter_master_data_t ginter_master;


static bool _core_sdo_is_ready(struct inter_master_data *m_master,uint8_t axis_id);
static int16_t _core_sdo_read(struct inter_master_data *m_master,uint8_t axis_id);
static int16_t _core_sdo_write(struct inter_master_data *m_master,uint8_t axis_id);

static inter_master_ops_t _master_ops = 
{
	.sdo_is_ready = _core_sdo_is_ready,
	.sdo_read  = _core_sdo_read,
	.sdo_write  = _core_sdo_write,
};

int16_t inter_master_init(void)
{

	int16_t rtn = SERVO_OK;

	ginter_master.p_dev = hal_device_find(DEV_NAME_CORE_COM);

	if(ginter_master.p_dev == NULL)
	{
		return  SERVO_NG;
	}

	rtn = hal_core_get_region_ptr(ginter_master.p_dev, (uint8_t **)&ginter_master.p_sdo_out,\
									&ginter_master.tsdo_len, HAL_CORE_COM_PTR_SDO_TX);
	if(rtn != SERVO_OK)
	{
		goto exit;
	}

	rtn = hal_core_get_region_ptr(ginter_master.p_dev, (uint8_t **)&ginter_master.p_sdo_in,\
									&ginter_master.rsdo_len, HAL_CORE_COM_PTR_SDO_RX);
	if(rtn != SERVO_OK)
	{
		goto exit;
	}

	rtn = hal_core_get_region_ptr(ginter_master.p_dev,(uint8_t **)&ginter_master.p_tpdo, \
									&ginter_master.tpdo_len, HAL_CORE_COM_PTR_PDO_TX);
	if(rtn != SERVO_OK)
	{
		goto exit;
	}

	rtn = hal_core_get_region_ptr(ginter_master.p_dev,(uint8_t **)&ginter_master.p_rpdo, \
									&ginter_master.rpdo_len, HAL_CORE_COM_PTR_PDO_RX);
	if(rtn != SERVO_OK)
	{
		goto exit;
	}
	

	ginter_master.ops = &_master_ops;
    
    MTX_INTERNAL_INIT();

exit:
	return rtn;
}


static int16_t _sdo_pack(inter_master_data_t *m_master,uint8_t opcode,inter_sdo_structure_t *sdo_cmd,uint8_t count,uint8_t axis_id)
{

	int16_t rtn = SERVO_OK;
	int16_t i = 0;

	if(sdo_cmd != NULL)
	{
		inter_sdo_structure_t *sdo_cmd_tmp = sdo_cmd;
		for(i = 0; i < count;i++)
		{
			sdo_cmd_tmp = sdo_cmd + i;
			memcpy(&m_master->p_sdo_out->date[i*FRAME_SDO_LEN], sdo_cmd_tmp,FRAME_SDO_LEN);
		}
	}

	m_master->p_sdo_out->head.axis_id = axis_id;
	m_master->p_sdo_out->head.opcode  = opcode;
	m_master->p_sdo_out->head.CO.bits.cotype = INTER_COTYPE_SDO_RE;
	m_master->p_sdo_out->head.len = i*FRAME_SDO_LEN + FRAME_HEAD_LEN;

	return rtn;

}


int16_t inter_master_sdo_ram_write(inter_master_data_t *m_master,inter_sdo_structure_t *sdo_cmd,uint8_t count,uint8_t axis_id)
{
	int16_t rtn = SERVO_OK;

	rtn = _sdo_pack(m_master,INTER_OPCODE_SDO_RAM,sdo_cmd,count,axis_id);

	if(m_master->ops->sdo_write != NULL)
	{
		rtn = m_master->ops->sdo_write(m_master,axis_id);
	}

	return rtn;
}


int16_t inter_master_sdo_fram_write(inter_master_data_t *m_master,inter_sdo_structure_t *sdo_cmd,uint8_t count,uint8_t axis_id)
{

	int16_t rtn = SERVO_OK;

	rtn = _sdo_pack(m_master,INTER_OPCODE_SDO_FRAM,sdo_cmd,count,axis_id);

	if(m_master->ops->sdo_write != NULL)
	{
		rtn = m_master->ops->sdo_write(m_master,axis_id);
	}

	return rtn;

}


int16_t inter_master_sdo_read(inter_master_data_t *m_master,inter_sdo_structure_t **sdo_cmd,uint8_t *count,uint8_t axis_id)
{

	int16_t rtn = SERVO_OK;

	if(m_master->ops->sdo_is_ready(m_master,axis_id))
	{
		rtn = m_master->ops->sdo_read(m_master,axis_id);

		if(rtn != SERVO_OK)
		{
			return rtn;
		}	
		
		if(m_master->p_sdo_in->head.axis_id != axis_id)
		{
			return SERVO_NG;
		}

		if(m_master->p_sdo_in->head.len != m_master->rsdo_len)
		{
			return SERVO_NG;
		}

		*count = (m_master->p_sdo_in->head.len - FRAME_HEAD_LEN)/FRAME_SDO_LEN;
		*sdo_cmd = (inter_sdo_structure_t*)&m_master->p_sdo_in->date[0];

	}
	else 
	{
		rtn = SERVO_NG;
	}
	
	return rtn;
}



int16_t inter_master_pdo_start(inter_master_data_t *m_master,uint8_t axis_id)
{

	int16_t rtn = SERVO_OK;

    MTX_INTERNAL_LOCK();

	rtn = _sdo_pack(m_master,INTER_OPCODE_TPDO_START,NULL,0,axis_id);

	if(m_master->ops->sdo_write != NULL)
	{
		rtn = m_master->ops->sdo_write(m_master,axis_id);
	}

    MTX_INTERNAL_UNLOCK();

	return rtn;
}


int16_t inter_master_pdo_stop(inter_master_data_t *m_master,uint8_t axis_id)
{

	int16_t rtn = SERVO_OK;

    MTX_INTERNAL_LOCK();

	rtn = _sdo_pack(m_master,INTER_OPCODE_TPDO_STOP,NULL,0,axis_id);

	if(m_master->ops->sdo_write != NULL)
	{
		rtn = m_master->ops->sdo_write(m_master,axis_id);
	}

    MTX_INTERNAL_UNLOCK();

	return rtn;
}


int16_t inter_master_pdo_mapping(inter_master_data_t *m_master, uint32_t index, uint8_t subindex, uint32_t slot_addr, uint8_t slot_size, uint8_t axis_id)
{
    int16_t ret;
    uint32_t data;


    data = ((index & 0xFFFF) << 16) | ((subindex & 0xFF) << 8);
    ret = inter_master_write_four_bytes(m_master, 0x5500, 0x01, data, axis_id);
    if (ret != SERVO_OK) 
    {
        return ret;
    }

    ret = inter_master_write_four_bytes(m_master, 0x5500, 0x02, slot_addr, axis_id);
    if (ret != SERVO_OK) 
    {
        return ret;
    }

    data = (uint32_t)slot_size; 
    ret = inter_master_write_four_bytes(m_master, 0x5500, 0x03, data, axis_id);
    if (ret != SERVO_OK) 
    {
        return ret;
    }

    return SERVO_OK;
}

int16_t inter_master_write_one_bytes(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t data,uint8_t axis_id)
{

	uint32_t ERRCODE = 0;
	int16_t rtn;
    
    MTX_INTERNAL_LOCK();

	inter_sdo_structure_t sdo_cmd;
	sdo_cmd.command.all = 0x2F;
	sdo_cmd.index.all   = index;
	sdo_cmd.subindex    = subindex;
	sdo_cmd.data.all    = data;
	inter_master_sdo_ram_write(m_master,&sdo_cmd,1,axis_id);

	inter_sdo_structure_t *psdo_cmd = NULL;
	uint8_t count;
	uint16_t delay = 0;

	do {

		rtn = inter_master_sdo_read(m_master, &psdo_cmd,&count,0);
		delay++;

	}while ((rtn != SERVO_OK) && (delay <= INTER_MAX_DELAY_COUNT));

	if(psdo_cmd == NULL)
	{
        MTX_INTERNAL_UNLOCK();
		return SERVO_NG;
	}

	ERRCODE = psdo_cmd->data.all;

	if(ERRCODE != 0x00 || delay > INTER_MAX_DELAY_COUNT)
	{
		rtn = SERVO_NG;
	}

    MTX_INTERNAL_UNLOCK();

	return rtn;

}



int16_t inter_master_write_two_bytes(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t data,uint8_t axis_id)
{
	
	uint32_t ERRCODE = 0;
	int16_t rtn;

    MTX_INTERNAL_LOCK();

	inter_sdo_structure_t sdo_cmd;
	sdo_cmd.command.all = 0x2B;
	sdo_cmd.index.all   = index;
	sdo_cmd.subindex    = subindex;
	sdo_cmd.data.all    = data;
	inter_master_sdo_ram_write(m_master,&sdo_cmd,1,axis_id);

	inter_sdo_structure_t *psdo_cmd = NULL;
	uint8_t count;
	uint16_t delay = 0;

	do {

		rtn = inter_master_sdo_read(m_master, &psdo_cmd,&count,0);
		delay++;

	}while ((rtn != SERVO_OK) && (delay <= INTER_MAX_DELAY_COUNT));

	if(psdo_cmd == NULL)
	{
        MTX_INTERNAL_UNLOCK();
		return SERVO_NG;
	}

	ERRCODE = psdo_cmd->data.all;

	if(ERRCODE != 0x00 || delay > INTER_MAX_DELAY_COUNT)
	{
		rtn = SERVO_NG;
	}

    MTX_INTERNAL_UNLOCK();

	return rtn;

}



int16_t inter_master_write_four_bytes(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t data,uint8_t axis_id)
{
	int16_t rtn;

    MTX_INTERNAL_LOCK();

	inter_sdo_structure_t sdo_cmd;
	sdo_cmd.command.all = 0x23;
	sdo_cmd.index.all   = index;
	sdo_cmd.subindex    = subindex;
	sdo_cmd.data.all    = data;
	inter_master_sdo_ram_write(m_master,&sdo_cmd,1,axis_id);

	inter_sdo_structure_t *psdo_cmd = NULL;
	uint8_t count;
	uint16_t delay = 0;

	do {

		rtn = inter_master_sdo_read(m_master, &psdo_cmd,&count,0);
		delay++;

	}while ((rtn != SERVO_OK) && (delay <= INTER_MAX_DELAY_COUNT));

	if(psdo_cmd == NULL)
	{
        MTX_INTERNAL_UNLOCK();
		return SERVO_NG;
	}

	if((psdo_cmd != NULL) && (psdo_cmd->command.all == SDO_COMMAND_ABORT))
	{
		rtn = SERVO_NG;
	}

    MTX_INTERNAL_UNLOCK();

	return rtn;
}


int16_t inter_master_write_one_bytes_fram(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t data,uint8_t axis_id)
{

	uint32_t ERRCODE = 0;
	int16_t rtn;
    
    MTX_INTERNAL_LOCK();

	inter_sdo_structure_t sdo_cmd;
	sdo_cmd.command.all = 0x2F;
	sdo_cmd.index.all   = index;
	sdo_cmd.subindex    = subindex;
	sdo_cmd.data.all    = data;
	inter_master_sdo_fram_write(m_master,&sdo_cmd,1,axis_id);

	inter_sdo_structure_t *psdo_cmd = NULL;
	uint8_t count;
	uint16_t delay = 0;

	do {

		rtn = inter_master_sdo_read(m_master, &psdo_cmd,&count,0);
		delay++;

	}while ((rtn != SERVO_OK) && (delay <= INTER_MAX_DELAY_COUNT));

	if(psdo_cmd == NULL)
	{
        MTX_INTERNAL_UNLOCK();
		return SERVO_NG;
	}

	ERRCODE = psdo_cmd->data.all;

	if(ERRCODE != 0x00 || delay > INTER_MAX_DELAY_COUNT)
	{
		rtn = SERVO_NG;
	}

    MTX_INTERNAL_UNLOCK();

	return rtn;

}

int16_t inter_master_write_two_bytes_fram(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t data,uint8_t axis_id)
{
	
	uint32_t ERRCODE = 0;
	int16_t rtn;
    
    MTX_INTERNAL_LOCK();

	inter_sdo_structure_t sdo_cmd;
	sdo_cmd.command.all = 0x2B;
	sdo_cmd.index.all   = index;
	sdo_cmd.subindex    = subindex;
	sdo_cmd.data.all    = data;
	inter_master_sdo_fram_write(m_master,&sdo_cmd,1,axis_id);

	volatile inter_sdo_structure_t *psdo_cmd = NULL;
	uint8_t count;
	uint16_t delay = 0;

	do {

		rtn = inter_master_sdo_read(m_master, &psdo_cmd,&count,0);
		delay++;

	}while ((rtn != SERVO_OK) && (delay <= INTER_MAX_DELAY_COUNT));

	if(psdo_cmd == NULL)
	{
        MTX_INTERNAL_UNLOCK();
		return SERVO_NG;
	}

	ERRCODE = psdo_cmd->data.all;

	if(ERRCODE != 0x00 || delay > INTER_MAX_DELAY_COUNT)
	{
		rtn = SERVO_NG;
	}

    MTX_INTERNAL_UNLOCK();
    
	return rtn;

}

int16_t inter_master_write_four_bytes_fram(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t data,uint8_t axis_id)
{
	int16_t rtn;
    
    MTX_INTERNAL_LOCK();

	inter_sdo_structure_t sdo_cmd;
	sdo_cmd.command.all = 0x23;
	sdo_cmd.index.all   = index;
	sdo_cmd.subindex    = subindex;
	sdo_cmd.data.all    = data;
	inter_master_sdo_fram_write(m_master,&sdo_cmd,1,axis_id);

	inter_sdo_structure_t *psdo_cmd = NULL;
	uint8_t count;
	uint16_t delay = 0;

	do {

		rtn = inter_master_sdo_read(m_master, &psdo_cmd,&count,0);
		delay++;

	}while ((rtn != SERVO_OK) && (delay <= INTER_MAX_DELAY_COUNT));

	if(psdo_cmd == NULL)
	{
        MTX_INTERNAL_UNLOCK();
		return SERVO_NG;
	}

	if((psdo_cmd != NULL) && (psdo_cmd->command.all == SDO_COMMAND_ABORT))
	{
		rtn = SERVO_NG;
	}

    MTX_INTERNAL_UNLOCK();
    
	return rtn;
}



int16_t inter_master_read_bytes(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t *data,uint8_t axis_id)
{

	int16_t rtn;
    
    MTX_INTERNAL_LOCK();

	inter_sdo_structure_t sdo_cmd;
	sdo_cmd.command.all = 0x40;
	sdo_cmd.index.all   = index;
	sdo_cmd.subindex    = subindex;
	sdo_cmd.data.all    = 0x00;
	inter_master_sdo_ram_write(m_master,&sdo_cmd,1,axis_id);

	inter_sdo_structure_t *psdo_cmd = NULL;
	uint8_t count;
	uint16_t delay = 0;

	do {

		rtn = inter_master_sdo_read(m_master, &psdo_cmd,&count,0);
		delay++;

	}while ((rtn != SERVO_OK) && (delay <= INTER_MAX_DELAY_COUNT));
	
	if(psdo_cmd == NULL)
	{
        MTX_INTERNAL_UNLOCK();
		return SERVO_NG;
	}

	if(psdo_cmd->command.all == SDO_COMMAND_ABORT)
	{
		rtn = SERVO_NG;
	}
	else 
	{
		*data = psdo_cmd->data.all;
	}
	
    MTX_INTERNAL_UNLOCK();

	return rtn;
}


int16_t inter_master_read_bytes_fram(inter_master_data_t *m_master,uint32_t index,uint8_t subindex,uint32_t *data,uint8_t axis_id)
{

	int16_t rtn;
    
    MTX_INTERNAL_LOCK();

	inter_sdo_structure_t sdo_cmd;
	sdo_cmd.command.all = 0x40;
	sdo_cmd.index.all   = index;
	sdo_cmd.subindex    = subindex;
	sdo_cmd.data.all    = 0x00;
	inter_master_sdo_fram_write(m_master,&sdo_cmd,1,axis_id);

	inter_sdo_structure_t *psdo_cmd = NULL;
	uint8_t count;
	uint16_t delay = 0;

	do {

		rtn = inter_master_sdo_read(m_master, &psdo_cmd,&count,0);
		delay++;

	}while ((rtn != SERVO_OK) && (delay <= INTER_MAX_DELAY_COUNT));
	
	if(psdo_cmd == NULL)
	{
        MTX_INTERNAL_UNLOCK();
		return SERVO_NG;
	}

	if(psdo_cmd->command.all == SDO_COMMAND_ABORT)
	{
		rtn = SERVO_NG;
	}
	else 
	{
		*data = psdo_cmd->data.all;
	}
	
    MTX_INTERNAL_UNLOCK();
    
	return rtn;
}


int16_t inter_master_txpdo(inter_master_data_t *m_master,uint8_t *p_data,uint32_t count,uint8_t axis_id)
{
	(void)axis_id;
    MTX_INTERNAL_LOCK();
	memcpy(p_data, m_master->p_tpdo->date, count);
    MTX_INTERNAL_UNLOCK();

	return SERVO_OK;

}

int16_t inter_master_rxpdo(inter_master_data_t *m_master,uint8_t *p_data,uint32_t count,uint8_t axis_id)
{
	(void)axis_id;
    MTX_INTERNAL_LOCK();
	m_master->p_rpdo->head.axis_id = axis_id;
	m_master->p_rpdo->head.opcode  = INTER_OPCODE_RPDO_FRAME;
	m_master->p_rpdo->head.len     = count + FRAME_HEAD_LEN;
	memcpy(m_master->p_rpdo->date, p_data, count);
    MTX_INTERNAL_UNLOCK();
	
	return SERVO_OK;

}


/**
 * @brief This function is get tpdo from core0
 *
 * @param core1 interactive master
 * @param core1 data buffer pointer
 * @param the offset of core0 pdo pointer
 * @param the count of pdo mapping
 * @param axis id
 * @return SERVO_OK / SERVO_NG
 */
int16_t inter_master_txpdo_offset(inter_master_data_t *m_master,uint8_t *p_data,uint32_t offset,uint32_t count,uint8_t axis_id)
{

	(void)axis_id;
    MTX_INTERNAL_LOCK();
	memcpy(p_data,&m_master->p_tpdo->date[offset], count);
    MTX_INTERNAL_UNLOCK();

	return SERVO_OK;

}


/**
 * @brief This function is set rpdo to core0
 *
 * @param core1 interactive master
 * @param core1 data buffer pointer
 * @param the offset of core0 pdo pointer
 * @param the count of pdo mapping
 * @param axis id
 * @return SERVO_OK / SERVO_NG
 */
int16_t inter_master_rxpdo_offset(inter_master_data_t *m_master,uint8_t *p_data,uint32_t offset,uint32_t count,uint8_t axis_id)
{

	(void)axis_id;
    MTX_INTERNAL_LOCK();
	memcpy(&m_master->p_rpdo->date[offset], p_data, count);
    MTX_INTERNAL_UNLOCK();
	
	return SERVO_OK;

}





//driver-----------------------------------------------------------------------------------

static bool _core_sdo_is_ready(struct inter_master_data *m_master,uint8_t axis_id)
{
	(void)axis_id;

	return hal_core_data_is_ready(m_master->p_dev);	
}



static int16_t _core_sdo_read(struct inter_master_data *m_master,uint8_t axis_id)
{

	(void)axis_id;
	
	return hal_core_read_data_ptr(m_master->p_dev,(uint8_t**)&m_master->p_sdo_in,&m_master->rsdo_len);
}



static int16_t _core_sdo_write(struct inter_master_data *m_master,uint8_t axis_id)
{

	(void)axis_id;
	int16_t rtn = SERVO_OK;
	
	rtn = hal_core_write_data(m_master->p_dev,(uint8_t*)m_master->p_sdo_out,m_master->p_sdo_out->head.len);
	rtn = hal_core_set_sdo_vaild(m_master->p_dev);

	
	return rtn;
}
