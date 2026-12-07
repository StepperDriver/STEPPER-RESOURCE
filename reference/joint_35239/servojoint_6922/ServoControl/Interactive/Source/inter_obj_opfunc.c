#include "inter_obj_opfunc.h"
#include "inter_objaccess.h"
#include "app_servo_driver.h"
#include "std_servolib.h"
#include "hal_fram.h"
#include "inter_slave.h"
#include "sev_fram_operate.h"
#include "inter_memory_list.h"
#include "std_float.h"
/* Fetch value from object dictionary */
#define BITS2BYTES(b) ((b + 7U) >> 3)

//#define GET_FRAM_ADDR(ptr)	(((inter_object_desc_t *)(ptr - ptr->subindex))->attr.fram_addr + \
//							ptr->attr.ram_addr -\
//							((inter_object_desc_t *)(ptr - ptr->subindex))->attr.ram_addr)

/**
 * Get object value
 *
 * This function atomically gets an object value.
 *
 * @param[in] m_obj   = object description
 * @return object value
 */

static void _default_get_value_from_ram(inter_object_desc_t *m_obj , uint32_t *m_out)
{

	if(m_obj->attr.ram_addr == 0)
	{

		*m_out = m_obj->value;

		return;
	}
	switch (m_obj->datatype) 
	{
	   case DTYPE_BIT1:
	   case DTYPE_BIT2:
	   case DTYPE_BIT3:
	   case DTYPE_BIT4:
	   case DTYPE_BIT5:
	   case DTYPE_BIT6:
	   case DTYPE_BIT7:
	   case DTYPE_BIT8:
	   case DTYPE_BOOLEAN:
	   case DTYPE_UNSIGNED8:
	   case DTYPE_INTEGER8:
	   case DTYPE_BITARR8:
	      *m_out = *(uint8_t *)m_obj->attr.ram_addr;
	      break;

	   case DTYPE_UNSIGNED16:
	   case DTYPE_INTEGER16:
	   case DTYPE_BITARR16:
	      *m_out = *(uint16_t *)m_obj->attr.ram_addr;
	      break;

	   case DTYPE_REAL32:
	   case DTYPE_UNSIGNED32:
	   case DTYPE_INTEGER32:
	   case DTYPE_BITARR32:
	      *m_out = *(uint32_t *)m_obj->attr.ram_addr;
	      break;
	   default:
	      *m_out = 0;
		break;
   }
}

static void _default_set_value_into_ram(inter_object_desc_t *m_obj , uint32_t m_in)
{
	if(m_obj->attr.ram_addr == 0)
	{
		m_obj->attr.default_value = m_in;
		m_obj->value = m_in;
		return;
	}
	switch (m_obj->datatype) 
	{
	   case DTYPE_BIT1:
	   case DTYPE_BIT2:
	   case DTYPE_BIT3:
	   case DTYPE_BIT4:
	   case DTYPE_BIT5:
	   case DTYPE_BIT6:
	   case DTYPE_BIT7:
	   case DTYPE_BIT8:
	   case DTYPE_BOOLEAN:
	   case DTYPE_UNSIGNED8:
	   case DTYPE_INTEGER8:
	   case DTYPE_BITARR8:
	       *(uint8_t *)m_obj->attr.ram_addr = m_in & 0XFF;
	      break;

	   case DTYPE_UNSIGNED16:
	   case DTYPE_INTEGER16:
	   case DTYPE_BITARR16:
	       *(uint16_t *)m_obj->attr.ram_addr = m_in & 0XFFFF;
	      break;

	   case DTYPE_REAL32:
	   case DTYPE_UNSIGNED32:
	   case DTYPE_INTEGER32:
	   case DTYPE_BITARR32:
	      *(uint32_t *)m_obj->attr.ram_addr = m_in;
	      break;
	   default:
	      break;
   }
}

static int16_t _default_set_value_into_fram(inter_object_desc_t *m_obj)
{

	//uint32_t fram_addr = GET_FRAM_ADDR(m_obj);
	int16_t rtn = SERVO_OK;

	//if(m_obj->attr.ram_addr == 0x00)
	//{
	//		//jump the empty object
	//		return SERVO_OK;
	//}
 
	switch (BITS2BYTES(m_obj->bitlength))
	{
		case 1:
            if(m_obj->attr.ram_addr != 0x00)
            {
                rtn = sev_param_write8(m_obj->attr.fram_addr, (uint8_t *)m_obj->attr.ram_addr, 0);
            }
            else
            {
                rtn = sev_param_write8(m_obj->attr.fram_addr, (uint8_t *)&m_obj->value, 0);
            }
		break;
		case 2:
            if(m_obj->attr.ram_addr != 0x00)
            {
                rtn = sev_param_write16(m_obj->attr.fram_addr, (uint16_t *)m_obj->attr.ram_addr, 0);
            }
            else
            {
                rtn = sev_param_write16(m_obj->attr.fram_addr, (uint16_t *)&m_obj->value, 0);
            }
		break;
		case 4:
		case 8://not support 8 bytes parameters
            if(m_obj->attr.ram_addr != 0x00)
            {
                rtn = sev_param_write32(m_obj->attr.fram_addr, (uint32_t *)m_obj->attr.ram_addr, 0);
            }
            else
            {
                rtn = sev_param_write32(m_obj->attr.fram_addr, (uint32_t *)&m_obj->value, 0);
            }
		break;
		
		default:

		break;
	}

	return rtn;
}

static int16_t _default_get_value_from_fram(inter_object_desc_t *m_obj,uint32_t *m_out)
{
	int16_t rtn = SERVO_OK;

	switch (BITS2BYTES(m_obj->bitlength))
	{
		case 1:
			rtn = sev_param_read8(m_obj->attr.fram_addr, (uint8_t *)m_out, 0);
		break;
		case 2:
			rtn = sev_param_read16(m_obj->attr.fram_addr, (uint16_t *)m_out, 0);
		break;
		case 4:
		case 8://not support 8 bytes parameters
			rtn = sev_param_read32(m_obj->attr.fram_addr, (uint32_t *)m_out, 0);
		break;
		
		default:

		break;
	}

	return rtn;
}

uint32_t sdo_1A000_default_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	(void)m_servo;
	//int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			if(m_desc->attr.ram_addr == 0)
			{
				*m_out = m_desc->value;
			}
		break;

		case ACC_CMD_WRITE:

			if(m_desc->attr.ram_addr == 0)
			{
				m_desc->value = (*m_in);
			}
			
		break;

		case ACC_CMD_READ_FRAM:
		case ACC_CMD_WRITE_FRAM:

		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_default_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	(void)m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			_default_set_value_into_ram(m_desc,  (*m_in));
			
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
				else 
				{
					return PARAM_PARV_REBOOT;
				}
			}

		break;

		case ACC_CMD_READ_FRAM:
			//DONE:add read data from fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}
uint32_t pdo_default_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	(void)m_servo;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			_default_set_value_into_ram(m_desc,  (*m_in));
			
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				return PARAM_PARV_RAM_ONLY;
			}

		break;

		case ACC_CMD_READ_FRAM:
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_1000_AL_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	(void)m_servo;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			
			//FIXME:Non-standard usage
			if(gsave.fsm.current_state != &gsave.idle_state)
			{
				return PARAM_PARV_NOT_IN_THIS_STATE;
			}
			_default_set_value_into_ram(m_desc,  (*m_in));

			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				return PARAM_PARV_RAM_ONLY;
			}
			
		break;

		case ACC_CMD_READ_FRAM:
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}


uint32_t sdo_2002_05_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	int16_t rtn = SERVO_OK;
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			
			//calculate the lpf coefficient
			m_pservo->servo_object[0].cur.rsv.param.klpf_spd_fb = std_pcalklpf1gain(m_pservo->servo_object[0].cur.rsv.param.lpf_fre,\
																 (m_pservo->servo_object[0].cur.mot.TS * m_pservo->servo_object[0].cur.rsv.param.maskflag.bit.SCAN),\
																 0xF00);
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;
		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;


}

