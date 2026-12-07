#include "hal_encoder.h"
#include "misc_assert.h"

MISC_DEFINE_THIS_MODULE("HAL_ENCODER")

int16_t hal_enc_register(hal_encoder_t * const me, const char *name,
                        const hal_encoder_ops_t *ops, void *driver_data)
{

	MISC_ASSERT(me   != NULL);
	MISC_ASSERT(name != NULL);
	MISC_ASSERT(ops  != NULL);

	int16_t rtn = SERVO_OK;

	hal_device_attr_t attr =
	{
		.name = (char *)name,

		.type = HAL_DEVICE_ENC,
	};

	//register to base object
	rtn = hal_device_register(&me->base, &attr,driver_data);

	me->ops = ops;


	return rtn;
}

int16_t hal_encoder_config(hal_device_t *m_device,hal_encoder_config_t *cfg)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(cfg      != NULL);

	hal_encoder_t *m_enc = (hal_encoder_t *)m_device;
	if(m_enc->ops->config != NULL)
	{
		return m_enc->ops->config(m_enc,cfg);
	}

	return SERVO_NG;
}


int16_t hal_encoder_set_pos(hal_device_t *m_device,uint32_t *pos)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(pos      != NULL);
	hal_encoder_t *m_enc = (hal_encoder_t *)m_device;

	if(m_enc->ops->set_pos != NULL)
	{
		return m_enc->ops->set_pos(m_enc,pos);
	}

	return  SERVO_NG;

}

//int16_t hal_encoder_get_pos(hal_device_t *m_device,uint32_t *pos)
//{
//	MISC_ASSERT(m_device != NULL);
//	MISC_ASSERT(pos      != NULL);
//	hal_encoder_t *m_enc = (hal_encoder_t *)m_device;

//	if(m_enc->ops->get_pos != NULL)
//	{
//		return m_enc->ops->get_pos(m_enc,pos);
//	}

//	return  SERVO_NG;
//}


int16_t hal_encoder_get_multi_pos(hal_device_t *m_device,uint32_t *pos)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(pos      != NULL);
	hal_encoder_t *m_enc = (hal_encoder_t *)m_device;

	if(m_enc->ops->get_multi_pos != NULL)
	{
		return m_enc->ops->get_multi_pos(m_enc,pos);
	}

	return  SERVO_NG;
}


int16_t hal_encoder_get_single_pos(hal_device_t *m_device,uint32_t *pos)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(pos      != NULL);
	hal_encoder_t *m_enc = (hal_encoder_t *)m_device;

	if(m_enc->ops->get_single_pos != NULL)
	{
		return m_enc->ops->get_single_pos(m_enc,pos);
	}

	return  SERVO_NG;
}

/**
 * read encoder status
 *
 * @param m_device encoder device
 * @param status   encoder status 
 *
 * @return result
 */
int16_t hal_encoder_get_status(hal_device_t *m_device,hal_enc_status_t *m_status)
{

	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(m_status      != NULL);
	hal_encoder_t *m_enc = (hal_encoder_t *)m_device;

	if(m_enc->ops->get_status != NULL)
	{
		return m_enc->ops->get_status(m_enc,m_status);
	}

	return  SERVO_NG;
}


/**
 * clear encoder status
 *
 * @param m_device encoder device
 * @param status   encoder status 
 *
 * @return result
 */
int16_t hal_encoder_clear_status(hal_device_t *m_device,hal_enc_status_t *m_status)
{

	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(m_status      != NULL);
	hal_encoder_t *m_enc = (hal_encoder_t *)m_device;

	if(m_enc->ops->clear_status != NULL)
	{
		return m_enc->ops->clear_status(m_enc,m_status);
	}

	return  SERVO_NG;

}

/**
 * encoder roperation function
 *
 * @param m_device encoder device
 * @param the operation code
 * @param input and output data pointer
 * @return result
 * @example
				hal_encoder_operation(p_enc_mot, IC_MU_OPCODE_ACTIVE,NULL, &enc_data);
				MISC_LOG_DEBUG("the encoder active: %#X\r\n",enc_data);
				hal_encoder_operation(p_enc_mot, IC_MU_OPCODE_SADA_TRANS,NULL, &enc_data);
				MISC_LOG_DEBUG("the encoder active: %#X\r\n",enc_data);
				hal_encoder_operation(p_enc_mot, IC_MU_OPCODE_SADA_STATUS,NULL,&enc_data);
				MISC_LOG_DEBUG("the encoder active: %#X\r\n",enc_data);

				enc_wdata[0] = 0x0E;
				rtn = hal_encoder_operation(p_enc_mot, IC_MU_OPCODE_READ_REG,enc_wdata,&enc_data);
				if(rtn == SERVO_OK)
					MISC_LOG_DEBUG("the encoder read 0x0E: %#X\r\n",enc_data);					
				else
					MISC_LOG_DEBUG("Read filure\r\n");

				enc_wdata[0] = 0x0E;
				enc_wdata[1] = 0x06;
				rtn = hal_encoder_operation(p_enc_mot, IC_MU_OPCODE_WRITE_REG,enc_wdata,&enc_data);
				if(rtn == SERVO_OK)
					MISC_LOG_DEBUG("the encoder write 0x0E: %#X\r\n",enc_data);					
				else
					MISC_LOG_DEBUG("write filure\r\n");

				enc_wdata[0] = 0x0E;
				rtn = hal_encoder_operation(p_enc_mot, IC_MU_OPCODE_READ_REG,enc_wdata,&enc_data);
				if(rtn == SERVO_OK)
					MISC_LOG_DEBUG("the encoder read 0x0E: %#X\r\n",enc_data);					
				else
					MISC_LOG_DEBUG("Read filure\r\n");
 * 
 */