uint32_t sdo_2002_0F_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	int16_t rtn = SERVO_OK;
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			
			//calculate intervar of position error for encoder
			if(1 == m_pservo->servo_object[0].cur.rsv.param.maskflag.bit.PCOM3)
			{
				m_pservo->servo_object[0].cur.rsv.param.pcom2_intv = m_pservo->servo_object[0].cur.rsv.param.line_num_pctl / m_pservo->servo_object[0].cur.rsv.param.pcom2_num + 1;
			}
			else 
			{
				m_pservo->servo_object[0].cur.rsv.param.pcom2_intv = m_pservo->servo_object[0].cur.rsv.param.line_num_sec / m_pservo->servo_object[0].cur.rsv.param.pcom2_num + 1;
			}
			

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = sev_param_write32(OBJ_MEM_2002_0E_ADDR,(uint32_t *)&m_pservo->servo_object[0].cur.rsv.param.pcom2_intv,0);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}

				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;
		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;


}

uint32_t sdo_2002_11_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	int16_t rtn = SERVO_OK;
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			
			//calculate intervar of position error for encoder
			m_pservo->servo_object[0].cur.rsv.param.pcom3_intv = m_pservo->servo_object[0].cur.rsv.param.line_num_trd / m_pservo->servo_object[0].cur.rsv.param.pcom3_num + 1;
			

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = sev_param_write32(OBJ_MEM_2002_10_ADDR,(uint32_t *)&m_pservo->servo_object[0].cur.rsv.param.pcom3_intv,0);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}

				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;
		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;


}

uint32_t sdo_2003_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
    int64_t lltemp , lltemp1;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			
			//calculate the lpf coefficient
			//gain lpf for oc
		    lltemp = (int64_t)m_pservo->servo_object[0].cur.alm.param.tf_oc * (int64_t)10000 + m_pservo->servo_object[0].cur.alm.param.Ts;
		    lltemp1 = (int64_t)m_pservo->servo_object[0].cur.alm.param.Ts << 24;
		    lltemp  = lltemp1 / lltemp;
		    m_pservo->servo_object[0].cur.alm.param.kf_oc = QSATLMT(lltemp , 0xFFFFFF,0);
			
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;
		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
	
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_2003_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
    int64_t lltemp , lltemp1;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			
			//calculate the lpf coefficient
			//gain lpf for oc
		    lltemp = (int64_t)m_pservo->servo_object[0].cur.alm.param.tf_oc * (int64_t)10000 + m_pservo->servo_object[0].cur.alm.param.Ts;
		    lltemp1 = (int64_t)m_pservo->servo_object[0].cur.alm.param.Ts << 24;
		    lltemp  = lltemp1 / lltemp;
		    m_pservo->servo_object[0].cur.alm.param.kf_ol = QSATLMT(lltemp , 0xFFFFFF,0);
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}


uint32_t sdo_2003_06_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
    int32_t ltemp;
    int64_t lltemp;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
            *m_out = (((int64_t)(*m_out) * 100) + 4096) >> 13;
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			ltemp = (((int64_t)(*m_in) << 13)+50)/100;
			_default_set_value_into_ram(m_desc,  (ltemp));
			
		    //limitation for current
			//3/2--->ia^2 + ib^2 + ic^2 = 3/2 * i_rate^2
		    ltemp  = (m_pservo->servo_object[0].cur.mot.Irat << 5) / 10;        //Q5
		    lltemp = ((int64_t)ltemp * (int64_t)m_pservo->servo_object[0].cur.alm.param.kg_oc) >> 13;
		    lltemp = ((int64_t)3*(lltemp * lltemp)) >> 1;   //Q10 3 * Q5 * Q5 >> 1
		    m_pservo->servo_object[0].cur.alm.param.oc_ulim = QSATLMT(lltemp , 0x7fffffff,0);
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
            *m_out = ((int64_t)(*m_out) * 100+ 4096) >> 13;
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_2003_07_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
    int32_t ltemp;
    int64_t lltemp;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
            *m_out = ((int64_t)(*m_out) * 100+ 4096) >> 13;
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			ltemp = (((int64_t)(*m_in) << 13) + 50)/100;
			_default_set_value_into_ram(m_desc,  (ltemp));
			
		    //limitation for current
			//3/2--->ia^2 + ib^2 + ic^2 = 3/2 * i_rate^2
		    ltemp  = (m_pservo->servo_object[0].cur.mot.Irat << 5) / 10;        //Q5
		    lltemp = ((int64_t)ltemp * (int64_t)m_pservo->servo_object[0].cur.alm.param.kg_ol) >> 13;
		    lltemp = ((int64_t)3*(lltemp * lltemp)) >> 1;   //Q10 3 * Q5 * Q5 >> 1
		    m_pservo->servo_object[0].cur.alm.param.ol_ulim = QSATLMT(lltemp , 0x7fffffff,0);
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
            *m_out = ((int64_t)(*m_out) * 100+ 4096) >> 13;
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;

		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_2005_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int32_t ltemp1,ltemp2;
	int64_t lltemp;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			
		    //limitation for current
		    ltemp1  = (int32_t)m_pservo->servo_object[0].cur.mot.Ldm * (int32_t)m_pservo->servo_object[0].cur.mot.Imax; 
		    ltemp2  = QMPY(m_pservo->servo_object[0].cur.db.param.fnc , Q13(1.79907),9);
		    lltemp  = ((int64_t)(ltemp1) *(int64_t)(ltemp2)) >> 13;
		    lltemp  = lltemp / m_pservo->servo_object[0].cur.mot.Vmax;
    
		    m_pservo->servo_object[0].cur.db.param.kpc = QSATLMT(lltemp,32767,0);
		    if(m_pservo->servo_object[0].cur.db.param.tic != 0)
		    {
		        ltemp1  = ((int32_t)m_pservo->servo_object[0].cur.db.param.kpc * (int32_t)m_pservo->servo_object[0].cur.mot.TS) / 1000; 
		        ltemp1  = (ltemp1 << 4) / m_pservo->servo_object[0].cur.db.param.tic;
		        m_pservo->servo_object[0].cur.db.param.kic = QSATLMT(ltemp1,32767,0);
		    }
		    else
		    {
		        m_pservo->servo_object[0].cur.db.param.kic = 0;
		    }
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;

		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;


}
uint32_t sdo_2005_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int32_t ltemp1;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			
		    //limitation for current
		    if(m_pservo->servo_object[0].cur.db.param.tic != 0)
		    {
		        ltemp1  = ((int32_t)m_pservo->servo_object[0].cur.db.param.kpc * (int32_t)m_pservo->servo_object[0].cur.mot.TS) / 1000; 
		        ltemp1  = (ltemp1 << 4) / m_pservo->servo_object[0].cur.db.param.tic;
		        m_pservo->servo_object[0].cur.db.param.kic = QSATLMT(ltemp1,32767,0);
		    }
		    else
		    {
		        m_pservo->servo_object[0].cur.db.param.kic = 0;
		    }
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;


}

uint32_t sdo_2006_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int32_t ltemp;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			
//calculate coefficient------------------------------------------------------------------
			ltemp = ((int32_t)m_pservo->servo_object[0].cur.lpf.param.tfd * 1000)+ (int32_t)m_pservo->servo_object[0].cur.mot.TS;  //TS+TF [ns] 
			m_pservo->servo_object[0].cur.lpf.param.kfd = QDIV(m_pservo->servo_object[0].cur.mot.TS,ltemp,14);
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;


}
uint32_t sdo_2006_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int32_t ltemp;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			
//calculate coefficient------------------------------------------------------------------
			ltemp = ((int32_t)m_pservo->servo_object[0].cur.lpf.param.tfq * 1000)+ (int32_t)m_pservo->servo_object[0].cur.mot.TS;  //TS+TF [ns] 
			m_pservo->servo_object[0].cur.lpf.param.kfq = QDIV(m_pservo->servo_object[0].cur.mot.TS,ltemp,14);
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_2007_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
    int32_t ltemp1;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			
//for d axis-----------------------------------------------------------------------------
		    if(m_pservo->servo_object[0].cur.ctrl.param.Ti_d != 0)
		    {
		        ltemp1  = ((int32_t)m_pservo->servo_object[0].cur.ctrl.param.kp_d * (int32_t)m_pservo->servo_object[0].cur.mot.TS) / 1000; 
		        ltemp1  = (ltemp1 << 4) / m_pservo->servo_object[0].cur.ctrl.param.Ti_d;
		        m_pservo->servo_object[0].cur.ctrl.param.ki_d = QSATLMT(ltemp1,32767,0);
		    }
		    else
		    {
		        m_pservo->servo_object[0].cur.ctrl.param.ki_d = 0;
		    }
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}
uint32_t sdo_2007_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
    int32_t ltemp1;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			
//for q axis-----------------------------------------------------------------------------
		    if(m_pservo->servo_object[0].cur.ctrl.param.Ti_q != 0)
		    {
		        ltemp1  = ((int32_t)m_pservo->servo_object[0].cur.ctrl.param.kp_q * (int32_t)m_pservo->servo_object[0].cur.mot.TS) / 1000; 
		        ltemp1  = (ltemp1 << 4) / m_pservo->servo_object[0].cur.ctrl.param.Ti_q;
		        m_pservo->servo_object[0].cur.ctrl.param.ki_q = QSATLMT(ltemp1,32767,0);
		    }
		    else
		    {
		        m_pservo->servo_object[0].cur.ctrl.param.ki_q = 0;
		    }
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_2007_05_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
    int32_t ltemp1,ltemp2,ltemp3;
    int64_t lltemp;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			
//for d axis-----------------------------------------------------------------------------
            //for current delay loop comptation
            if(m_pservo->servo_object[0].cur.ctrl.param.delay_cop)
            {
                ltemp1 = ((int64_t)m_pservo->servo_object[0].cur.ctrl.param.fbw_d * (int64_t)m_pservo->servo_object[0].cur.mot.TS *(int64_t)16777216)/1000000000;

                ltemp2 = std_sin(ltemp1);//Q15
                ltemp3 = (int32_t)ltemp2 * ltemp2 + (int32_t)Q15(1) * Q15(1);//Q30
                ltemp3 = (int32_t)std_sqrtf((ltemp3 * 1.0f));//Q15
                ltemp3 = ltemp3 - ltemp2;//Q15
                ltemp3 = (int32_t)QMPY64(ltemp1, ltemp3, 20);//Q15

                m_pservo->servo_object[0].cur.ctrl.param.factor = ((int64_t)ltemp3 * (int64_t)4857)/m_pservo->servo_object[0].cur.mot.TS;

    		    ltemp1  = (int32_t)m_pservo->servo_object[0].cur.mot.Ldm * (int32_t)m_pservo->servo_object[0].cur.mot.Imax; 
    		    ltemp2  = QMPY(m_pservo->servo_object[0].cur.ctrl.param.factor , Q13(1.79907),9);
    		    lltemp  = ((int64_t)(ltemp1) *(int64_t)(ltemp2)) >> 13;
    		    lltemp  = lltemp / m_pservo->servo_object[0].cur.mot.Vmax;
    
    		    m_pservo->servo_object[0].cur.ctrl.param.kp_d = QSATLMT(lltemp,32767,0);
    		    if(m_pservo->servo_object[0].cur.ctrl.param.Ti_d != 0)
    		    {
    		        ltemp1  = ((int32_t)m_pservo->servo_object[0].cur.ctrl.param.kp_d * (int32_t)m_pservo->servo_object[0].cur.mot.TS) / 1000; 
    		        ltemp1  = (ltemp1 << 4) / m_pservo->servo_object[0].cur.ctrl.param.Ti_d;
    		        m_pservo->servo_object[0].cur.ctrl.param.ki_d = QSATLMT(ltemp1,32767,0);
    		    }
    		    else
    		    {
    		        m_pservo->servo_object[0].cur.ctrl.param.ki_d = 0;
    		    }

            }
            else
            {
    		    ltemp1  = (int32_t)m_pservo->servo_object[0].cur.mot.Ldm * (int32_t)m_pservo->servo_object[0].cur.mot.Imax; 
    		    ltemp2  = QMPY(m_pservo->servo_object[0].cur.ctrl.param.fbw_d , Q13(1.79907),9);
    		    lltemp  = ((int64_t)(ltemp1) *(int64_t)(ltemp2)) >> 13;
    		    lltemp  = lltemp / m_pservo->servo_object[0].cur.mot.Vmax;
    
    		    m_pservo->servo_object[0].cur.ctrl.param.kp_d = QSATLMT(lltemp,32767,0);
    		    if(m_pservo->servo_object[0].cur.ctrl.param.Ti_d != 0)
    		    {
    		        ltemp1  = ((int32_t)m_pservo->servo_object[0].cur.ctrl.param.kp_d * (int32_t)m_pservo->servo_object[0].cur.mot.TS) / 1000; 
    		        ltemp1  = (ltemp1 << 4) / m_pservo->servo_object[0].cur.ctrl.param.Ti_d;
    		        m_pservo->servo_object[0].cur.ctrl.param.ki_d = QSATLMT(ltemp1,32767,0);
    		    }
    		    else
    		    {
    		        m_pservo->servo_object[0].cur.ctrl.param.ki_d = 0;
    		    }
            }


			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;
		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		

		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}
uint32_t sdo_2007_06_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
    int32_t ltemp1,ltemp2,ltemp3;
    int64_t lltemp;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			
//for q axis-----------------------------------------------------------------------------
            //for current delay loop comptation
            if(m_pservo->servo_object[0].cur.ctrl.param.delay_cop)
            {
                ltemp1 = ((int64_t)m_pservo->servo_object[0].cur.ctrl.param.fbw_q * (int64_t)m_pservo->servo_object[0].cur.mot.TS *(int64_t)16777216)/1000000000;

                ltemp2 = std_sin(ltemp1);//Q15
                ltemp3 = (int32_t)ltemp2 * ltemp2 + (int32_t)Q15(1) * Q15(1);//Q30
                ltemp3 = (int32_t)std_sqrtf((ltemp3 * 1.0f));//Q15
                ltemp3 = ltemp3 - ltemp2;//Q15
                ltemp3 = (int32_t)QMPY64(ltemp1, ltemp3, 20);//Q15

                m_pservo->servo_object[0].cur.ctrl.param.factor = ((int64_t)ltemp3 * (int64_t)4857)/m_pservo->servo_object[0].cur.mot.TS;

    		    ltemp1  = (int32_t)m_pservo->servo_object[0].cur.mot.Lqm * (int32_t)m_pservo->servo_object[0].cur.mot.Imax; 
    		    ltemp2  = QMPY(m_pservo->servo_object[0].cur.ctrl.param.factor , Q13(1.79907),9);
    		    lltemp  = ((int64_t)(ltemp1) *(int64_t)(ltemp2)) >> 13;
    		    lltemp  = lltemp / m_pservo->servo_object[0].cur.mot.Vmax;
    
    		    m_pservo->servo_object[0].cur.ctrl.param.kp_q = QSATLMT(lltemp,32767,0);
    		    if(m_pservo->servo_object[0].cur.ctrl.param.Ti_q != 0)
    		    {
    		        ltemp1  = ((int32_t)m_pservo->servo_object[0].cur.ctrl.param.kp_q * (int32_t)m_pservo->servo_object[0].cur.mot.TS) / 1000; 
    		        ltemp1  = (ltemp1 << 4) / m_pservo->servo_object[0].cur.ctrl.param.Ti_q;
    		        m_pservo->servo_object[0].cur.ctrl.param.ki_q = QSATLMT(ltemp1,32767,0);
    		    }
    		    else
    		    {
    		        m_pservo->servo_object[0].cur.ctrl.param.ki_q = 0;
    		    }

            }
            else
            {
    		    ltemp1  = (int32_t)m_pservo->servo_object[0].cur.mot.Lqm * (int32_t)m_pservo->servo_object[0].cur.mot.Imax; 
    		    ltemp2  = QMPY(m_pservo->servo_object[0].cur.ctrl.param.fbw_q , Q13(1.79907),9);
    		    lltemp  = ((int64_t)(ltemp1) *(int64_t)(ltemp2)) >> 13;
    		    lltemp  = lltemp / m_pservo->servo_object[0].cur.mot.Vmax;
    
    		    m_pservo->servo_object[0].cur.ctrl.param.kp_q = QSATLMT(lltemp,32767,0);
    		    if(m_pservo->servo_object[0].cur.ctrl.param.Ti_q != 0)
    		    {
    		        ltemp1  = ((int32_t)m_pservo->servo_object[0].cur.ctrl.param.kp_q * (int32_t)m_pservo->servo_object[0].cur.mot.TS) / 1000; 
    		        ltemp1  = (ltemp1 << 4) / m_pservo->servo_object[0].cur.ctrl.param.Ti_q;
    		        m_pservo->servo_object[0].cur.ctrl.param.ki_q = QSATLMT(ltemp1,32767,0);
    		    }
    		    else
    		    {
    		        m_pservo->servo_object[0].cur.ctrl.param.ki_q = 0;
    		    }
            }
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
	

		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_2008_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
    int64_t lltemp,lltemp1;
    int32_t kx,sx,ltemp;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

            kx = std_scalkxgain((int32_t)m_pservo->servo_object[0].cur.mot.Vmax, 15000, 16384,&sx,0);
            kx = std_pcalkxgain(kx, m_pservo->servo_object[0].cur.fwk.param.kv , m_pservo->servo_object[0].cur.mot.Nos  ,&sx,0);
            kx = std_pcalkxgain(kx, m_pservo->servo_object[0].cur.fwk.param.tv , m_pservo->servo_object[0].cur.mot.Ldm  ,&sx,0);
            kx = std_pcalkxgain(kx, 15000           , m_pservo->servo_object[0].cur.mot.PPN  ,&sx,0);
            kx = std_pcalkxgain(kx, 60              , m_pservo->servo_object[0].cur.mot.Imax ,&sx,24);

            m_pservo->servo_object[0].cur.fwk.param.kpb = kx;

            kx = std_scalkxgain((int32_t)m_pservo->servo_object[0].cur.mot.Vmax, 15000, 16384,&sx,0);
            kx = std_pcalkxgain(kx, m_pservo->servo_object[0].cur.fwk.param.kv , m_pservo->servo_object[0].cur.mot.Nos  ,&sx,0);
            kx = std_pcalkxgain(kx, m_pservo->servo_object[0].cur.mot.TS , m_pservo->servo_object[0].cur.mot.Ldm  ,&sx,0);
            kx = std_pcalkxgain(kx, 15              , m_pservo->servo_object[0].cur.mot.PPN  ,&sx,0);
            kx = std_pcalkxgain(kx, 60              , m_pservo->servo_object[0].cur.mot.Imax ,&sx,24);
            kx = std_pcalkxgain(kx, 1048576         , 16777216    ,&sx,24);

            m_pservo->servo_object[0].cur.fwk.param.kib = kx;
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}

		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_200D_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

			m_pservo->servo_object[0].vel.vfil.param.ramp_delta = std_pcalrampdelta(m_pservo->servo_object[0].vel.vfil.param.ramp_tf,\
																					(m_pservo->servo_object[0].vel.vfil.param.TS * 100),
																					16777216);
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}

		break;

		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}