int16_t hal_encoder_operation(hal_device_t *m_device,uint8_t opcode,uint8_t* wdata,uint32_t *rdata)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(rdata      != NULL);
	hal_encoder_t *m_enc = (hal_encoder_t *)m_device;

	if(m_enc->ops->wr != NULL)
	{
		switch (opcode) 
		{
			case IC_MU_OPCODE_ACTIVE:
			{
				uint8_t wbuff[2] = {IC_MU_OPCODE_ACTIVE,0x83};
				uint8_t rbuff[2];

				if(m_enc->ops->wr(m_enc,wbuff,2,rbuff,2) == SERVO_OK)
				{
					
					if(rbuff[0] == 0xB0 && rbuff[1] == 0x20)
					{
						*rdata = (rbuff[0] << 8) | (rbuff[1]);
						return SERVO_OK;
					}

					*rdata = 0xFFFFFFFF;
				}
				return SERVO_NG;
			}
			break;
			case IC_MU_OPCODE_SDAD_TRANS:
			{
				uint8_t wbuff[4] = {IC_MU_OPCODE_SDAD_TRANS,0x00,0X00,0X00};
				uint8_t rbuff[4] ={0,0,0,0};
				if(m_enc->ops->wr(m_enc,wbuff,4,rbuff,4) == SERVO_OK)
				{
					//FIXME；MSB OR LSB
					*rdata = (rbuff[3] << 0) | (rbuff[2] << 8) | (rbuff[1] << 16 );

					return SERVO_OK;
				}
				return SERVO_NG;
			}
			break;
			case IC_MU_OPCODE_SDAD_STATUS:
			{
				uint8_t wbuff[2] = {IC_MU_OPCODE_SDAD_STATUS,0x00};
				uint8_t rbuff[2];

				if(m_enc->ops->wr(m_enc,wbuff,2,rbuff,2) == SERVO_OK)
				{
					
					if(rbuff[0] == IC_MU_OPCODE_SDAD_STATUS)
					{
						*rdata = rbuff[1];
						return SERVO_OK;
					}

					*rdata = 0xFFFFFFFF;
				}
				return SERVO_NG;
			}
			break;
			case IC_MU_OPCODE_READ_REG:
			{
				if(wdata == NULL)
					return SERVO_NG;
				uint8_t wbuff[3] = {IC_MU_OPCODE_READ_REG,wdata[0],0x00};
				uint8_t rbuff[3];
				uint8_t cnt = 0;
				do 
				{
					//set read address
					m_enc->ops->wr(m_enc,wbuff,2,rbuff,2);
					
					//get data
					wbuff[0] = IC_MU_OPCODE_REG_SD;

					do
					{
						//rbuff[0] : opcode
						//rbuff[1] : status
						//rbuff[2] : data
						m_enc->ops->wr(m_enc,wbuff,3,rbuff,3);

						if((cnt++) == 5)
						{
							cnt = 0;
							break;
						}

					}while(rbuff[1] & IC_MU_STATUS_MASK_BUSY);

					//error check
					if((rbuff[1] & IC_MU_STATUS_MASK_DIAMISS) || (rbuff[1] & IC_MU_STATUS_MASK_ERROR))
					{
						return SERVO_NG;
					}
					
					
					if(rbuff[1] & IC_MU_STATUS_MASK_VALID)
					{
						*rdata = rbuff[2];
						return SERVO_OK;
					}
					
					//retry
					if((cnt++) == 5)
					{
						return SERVO_NG;
					}
					
				}while (rbuff[1] & IC_MU_STATUS_MASK_FAIL);
				
				return SERVO_OK;

			}
			break;
			case IC_MU_OPCODE_WRITE_REG:
			{
				if(wdata == NULL)
					return SERVO_NG;
				uint8_t wbuff[3] = {IC_MU_OPCODE_WRITE_REG,wdata[0],wdata[1]};
				uint8_t rbuff[3];
				uint8_t cnt = 0;
				
				do {

					wbuff[0] = IC_MU_OPCODE_WRITE_REG;
					m_enc->ops->wr(m_enc,wbuff,3,rbuff,3);
					
					wbuff[0] = IC_MU_OPCODE_REG_SD;

					do
					{
						m_enc->ops->wr(m_enc,wbuff,3,rbuff,3);

						if((cnt++) == 5)
						{
							cnt = 0;
							break;
						}

					}while(rbuff[1] & IC_MU_STATUS_MASK_BUSY);
					
					//error check
					if((rbuff[1] & IC_MU_STATUS_MASK_DIAMISS) || (rbuff[1] & IC_MU_STATUS_MASK_ERROR))
					{
						return SERVO_NG;
					}

					if(rbuff[1] & IC_MU_STATUS_MASK_VALID)
					{
						*rdata = rbuff[2];
						return SERVO_OK;
					}
					
					if((cnt++) == 5)
					{
						return SERVO_NG;
					}

				}while (rbuff[1] & IC_MU_STATUS_MASK_FAIL);

				return SERVO_OK;
			}
			break;
			default:

			break;
		}

	}

	return SERVO_NG;

}