uint32_t sdo_200D_05_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;

	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

			std_filter_param_cal(&m_pservo->servo_object[0].vel.vfil.param.fil_prm[0],\
									(m_pservo->servo_object[0].vel.vfil.param.TS * 100));
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}

		break;

		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;

		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_200D_0F_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

			std_filter_param_cal(&m_pservo->servo_object[0].vel.vfil.param.fil_prm[1],\
									(m_pservo->servo_object[0].vel.vfil.param.TS * 100));
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}

		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_200E_02_callback(uint16_t m_cmd, inter_object_desc_t* m_desc, \
                              void* m_servo, uint32_t *m_in, uint32_t *m_out)
{
    uint32_t ltemp = 0;
    int16_t rtn = SERVO_OK;
    int64_t temp_val;
    (void)m_servo;

    switch (m_cmd) 
    {
        case ACC_CMD_READ:
            _default_get_value_from_ram(m_desc, &ltemp);
            temp_val = (int64_t)(int32_t)ltemp * 100;
            *m_out = (uint32_t)((temp_val >= 0) ? ((temp_val + 8388608) / 16777216) : ((temp_val - 8388608) / 16777216));
            break;

        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            if (((int32_t)(*m_in) < m_desc->attr.llim) || \
                ((int32_t)(*m_in) > m_desc->attr.ulim))
            {
                return PARAM_PARV_VALUE_INVAILD;
            }

            temp_val = ((int64_t)(int32_t)(*m_in)) << 24;
            ltemp = (uint32_t)(temp_val >= 0 ? (temp_val + 50) / 100 : (temp_val - 50) / 100);
            _default_set_value_into_ram(m_desc, ltemp);

            if (m_cmd == ACC_CMD_WRITE_FRAM)
            {
                rtn = _default_set_value_into_fram(m_desc);
                if (rtn != SERVO_OK)
                {
                    return PARAM_PARV_STORE_ERROR;
                }
            }
            break;

        case ACC_CMD_READ_FRAM:
            rtn = _default_get_value_from_fram(m_desc, &ltemp);
            temp_val = (int64_t)(int32_t)ltemp * 100;
            *m_out = (uint32_t)((temp_val >= 0) ? ((temp_val + 8388608) / 16777216) : ((temp_val - 8388608) / 16777216));
            
            if (rtn != SERVO_OK)
            {
                return PARAM_PARV_GENERAL_ERROR;
            }
            break;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;
}

//uint32_t sdo_200E_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
//								void* m_servo,uint32_t *m_in,uint32_t *m_out)
//{
//	uint32_t ltemp = 0;
//	int16_t rtn = SERVO_OK;
//	switch (m_cmd) 
//	{
//		case ACC_CMD_READ:

//			_default_get_value_from_ram(m_desc,&ltemp);
//			*m_out = (((int64_t)ltemp * 100 + 8388608) >> 24);

//		break;

//		case ACC_CMD_WRITE:
//		case ACC_CMD_WRITE_FRAM:
//			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
//			   ((int32_t)(*m_in) > m_desc->attr.ulim))
//			{
//				return PARAM_PARV_VALUE_INVAILD;
//			}
//			//set in ram
//			ltemp = (((int64_t)(*m_in) << 24) + 50) / 100;
//			_default_set_value_into_ram(m_desc, ltemp);
//			//write into fram
//			if(m_cmd == ACC_CMD_WRITE_FRAM)
//			{
//				rtn = _default_set_value_into_fram(m_desc);
//				if(rtn != SERVO_OK)
//				{
//					return PARAM_PARV_STORE_ERROR;
//				}
//			}
//		break;


//		case ACC_CMD_READ_FRAM:
//			//TODO:add write data into fram
//			rtn = _default_get_value_from_fram(m_desc,&ltemp);
//            *m_out = (((int64_t)ltemp * 100 + 8388608) >> 24);
//			if(rtn != SERVO_OK)
//			{
//				return PARAM_PARV_GENERAL_ERROR;
//			}
//		break;
//		default:
//			return PARAM_PARV_CMD_UNSUPPORT;
//		break;
	
//	}

//	return PARAM_PARV_SUCCESS;

//}


uint32_t sdo_200F_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
    int32_t sx;
    int32_t kx;
    int32_t sy;
    int32_t ky;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			

		    //kv
		    sx = 24;
		    kx = std_pcalkxmulx(Q24(0.404258996),m_pservo->servo_object[0].cur.mot.Nos,m_pservo->servo_object[0].cur.mot.Jm,&sx);
		    kx = std_pcalkxmulx(kx,m_pservo->servo_object[0].vel.ctrl.param.fbw,(100+m_pservo->servo_object[0].cur.mot.Jrat),&sx);
		    sy = 0;
		    ky = std_pcalkxmulx(m_pservo->servo_object[0].cur.mot.Imax,m_pservo->servo_object[0].cur.mot.Kti,6000,&sy);
		    m_pservo->servo_object[0].vel.ctrl.param.kv = std_pcalkxdivx(kx,sx,ky,sy,24);

		    //ki
			if(m_pservo->servo_object[0].vel.ctrl.param.ti != 0)
			{
			    sx = 0;
				m_pservo->servo_object[0].vel.ctrl.param.ki = std_scalkskxkx(m_pservo->servo_object[0].vel.ctrl.param.kv,\
																				m_pservo->servo_object[0].vel.ctrl.param.TS,\
																				(100*m_pservo->servo_object[0].vel.ctrl.param.ti),&sx,24);
			}
			else 
			{
				m_pservo->servo_object[0].vel.ctrl.param.ki = 0;
			}
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

	
		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}


uint32_t sdo_200F_0C_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
    int32_t kx;
    int32_t ky;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			
            //200F 0C
            kx = (int32_t)m_pservo->servo_object[0].vel.ctrl.param.abs_rat * m_pservo->servo_object[0].vel.ctrl.param.pos_rat;
            ky = -((int32_t)m_pservo->servo_object[0].vel.ctrl.param.abs_rat * m_pservo->servo_object[0].vel.ctrl.param.neg_rat);

            m_pservo->servo_object[0].vel.ctrl.param.ulim_kv = QSATLMT(kx,0x04000000,0);
            m_pservo->servo_object[0].vel.ctrl.param.llim_kv = QSATLMT(ky,0,-0x04000000);
            
            m_pservo->servo_object[0].vel.ctrl.param.ulim_ki = QSATLMT(kx,0x04000000,0);
            m_pservo->servo_object[0].vel.ctrl.param.llim_ki = QSATLMT(ky,0,-0x04000000);


			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

	
		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_200F_10_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
    int32_t sx;
    int32_t kx;
    int32_t sy;
    int32_t ky;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			

		    //kv
		    sx = 24;
		    kx = std_pcalkxmulx(Q24(0.404258996),m_pservo->servo_object[0].cur.mot.Nos,m_pservo->servo_object[0].cur.mot.Jm,&sx);
		    kx = std_pcalkxmulx(kx,m_pservo->servo_object[0].vel.ctrl.param.fbw_sec,(100+m_pservo->servo_object[0].cur.mot.Jrat),&sx);
		    sy = 0;
		    ky = std_pcalkxmulx(m_pservo->servo_object[0].cur.mot.Imax,m_pservo->servo_object[0].cur.mot.Kti,6000,&sy);
		    m_pservo->servo_object[0].vel.ctrl.param.kv_sec = std_pcalkxdivx(kx,sx,ky,sy,24);

		    //ki
			if(m_pservo->servo_object[0].vel.ctrl.param.ti_sec != 0)
			{
			    sx = 0;
				m_pservo->servo_object[0].vel.ctrl.param.ki_sec = std_scalkskxkx(m_pservo->servo_object[0].vel.ctrl.param.kv_sec,\
																				m_pservo->servo_object[0].vel.ctrl.param.TS,\
																				(100*m_pservo->servo_object[0].vel.ctrl.param.ti_sec),&sx,24);
			}
			else 
			{
				m_pservo->servo_object[0].vel.ctrl.param.ki_sec = 0;
			}
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

	
		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;
}

uint32_t sdo_200F_15_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
            *m_out = (int32_t)(*m_out) * (int32_t)m_pservo->servo_object[0].vel.ctrl.param.TS / 10000;
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
            m_pservo->servo_object[0].vel.ctrl.param.kvi_wa_time = (int32_t)(*m_in)*(int32_t)10000 / m_pservo->servo_object[0].vel.ctrl.param.TS;
			_default_set_value_into_ram(m_desc,m_pservo->servo_object[0].vel.ctrl.param.kvi_wa_time);
			


			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

	
		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);

            *m_out = (int32_t)(*m_out) * (int32_t)m_pservo->servo_object[0].vel.ctrl.param.TS / 10000;
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;
}


uint32_t sdo_rpm_Q24_callback(uint16_t m_cmd, inter_object_desc_t* m_desc, \
                              void* m_servo, uint32_t *m_in, uint32_t *m_out)
{
    app_servo_driver_t * m_pservo = (app_servo_driver_t *)m_servo;
    int16_t rtn = SERVO_OK;
    int32_t lltmp = 0;
    int64_t temp_val;
    int64_t nos;

    switch (m_cmd) 
    {
        case ACC_CMD_READ:
            _default_get_value_from_ram(m_desc, m_out);
            temp_val = (int64_t)(int32_t)(*m_out) * (int64_t)m_pservo->servo_object[0].cur.mot.Nos;
            *m_out = (uint32_t)((temp_val >= 0) ? ((temp_val + 8388608) / 16777216) : ((temp_val - 8388608) / 16777216));
            break;

        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            if (((int32_t)(*m_in) < m_desc->attr.llim) || \
                ((int32_t)(*m_in) > m_desc->attr.ulim))
            {
                return PARAM_PARV_VALUE_INVAILD;
            }

            temp_val = ((int64_t)(int32_t)(*m_in)) << 24;
            nos = (int64_t)m_pservo->servo_object[0].cur.mot.Nos;
            lltmp = (int32_t)((temp_val >= 0) ? ((temp_val + (nos / 2)) / nos) : ((temp_val - (nos / 2)) / nos));
            
            _default_set_value_into_ram(m_desc, lltmp);

            if (m_cmd == ACC_CMD_WRITE_FRAM)
            {
                rtn = _default_set_value_into_fram(m_desc);
                if (rtn != SERVO_OK)
                {
                    return PARAM_PARV_STORE_ERROR;
                }
            }
            break;

        case ACC_CMD_READ_FRAM:
            rtn = _default_get_value_from_fram(m_desc, m_out);
            temp_val = (int64_t)(int32_t)(*m_out) * (int64_t)m_pservo->servo_object[0].cur.mot.Nos;
            *m_out = (uint32_t)((temp_val >= 0) ? ((temp_val + 8388608) / 16777216) : ((temp_val - 8388608) / 16777216));
            
            if (rtn != SERVO_OK)
            {
                return PARAM_PARV_GENERAL_ERROR;
            }
            break;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;
}

//uint32_t sdo_rpm_Q24_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
//								void* m_servo,uint32_t *m_in,uint32_t *m_out)
//{
//	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
//	int16_t rtn = SERVO_OK;
//    int32_t lltmp = 0;
//	switch (m_cmd) 
//	{
//		case ACC_CMD_READ:

//			_default_get_value_from_ram(m_desc,m_out);
//            *m_out = (((int64_t)(*m_out) * (int64_t)m_pservo->servo_object[0].cur.mot.Nos) + Q23(1))>> 24;
//		break;

//		case ACC_CMD_WRITE:
//		case ACC_CMD_WRITE_FRAM:
//			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
//			   ((int32_t)(*m_in) > m_desc->attr.ulim))
//			{
//				return PARAM_PARV_VALUE_INVAILD;
//			}

//			//set in ram
//            lltmp = (int32_t)((((int64_t)(*m_in) << 24) + (m_pservo->servo_object[0].cur.mot.Nos >> 1)) / m_pservo->servo_object[0].cur.mot.Nos);
//			_default_set_value_into_ram(m_desc,lltmp);
			


//			//write into fram
//			if(m_cmd == ACC_CMD_WRITE_FRAM)
//			{
//				rtn = _default_set_value_into_fram(m_desc);
//				if(rtn != SERVO_OK)
//				{
//					return PARAM_PARV_STORE_ERROR;
//				}
//			}
//		break;

	
//		case ACC_CMD_READ_FRAM:
//			//TODO:add write data into fram
//			rtn = _default_get_value_from_fram(m_desc,m_out);

//            *m_out = (((int64_t)(*m_out) * (int64_t)m_pservo->servo_object[0].cur.mot.Nos) + Q23(1))>> 24;
//			if(rtn != SERVO_OK)
//			{
//				return PARAM_PARV_GENERAL_ERROR;
//			}
//		break;
//		default:
//			return PARAM_PARV_CMD_UNSUPPORT;
//		break;
	
//	}

//	return PARAM_PARV_SUCCESS;

//}

uint32_t sdo_2010_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

			std_filter_param_cal(&m_pservo->servo_object[0].vel.tfil.param.fil_prm[0],\
									(m_pservo->servo_object[0].vel.tfil.param.TS * 100));
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}

		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_2010_0C_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

			std_filter_param_cal(&m_pservo->servo_object[0].vel.tfil.param.fil_prm[1],\
									(m_pservo->servo_object[0].vel.tfil.param.TS * 100));

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}
uint32_t sdo_2010_16_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;

	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

			std_filter_param_cal(&m_pservo->servo_object[0].vel.tfil.param.fil_prm[2],\
									(m_pservo->servo_object[0].vel.tfil.param.TS * 100));

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}
uint32_t sdo_2010_20_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

			std_filter_param_cal(&m_pservo->servo_object[0].vel.tfil.param.fil_prm[3],\
									(m_pservo->servo_object[0].vel.tfil.param.TS * 100));
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}

		break;

		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}
uint32_t sdo_2010_2A_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

			std_filter_param_cal(&m_pservo->servo_object[0].vel.tfil.param.fil_prm[4],\
									(m_pservo->servo_object[0].vel.tfil.param.TS * 100));
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}
uint32_t sdo_2010_34_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

			std_filter_param_cal(&m_pservo->servo_object[0].vel.tfil.param.fil_prm[5],\
									(m_pservo->servo_object[0].vel.tfil.param.TS * 100));

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_2013_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	int32_t ltemp;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

			ltemp = QSATLMT(m_pservo->servo_object[0].pos.filter.param.smooth_time,\
								m_pservo->servo_object[0].pos.filter.param.smooth_ulim,0);
		    ltemp = ltemp * 1000 /m_pservo->servo_object[0].pos.filter.param.TS;

			m_pservo->servo_object[0].pos.filter.param.maf_num = QSATLMT(ltemp,SERVO_PCMD_MAF_NUM , 1);
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}

		break;

		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_2013_06_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

			std_filter_param_cal(&m_pservo->servo_object[0].pos.filter.param.iir_prm[0],\
									(m_pservo->servo_object[0].pos.filter.param.TS * 100));

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}
uint32_t sdo_2013_10_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

			std_filter_param_cal(&m_pservo->servo_object[0].pos.filter.param.iir_prm[1],\
									(m_pservo->servo_object[0].pos.filter.param.TS * 100));

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}
uint32_t sdo_2013_1A_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

			std_filter_param_cal(&m_pservo->servo_object[0].pos.filter.param.iir_prm[2],\
									(m_pservo->servo_object[0].pos.filter.param.TS * 100));

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}


uint32_t sdo_2014_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	int32_t sx;
	int32_t ltemp;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

			/*-------------------------------------------------------------------------------------*/
			/*------------------------[Position control gain calculate]----------------------------*/
			/*              2*pi                                                                   */
			/*  Kfbpls = -----------         [rad/pulse]                                           */
			/*             line_num(Encoder resolution)                                            */
			/*-------------------------------------------------------------------------------------*/
			/*         Kfbpls * 2^24      60                     1                                 */
			/*  Kp = ---------------- *-------- *2*pi*frequency*----                               */
			/*           overspeed       2*pi                    10                                */
			/*-------------------------------------------------------------------------------------*/ 
		    sx = 0;
		    ltemp = std_scalkxgain(m_pservo->servo_object[0].pos.ctrl.param.fbw,603,m_pservo->servo_object[0].cur.mot.Nos,&sx,0);
		    m_pservo->servo_object[0].pos.ctrl.param.kp = std_pcalkxgain(ltemp,0x100000,m_pservo->servo_object[0].cur.rsv.param.line_num_pctl,&sx,24);

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_2014_07_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	int32_t sx;
	int32_t ltemp;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

			/*-------------------------------------------------------------------------------------*/
			/*------------------------[Position control gain calculate]----------------------------*/
			/*              2*pi                                                                   */
			/*  Kfbpls = -----------         [rad/pulse]                                           */
			/*             line_num(Encoder resolution)                                            */
			/*-------------------------------------------------------------------------------------*/
			/*         Kfbpls * 2^24      60                     1                                 */
			/*  Kp = ---------------- *-------- *2*pi*frequency*----                               */
			/*           overspeed       2*pi                    10                                */
			/*-------------------------------------------------------------------------------------*/ 
		    sx = 0;
		    ltemp = std_scalkxgain(m_pservo->servo_object[0].pos.ctrl.param.fbw_sec,603,m_pservo->servo_object[0].cur.mot.Nos,&sx,0);
		    m_pservo->servo_object[0].pos.ctrl.param.kp_sec = std_pcalkxgain(ltemp,0x100000,m_pservo->servo_object[0].cur.rsv.param.line_num_pctl,&sx,24);

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}
uint32_t sdo_2014_09_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	int32_t sx;
	int32_t ltemp;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

		    sx = 0;
		    ltemp = std_scalkxgain(m_pservo->servo_object[0].pos.ctrl.param.diff_coff,96,m_pservo->servo_object[0].cur.mot.Nos,&sx,0);
		    m_pservo->servo_object[0].pos.ctrl.param.kdiff = std_pcalkxgain(ltemp,10486,m_pservo->servo_object[0].cur.rsv.param.line_num_pctl,&sx,24);

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_2014_0B_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

            std_pcalkdiffgain(m_pservo->servo_object[0].pos.ctrl.param.fre,\
                                m_pservo->servo_object[0].pos.ctrl.param.zeta,\
                                    m_pservo->servo_object[0].pos.ctrl.param.TS * 100,\
                                        m_pservo->servo_object[0].pos.ctrl.param.kd, 0xF0);

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}
uint32_t sdo_2014_0D_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
    int32_t kx;
    int32_t ky;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}
			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			
            //200F 0C
            kx = (int32_t)m_pservo->servo_object[0].pos.ctrl.param.abs_rat * m_pservo->servo_object[0].pos.ctrl.param.pos_rat;
            ky = -((int32_t)m_pservo->servo_object[0].pos.ctrl.param.abs_rat * m_pservo->servo_object[0].pos.ctrl.param.neg_rat);

            m_pservo->servo_object[0].pos.ctrl.param.po_ulim = QSATLMT(kx,0x04000000,0);
            m_pservo->servo_object[0].pos.ctrl.param.po_llim = QSATLMT(ky,0,-0x04000000);
            
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

	
		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_2014_11_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
            *m_out = (int32_t)(*m_out) * (int32_t)m_pservo->servo_object[0].pos.ctrl.param.TS / 10000;
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
            m_pservo->servo_object[0].pos.ctrl.param.kp_wa_time = (int32_t)(*m_in)*(int32_t)10000 / m_pservo->servo_object[0].pos.ctrl.param.TS;
			_default_set_value_into_ram(m_desc,m_pservo->servo_object[0].pos.ctrl.param.kp_wa_time);
			


			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

	
		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);

            *m_out = (int32_t)(*m_out) * (int32_t)m_pservo->servo_object[0].pos.ctrl.param.TS / 10000;
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2015_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	int32_t sx;
	int32_t ltemp;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

		    //Kv
		    sx = 0;
		    ltemp = std_scalkxgain(6000000,m_pservo->servo_object[0].pos.ffd.param.ffgv,m_pservo->servo_object[0].cur.mot.Nos,&sx,0);
		    ltemp = std_pcalkxgain(ltemp,0x100000,m_pservo->servo_object[0].cur.rsv.param.line_num_pctl,&sx,0);
		    m_pservo->servo_object[0].pos.ffd.param.kv = std_pcalkxgain(ltemp,0x10,m_pservo->servo_object[0].pos.ffd.param.ts,&sx,24);
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_2015_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	int32_t sx,sy;
	int32_t ltemp,ltemp1;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

		    //Ka
		    sx = 0;
		    ltemp = std_pcalkxmulx(m_pservo->servo_object[0].pos.ffd.param.ts*100,\
										m_pservo->servo_object[0].cur.mot.Imax,m_pservo->servo_object[0].cur.mot.Kti,&sx);
		    sy = 0;
		    ltemp1 = std_pcalkxmulx(107,m_pservo->servo_object[0].cur.mot.Jm,(100 + m_pservo->servo_object[0].cur.mot.Jrat),&sy);
			ltemp1 = std_pcalkxmulx(ltemp1,m_pservo->servo_object[0].pos.ffd.param.ffga, m_pservo->servo_object[0].cur.mot.Nos, &sy);
		    m_pservo->servo_object[0].pos.ffd.param.ka = std_pcalkxdivx(ltemp1,sy,ltemp,sx,24);
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;

		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_2015_07_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));

			m_pservo->servo_object[0].pos.ffd.param.kfv = std_pcalklpf1gain(m_pservo->servo_object[0].pos.ffd.param.tfv,\
																			m_pservo->servo_object[0].pos.ffd.param.ts,\
																			m_pservo->servo_object[0].pos.ffd.param.un_sel);
			m_pservo->servo_object[0].pos.ffd.param.kfa = std_pcalklpf1gain(m_pservo->servo_object[0].pos.ffd.param.tfa,\
																			m_pservo->servo_object[0].pos.ffd.param.ts,\
																			m_pservo->servo_object[0].pos.ffd.param.un_sel);
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}


uint32_t sdo_2016_AL_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			pos_egear_param_cal(&m_pservo->servo_object[0].pos.egear_in); 
			
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;

		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_2017_AL_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
			pos_egear_param_cal(&m_pservo->servo_object[0].pos.egear_ex); 
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			} 
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add write data into fram
			rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}


uint32_t sdo_201B_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{

	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	uint32_t ltmp = 0;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,&ltmp);
            *m_out = ltmp * m_pservo->servo_object[0].vel.ctrl.param.TS / 10000;
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			//1ms ---> count
			ltmp = (*m_in) * 10000 / m_pservo->servo_object[0].vel.ctrl.param.TS;
			_default_set_value_into_ram(m_desc,  ltmp);

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			} 
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add read data into fram
			rtn = _default_get_value_from_fram(m_desc,&ltmp);
			*m_out = ltmp * m_pservo->servo_object[0].vel.ctrl.param.TS / 10000;
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;


}

uint32_t sdo_201B_24_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{

	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;

	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			m_pservo->servo_object[0].seq.param.cmd_dir= (*m_in);

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			} 
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add read data into fram
			//*m_out = m_pservo->servo_object[0].seq.param.cmd_dir;
            rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;



}

uint32_t sdo_201C_06_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
    uint32_t ultmp = 0;

	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,&ultmp);
            *m_out = ((int64_t)ultmp * (int64_t)m_pservo->servo_object[0].pos.ctrl.param.TS) / 10000;
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
            ultmp = ((int64_t)(*m_in) * (int64_t)10000) / (int64_t)m_pservo->servo_object[0].pos.ctrl.param.TS;
            _default_set_value_into_ram(m_desc, ultmp);
			

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			} 
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add read data into fram
			//*m_out = m_pservo->servo_object[0].pre.param.fre;
            rtn = _default_get_value_from_fram(m_desc,&ultmp);
            *m_out = ((int64_t)ultmp * (int64_t)m_pservo->servo_object[0].pos.ctrl.param.TS) / 10000;
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}



uint32_t sdo_2021_06_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;

	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			m_pservo->servo_object[0].pre.param.fre= (*m_in);
            std_pcalkdiffgain(m_pservo->servo_object[0].pre.param.fre, m_pservo->servo_object[0].pre.param.zeta,\
                                m_pservo->servo_object[0].pre.param.TS * 100, m_pservo->servo_object[0].pre.param.kd, 0xf0);

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			} 
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add read data into fram
			//*m_out = m_pservo->servo_object[0].pre.param.fre;
            rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}


uint32_t sdo_2021_07_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;

	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			m_pservo->servo_object[0].pre.param.zeta= (*m_in);
            std_pcalkdiffgain(m_pservo->servo_object[0].pre.param.fre, m_pservo->servo_object[0].pre.param.zeta,\
                                m_pservo->servo_object[0].pre.param.TS * 100, m_pservo->servo_object[0].pre.param.kd, 0xf0);

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			} 
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add read data into fram
			//*m_out = m_pservo->servo_object[0].pre.param.zeta;
            rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}
  
uint32_t sdo_2021_08_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;

	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			m_pservo->servo_object[0].pre.param.cmd_lpf_tf= (*m_in);
            m_pservo->servo_object[0].pre.param.klpf_pre_lpf = std_pcalklpf1gain(m_pservo->servo_object[0].pre.param.cmd_lpf_tf * 10000, m_pservo->servo_object[0].pre.param.TS,0x0F);

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			} 
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add read data into fram
			//*m_out = m_pservo->servo_object[0].pre.param.cmd_lpf_tf;
            rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

} 

uint32_t sdo_2021_09_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
    int32_t ltmp;
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			m_pservo->servo_object[0].pre.param.cmd_rmp_tf= (*m_in);
            //ramp
            ltmp = m_pservo->servo_object[0].pre.param.cmd_rmp_tf * 10000 / m_pservo->servo_object[0].pre.param.TS;
            m_pservo->servo_object[0].pre.param.ramp_delta = Q24(1)/ltmp;

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			} 
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add read data into fram
			//*m_out = m_pservo->servo_object[0].pre.param.cmd_rmp_tf;
            rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;
} 

uint32_t sdo_2021_0C_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;

	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			m_pservo->servo_object[0].pre.param.acc_lpf_tf= (*m_in);
            m_pservo->servo_object[0].pre.param.klpf_acc_lpf = std_pcalklpf1gain(m_pservo->servo_object[0].pre.param.acc_lpf_tf * 10000, m_pservo->servo_object[0].pre.param.TS,0xF);

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			} 
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add read data into fram
			//*m_out = m_pservo->servo_object[0].pre.param.acc_lpf_tf;
            rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}


uint32_t sdo_2021_0D_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	int16_t rtn = SERVO_OK;

	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
		case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			m_pservo->servo_object[0].pre.param.vel_lpf= (*m_in);
            m_pservo->servo_object[0].pre.param.klpf_vel_lpf = std_pcalklpf1gain(m_pservo->servo_object[0].pre.param.vel_lpf, m_pservo->servo_object[0].pre.param.TS * 100,0x0F0);

			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			} 
		break;


		case ACC_CMD_READ_FRAM:
			//TODO:add read data into fram
			//*m_out = m_pservo->servo_object[0].pre.param.vel_lpf;
            rtn = _default_get_value_from_fram(m_desc,m_out);
			if(rtn != SERVO_OK)
			{
				return PARAM_PARV_GENERAL_ERROR;
			}
		break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_2022_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	(void)m_servo;
	int16_t ltemp;
    int16_t rtn = SERVO_OK;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
			ltemp = (int16_t)*m_out;
			*m_out = (uint32_t)(ltemp/150);
		break;
		
		case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			*m_in = (uint32_t)(((int32_t)*m_in * 150));
			_default_set_value_into_ram(m_desc,  (*m_in));
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			}
		break;

		case ACC_CMD_READ_FRAM:
			_default_get_value_from_fram(m_desc,m_out);
			ltemp = (int16_t)*m_out;
			*m_out = (uint32_t)(ltemp/150);
        break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}
uint32_t sdo_2023_02_callback(uint16_t m_cmd, inter_object_desc_t* m_desc, \
                              void* m_servo, uint32_t *m_in, uint32_t *m_out)
{
    (void)m_servo;
    int16_t rtn = SERVO_OK;
    int64_t temp_val;

    switch (m_cmd) 
    {
        case ACC_CMD_READ:
            _default_get_value_from_ram(m_desc, m_out);
            temp_val = (int64_t)(int32_t)(*m_out) * 100;
            *m_out = (uint32_t)((temp_val >= 0 )? ((temp_val + 8388608) / 16777216) : ((temp_val - 8388608) / 16777216));
            break;

        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            if (((int32_t)(*m_in) < m_desc->attr.llim) || \
                ((int32_t)(*m_in) > m_desc->attr.ulim))
            {
                return PARAM_PARV_VALUE_INVAILD;
            }

            temp_val = ((int64_t)(int32_t)(*m_in)) << 24;
            *m_in = (uint32_t)((temp_val >= 0) ? ((temp_val + 50) / 100) : ((temp_val - 50) / 100));
            _default_set_value_into_ram(m_desc, (*m_in));

            if (m_cmd == ACC_CMD_WRITE_FRAM)
            {
                rtn = _default_set_value_into_fram(m_desc);
                if (rtn != SERVO_OK)
                {
                    return PARAM_PARV_STORE_ERROR;
                }
            } 
            break;

        case ACC_CMD_READ_FRAM:
            _default_get_value_from_fram(m_desc, m_out);
            temp_val = (int64_t)(int32_t)(*m_out) * 100;
            *m_out = (uint32_t)((temp_val >= 0) ? ((temp_val + 8388608) / 16777216) : ((temp_val - 8388608) / 16777216));
            break;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;
}
//uint32_t sdo_2023_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
//								void* m_servo,uint32_t *m_in,uint32_t *m_out)
//{
//	(void)m_servo;
//    int16_t rtn = SERVO_OK;

//	switch (m_cmd) 
//	{
//		case ACC_CMD_READ:

//			_default_get_value_from_ram(m_desc,m_out);
//			*m_out = (uint32_t)((((int64_t)*m_out * 100) + (int64_t)8388608) >> 24);
//		break;

//		case ACC_CMD_WRITE:
//        case ACC_CMD_WRITE_FRAM:
//			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
//			   ((int32_t)(*m_in) > m_desc->attr.ulim))
//			{
//				return PARAM_PARV_VALUE_INVAILD;
//			}

//			//set in ram
//			*m_in = (uint32_t)(((((int32_t)*m_in) << 24) + 50)/100);
//			_default_set_value_into_ram(m_desc,  (*m_in));

//			//write into fram
//			if(m_cmd == ACC_CMD_WRITE_FRAM)
//			{
//				rtn = _default_set_value_into_fram(m_desc);
//				if(rtn != SERVO_OK)
//				{
//					return PARAM_PARV_STORE_ERROR;
//				}
//			} 
//		break;

//		case ACC_CMD_READ_FRAM:
//			_default_get_value_from_fram(m_desc,m_out);
//			*m_out = (uint32_t)((((int64_t)*m_out * 100) + (int64_t)8388608) >> 24);
//        break;
//		default:
//			return PARAM_PARV_CMD_UNSUPPORT;
//		break;
	
//	}

//	return PARAM_PARV_SUCCESS;


//}

uint32_t sdo_2023_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	(void)m_servo;
    int16_t ltemp;
    int16_t rtn = SERVO_OK;

    app_servo_driver_t * m_pservo = (app_servo_driver_t * )m_servo;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			_default_set_value_into_ram(m_desc,  (*m_in));
            m_pservo->servo_object[0].ift.param.ramp_delta =\
                 std_pcalrampdelta((*m_in),(m_pservo->servo_object[0].ift.param.TS * 100),Q24(1));
			//write into fram
			if(m_cmd == ACC_CMD_WRITE_FRAM)
			{
				rtn = _default_set_value_into_fram(m_desc);
				if(rtn != SERVO_OK)
				{
					return PARAM_PARV_STORE_ERROR;
				}
			} 
		break;

		case ACC_CMD_READ_FRAM:
			_default_get_value_from_fram(m_desc,m_out);
        break;
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;
}



uint32_t sdo_3001_Percent_to_Cur_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
	(void)m_servo;
	int16_t ltemp;
	switch (m_cmd) 
	{
		case ACC_CMD_READ:

			_default_get_value_from_ram(m_desc,m_out);
			ltemp = (int16_t)*m_out;
			*m_out = (uint32_t)(ltemp/150);
		break;

		case ACC_CMD_WRITE:
			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
			   ((int32_t)(*m_in) > m_desc->attr.ulim))
			{
				return PARAM_PARV_VALUE_INVAILD;
			}

			//set in ram
			*m_in = (uint32_t)(((int32_t)*m_in * 150));
			_default_set_value_into_ram(m_desc,  (*m_in));
			   
		break;

		case ACC_CMD_READ_FRAM:
		case ACC_CMD_WRITE_FRAM:
		default:
			return PARAM_PARV_CMD_UNSUPPORT;
		break;
	
	}

	return PARAM_PARV_SUCCESS;

}

uint32_t sdo_3001_Percent_to_Vol_callback(uint16_t m_cmd, inter_object_desc_t* m_desc, \
                                          void* m_servo, uint32_t *m_in, uint32_t *m_out)
{
    (void)m_servo;
    int64_t temp_val;

    switch (m_cmd) 
    {
        case ACC_CMD_READ:
            _default_get_value_from_ram(m_desc, m_out);
            temp_val = (int64_t)(int16_t)(*m_out) * 100;
            *m_out = (uint32_t)((temp_val >= 0) ? ((temp_val + 8192) / 16384) : ((temp_val - 8192) / 16384));
            break;

        case ACC_CMD_WRITE:
            if (((int32_t)(*m_in) < m_desc->attr.llim) || \
                ((int32_t)(*m_in) > m_desc->attr.ulim))
            {
                return PARAM_PARV_VALUE_INVAILD;
            }

            temp_val = ((int64_t)(int32_t)(*m_in)) << 14;
            *m_in = (uint32_t)((temp_val >= 0) ? ((temp_val + 50) / 100) : ((temp_val - 50) / 100));
            _default_set_value_into_ram(m_desc, (*m_in));
            break;

        case ACC_CMD_READ_FRAM:
        case ACC_CMD_WRITE_FRAM:
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;
}

//uint32_t sdo_3001_Percent_to_Vol_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
//								void* m_servo,uint32_t *m_in,uint32_t *m_out)
//{
//	(void)m_servo;
//	int16_t ltemp;
//	switch (m_cmd) 
//	{
//		case ACC_CMD_READ:

//			_default_get_value_from_ram(m_desc,m_out);
//			ltemp = (int16_t)*m_out;
//			*m_out = (uint32_t)(((int32_t)ltemp * 100 + 8192) >> 14);
//		break;

//		case ACC_CMD_WRITE:
//			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
//			   ((int32_t)(*m_in) > m_desc->attr.ulim))
//			{
//				return PARAM_PARV_VALUE_INVAILD;
//			}

//			//set in ram
//			*m_in = (uint32_t)(((((int32_t)*m_in) << 14) + 50)/100);
//			_default_set_value_into_ram(m_desc,  (*m_in));
			   
//		break;

//		case ACC_CMD_READ_FRAM:
//		case ACC_CMD_WRITE_FRAM:
//		default:
//			return PARAM_PARV_CMD_UNSUPPORT;
//		break;
	
//	}

//	return PARAM_PARV_SUCCESS;
//}

//uint32_t sdo_3001_Percent_to_SPD_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
//								void* m_servo,uint32_t *m_in,uint32_t *m_out)
//{
//	(void)m_servo;
//	switch (m_cmd) 
//	{
//		case ACC_CMD_READ:

//			_default_get_value_from_ram(m_desc,m_out);
//			*m_out = (uint32_t)((((int64_t)*m_out * 100) + (int64_t)8388608) >> 24);
//		break;

//		case ACC_CMD_WRITE:
//			if(((int32_t)(*m_in) < m_desc->attr.llim) ||\
//			   ((int32_t)(*m_in) > m_desc->attr.ulim))
//			{
//				return PARAM_PARV_VALUE_INVAILD;
//			}

//			//set in ram
//			*m_in = (uint32_t)(((((int32_t)*m_in) << 24) + 50)/100);
//			_default_set_value_into_ram(m_desc,  (*m_in));
			   
//		break;

//		case ACC_CMD_READ_FRAM:
//		case ACC_CMD_WRITE_FRAM:
//		default:
//			return PARAM_PARV_CMD_UNSUPPORT;
//		break;
	
//	}

//	return PARAM_PARV_SUCCESS;

//}
uint32_t sdo_3001_Percent_to_SPD_callback(uint16_t m_cmd, inter_object_desc_t* m_desc, \
                                          void* m_servo, uint32_t *m_in, uint32_t *m_out)
{
    (void)m_servo;
    int64_t temp_val;

    switch (m_cmd) 
    {
        case ACC_CMD_READ:
            _default_get_value_from_ram(m_desc, m_out);
            

            temp_val = (int64_t)(int32_t)(*m_out) * 100;

             *m_out = (uint32_t)((temp_val >= 0)?((temp_val + 8388608) / 16777216):((temp_val - 8388608)  / 16777216));
            break;

        case ACC_CMD_WRITE:
            if(((int32_t)(*m_in) < m_desc->attr.llim) || \
               ((int32_t)(*m_in) > m_desc->attr.ulim))
            {
                return PARAM_PARV_VALUE_INVAILD;
            }

            temp_val = ((int64_t)(int32_t)(*m_in)) << 24;

            *m_in = (temp_val >= 0)?((temp_val + 50) / 100):((temp_val - 50) / 100);

            // set in ram
            _default_set_value_into_ram(m_desc, (*m_in));
            break;

        case ACC_CMD_READ_FRAM:
        case ACC_CMD_WRITE_FRAM:
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;
}