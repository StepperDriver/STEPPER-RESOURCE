#include "inter_opfunction.h"
#include "inter_access.h"
#include "misc_config.h"

#include	"SevObjMang.h"
#include	"SevTaskSched.h"
#include "spiFramOpt.h"
#include    "wave_record_flash.h"
#include "gs_ph_res.h"
#include "gs_param_store.h"
#include "hal_interface.h"
#include "d_shm_api.h"
#include "HalHardResRZT2M.h"


#define         SERVO_TORQUE_CONSTNT_MOLECULAR            10000              
#define         SERVO_TORQUE_CONSTNT_DENOMINATOR          12                    //4096
#define BITS2BYTES(b) ((b + 7U) >> 3)

/**
 * Get object value
 *
 * This function atomically gets an object value.
 *
 * @param[in] m_obj   = object description
 * @return object value
 */

uint32_t sdo_1A000_default_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
	(void)m_servo;
    (void)m_axis;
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


extern const inter_object_table_t gobject_table;


static uint16_t ipc_map_target_index = 0;
static uint8_t  ipc_map_target_sub   = 0;
static uint32_t ipc_map_slot_addr    = 0;

uint32_t sdo_5500_mapping_callback(uint16_t m_cmd, inter_object_desc_t* m_desc, void* p_servo, uint32_t *m_in, uint32_t *m_out, int8_t m_axis)
{

    (void)p_servo;
    (void)m_axis;

    if ((m_cmd & 0xffff) == ACC_CMD_READ)
    {
        *m_out = m_desc->value;
        return PARAM_PARV_SUCCESS;
    }
    else if ((m_cmd & 0xffff) == ACC_CMD_WRITE)
    {
        m_desc->value = *m_in; 
        if (m_desc->subindex == 1) 
        {
            ipc_map_target_index = (uint16_t)((*m_in >> 16) & 0xFFFF);
            ipc_map_target_sub   = (uint8_t)((*m_in >> 8)  & 0xFF);
        }
        else if (m_desc->subindex == 2) 
        {
            ipc_map_slot_addr = *m_in;
        }
        else if (m_desc->subindex == 3) 
        {
            uint8_t ipc_map_slot_size = (uint8_t)(*m_in);
            int32_t i;

            for (i = 0; i < gobject_table.maxnode; i++) 
            {
                if (gobject_table.list[i].index == ipc_map_target_index) 
                {
                    if (ipc_map_target_sub <= gobject_table.list[i].maxsub) 
                    {

                        inter_object_desc_t *target_obj = (inter_object_desc_t *)&gobject_table.list[i].objdesc[ipc_map_target_sub];
                        
                        target_obj->slot_addr = ipc_map_slot_addr;
                        target_obj->slot_size = ipc_map_slot_size;
                        
                        break;
                    }
                }
            }
        }
        return PARAM_PARV_SUCCESS;
    }
    
    return PARAM_PARV_CMD_UNSUPPORT;
  
}

static void _default_get_value_from_ram(inter_object_desc_t *m_obj , uint32_t *m_out)
{

	if(m_obj->attr.ram_addr == 0)
	{

		*m_out = m_obj->attr.default_value;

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

static int16_t _default_set_value_into_fram(inter_object_desc_t *m_obj,uint32_t *m_in)
{

	//uint32_t fram_addr = GET_FRAM_ADDR(m_obj);
	int16_t rtn = SERVO_OK;

//	if(m_obj->attr.ram_addr == 0x00)
//	{
//			//jump the empty object
//			return SERVO_NG;
//	}
 
	switch (BITS2BYTES(m_obj->bitlength))
	{
		case 1:
			return SERVO_NG;
		break;
		case 2:
            if(m_obj->attr.ram_addr != 0)
            {
                SclFram_Write16(0,m_obj->attr.fram_addr, (uint16_t *)m_obj->attr.ram_addr);
            }
            else
            {
                SclFram_Write16(0,m_obj->attr.fram_addr, (uint16_t *)m_in);
            }
		break;
		case 4:
		case 8://not support 8 bytes parameters
            if(m_obj->attr.ram_addr != 0)
            {
                SclFram_Write32(0,m_obj->attr.fram_addr, (uint32_t *)m_obj->attr.ram_addr);
            }
            else
            {
                SclFram_Write32(0,m_obj->attr.fram_addr, (uint32_t *)m_in);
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
			return SERVO_NG;
		break;
		case 2:
			SclFramInit_Read16(0,m_obj->attr.fram_addr, (uint16_t *)m_out);
		break;
		case 4:
		case 8://not support 8 bytes parameters
			SclFramInit_Read32(0,m_obj->attr.fram_addr, (uint32_t *)m_out);
		break;
		
		default:

		break;
	}

	return rtn;
}

uint32_t sdo_default_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
    uint16_t wrcmd = m_cmd & 0xffff;
    int16_t rtn = SERVO_OK;
	switch (wrcmd) 
	{
		case ACC_CMD_READ:
			_default_get_value_from_ram(m_desc,m_out);
		break;

		case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
      
            //usigned compare with sign will convert to usigned
            if(((int32_t)(*m_in)) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)(*m_in)) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            _default_set_value_into_ram(m_desc,  (*m_in));
            
            if(wrcmd == ACC_CMD_WRITE_FRAM)
            {
              rtn = _default_set_value_into_fram(m_desc,m_in);
              if(rtn != SERVO_OK)
              {
                      return PARAM_PARV_STORE_ERROR;
              }
              else 
              {
                      return PARAM_PARV_SUCCESS;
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

uint32_t sdo_2000_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    (void)m_axis;

    if(m_in != NULL)
    {
        input_value = *m_in;
    }
    


    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //write ram
            //m_servo_obj->ebap.fpc.prm.ext_mode = (int16_t)input_value;
            input_value = (*m_in + 5) / 10;
            _default_set_value_into_ram(m_desc,input_value);
            
            
            break;
            
        case ACC_CMD_READ:
            
            //*m_out = (uint32_t)(m_servo_obj->ebap.fpc.prm.ext_mode);
          _default_get_value_from_ram(m_desc,&input_value);
          *m_out = input_value * 10;
           
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


    return PARAM_PARV_SUCCESS; 
    
    
}

//by zzd
uint32_t sdo_2000_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    wrcmd = ACC_CMD_WRITE_FRAM;
    uint32_t input_value = 0;
    
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    (void)m_axis;

    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch (wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            m_servo_obj->cur.mot.Imax_1 = (Uint16)((*m_in +50U)/ 100U);
            if (wrcmd == ACC_CMD_WRITE_FRAM)
                SclFram_Write16(m_axis, m_desc->attr.fram_addr,&m_servo_obj->cur.mot.Imax_1);
            
            break;

        case ACC_CMD_READ:
            
            *m_out = (m_servo_obj->cur.mot.Imax_1*100U);
            
            break;
        case ACC_CMD_READ_FRAM:
            SclFramInit_Read16(
                m_axis, m_desc->attr.fram_addr, (Uint16*)&input_value);

            *m_out = (uint32_t)input_value * 100U;
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }
    
    return PARAM_PARV_SUCCESS; 
}
static void sdo_2061_update_lpf1(SERVO_OBJ *obj, Uint16 level)
{
    int32 insel;

    insel = obj->vel.trf.prm.un_sel & 0x00FF;

    obj->vel.trf.prm.prmf[level].kf1 =
        KENPcalKf1gain(obj->vel.trf.prm.prmf[level].fn1,
                       obj->vel.trf.prm.ts,
                       insel);
}

static void sdo_2061_update_lpf2(SERVO_OBJ *obj, Uint16 level)
{
    int32 insel;

    insel = obj->vel.trf.prm.un_sel & 0x00FF;

    KENPcalKf2gain(obj->vel.trf.prm.prmf[level].fn2,
                   obj->vel.trf.prm.prmf[level].qx2,
                   obj->vel.trf.prm.ts,
                   obj->vel.trf.prm.prmf[level].kf2,
                   insel);
}

static void sdo_2061_update_notch(SERVO_OBJ *obj, Uint16 level)
{
    int32 ltmp;
    int32 insel;

    ltmp  = (obj->vel.trf.prm.un_sel >> 8) & 0x000F;
    insel = (obj->vel.trf.prm.un_sel & 0x00F0) | ltmp;

    if (obj->vel.trf.prm.prmf[level].fit_sel == NOTCH_FIT)
    {
        KENPcalKnf2gain(obj->vel.trf.prm.prmf[level].fn_nch,
                        obj->vel.trf.prm.prmf[level].qx_nch,
                        obj->vel.trf.prm.prmf[level].kn_nch,
                        obj->vel.trf.prm.ts,
                        obj->vel.trf.prm.prmf[level].kfn,
                        insel);
    }
    else
    {
        KENPcalAdvKnf2gain(obj->vel.trf.prm.prmf[level].fn_nch,
                           obj->vel.trf.prm.prmf[level].qx_nch,
                           obj->vel.trf.prm.prmf[level].kn_nch,
                           obj->vel.trf.prm.ts,
                           obj->vel.trf.prm.prmf[level].kfn_ad,
                           insel);
    }
}

uint32_t sdo_2061_callback(uint16_t m_cmd,
                           inter_object_desc_t *m_desc,
                           void *p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32 input_value = 0;
    Uint16 level;
    Uint16 item;
    SERVO_OBJ *obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];

    if ((m_desc->subindex < 0x01) || (m_desc->subindex > 0x3C))
    {
        return PARAM_PARV_GENERAL_ERROR;
    }

    level = (m_desc->subindex - 1) / 10;
    item  = (m_desc->subindex - 1) % 10;

    if (m_in != NULL)
    {
        input_value = (int32)(*m_in);
    }
    //wrcmd = ACC_CMD_WRITE_FRAM;
    switch (wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if (input_value < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if (input_value > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }

            switch (item)
            {
                case 0:
                    if ((input_value >= 1) && (input_value <= 4))
                    {
                        obj->vel.trf.prm.prmf[level].fit_sel = (tFitSel)input_value;
                    }
                    else
                    {
                        obj->vel.trf.prm.prmf[level].fit_sel = SHORT_CIRCUIT;
                    }
                    break;

                case 1:
                    obj->vel.trf.prm.prmf[level].fn1 = IQSatLimit(input_value, 30000, 1);
                    sdo_2061_update_lpf1(obj, level);
                    break;

                case 2:
                    obj->vel.trf.prm.prmf[level].fn2 = IQSatLimit(input_value, 30000, 1);
                    sdo_2061_update_lpf2(obj, level);
                    break;

                case 3:
                    obj->vel.trf.prm.prmf[level].qx2 = IQSatLimit(input_value, 30000, 1);
                    sdo_2061_update_lpf2(obj, level);
                    break;

                case 4:
                case 7:
                    obj->vel.trf.prm.prmf[level].fn_nch = IQSatLimit(input_value, 30000, 1);
                    sdo_2061_update_notch(obj, level);
                    break;

                case 5:
                case 8:
                    obj->vel.trf.prm.prmf[level].qx_nch = IQSatLimit(input_value, 30000, 1);
                    sdo_2061_update_notch(obj, level);
                    break;

                case 6:
                case 9:
                    obj->vel.trf.prm.prmf[level].kn_nch = IQSatLimit(input_value, 30000, 1);
                    sdo_2061_update_notch(obj, level);
                    break;

                default:
                    return PARAM_PARV_GENERAL_ERROR;
            }
            
            if ((wrcmd == ACC_CMD_WRITE_FRAM) && (m_desc->attr.fram_addr != 0x0000))
            {
                if (m_desc->bitlength == 16)
                {
                    SclFram_Write16(m_axis,
                                    m_desc->attr.fram_addr,
                                    (Uint16 *)m_desc->attr.ram_addr);
                }
                else if (m_desc->bitlength == 32)
                {
                    SclFram_Write32(m_axis,
                                    m_desc->attr.fram_addr,
                                    (Uint32 *)m_desc->attr.ram_addr);
                }
                else
                {
                    return PARAM_PARV_GENERAL_ERROR;
                }
            }

            break;
        }

        case ACC_CMD_READ:
        {
            _default_get_value_from_ram(m_desc, m_out);
            break;
        }

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}
//

uint32_t sdo_2100_callback(uint16_t m_cmd,
                           inter_object_desc_t *m_desc,
                           void *p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xFFFF;
    int32_t input_value = 0;
    SERVO_OBJ *obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];

    if ((m_desc->subindex < 0x01) ||
        (m_desc->subindex > 0x0C))
    {
        return PARAM_PARV_GENERAL_ERROR;
    }

    if (m_in != NULL)
    {
        input_value = (int32_t)(*m_in);
    }

    switch (wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            switch (m_desc->subindex)
            {
                case 0x05:
                {
                    int32_t tmp;

                    if (input_value < m_desc->attr.llim.i32Val)
                        return PARAM_PARV_VALUE_TOO_LOW;

                    if (input_value > m_desc->attr.ulim.i32Val)
                        return PARAM_PARV_VALUE_TOO_HIGH;

                    obj->prec.prm.abs_lim_rat = input_value;

                    tmp = (int32_t)obj->prec.prm.abs_lim_rat << 12;
                    obj->prec.prm.po_ulim = tmp;
                    obj->prec.prm.po_llim = -tmp;
                    obj->prec.prm.pi_ulim = (int64_t)tmp << 24;
                    obj->prec.prm.pi_llim = -((int64_t)tmp << 24);
                    break;
                }

                case 0x0A:
                {
                    int32_t tf_rmp;

                    /*        VpiPreRefRmpTfSet   ȫ  ͬ ı     Ϊ */
                    tf_rmp = IQSatLimit(input_value, 0x200000, 1);

                    obj->prec.prm.tf_rmp = tf_rmp;
                    KpiUpdatePreRampStep(obj);
                    break;
                }

                default:
                    return PARAM_PARV_GENERAL_ERROR;
            }

            if ((wrcmd == ACC_CMD_WRITE_FRAM) &&
                (m_desc->attr.fram_addr != 0))
            {
                if (m_desc->bitlength == 16)
                {
                    SclFram_Write16(
                        m_axis,
                        m_desc->attr.fram_addr,
                        (Uint16 *)m_desc->attr.ram_addr);
                }
                else if (m_desc->bitlength == 32)
                {
                    SclFram_Write32(
                        m_axis,
                        m_desc->attr.fram_addr,
                        (Uint32 *)m_desc->attr.ram_addr);
                }
                else
                {
                    return PARAM_PARV_GENERAL_ERROR;
                }
            }
            break;
        }

        case ACC_CMD_READ:
            _default_get_value_from_ram(m_desc, m_out);
            break;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2210_0A_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xFFFF;
    int32_t input_value;
    SERVO_OBJ *obj;

    if ((p_servo == NULL) || (m_desc == NULL))
    {
        return PARAM_PARV_GENERAL_ERROR;
    }

    obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];

    switch (wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if (m_in == NULL)
            {
                return PARAM_PARV_GENERAL_ERROR;
            }

            /*
             * 2210:0A    INTEGER16  
             * m_in  е 16λ  Ҫ  ת  Ϊ int16    ֤      ȷ      չ  
             */
            input_value = (int32_t)(int16_t)(uint16_t)(*m_in);

            if (input_value < -32768)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }

            if (input_value > 32767)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }

            obj->cur.adc.prm.t_mot_ofst = (int16_t)input_value;

            if (wrcmd == ACC_CMD_WRITE_FRAM)
            {
                if (m_desc->attr.fram_addr == 0)
                {
                    return PARAM_PARV_STORE_ERROR;
                }

                SclFram_Write16(
                    m_axis,
                    m_desc->attr.fram_addr,
                    (Uint16 *)&obj->cur.adc.prm.t_mot_ofst);
            }

            break;
        }

        case ACC_CMD_READ:
        {
            if (m_out == NULL)
            {
                return PARAM_PARV_GENERAL_ERROR;
            }

            /*
             *     16λԭʼλģʽ  
             *      -100    ص 16λ 0xFF9C  
             */
            *m_out = (uint32_t)(uint16_t)obj->cur.adc.prm.t_mot_ofst;
            break;
        }

        case ACC_CMD_READ_FRAM:
        {
            if (m_out == NULL)
            {
                return PARAM_PARV_GENERAL_ERROR;
            }

            SclFramInit_Read16(
                    m_axis,
                    m_desc->attr.fram_addr,
                    (Uint16 *)m_out);
            
            break;
        }

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2210_0C_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xFFFF;
    int32_t value;
    SERVO_OBJ *obj;
    Uint64 saved;

    if ((p_servo == NULL) || (m_desc == NULL))
    {
        return PARAM_PARV_GENERAL_ERROR;
    }

    obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];

    switch (wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if (m_in == NULL)
                return PARAM_PARV_GENERAL_ERROR;

            value = (int32_t)*m_in;

            if (value < m_desc->attr.llim.i32Val)
                return PARAM_PARV_VALUE_TOO_LOW;

            if (value > m_desc->attr.ulim.i32Val)
                return PARAM_PARV_VALUE_TOO_HIGH;

            if ((int64)value <= obj->pos.seq.prm.soft_pos_lim_neg)
                return PARAM_PARV_VALUE_TOO_LOW;

            if ((m_cmd == ACC_CMD_WRITE_FRAM) &&
                (m_desc->attr.fram_addr == 0))
                return PARAM_PARV_STORE_ERROR;

            obj->pos.seq.prm.soft_pos_lim_pos = (int64)value;

            if (m_cmd == ACC_CMD_WRITE_FRAM)
            {
                saved = (Uint64)obj->pos.seq.prm.soft_pos_lim_pos;
                SclFram_Write64(
                    m_axis, m_desc->attr.fram_addr, &saved);
            }
            break;
        }

        case ACC_CMD_READ:
        {
            if (m_out == NULL)
                return PARAM_PARV_GENERAL_ERROR;

            if (obj->pos.seq.prm.soft_pos_lim_pos <
                (-2147483647LL - 1LL))
                return PARAM_PARV_VALUE_TOO_LOW;

            if (obj->pos.seq.prm.soft_pos_lim_pos > 2147483647LL)
                return PARAM_PARV_VALUE_TOO_HIGH;

            *m_out = (uint32_t)(int32_t)
                     obj->pos.seq.prm.soft_pos_lim_pos;
            break;
        }
        
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}


uint32_t sdo_2210_0E_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xFFFF;
    int32_t value;
    SERVO_OBJ *obj;
    Uint64 saved;

    if ((p_servo == NULL) || (m_desc == NULL))
    {
        return PARAM_PARV_GENERAL_ERROR;
    }

    obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];

    switch (wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if (m_in == NULL)
                return PARAM_PARV_GENERAL_ERROR;

            value = (int32_t)*m_in;

            if (value < m_desc->attr.llim.i32Val)
                return PARAM_PARV_VALUE_TOO_LOW;

            if (value > m_desc->attr.ulim.i32Val)
                return PARAM_PARV_VALUE_TOO_HIGH;

            if ((int64)value >= obj->pos.seq.prm.soft_pos_lim_pos)
                return PARAM_PARV_VALUE_TOO_HIGH;

            if ((m_cmd == ACC_CMD_WRITE_FRAM) &&
                (m_desc->attr.fram_addr == 0))
                return PARAM_PARV_STORE_ERROR;

            obj->pos.seq.prm.soft_pos_lim_neg = (int64)value;

            if (m_cmd == ACC_CMD_WRITE_FRAM)
            {
                saved = (Uint64)obj->pos.seq.prm.soft_pos_lim_neg;
                SclFram_Write64(
                    m_axis, m_desc->attr.fram_addr, &saved);
            }
            break;
        }

        case ACC_CMD_READ:
        {
            if (m_out == NULL)
                return PARAM_PARV_GENERAL_ERROR;

            if (obj->pos.seq.prm.soft_pos_lim_neg <
                (-2147483647LL - 1LL))
                return PARAM_PARV_VALUE_TOO_LOW;

            if (obj->pos.seq.prm.soft_pos_lim_neg > 2147483647LL)
                return PARAM_PARV_VALUE_TOO_HIGH;

            *m_out = (uint32_t)(int32_t)
                     obj->pos.seq.prm.soft_pos_lim_neg;
            break;
        }
        
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2303_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }

     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            if(input_value == 0)
            {
                m_servo_obj->cur.rsv.acc_enc_fb  = 0;
                m_servo_obj->cur.rsv.acc_enc_fb2 = 0;
                m_servo_obj->cur.rsv.acc_enc_fb3 = 0;
                
            }

            break;
            
        case ACC_CMD_READ:
          
          if((m_servo_obj->cur.rsv.acc_enc_fb)  != 0 ||
             (m_servo_obj->cur.rsv.acc_enc_fb2) != 0 ||
             (m_servo_obj->cur.rsv.acc_enc_fb3) != 0  )
          {
                lltmp = m_servo_obj->cur.rsv.acc_enc_fb;
                if(IQAbsCal(lltmp) < IQAbsCal(m_servo_obj->cur.rsv.acc_enc_fb2))
                {
                    lltmp = m_servo_obj->cur.rsv.acc_enc_fb2;
                }
                
                if(IQAbsCal(lltmp) < IQAbsCal(m_servo_obj->cur.rsv.acc_enc_fb3))
                {
                  lltmp = m_servo_obj->cur.rsv.acc_enc_fb3;
                }
            
                *m_out = (int16_t)lltmp;
          }
          else
          {
            
                *m_out = 0;
          }
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 
  
    return PARAM_PARV_SUCCESS; 
  
  
}

uint32_t sdo_2304_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t cmd = m_cmd & 0xFFFFU;
    SERVO_DRV *drv;
    SERVO_OBJ *obj;
    //cmd = ACC_CMD_WRITE_FRAM;
    if ((m_desc == NULL) || (p_servo == NULL))
    {
        return PARAM_PARV_GENERAL_ERROR;
    }

    drv = (SERVO_DRV *)p_servo;
    obj = &drv->sev_obj[m_axis];

    switch (cmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if (m_in == NULL)
            {
                return PARAM_PARV_GENERAL_ERROR;
            }

            /*                     ޣ     м 顣 */
            if ((int32_t)(*m_in) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }

            if ((int32_t)(*m_in) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }

            if (*m_in == 1U)
            {
                /* ʹ ܣ  ڲ ENλ   㡣 */
                obj->dob.prm.mask_flag.all &=
                    (uint16_t)(~0x0001U);
            }
            else
            {
                /*  رգ  ڲ ENλ  1   */
                obj->dob.prm.mask_flag.all |= 0x0001U;
            }
            if (cmd == ACC_CMD_WRITE_FRAM)
            {
                SclFram_Write16(
                    m_axis,
                    m_desc->attr.fram_addr,
                    &obj->dob.prm.mask_flag.all);
            }
            break;
        }

        case ACC_CMD_READ:
        {
            if (m_out == NULL)
            {
                return PARAM_PARV_GENERAL_ERROR;
            }

            *m_out = ((obj->dob.prm.mask_flag.all & 0x0001U) == 0U)? 1U: 0U;
            break;
        }

        default:
        {
            return PARAM_PARV_CMD_UNSUPPORT;
        }
    }

    return PARAM_PARV_SUCCESS;
}


uint32_t sdo_3100_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    switch (wrcmd)
    {
        case  ACC_CMD_READ:
            if(m_servo_obj->ebap.fpc.prm.cfg_opt.bit.FASTDETC)
            {
              static uint16_t force_sts=0;
              switch(m_servo_obj->ebap.fpc.work_mode)
              {
                case INIT_STAGE_FPCM:
                case READY_PP_STAGE_FPCM:
                case CSP_EXM_STAGE_FPCM:
                  {
                    force_sts=m_servo_obj->ebap.fpc.work_mode;
                    break;
                  }
                case FFWD_PP_STAGE_FPCM:
                case PROB_PV_STAGE_FPCM:
                {
                    force_sts=1;
                    break;
                }
                case FORCE_PPRE_STAGE_FPCM:
                case FORCE_PV_STAGE_FPCM:
                  {
                    force_sts=2;
                    if(m_servo_obj->ebap.fpc.stop_flag)
                    {
                      force_sts=3;
                    }
                    break;
                  }
                case RETRA_PP_STAGE_FPCM:
                case RETRA_PP_DELAY_STAGE_FPCM:
                case STOP_PV_STAGE_FPCM:
                case STOP_EXM_STAGE_FPCM:
                case RETRA_PP_RUN_STAGE_FPCM:
                case 12:
                  {
                    if(force_sts==3)//由于强制保压回退导致的，必须是停止标志进入后，再判断合理
                    {
                      force_sts=3;
                    }
                    break;
                  }
                default:
                  {
                    
                    break;
                  }
              }
              
              if(m_servo_obj->ebap.fpc.pre_reach_flag)
              {
                force_sts=4;
              }
              
              *m_out = (uint32_t)force_sts;
            }
            else
            {
              //*m_out = *(uint16_t*)m_desc->ram_addr;
              *m_out = (uint32_t)m_servo_obj->ebap.fpc.work_mode;
            }
            
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
        
    }
    
    //m_servo_obj->prft.qua_insp_data[0]=*m_out;
      
    return PARAM_PARV_SUCCESS;
    
}



uint32_t sdo_3100_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];

    if(m_in != NULL)
    {
        input_value = *m_in;
    }
    


    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //write ram
            m_servo_obj->ebap.fpc.prm.ext_mode = (int16_t)input_value;
            
            break;
            
        case ACC_CMD_READ:
            
            *m_out = (uint32_t)(m_servo_obj->ebap.fpc.prm.ext_mode);
           
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


    return PARAM_PARV_SUCCESS; 
    
    
}

uint32_t sdo_3100_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];

    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }
    


    static uint16_t ctl_word=0;
    
    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
            if(m_servo_obj->ebap.fpc.prm.cfg_opt.bit.FASTDETC)
            {
              if((input_value&0x0001)==0x0001)
              {
                m_servo_obj->ebap.ctl_word.bit.EO = 1;
              }
              else
              {
                m_servo_obj->ebap.ctl_word.bit.EO = 0;
              }
              
              if((input_value&0x0002)==0x0002)
              {
                 m_servo_obj->ebap.fpc.prm.ext_mode=CSP_FP_MODE_FPEM;
              }
             
              if((input_value&0x0004)==0x0004)
              {
                 m_servo_obj->ebap.fpc.usr_retra_flag=1;
              }
              
              ctl_word=input_value;
            }
            else
            {
              if((input_value&0xFF) == 0x00)
              {
                  //*(uint16_t*)m_desc->ram_addr &= 0xFFFD;
                  //m_servo_obj->pos.seq.ctl_word.bit.EO = 0;
                  m_servo_obj->ebap.ctl_word.bit.EO = 0;
              }
              else if ((input_value&0xFF) == 0x02)
              {
                  //m_servo_obj->pos.seq.ctl_word.bit.EO = 1;
                   m_servo_obj->ebap.ctl_word.bit.EO = 1;
              }
              else 
              {
                  return PARAM_PARV_VALUE_INVAILD;
              }
            }
              break;
            
        case ACC_CMD_READ:
            if(m_servo_obj->ebap.fpc.prm.cfg_opt.bit.FASTDETC)
            {
              *m_out=ctl_word;
            }
            else
            {
              *m_out = (uint32_t)(m_servo_obj->ebap.ctl_word.all & 0x02);
            }
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    
    return PARAM_PARV_SUCCESS; 
    
}

uint32_t sdo_3100_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }
    


    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) == 0)
            {
                input_value = 0;
            }
            else if(((int32_t)input_value) == 0x5a5a)
            {
                input_value = 1;
            }
            else 
            {
                return PARAM_PARV_VALUE_INVAILD;
            }
            
            //write ram
            *(int16_t*)m_desc->attr.ram_addr = (int16_t)input_value;
            
            break;
            
        case ACC_CMD_READ:
            
            if((uint32_t)(*(int16_t*)m_desc->attr.ram_addr) == 1)
            {
                *m_out = 0x5A5A;
            }
            else 
            {
                *m_out = 0;
            }
           
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


    return PARAM_PARV_SUCCESS; 
    
}


uint32_t sdo_3100_07_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }
    

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
           
            if(((int32_t)input_value) == 1)
            {
                m_servo_obj->ebap.fpc.prm.cfg_opt.all&=0xFFFB;
            }
            else if(((int32_t)input_value) == 2)
            {
                m_servo_obj->ebap.fpc.prm.cfg_opt.all|=0x0004;
            }
            else 
            {
                return PARAM_PARV_VALUE_INVAILD;
            }
            break;
            
        case ACC_CMD_READ:
            
            if((m_servo_obj->ebap.fpc.prm.cfg_opt.all)&0x0004)
            {
              *m_out =2;
            }
            else
            {
              *m_out =1;
            }
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


      return PARAM_PARV_SUCCESS; 
}


uint32_t sdo_3100_08_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }
    

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
           
            if(((int32_t)input_value) == 1)
            {
                m_servo_obj->cur.pro.prm.alm_mask_flag.all |= 0x0000800;
            }
            else if(((int32_t)input_value) == 0)
            {
                m_servo_obj->cur.pro.prm.alm_mask_flag.all &= 0xFFFFF7FF;
            }
            else
            {
                return PARAM_PARV_VALUE_INVAILD;
            }
            break;
            
        case ACC_CMD_READ:
            
            if((m_servo_obj->cur.pro.prm.alm_mask_flag.all)&0x0000800)
            {
              *m_out =1;
            }
            else
            {
              *m_out =0;
            }
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


      return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_3100_09_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int32_t ltmp;
    int32_t ltmp1;
    Uint16 utmp;
    uint8_t shift = 16;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }

    
    
    //read 21d1	
    if(m_enc_cfg->high_resolution)
    {
        shift = 24;
    }
    
    
    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
            
            //usigned compare with sign will convert to usigned
            if((input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if((input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
           
            //convert  2158  elec gear
            //需要判断21D1对象字的Bit位
            //integer
            lltmp = (int64_t)((int64_t)input_value * (int64_t)m_servo_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo_obj->pos.gear.prm.d;
            
            lltmp = lltmp / ((int64_t)m_servo_obj->pos.gear.prm.c << shift);
            ltmp  = IQSatLimit(lltmp,2147483646,0);
            
            //remainder
            ltmp1 = (int32_t)((int64_t)((int64_t)input_value * (int64_t)m_servo_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo_obj->pos.gear.prm.d % ((int64_t)m_servo_obj->pos.gear.prm.c << shift));
            //remainder != 0
            if(ltmp1 != 0)
            {
                ltmp += ((ltmp >0) ? (1):(-1));
            }
            
            //write ram
            *(int32_t*)m_desc->attr.ram_addr = ltmp;
            break;
        case ACC_CMD_READ:
            
            //read from ram
            ltmp = (*(int32_t*)m_desc->attr.ram_addr);
            //2158 --> convert pulse
            ltmp = (int32_t)(((int64_t)ltmp * (int64_t)m_servo_obj->pos.gear.prm.c << shift)/ \
                             ((int64_t)m_servo_obj->pos.mkr.prm.rot_res * (int64_t)m_servo_obj->pos.gear.prm.d));
            *m_out = (uint32_t)ltmp;
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_3100_0B_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }
    

    switch(wrcmd)
    {
        
           

            
        case ACC_CMD_READ:
            
            //TODO：add code
            if(m_servo_obj->ebap.fpc.pml_flag)
            {
              *m_out =1;
            }
            else
            {
              *m_out =0;
            }
            break;
        
        case ACC_CMD_WRITE:
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


      return PARAM_PARV_SUCCESS; 
}


uint32_t sdo_3101_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int32_t ltmp;
    int32_t ltmp1;
    Uint16 utmp;
    uint8_t shift = 16;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];

    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }

    
    
    //read 21d1
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);		
    if(m_enc_cfg->high_resolution)
    {
        shift = 24;
    }
    
    
    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
            
            //usigned compare with sign will convert to usigned
            if((input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if((input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
           
            //convert  2158  elec gear
            //需要判断21D1对象字的Bit位
            //integer
            lltmp = (int64_t)((int64_t)input_value * (int64_t)m_servo_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo_obj->pos.gear.prm.d;
            
            lltmp = lltmp / ((int64_t)m_servo_obj->pos.gear.prm.c << shift);
            ltmp  = IQSatLimit(lltmp,2147483646,0);
            //remainder
            ltmp1 = (int32_t)((int64_t)((int64_t)input_value * (int64_t)m_servo_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo_obj->pos.gear.prm.d % ((int64_t)m_servo_obj->pos.gear.prm.c << shift));
            //remainder != 0
            if(ltmp1 != 0)
            {
                ltmp += ((ltmp >0) ? (1):(-1));
            }
            
            //write ram
            *(int32_t*)m_desc->attr.ram_addr = ltmp;
            break;
        case ACC_CMD_READ:
            
            //read from ram
            ltmp = (*(int32_t*)m_desc->attr.ram_addr);
            //2158 --> convert pulse
            ltmp = (int32_t)(((int64_t)ltmp * (int64_t)m_servo_obj->pos.gear.prm.c << shift)/ \
                             ((int64_t)m_servo_obj->pos.mkr.prm.rot_res * (int64_t)m_servo_obj->pos.gear.prm.d));
            *m_out = (uint32_t)ltmp;
            
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;

}

uint32_t sdo_3101_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int32_t ltmp;
    int32_t ltmp1;
    Uint16 utmp;
    uint8_t shift = 16;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];

    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }

    
    //read 21d1
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);		
    if(m_enc_cfg->high_resolution)
    {
        shift = 24;
    }
    
    
    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
            
            //usigned compare with sign will convert to usigned
            if((input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if((input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
           
            //convert  2158  elec gear
            //需要判断21D1对象字的Bit位
            //integer
            lltmp = (int64_t)((int64_t)input_value * (int64_t)m_servo_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo_obj->pos.gear.prm.d;
            
            lltmp = lltmp / ((int64_t)m_servo_obj->pos.gear.prm.c << shift);
            ltmp  = IQSatLimit(lltmp,2147483646,0);

            ltmp1 = (int32_t)((int64_t)((int64_t)input_value * (int64_t)m_servo_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo_obj->pos.gear.prm.d % ((int64_t)m_servo_obj->pos.gear.prm.c << shift));
            //remainder != 0
            if(ltmp1 != 0)
            {
                ltmp += ((ltmp >0) ? (1):(-1));
            }
            
            if(ltmp >= m_servo_obj->ebap.fpc.prm.pos_mv_lim)
            {
                return PARAM_PARV_VALUE_INVAILD;
            }
            
            //write ram
            *(int32_t*)m_desc->attr.ram_addr = ltmp;
            break;
        case ACC_CMD_READ:
            
            //read from ram
            ltmp = (*(int32_t*)m_desc->attr.ram_addr);
            //2158 --> convert pulse
            ltmp = (int32_t)(((int64_t)ltmp * (int64_t)m_servo_obj->pos.gear.prm.c << shift)/ \
                             ((int64_t)m_servo_obj->pos.mkr.prm.rot_res * (int64_t)m_servo_obj->pos.gear.prm.d));
            *m_out = (uint32_t)ltmp;
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;

}


uint32_t sdo_3101_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int32_t ltmp;
    int32_t ltmp1;
    Uint16 utmp;
    uint8_t shift = 16;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];

    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }

    
    
    //read 21d1
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);		
    if(m_enc_cfg->high_resolution)
    {
        shift = 24;
    }
    
    
    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
            
            //usigned compare with sign will convert to usigned
            if((input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if((input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
           
            //convert  2158  elec gear
            //需要判断21D1对象字的Bit位
            //integer
            lltmp = (int64_t)((int64_t)input_value * (int64_t)m_servo_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo_obj->pos.gear.prm.d;
            
            lltmp = lltmp / ((int64_t)m_servo_obj->pos.gear.prm.c << shift);
            ltmp  = IQSatLimit(lltmp,2147483646,0);
            
            //remainder
            ltmp1 = (int32_t)((int64_t)((int64_t)input_value * (int64_t)m_servo_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo_obj->pos.gear.prm.d % ((int64_t)m_servo_obj->pos.gear.prm.c << shift));
            //remainder != 0
            if(ltmp1 != 0)
            {
                ltmp += ((ltmp >0) ? (1):(-1));
            }
            
            if(ltmp >= m_servo_obj->ebap.fpc.prm.vcmd_sw_pos_thd)
            {
                return PARAM_PARV_VALUE_INVAILD;
            }
            
            //write ram
            *(int32_t*)m_desc->attr.ram_addr = ltmp;
            break;
        case ACC_CMD_READ:
            
            //read from ram
            ltmp = (*(int32_t*)m_desc->attr.ram_addr);
            //2158 --> convert pulse
            ltmp = (int32_t)(((int64_t)ltmp * (int64_t)m_servo_obj->pos.gear.prm.c << shift)/ \
                             ((int64_t)m_servo_obj->pos.mkr.prm.rot_res * (int64_t)m_servo_obj->pos.gear.prm.d));
            *m_out = (uint32_t)ltmp;
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;

}


uint32_t sdo_3101_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int32_t ltmp;
    int32_t ltmp1;
    Uint16 utmp;
    uint8_t shift = 16;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }

    
    
    //read 21d1
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);		
    if(m_enc_cfg->high_resolution)
    {
        shift = 24;
    }
    
    
    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
            
            //usigned compare with sign will convert to usigned
            if((input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if((input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
           
            //convert  2158  elec gear
            //需要判断21D1对象字的Bit位
            //integer
            lltmp = (int64_t)((int64_t)input_value * (int64_t)m_servo_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo_obj->pos.gear.prm.d;
            
            lltmp = lltmp / ((int64_t)m_servo_obj->pos.gear.prm.c << shift);
            
            ltmp  = IQSatLimit(lltmp,2147483646,0);
            //remainder
            ltmp1 = (int32_t)((int64_t)((int64_t)input_value * (int64_t)m_servo_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo_obj->pos.gear.prm.d % ((int64_t)m_servo_obj->pos.gear.prm.c << shift));
            //remainder != 0
            if(ltmp1 != 0)
            {
                ltmp += ((ltmp >0) ? (1):(-1));
            }
            
            if(ltmp >= m_servo_obj->ebap.fpc.prm.ffwd_pos_cmd)
            {
                return PARAM_PARV_VALUE_INVAILD;
            }
            
            //write ram
            *(int32_t*)m_desc->attr.ram_addr = ltmp;
            break;
        case ACC_CMD_READ:
            
            //read from ram
            ltmp = (*(int32_t*)m_desc->attr.ram_addr);
            //2158 --> convert pulse
            ltmp = (int32_t)(((int64_t)ltmp * (int64_t)m_servo_obj->pos.gear.prm.c << shift)/ \
                             ((int64_t)m_servo_obj->pos.mkr.prm.rot_res * (int64_t)m_servo_obj->pos.gear.prm.d));
            *m_out = (uint32_t)ltmp;
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;

}

uint32_t sdo_3101_05_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t lutmp;
    int32_t input_value = 0;
    int64_t lltmp;
    Uint16 utmp;
    uint8_t shift = 16;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    

    
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);		
    if(m_enc_cfg->high_resolution)
    {
        shift = 24;
    }
    
    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
            
            //usigned compare with sign will convert to usigned

            

            //convert pulse/ms --> unit[2^24/Nos]
            lltmp = (int64_t)((((int64_t)input_value << (24-shift)) * (int64_t)m_servo_obj->pos.gear.prm.d *60) / ((int64_t)m_servo_obj->pos.gear.prm.c)); //r/min
            
            //round off
            lltmp = (lltmp + (m_servo_obj->cur.mot.Nos_1 >> 1))/ (int64_t)m_servo_obj->cur.mot.Nos_1;      //[2^24/Nos]
            
            input_value = (uint32_t)IQSatLimit(lltmp, 0x70000000, 1);
            
            //input_value += 1;
            
            if((input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if((input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //write ram
            *(int32_t*)m_desc->attr.ram_addr = (int32_t)input_value;
            
            
            break;
            
        case ACC_CMD_READ:
            
            lutmp = (uint32_t)(*(int32_t*)m_desc->attr.ram_addr);

            //convert to [2^24/Nos]--> pulse/ms
            lltmp = (int64_t)lutmp * (int64_t)m_servo_obj->cur.mot.Nos_1;
            lltmp = (lltmp * ((int64_t)m_servo_obj->pos.gear.prm.c) / (((int64_t)m_servo_obj->pos.gear.prm.d *60) << (24-shift)));
            *m_out = (uint32_t)lltmp;
            
            break;
            
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;  
}


uint32_t sdo_3101_09_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int32_t ltmp;
    Uint16 utmp;
    uint8_t shift = 16;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }

    
    
    //read 21d1
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);		
    if(m_enc_cfg->high_resolution)
    {
        shift = 24;
    }
    
    
    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
            
            //usigned compare with sign will convert to usigned
            if((input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if((input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
           
            //convert  2158  elec gear
            //需要判断21D1对象字的Bit位
            //integer
            lltmp = (int64_t)((int64_t)input_value * (int64_t)m_servo_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo_obj->pos.gear.prm.d;
            
            lltmp = lltmp / ((int64_t)m_servo_obj->pos.gear.prm.c << shift);
            
            //round off
            lltmp = (lltmp + 5000) / 10000;
            ltmp  = IQSatLimit(lltmp,2147483646,0);
            
            
//            ltmp  = (int32_t)((int64_t)((int64_t)input_value * (int64_t)m_servo_obj->pos.mkr.prm.rot_res)*\
//                              (int64_t)m_servo_obj->pos.gear.prm.d / ((int64_t)m_servo_obj->pos.gear.prm.c << shift)) / 100;
//            
            //ltmp  = IQSatLimit(lltmp,2147483646,0);
            //remainder
//            ltmp1 = (int32_t)((int64_t)((int64_t)input_value * (int64_t)m_servo_obj->pos.mkr.prm.rot_res)*\
//                              (int64_t)m_servo_obj->pos.gear.prm.d % ((int64_t)m_servo_obj->pos.gear.prm.c << shift));
//            //remainder != 0
//            if(ltmp1 != 0)
//            {
//                ltmp += ((ltmp >0) ? (1):(-1));
//            }
            
            //write ram
            *(int32_t*)m_desc->attr.ram_addr = ltmp;
            break;
        case ACC_CMD_READ:
            
            //read from ram
            ltmp = (*(int32_t*)m_desc->attr.ram_addr);
            
            ltmp = (int32_t)(((int64_t)ltmp *10000 * (int64_t)m_servo_obj->pos.gear.prm.c << shift)/ \
                             ((int64_t)m_servo_obj->pos.mkr.prm.rot_res * (int64_t)m_servo_obj->pos.gear.prm.d));
            *m_out = (uint32_t)ltmp;
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;
    
}



uint32_t sdo_3101_0F_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    uint16_t utmp;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
 
    if(m_in != NULL)
    {
        input_value = *m_in;
    }
    

    
    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //convert % --> 4096 round off
            input_value = (input_value * 4096 + 5000) / 10000;
            
            //write ram
            *(int16_t*)m_desc->attr.ram_addr = (int16_t)input_value;
            break;
            
        case ACC_CMD_READ:
    
            utmp = (uint32_t)(*(int16_t*)m_desc->attr.ram_addr);
            //convert 4096 --> 100
            utmp = ((utmp * 10000) >> 12);
            
            *m_out = (uint32_t)utmp;
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }     

    return PARAM_PARV_SUCCESS; 
       
}


uint32_t sdo_3101_11_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    uint16_t utmp;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
 
    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //convert 10000--> 15000
            input_value = input_value * 15 / 10;
            
            //write ram
            *(int16_t*)m_desc->attr.ram_addr = (int16_t)input_value;
            break;
            
        case ACC_CMD_READ:
            
            utmp = (uint32_t)(*(int16_t*)m_desc->attr.ram_addr);
                
            //convert 15000 --> 10000
            utmp = ((utmp * 10) /15);
            
            *m_out = (uint32_t)utmp;
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS; 
       
} 

uint32_t sdo_3101_12_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t ltmp;
    int32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
 
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            input_value = input_value/ 1000;
            
            //write ram
            *(int16_t*)m_desc->attr.ram_addr = (int16_t)input_value;
            break;
            
        case ACC_CMD_READ:
            
            ltmp = (int32_t)(*(int16_t*)m_desc->attr.ram_addr);
                
            ltmp = ((ltmp * 1000));
            
            *m_out = (uint32_t)ltmp;
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS; 
       
} 

uint32_t sdo_3101_13_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
 
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //round off
            lltmp = ((((int64_t)m_servo_obj->ebap.fpc.prm.k_g_to_tqr * input_value * 15) >> 26) + 1) >> 1;
            *(int32_t*)m_desc->attr.ram_addr = (int32_t)lltmp;

            break;
            
        case ACC_CMD_READ:
             lltmp =  ((int64_t)*(int32_t*)m_desc->attr.ram_addr << 27) /(15 * m_servo_obj->ebap.fpc.prm.k_g_to_tqr );
             
             *m_out = (uint32_t)lltmp;

            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;
    
    
}

uint32_t sdo_3101_14_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    SERVO_DRV *m_servo=(SERVO_DRV *)p_servo;



     switch(wrcmd)
    {
        case ACC_CMD_READ:
             lltmp =  ((int64_t)m_servo_obj->ebap.fpc.prm.pre_g_cmd * m_servo_obj->cur.ctl.iq_ref*1000) / m_servo[m_axis].sev_task->iq_ref;
             if(0x04 == m_servo_obj->ebap.fpc.work_mode)
             {
                *m_out = (uint32_t)lltmp;
             }
             else 
             {
                 *m_out = 0;
             }


            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;
    
}


uint32_t sdo_3103_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
 
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //22bd
            *(Uint16*)m_desc->attr.ram_addr = (Uint32)input_value / 10000;

            break;
            
        case ACC_CMD_READ:
            *m_out =  (*(Uint16*)m_desc->attr.ram_addr) * 10000;

            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;  
    
}


uint32_t sdo_3103_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
 
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            if((m_servo_obj->prft.prm.pre_max * 6667) < input_value)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //201d
            lltmp = ((int64_t)input_value << 12) / ((int64_t)m_servo_obj->prft.prm.pre_max * 1000);
            *(int16*)m_desc->attr.ram_addr = (int16)lltmp;

            break;
            
        case ACC_CMD_READ:
            
            lltmp = (((int64_t)(*(int16*)m_desc->attr.ram_addr) * ((int64_t)1000 * m_servo_obj->prft.prm.pre_max)) >> 12);
            *m_out = (uint32_t)lltmp;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;    
    

}


uint32_t sdo_3103_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
 
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            
            //23da
            lltmp = ((int64_t)input_value << 24) / ((int64_t)10000 * m_servo_obj->prft.prm.pre_max);
            
            lltmp = (lltmp << 15) / m_servo_obj->ebap.fpc.prm.k_g_to_tqr;
            
            if(lltmp <= 0 || lltmp >= 2147483647)
            {
                return PARAM_PARV_VALUE_INVAILD;
            }
            
            lltmp = IQSatLimit(lltmp,2147483647,0);

            *(int32*)m_desc->attr.ram_addr = (int32)lltmp;

            break;
            
        case ACC_CMD_READ:
            
            //lltmp = ((int64_t)(*(int32*)m_desc->attr.ram_addr) * ((int64_t)10000 * m_servo_obj->prft.prm.pre_max * m_servo_obj->ebap.fpc.prm.k_g_to_tqr)) >> 39;
            lltmp = ((int64_t)(*(int32*)m_desc->attr.ram_addr) * (((int64_t)625 * m_servo_obj->prft.prm.pre_max * m_servo_obj->ebap.fpc.prm.k_g_to_tqr)) >> 15) >> 20;

            *m_out = (uint32_t)lltmp;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;    
    
    
}


uint32_t sdo_3103_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
 
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            
            //23e3
            lltmp = input_value;
            lltmp = (((int64_t)lltmp << 24) + 5000) / 10000;

            *(int32*)m_desc->attr.ram_addr = (int32)lltmp;

            break;
            
        case ACC_CMD_READ:
            
            lltmp = ((int64_t)(*(int32*)m_desc->attr.ram_addr) *10000) >> 24;
                    
            *m_out = (uint32_t)lltmp;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;   
    
}


uint32_t sdo_3103_05_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
 
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    

     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            
            //23DB
            lltmp = ((int64_t)input_value << 15) / 10000;

            *(int32*)m_desc->attr.ram_addr = (int32)lltmp;

            break;
            
        case ACC_CMD_READ:
            
            lltmp = ((*(int32*)m_desc->attr.ram_addr) *10000) >> 15;
                    
            *m_out = (uint32_t)lltmp;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;   
    
}



uint32_t sdo_3103_06_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    

     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            
            //2425
            lltmp = ((int64_t)input_value << 24) / ((int64_t)m_servo_obj->prft.prm.pre_max *(-10000));
            
            lltmp = (lltmp << 15)/ (int64_t)m_servo_obj->ebap.fpc.prm.k_g_to_tqr;
            
            *(int32*)m_desc->attr.ram_addr = (int32)lltmp;

            break;
            
        case ACC_CMD_READ:
            
            //lltmp = ((int64_t)(*(int32*)m_desc->attr.ram_addr) * ((int64_t)m_servo_obj->prft.prm.pre_max * (int64_t)m_servo_obj->ebap.fpc.prm.k_g_to_tqr) * (-10000)) >> 39;
            lltmp = ((int64_t)(*(int32*)m_desc->attr.ram_addr) * (((int64_t)m_servo_obj->prft.prm.pre_max * (int64_t)m_servo_obj->ebap.fpc.prm.k_g_to_tqr) * (-625)) >> 15) >> 20;
                 
            *m_out = (uint32_t)lltmp;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;   
    
    
    
}


uint32_t sdo_3103_07_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
 
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            
            //23DB
            lltmp = (((int64_t)input_value << 15) + 5000) / 10000;

            *(int32*)m_desc->attr.ram_addr = (int32)lltmp;

            break;
            
        case ACC_CMD_READ:
            
            lltmp = ((*(int32*)m_desc->attr.ram_addr) *10000) >> 15;
                    
            *m_out = (uint32_t)lltmp;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;   
    
    
}

uint32_t sdo_3103_08_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
 
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    
 

     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            
            //23DB
            lltmp = (((int64_t)input_value << 24)  + 5000) / 10000;

            *(int32*)m_desc->attr.ram_addr = (int32)lltmp;

            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write32(m_axis, m_desc->attr.fram_addr,(Uint32 *)&lltmp);
            }
            break;
            
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
            lltmp=(int64_t)((*(int32*)m_desc->attr.ram_addr));

            if(lltmp>=0)
            {
               lltmp = (lltmp *10000+8388608) >> 24;
            }
            else {
               lltmp = (lltmp *10000-8388608) >> 24;
            }
                    
            *m_out = (uint32_t)lltmp;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;   
    
    
}



uint32_t sdo_3103_09_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
   uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
 
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_READ:
            
//            lltmp = (((int64_t)(*(int16*)m_desc->attr.ram_addr) - m_servo_obj->cur.adc.prm.pre_ofst) * 20000 \
//                    * m_servo_obj->prft.prm.pre_max * m_servo_obj->cur.adc.prm.kpre* m_servo_obj->ebap.fpc.prm.k_g_to_tqr) >> 43;
          
            lltmp = (((int64_t)(*(int16*)m_desc->attr.ram_addr) - m_servo_obj->cur.adc.prm.pre_ofst) * (int64_t)625 \
                    * (((int64_t)m_servo_obj->prft.prm.pre_max * (int64_t)m_servo_obj->cur.adc.prm.kpre* m_servo_obj->ebap.fpc.prm.k_g_to_tqr) >> 15)) >> 23;    
            
            *m_out = (uint32_t)lltmp;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;   
    
    
    
    
}


uint32_t sdo_3103_0A_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
 
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    

     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            
            //23DB
            lltmp = (((int64_t)input_value << 24) + 5000) / 10000;

            *(int32*)m_desc->attr.ram_addr = (int32)lltmp;

            break;
            
        case ACC_CMD_READ:
            
            lltmp = ((int64_t)(*(int32*)m_desc->attr.ram_addr) *10000) >> 24;
                    
            *m_out = (uint32_t)lltmp;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;    
    
}
uint32_t sdo_3103_0B_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            
            //23DB
            lltmp = input_value;

            *(int16*)m_desc->attr.ram_addr = (int16)lltmp;

            break;
            
        case ACC_CMD_READ:
            
            lltmp = (*(int16*)m_desc->attr.ram_addr);
                    
            *m_out = (uint32_t)lltmp;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;    
    
}



uint32_t sdo_3103_0D_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            
            //201E
            lltmp = input_value;
            lltmp = ((int64_t)(((int64_t)(lltmp << 30) / m_servo_obj->ebap.fpc.prm.k_g_to_tqr) << 12)) / ((int64_t)m_servo_obj->prft.prm.pre_max * m_servo_obj->cur.adc.prm.kpre * 10000);
            
            if(((int32_t)lltmp) < -32767)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)lltmp) > 32767)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            *(int16*)m_desc->attr.ram_addr = (int16_t)(-lltmp);
            break;
            
        case ACC_CMD_READ:
            
//            lltmp = (((int64_t)(*(int16*)m_desc->attr.ram_addr)) * 20000 \
//                    * m_servo_obj->prft.prm.pre_max * m_servo_obj->cur.adc.prm.kpre* m_servo_obj->ebap.fpc.prm.k_g_to_tqr) >> 43;
//                         
            lltmp = (((int64_t)(*(int16*)m_desc->attr.ram_addr)) * (int64_t)625 \
                    * (((int64_t)m_servo_obj->prft.prm.pre_max * (int64_t)m_servo_obj->cur.adc.prm.kpre* (int64_t)m_servo_obj->ebap.fpc.prm.k_g_to_tqr) >> 15)) >> 23;    
            
            *m_out = (uint32_t)(-lltmp);
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 

    return PARAM_PARV_SUCCESS;    
}

uint32_t sdo_3103_0E_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            
            //201E
            lltmp = input_value;
            lltmp = (int64_t)((int64_t)(lltmp << 14) / ((int64_t)m_servo_obj->prft.prm.pre_max * 10000));
            
            if(((int32_t)lltmp) < 0)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)lltmp) > 16384)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            *(int16*)m_desc->attr.ram_addr = (int16_t)(lltmp);
            break;
            
        case ACC_CMD_READ:
            
//            lltmp = (((int64_t)(*(int16*)m_desc->attr.ram_addr)) * 20000 \
//                    * m_servo_obj->prft.prm.pre_max * m_servo_obj->cur.adc.prm.kpre* m_servo_obj->ebap.fpc.prm.k_g_to_tqr) >> 43;
//                         
            lltmp = ((int64_t)(*(int16*)m_desc->attr.ram_addr))* (((int64_t)m_servo_obj->prft.prm.pre_max * 10000)) >> 14;    
            
            *m_out = (uint32_t)(lltmp);
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 

    return PARAM_PARV_SUCCESS;    
}

uint32_t sdo_3103_0F_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            
            *(int32*)m_desc->attr.ram_addr = input_value;
            
            
            break;
            
        case ACC_CMD_READ:
            
            
            *m_out = (uint32_t)(*(int32*)m_desc->attr.ram_addr);
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 

    return PARAM_PARV_SUCCESS;    
}

uint32_t sdo_3104_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //toggle
            if(input_value == 0x5A5A)
            {
              
              
            }
            else if(input_value == 0)
            {
              
              
            }
            else
            {
                return PARAM_PARV_VALUE_INVAILD;
            }
            
            
            break;
            
        case ACC_CMD_READ:
            
            
            *m_out = 0;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 

    return PARAM_PARV_SUCCESS;    
}


uint32_t sdo_3104_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        


            
        case ACC_CMD_READ:
            
            
            *m_out = 0;
  
            break;
        case ACC_CMD_WRITE:
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 

    return PARAM_PARV_SUCCESS;    
}
uint32_t sdo_3104_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            

            
            
            break;
            
        case ACC_CMD_READ:
            
            
            *m_out = 0;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 

    return PARAM_PARV_SUCCESS;    
}



uint32_t sdo_3104_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            
            
            
            
            break;
            
        case ACC_CMD_READ:
            
            
            *m_out = 0;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 

    return PARAM_PARV_SUCCESS;
}

/*----------------------------------------------------------------------------
 * 0x5000:01 / 0x5000:02 共用 FRAM 字 PRM_STATION_STATION_ID(DSP_STORE_MSG)
 *   bit4 id_auto_set_en(0/手动 1/自动)   bit8~15 station_id
 * 写入读-改-写，其它位保持不变，重新上电生效
 *--------------------------------------------------------------------------*/
#define STATION_ID_MASK         (0xFF00u)
#define STATION_ID_SHIFT        (8u)
#define STATION_AUTO_EN_MASK    (0x0010u)
#define STATION_AUTO_EN_SHIFT   (4u)

uint32_t sdo_5000_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint16_t station_msg = 0u;
    int32_t  input_value = 0;
    (void)p_servo;

    if(m_in != NULL)
    {
        input_value = (int32_t)(*m_in);
    }

    SclFramInit_Read16(m_axis, PRM_STATION_STATION_ID, &station_msg);
    if(station_msg == 0xFFFFu) { station_msg = 0x0000u; }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            if(input_value < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(input_value > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }

            station_msg &= (uint16_t)(~STATION_ID_MASK);
            station_msg |= (uint16_t)(((uint16_t)input_value << STATION_ID_SHIFT) & STATION_ID_MASK);

            SclFram_Write16(m_axis, PRM_STATION_STATION_ID, &station_msg);
            break;

        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
            *m_out = (uint32_t)((station_msg & STATION_ID_MASK) >> STATION_ID_SHIFT);
            break;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

/*----------------------------------------------------------------------------
 * 0x2070 Device_Info(RO): 01 device type(common for every device)
 *--------------------------------------------------------------------------*/
uint32_t sdo_2070_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    (void)p_servo;
    (void)m_axis;
    (void)m_in;

    switch(wrcmd)
    {
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
            switch(m_desc->subindex)
            {
                case 0x01:  *m_out = (uint32_t)(DEVICE_TYPE);                    break;
                default:    return PARAM_PARV_SUB_NOT_EXIST;
            }
            break;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

/*----------------------------------------------------------------------------
 * 0x2071 Version_Info(RO): 01-03 servo core, 04-06 protocol core(from
 * st_shm.proto_ver), 07 local hardware version
 *--------------------------------------------------------------------------*/
uint32_t sdo_2071_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    (void)p_servo;
    (void)m_axis;
    (void)m_in;

    switch(wrcmd)
    {
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
            switch(m_desc->subindex)
            {
                case 0x01:  *m_out = (uint32_t)(SERVO_DRV_SOFTWARE_VERSION);      break;
                case 0x02:  *m_out = (uint32_t)(SERVO_SOFTWARE_MINI_VERSION);    break;
                case 0x03:  *m_out = (uint32_t)(SERVO_SOFTWARE_TINY_VERSION);    break;
                case 0x04:  *m_out = (uint32_t)pGS_SHMDATA->proto_ver.main_ver;  break;
                case 0x05:  *m_out = (uint32_t)pGS_SHMDATA->proto_ver.mini_ver;  break;
                case 0x06:  *m_out = (uint32_t)pGS_SHMDATA->proto_ver.tiny_ver;  break;
                case 0x07:  *m_out = (uint32_t)(SERVO_HARDWARE_VERSION);         break;
                default:    return PARAM_PARV_SUB_NOT_EXIST;
            }
            break;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

/*----------------------------------------------------------------------------
 * 0x2073:01 HWVer_Check(WO): image hwVer >= SERVO_HARDWARE_VERSION unlocks
 * the firmware area(0xFFFF = force), lower value returns VALUE_TOO_LOW
 *--------------------------------------------------------------------------*/
uint32_t sdo_2073_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t  input_value = 0;
    (void)m_desc;
    (void)p_servo;
    (void)m_out;
    (void)m_axis;

    if(m_in != NULL)
    {
        input_value = (int32_t)(*m_in);
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            if(input_value < (int32_t)SERVO_HARDWARE_VERSION)
            {
                gFlashBurnPermit = 0u;
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            gFlashBurnPermit = 1u;
            break;

        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
            return PARAM_PARV_WRITE_ONLY;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

/*----------------------------------------------------------------------------
 * 0x2073:02 Burn_Permit(RO): 1 = firmware area unlocked for this burn session
 *--------------------------------------------------------------------------*/
uint32_t sdo_2073_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    (void)m_desc;
    (void)p_servo;
    (void)m_in;
    (void)m_axis;

    switch(wrcmd)
    {
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
            *m_out = (uint32_t)gFlashBurnPermit;
            break;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

/*----------------------------------------------------------------------------
 * 0x2073:03 Int_Switch(WO): 0 = disable, nonzero = enable(refuse if servo on)
 *--------------------------------------------------------------------------*/
uint32_t sdo_2073_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t  input_value = 0;
    int16   i, rtn;
    (void)m_desc;
    (void)p_servo;
    (void)m_out;
    (void)m_axis;

    if(m_in != NULL)
    {
        input_value = (int32_t)(*m_in);
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            for(i = 0;i < SERVO_AXIS_NUM;++i)
            {
                if(gSevDrv.sev_chd[i].serv_ready)
                {
                    return PARAM_PARV_NOT_IN_THIS_STATE;
                }
            }
            if(input_value)
            {
                rtn = hal_sysctl_enable_interrupt(gdev_group.p_stsctrl);
            }
            else
            {
                rtn = hal_sysctl_disable_interrupt(gdev_group.p_stsctrl);
            }
            if(rtn != SERVO_OK)
            {
                return PARAM_PARV_GENERAL_ERROR;
            }
            break;

        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
            return PARAM_PARV_WRITE_ONLY;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_5000_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint16_t station_msg = 0u;
    int32_t  input_value = 0;
    (void)p_servo;

    if(m_in != NULL)
    {
        input_value = (int32_t)(*m_in);
    }

    SclFramInit_Read16(m_axis, PRM_STATION_STATION_ID, &station_msg);
    if(station_msg == 0xFFFFu) { station_msg = 0x0000u; }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            if(input_value < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(input_value > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }

            station_msg &= (uint16_t)(~STATION_AUTO_EN_MASK);
            station_msg |= (uint16_t)(((uint16_t)input_value << STATION_AUTO_EN_SHIFT) & STATION_AUTO_EN_MASK);

            SclFram_Write16(m_axis, PRM_STATION_STATION_ID, &station_msg);
            break;

        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
            *m_out = (uint32_t)((station_msg & STATION_AUTO_EN_MASK) >> STATION_AUTO_EN_SHIFT);
            break;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2305_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t  input_value = 0;
    uint16_t subidx;
    (void)p_servo;
    (void)m_axis;

    if (m_desc == NULL)
    {
        return PARAM_PARV_CMD_UNSUPPORT;
    }
    subidx = m_desc->subindex;

    if (m_in != NULL)
    {
        input_value = (int32_t)(*m_in);
    }

    switch (wrcmd)
    {
        case ACC_CMD_WRITE:                                // 控制类: 均需写 0x5A5A
        {
            if (input_value != 0x5a5a)
            {
                return PARAM_PARV_VALUE_INVAILD;
            }
            switch (subidx)
            {
                case 0x01:                                  // Restart: 清空 + 恢复
                    wave_record_flash_reset(&gRecFlash);
                    break;
                case 0x02:                                  // Arm: 单发 arm 下一组(reset data_ready)
                    wave_record_flash_arm(&gRecFlash);
                    break;
                case 0x03:                                  // Pause: 冻结 FSM 写入, 供安全读出
                    gRecFlash.paused = 1;
                    break;
                case 0x04:                                  // Resume: 恢复
                    gRecFlash.paused = 0;
                    break;
                default:
                    return PARAM_PARV_CMD_UNSUPPORT;
            }
            break;
        }
        case ACC_CMD_READ:                                 // 状态/容量类
        {
            switch (subidx)
            {
                case 0x05:                                  // Status 位掩码
                {
                    uint16_t st = 0;
                    if (gRecFlash.flag == SERVO_TRUE)                            st |= 0x0001;  // bit0 cfg_valid
                    if (gWaveRecord.prm.cfg.bit.EN)                              st |= 0x0002;  // bit1 EN
                    if (gRecFlash.paused)                                       st |= 0x0004;  // bit2 paused
                    if (gRecFlash.write_stopped)                                st |= 0x0008;  // bit3 stopped
                    if (gRecFlash.fsm.current_state != &gRecFlash.idle_state)   st |= 0x0010;  // bit4 writing
                    if (gRecFlash.data_ready)                                   st |= 0x0020;  // bit5 data_ready
                    if ((gRecFlash.write_limit != 0U) && (gRecFlash.group_count >= gRecFlash.write_limit))
                    {
                        st |= 0x0040;                                                        // bit6 limit_hit(到限冻结, 与 bit3 写满/Stopped 区分)
                    }
                    *m_out = (uint32_t)st;
                    break;
                }
                case 0x06:                                  // Mode: bit0=overwrite_en, bit1=auto_rearm
                    *m_out = (uint32_t)((gRecFlash.overwrite_en ? 0x0001u : 0u) | (gRecFlash.auto_rearm ? 0x0002u : 0u));
                    break;
                case 0x07:                                  // WriteIndex
                    *m_out = (uint32_t)gRecFlash.write_index;
                    break;
                case 0x08:                                  // GroupCount
                    *m_out = (uint32_t)gRecFlash.group_count;
                    break;
                case 0x09:                                  // MaxType: 固件支持的 INFO Type 上限
                    *m_out = (uint32_t)WAVE_RECORD_MAX_INFO_TYPE;
                    break;
                case 0x0A:                                  // StorageType: 数据存储介质(0未知/1 NOR Flash/2 FRAM,NVRAM)
                    *m_out = (uint32_t)WAVE_RECORD_STORAGE_TYPE;
                    break;
                case 0x0B:                                  // BufMaxSize (字节)
                    *m_out = (uint32_t)WAVE_RECORD_BUF_MAX_SIZE * 2u;
                    break;
                case 0x0C:                                  // FlashDataSize (字节)
                    *m_out = (uint32_t)WAVE_RECORD_SIZE;
                    break;
                case 0x0D:                                  // Fingerprint: 当前已装载配置的指纹
                    *m_out = (uint32_t)gRecFlash.Fingerprint;
                    break;
                case 0x0E:                                  // WriteLimitMax: write_limit 合法上限(非 FRAM=强制上限; FRAM=0 无约束, wl=0 合法)
#if (WAVE_RECORD_STORAGE_TYPE != WAVE_RECORD_STORAGE_FRAM_NVRAM)
                    *m_out = (uint32_t)WAVE_RECORD_WRITE_LIMIT_MAX;
#else
                    *m_out = 0u;                            // 0 = 无上限约束(仅 FRAM 无磨损介质)
#endif
                    break;
                default:
                    return PARAM_PARV_CMD_UNSUPPORT;
            }
            break;
        }
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}


uint32_t sdo_5000_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    (void)m_axis;
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    
     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
          
            if(((int32_t)input_value) == 0x5a5a)
            {
                gRecFlash.func.fp_wave_record_flash_reset(&gRecFlash);
            }
            else 
            {
                return PARAM_PARV_VALUE_INVAILD;
            }

            break;
            

            break;
            
        case ACC_CMD_READ:
            
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 

    return PARAM_PARV_SUCCESS;    
  
}

uint32_t sdo_5000_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    (void)m_axis;
    
     switch(wrcmd)
    {
        case ACC_CMD_WRITE:


            
        case ACC_CMD_READ:
          
            if(gRecFlash.write_flag == SERVO_TRUE)
            {
                *m_out = 0x5a5a;
            }
            else
            {
                *m_out = 0;
            }
            
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 

    return PARAM_PARV_SUCCESS;    
  
}

uint32_t sdo_2050_10_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
    
    if(m_in != NULL)
    {
         input_value = (int32_t)(int16_t)(*m_in & 0xFFFF); 
    }

     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            *((int16*)m_desc->attr.ram_addr) = 15 * input_value;
            
            
            break;
            
        case ACC_CMD_READ:
            
            
            *m_out = (*((int16*)m_desc->attr.ram_addr)) / 15;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 
  
    return PARAM_PARV_SUCCESS;    
}


//uint32_t sdo_2050_11_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
//{
//  
//  
//    return PARAM_PARV_SUCCESS;    
//}


uint32_t sdo_2050_12_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }

     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value != 0) && ((int32_t)input_value != 1))
            {
                return PARAM_PARV_VALUE_INVAILD;
            }
            
            m_servo_obj->pos.seq.prm.cfg_opt2.bit.MOTHEATING = input_value & 0x1;
            
            
            
            
            break;
            
        case ACC_CMD_READ:
            
            *m_out = m_servo_obj->pos.seq.prm.cfg_opt2.bit.MOTHEATING;
            
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 
  
    return PARAM_PARV_SUCCESS;     
}


uint32_t sdo_2050_13_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }

     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
             //usigned compare with sign will convert to usigned
            if(((int32_t)input_value != 0) && ((int32_t)input_value != 1))
            {
                return PARAM_PARV_VALUE_INVAILD;
            }
            
            m_servo_obj->pos.seq.prm.cfg_opt2.bit.IDPLUSEN = input_value & 0x1;
            
            break;
            
        case ACC_CMD_READ:
            
            *m_out = m_servo_obj->pos.seq.prm.cfg_opt2.bit.IDPLUSEN;
            
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 
  
    return PARAM_PARV_SUCCESS;     
}


uint32_t sdo_2050_14_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    

     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            return PARAM_PARV_CMD_UNSUPPORT;
            
            break;
            
        case ACC_CMD_READ:
            
            *m_out = m_servo_obj->pos.seq.prm.cfg_opt2.bit.IDPLUSEN & m_servo_obj->pos.seq.prm.cfg_opt2.bit.MOTHEATING;
            
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 
  
    return PARAM_PARV_SUCCESS;  
    
}

uint32_t sdo_2050_15_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    uint32_t imax_ma;
    uint32_t input_ma;
    int64_t raw;
    Uint16 saved;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_axis;
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }

    /* Imax_1  λΪ0.1A  ת    mA */
    imax_ma = (uint32_t)m_servo_obj->cur.mot.Imax_1 * 100U;

    if (imax_ma == 0U)
    {
        return PARAM_PARV_GENERAL_ERROR;
    }
    
     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if (m_in == NULL)
                return PARAM_PARV_GENERAL_ERROR;

            input_ma = *m_in;

            /*
             *   2050:10   з Χ    һ £ 
             *        100% Imax  
             */
            if (input_ma > imax_ma)
                return PARAM_PARV_VALUE_TOO_HIGH;

            /* mAת  Ϊ ڲ   ȣ          */
            raw = ((int64_t)input_ma * 15000 +
                   imax_ma / 2U) / imax_ma;

            if (raw > 32767)
                return PARAM_PARV_VALUE_TOO_HIGH;

            if ((m_cmd == ACC_CMD_WRITE_FRAM) &&
                (m_desc->attr.fram_addr == 0U))
            {
                return PARAM_PARV_STORE_ERROR;
            }

            m_servo_obj->pos.seq.prm.idr_heat_comp = (int16)raw;

            if (m_cmd == ACC_CMD_WRITE_FRAM)
            {
                /* FRAM Ա    ڲ    ֵ */
                saved = (Uint16)m_servo_obj->pos.seq.prm.idr_heat_comp;

                SclFram_Write16(
                    m_axis,
                    m_desc->attr.fram_addr,
                    &saved);
            }

            break;
        }
            
        case ACC_CMD_READ:
        {
            if (m_out == NULL)
                return PARAM_PARV_GENERAL_ERROR;

            raw = m_servo_obj->pos.seq.prm.idr_heat_comp;

            if (raw < 0)
                return PARAM_PARV_VALUE_TOO_LOW;

            /*  ڲ    ת  ΪmA           */
            *m_out = (uint32_t)(
                (raw * imax_ma + 7500) / 15000);

            break;
        }
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 
  
    return PARAM_PARV_SUCCESS;    
}

uint32_t sdo_2060_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
	
	int32	sx, sy, kx, ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //write ram
            m_servo_obj->vel.ctl.prm.fn_fst_5 = (int32_t)input_value;
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write16(m_axis, m_desc->attr.fram_addr, (Uint16 *)&m_servo_obj->vel.ctl.prm.fn_fst_5 );
            }
            sx												=	24;
            kx												=	IQPcalKxmulx(IQ24(0.404258996),m_servo_obj->cur.mot.Nos_1, m_servo_obj->cur.mot.Jm_1, &sx);
            kx												=	IQPcalKxmulx(kx,m_servo_obj->vel.ctl.prm.fn_fst_5,(100+m_servo_obj->cur.mot.Jrat_1) , &sx);

            sy												=	0;
            ky												=	IQPcalKxmulx(m_servo_obj->cur.mot.Imax_1,m_servo_obj->cur.mot.Kti,6000, &sy);
            m_servo_obj->vel.ctl.prm.kv_fst		=	IQPcalKxdivx(kx,sx,ky,sy,24);

            if (m_servo_obj->vel.ctl.prm.ti_fst_5 == 32767)
            {
                m_servo_obj->vel.ctl.prm.ki_fst	=	0;
            }
            else
            {
                sx						=	0;
                m_servo_obj->vel.ctl.prm.ki_fst		=	IQScalKskxkx(m_servo_obj->vel.ctl.prm.kv_fst,m_servo_obj->vel.ctl.prm.ts,(10*m_servo_obj->vel.ctl.prm.ti_fst_5), &sx, 24);			  	
            }		
    //--------------------------------------------------------------------------------------------------------
             if (m_servo_obj->vel.ctl.prm.kvi_sel == KVI_FST)
             {
                 m_servo_obj->vel.ctl.prm.kv		=	m_servo_obj->vel.ctl.prm.kv_fst;
                 m_servo_obj->vel.ctl.prm.ki		=	m_servo_obj->vel.ctl.prm.ki_fst;
             }
             else
             {
                 m_servo_obj->vel.ctl.prm.kv		=	m_servo_obj->vel.ctl.prm.kv_sec;
                 m_servo_obj->vel.ctl.prm.ki		=	m_servo_obj->vel.ctl.prm.ki_sec;
             }		
                
            
            break;
            
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:    
            *m_out = (uint32_t)(m_servo_obj->vel.ctl.prm.fn_fst_5);
           
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


    return PARAM_PARV_SUCCESS; 
    
    
}

uint32_t sdo_2060_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
	
	int32	sx, sy, kx, ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //write ram
            m_servo_obj->vel.ctl.prm.ti_fst_5 = input_value;
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write16(m_axis, m_desc->attr.fram_addr, (Uint16 *)&m_servo_obj->vel.ctl.prm.ti_fst_5);
            }
            
            sx												=	24;
            kx												=	IQPcalKxmulx(IQ24(0.404258996),m_servo_obj->cur.mot.Nos_1, m_servo_obj->cur.mot.Jm_1, &sx);
            kx												=	IQPcalKxmulx(kx,m_servo_obj->vel.ctl.prm.fn_fst_5,(100+m_servo_obj->cur.mot.Jrat_1) , &sx);

            sy												=	0;
            ky												=	IQPcalKxmulx(m_servo_obj->cur.mot.Imax_1,m_servo_obj->cur.mot.Kti,6000, &sy);
            m_servo_obj->vel.ctl.prm.kv_fst		=	IQPcalKxdivx(kx,sx,ky,sy,24);

            if (m_servo_obj->vel.ctl.prm.ti_fst_5 == 32767)
            {
                m_servo_obj->vel.ctl.prm.ki_fst	=	0;
            }
            else
            {
                sx						=	0;
                m_servo_obj->vel.ctl.prm.ki_fst		=	IQScalKskxkx(m_servo_obj->vel.ctl.prm.kv_fst,m_servo_obj->vel.ctl.prm.ts,(10*m_servo_obj->vel.ctl.prm.ti_fst_5), &sx, 24);			  	
            }		
    //--------------------------------------------------------------------------------------------------------
             if (m_servo_obj->vel.ctl.prm.kvi_sel == KVI_FST)
             {
                 m_servo_obj->vel.ctl.prm.kv		=	m_servo_obj->vel.ctl.prm.kv_fst;
                 m_servo_obj->vel.ctl.prm.ki		=	m_servo_obj->vel.ctl.prm.ki_fst;
             }
             else
             {
                 m_servo_obj->vel.ctl.prm.kv		=	m_servo_obj->vel.ctl.prm.kv_sec;
                 m_servo_obj->vel.ctl.prm.ki		=	m_servo_obj->vel.ctl.prm.ki_sec;
             }		
                
            
            break;
            
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:    
            *m_out = (uint32_t)(m_servo_obj->vel.ctl.prm.ti_fst_5);
           
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


    return PARAM_PARV_SUCCESS; 
    
    
}

uint32_t sdo_2062_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];

	int32	ltmp, sx;	
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //write ram
            m_servo_obj->pos.ctl.prm.fn_fst_6 = (int32_t)input_value;
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write16(m_axis, m_desc->attr.fram_addr, (Uint16 *)&m_servo_obj->pos.ctl.prm.fn_fst_6 );
            }
            
            
            sx												=	0;
            ltmp											=	IQScalKxgain(m_servo_obj->pos.ctl.prm.fn_fst_6, 603, m_servo_obj->cur.mot.Nos_1,&sx,0);
            m_servo_obj->pos.ctl.prm.kp_fst		=	IQPcalKxgain(ltmp,0x100000,m_servo_obj->cur.rsv.prm.line_num_pctl,&sx,24);		
            
            
            if (m_servo_obj->pos.ctl.prm.kp_sel == KP_FST)
            {
               m_servo_obj->pos.ctl.prm.kp		=	m_servo_obj->pos.ctl.prm.kp_fst;
            }
            else
            {
               m_servo_obj->pos.ctl.prm.kp		=	m_servo_obj->pos.ctl.prm.kp_sec;
            }		
			
            
            break;
            
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
            *m_out = (uint32_t)m_servo_obj->pos.ctl.prm.fn_fst_6;
           
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


    return PARAM_PARV_SUCCESS; 
    
    
}


uint32_t sdo_6098_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];

    if(m_in != NULL)
    {
        input_value = (int32_t)(*m_in);
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            int32_t home_type = input_value;
            if((home_type >= 101) && (home_type <= 104))
            {
                home_type -= 65;
            }

            if(home_type < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(home_type > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }

            m_desc->value = (uint32_t)input_value;
            m_servo_obj->mfj.prm.home_type = home_type;
            
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write16(0, SEV_OBJ_MFJ_PRM_HOME_TYPE, (Uint16 *)&m_servo_obj->mfj.prm.home_type);
            }
            break;
        }

        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
        {
            int32_t home_type = m_servo_obj->mfj.prm.home_type;
            if(home_type >= 36)
            {
                home_type += 65;
            }
            *m_out = (uint32_t)home_type;
            break;
        }

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_60B8_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    (void)p_servo;
    (void)m_desc;
    (void)m_axis;

    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
            
            break;
        case ACC_CMD_READ:
            
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_60B9_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    (void)m_cmd;
    (void)m_desc;
    (void)p_servo;
    (void)m_in;
    (void)m_axis;
    
    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_60BA_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    (void)m_desc;
    (void)m_in;

    if((m_cmd & 0xffff) != ACC_CMD_READ)
    {
        return PARAM_PARV_CMD_UNSUPPORT;
    }

    *m_out = (uint32_t)m_servo_obj->prft.prob_pos;
    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_60BB_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    (void)m_desc;
    (void)p_servo;
    (void)m_in;
    (void)m_axis;

    if((m_cmd & 0xffff) != ACC_CMD_READ)
    {
        return PARAM_PARV_CMD_UNSUPPORT;
    }

    
    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_60BC_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    (void)m_desc;
    (void)p_servo;
    (void)m_in;
    (void)m_axis;

    if((m_cmd & 0xffff) != ACC_CMD_READ)
    {
        return PARAM_PARV_CMD_UNSUPPORT;
    }

    
    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_60BD_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    (void)m_desc;
    (void)p_servo;
    (void)m_in;
    (void)m_axis;

    if((m_cmd & 0xffff) != ACC_CMD_READ)
    {
        return PARAM_PARV_CMD_UNSUPPORT;
    }

    
    return PARAM_PARV_SUCCESS;
}
uint32_t sdo_6081_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);
    
    int32	ltmp;
    int64       i64Val;
    Uint32	xx[2];	
        
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //write ram
            ltmp=input_value;
            i64Val=(int64)ltmp*(int64)SERVO_OBJ_INNVEL_MAX;
            i64Val=(i64Val+(((int64)m_enc_cfg->v_rfNorFactor)>>1))/(int64)m_enc_cfg->v_rfNorFactor;
            ltmp=GS_VAL_LIMIT(i64Val,0x4000000,1);
            m_servo_obj->pos.mkr.prm.maxspd=ltmp;
            
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write32(m_axis, m_desc->attr.fram_addr,(Uint32*)&ltmp);
            }
            
            MPY3232(((int64)(m_servo_obj->pos.mkr.prm.osvpm) << 4), ((int64)(m_servo_obj->pos.mkr.prm.maxspd) << 4),xx);
            m_servo_obj->pos.mkr.prm.maxvp		=	xx[1] >> (8 - m_servo_obj->pos.mkr.prm.pshlx);				
            
            break;
            
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
            ltmp=m_servo_obj->pos.mkr.prm.maxspd;
            i64Val=(int64)ltmp*(int64)m_enc_cfg->v_rfNorFactor;
            i64Val=(i64Val+(((int64)SERVO_OBJ_INNVEL_MAX)>>1))/(int64)SERVO_OBJ_INNVEL_MAX;
            *m_out=(Uint32)i64Val;
            
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


    return PARAM_PARV_SUCCESS; 
  
}

uint32_t sdo_6083_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);
    
    int32	kx, sx;
    int32	kunit, ltmp;
    
    int64   i64Val;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            m_desc->value=input_value;//  Ϊ ض     
            
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //write ram
            switch(m_servo_obj->pos.seq.sts_word.bit.OMSS)
            {
            case PROF_VEL_INS_MODE:
              {
                ltmp=*m_in;
                i64Val=(int64)m_enc_cfg->v_rfNorFactor;
                i64Val=i64Val*1000;
                i64Val=i64Val/((int64_t)ltmp);
                
                m_servo_obj->vel.vrf.prm.tf_rmp=GS_VAL_LIMIT(i64Val,0x20000000,0);
                if(wrcmd==ACC_CMD_WRITE_FRAM)
                {
                  SclFram_Write32(m_axis, SEV_OBJ_VEL_VRF_PRM_TF_RMP,(Uint32*)&m_servo_obj->vel.vrf.prm.tf_rmp);
                }
                  //ͨ ú       
                 i64Val					                        =	(int64)(m_servo_obj->vel.vrf.prm.tf_rmp) * (int64)(1000);
                 i64Val					                        =	((int64)(m_servo_obj->vel.vrf.prm.ts) << 24) / i64Val;
                 m_servo_obj->vel.vrf.prm.delt_rmp		=	IQSatLimit(i64Val, 0x01000000,0);       		
                break;
              }
            case INTEP_POS_INS_MODE:
              {
                ltmp=*m_in;
                i64Val=(int64_t)ltmp;
                i64Val=i64Val*m_enc_cfg->mt_acc_feed_a;
                i64Val=(i64Val+(m_enc_cfg->mt_acc_feed_b>>1))/m_enc_cfg->mt_acc_feed_b;
                
                m_servo_obj->pos.mkr.prm.accrate=GS_VAL_LIMIT(i64Val,0x40000000,0);
                
                if(wrcmd==ACC_CMD_WRITE_FRAM)
                {
                  SclFram_Write32(m_axis, SEV_OBJ_POS_MKR_PRM_ACCRATE,(Uint32*)&m_servo_obj->pos.mkr.prm.accrate);
                }
                //---------------------------------------------------------------------------------------------------------
		kunit					=	((m_servo_obj->pos.mkr.prm.insel & 0xF0)==0)? 1 : 1000;

		sx						=	m_servo_obj->pos.mkr.prm.pshlx;
		kx						=	IQPcalKxmulx(kunit, kunit, 100000000, &sx );
		sx						=	-sx;			 
		kx						=	IQPcalKxgain(m_servo_obj->pos.mkr.prm.ts, m_servo_obj->pos.mkr.prm.ts, kx, &sx, -1);
//---------------------------------------------------------------------------------------------------------
		sx						=	0;
		m_servo_obj->pos.mkr.prm.vpacc		=	IQPcalKskxkx(kx, m_servo_obj->pos.mkr.prm.accrate, 1, &sx, -24 );
		if (m_servo_obj->pos.mkr.prm.vpacc <= 0) 
		{
			m_servo_obj->pos.mkr.prm.vpacc	=	1;
		}

		sx						=	0;
		m_servo_obj->pos.mkr.prm.vpdec		=	IQPcalKskxkx(kx, m_servo_obj->pos.mkr.prm.decrate, 1, &sx, -24 );
		if (m_servo_obj->pos.mkr.prm.vpdec <= 0)
		{
			m_servo_obj->pos.mkr.prm.vpdec	=	1;
		}
//---------------------------------------------------------------------------------------------------------
		m_servo_obj->pos.mkr.prm.vpamx		=	m_servo_obj->pos.mkr.prm.vpacc / m_servo_obj->pos.mkr.prm.vpdec;
		m_servo_obj->pos.mkr.prm.vparx		=	m_servo_obj->pos.mkr.prm.vpacc - (m_servo_obj->pos.mkr.prm.vpamx * m_servo_obj->pos.mkr.prm.vpdec);

		if (m_servo_obj->pos.mkr.prm.vpamx & 0x0001)
		{
			m_servo_obj->pos.mkr.prm.vpapx		=	((m_servo_obj->pos.mkr.prm.vpamx+1)>>1)*(m_servo_obj->pos.mkr.prm.vpacc + m_servo_obj->pos.mkr.prm.vparx);
		}
		else
		{
			m_servo_obj->pos.mkr.prm.vpapx		=	(m_servo_obj->pos.mkr.prm.vpamx+1)*((m_servo_obj->pos.mkr.prm.vpacc + m_servo_obj->pos.mkr.prm.vparx)>>1);
		}
                
                break;
              }
            }
            
            break;
            
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
            switch(m_servo_obj->pos.seq.sts_word.bit.OMSS)
            {
            case PROF_VEL_INS_MODE:
              {
                ltmp=m_desc->value;
                i64Val=(int64)m_enc_cfg->v_rfNorFactor;
                i64Val=i64Val*1000;
                i64Val=i64Val/((int64_t)ltmp);
                
                if(i64Val!=m_servo_obj->vel.vrf.prm.tf_rmp)
                {
                  i64Val=(int64)m_enc_cfg->v_rfNorFactor;
                  i64Val=i64Val*1000;
                  i64Val=i64Val/(int64_t)m_servo_obj->vel.vrf.prm.tf_rmp;;
                  *m_out=(int32_t)i64Val;
                }
                else
                {
                  // ض   ͬ
                  *m_out=m_desc->value;
                }
                
                break;
              }
            case INTEP_POS_INS_MODE:
              {
                ltmp=m_desc->value;
                i64Val=(int64_t)ltmp;
                i64Val=i64Val*m_enc_cfg->mt_acc_feed_a;
                i64Val=(i64Val+(m_enc_cfg->mt_acc_feed_b>>1))/m_enc_cfg->mt_acc_feed_b;
                
                if(i64Val!=m_servo_obj->pos.mkr.prm.accrate)
                {
                  i64Val=(int64_t)m_servo_obj->pos.mkr.prm.accrate;
                  i64Val=i64Val*m_enc_cfg->mt_acc_feed_b;
                  i64Val=(i64Val+(m_enc_cfg->mt_acc_feed_a>>1))/m_enc_cfg->mt_acc_feed_a;
                  *m_out=(int32_t)i64Val;
                }
                else
                {
                  *m_out=m_desc->value;
                }
                break;
              }
              
            }
            
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_6084_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);
	
    int32	kx, sx;
    int32	kunit, ltmp;
    
    int64   i64Val;
    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //write ram
            m_desc->value=input_value;//  Ϊ ض     
            
            ltmp=*m_in;
            i64Val=(int64_t)ltmp;
            i64Val=i64Val*m_enc_cfg->mt_acc_feed_a;
            i64Val=(i64Val+(m_enc_cfg->mt_acc_feed_b>>1))/m_enc_cfg->mt_acc_feed_b;
                
            m_servo_obj->pos.mkr.prm.decrate=GS_VAL_LIMIT(i64Val,0x40000000,0);
            
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write32(m_axis, SEV_OBJ_POS_MKR_PRM_DECRATE,(Uint32*)&m_servo_obj->pos.mkr.prm.decrate);
            }
            //---------------------------------------------------------------------------------------------------------
            kunit					=	((m_servo_obj->pos.mkr.prm.insel & 0xF0)==0)? 1 : 1000;

            sx						=	m_servo_obj->pos.mkr.prm.pshlx;
            kx						=	IQPcalKxmulx(kunit, kunit, 100000000, &sx );
            sx						=	-sx;			 
            kx						=	IQPcalKxgain(m_servo_obj->pos.mkr.prm.ts, m_servo_obj->pos.mkr.prm.ts, kx, &sx, -1);
//---------------------------------------------------------------------------------------------------------
            sx						=	0;
            m_servo_obj->pos.mkr.prm.vpacc		=	IQPcalKskxkx(kx, m_servo_obj->pos.mkr.prm.accrate, 1, &sx, -24 );
            if (m_servo_obj->pos.mkr.prm.vpacc <= 0) 
            {
                    m_servo_obj->pos.mkr.prm.vpacc	=	1;
            }

            sx						=	0;
            m_servo_obj->pos.mkr.prm.vpdec		=	IQPcalKskxkx(kx, m_servo_obj->pos.mkr.prm.decrate, 1, &sx, -24 );
            if (m_servo_obj->pos.mkr.prm.vpdec <= 0)
            {
                    m_servo_obj->pos.mkr.prm.vpdec	=	1;
            }
//---------------------------------------------------------------------------------------------------------
            m_servo_obj->pos.mkr.prm.vpamx		=	m_servo_obj->pos.mkr.prm.vpacc / m_servo_obj->pos.mkr.prm.vpdec;
            m_servo_obj->pos.mkr.prm.vparx		=	m_servo_obj->pos.mkr.prm.vpacc - (m_servo_obj->pos.mkr.prm.vpamx * m_servo_obj->pos.mkr.prm.vpdec);

            if (m_servo_obj->pos.mkr.prm.vpamx & 0x0001)
            {
                    m_servo_obj->pos.mkr.prm.vpapx		=	((m_servo_obj->pos.mkr.prm.vpamx+1)>>1)*(m_servo_obj->pos.mkr.prm.vpacc + m_servo_obj->pos.mkr.prm.vparx);
            }
            else
            {
                    m_servo_obj->pos.mkr.prm.vpapx		=	(m_servo_obj->pos.mkr.prm.vpamx+1)*((m_servo_obj->pos.mkr.prm.vpacc + m_servo_obj->pos.mkr.prm.vparx)>>1);
            }
//---------------------------------------------------------------------------------------------------------	
            break;
            
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
            ltmp=m_desc->value;
            i64Val=(int64_t)ltmp;
            i64Val=i64Val*m_enc_cfg->mt_acc_feed_a;
            i64Val=(i64Val+(m_enc_cfg->mt_acc_feed_b>>1))/m_enc_cfg->mt_acc_feed_b;
            
            if(i64Val!=m_servo_obj->pos.mkr.prm.decrate)
            {
              i64Val=(int64_t)m_servo_obj->pos.mkr.prm.decrate;
              i64Val=i64Val*m_enc_cfg->mt_acc_feed_b;
              i64Val=(i64Val+(m_enc_cfg->mt_acc_feed_a>>1))/m_enc_cfg->mt_acc_feed_a;
              *m_out=(int32_t)i64Val;
            }
            else
            {
              *m_out=m_desc->value;
            }
                
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


    return PARAM_PARV_SUCCESS; 
  
}


uint32_t sdo_6099_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);
    
    int32	ltmp, sx;
    int64_t     i64Val;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            m_desc->value=input_value;
            
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //write ram
            ltmp=(int32_t)input_value;
            i64Val=(((int64_t)ltmp)<<14)/(int64_t)m_enc_cfg->v_rfNorFactor;
            
            m_servo_obj->mfj.prm.home_sw_sch_vel_cmd=(int16_t)i64Val;
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write16(m_axis, m_desc->attr.fram_addr,(Uint16*)&m_servo_obj->mfj.prm.home_sw_sch_vel_cmd);
            }
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            //write ram
            ltmp=(int32_t)m_desc->value;
            i64Val=(((int64_t)ltmp)<<14)/(int64_t)m_enc_cfg->v_rfNorFactor;
            
            if(i64Val!=m_servo_obj->mfj.prm.home_sw_sch_vel_cmd)
            {
              i64Val=(int64_t)m_servo_obj->mfj.prm.home_sw_sch_vel_cmd;
              i64Val=i64Val*(int64_t)m_enc_cfg->v_rfNorFactor;
              i64Val=i64Val>>14;
              *m_out=(int32_t)i64Val;
            }
            else
            {
              *m_out=(int32_t)m_desc->value;
            }
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_6099_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);
    
    int32	ltmp, sx;
    int64_t     i64Val;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            m_desc->value=input_value;
            
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //write ram
            ltmp=(int32_t)input_value;
            i64Val=(((int64_t)ltmp)<<14)/(int64_t)m_enc_cfg->v_rfNorFactor;
            
            m_servo_obj->mfj.prm.home_index_sch_vel_cmd=(int16_t)i64Val;
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write16(m_axis, m_desc->attr.fram_addr,(Uint16*)&m_servo_obj->mfj.prm.home_index_sch_vel_cmd);
            }
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            ltmp=(int32_t)m_desc->value;
            i64Val=(((int64_t)ltmp)<<14)/(int64_t)m_enc_cfg->v_rfNorFactor;
            
            if(i64Val!=m_servo_obj->mfj.prm.home_index_sch_vel_cmd)
            {
              i64Val=(int64_t)m_servo_obj->mfj.prm.home_index_sch_vel_cmd;
              i64Val=i64Val*(int64_t)m_enc_cfg->v_rfNorFactor;
              i64Val=i64Val>>14;
              *m_out=(int32_t)i64Val;
            }
            else
            {
              *m_out=(int32_t)m_desc->value;
            }
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_609A_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);
    
    int32	kx, sx;
    int32	kunit, ltmp;
    
    int64   i64Val;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            m_desc->value=input_value;//    
            
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //write ram
           
            {
              ltmp=*m_in;
              i64Val=(int64)m_enc_cfg->v_rfNorFactor;
              i64Val=i64Val*1000;
              i64Val=i64Val/((int64_t)ltmp);
              
              m_servo_obj->vel.vrf.prm.tf_rmp=GS_VAL_LIMIT(i64Val,0x20000000,0);
              
                //       
               i64Val					                        =	(int64)(m_servo_obj->vel.vrf.prm.tf_rmp) * (int64)(1000);
               i64Val					                        =	((int64)(m_servo_obj->vel.vrf.prm.ts) << 24) / i64Val;
               m_servo_obj->vel.vrf.prm.delt_rmp		=	IQSatLimit(i64Val, 0x01000000,0);       		
              
               if(wrcmd==ACC_CMD_WRITE_FRAM)
               {
                 SclFram_Write32(m_axis, SEV_OBJ_VEL_VRF_PRM_TF_RMP, (Uint32 *)&m_servo_obj->vel.vrf.prm.tf_rmp);
               }
            }
           
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
                ltmp=m_desc->value;
                i64Val=(int64)m_enc_cfg->v_rfNorFactor;
                i64Val=i64Val*1000;
                i64Val=i64Val/((int64_t)ltmp);
                
                if(i64Val!=m_servo_obj->vel.vrf.prm.tf_rmp)
                {
                  i64Val=(int64)m_enc_cfg->v_rfNorFactor;
                  i64Val=i64Val*1000;
                  i64Val=i64Val/(int64_t)m_servo_obj->vel.vrf.prm.tf_rmp;
                  *m_out=(int32_t)i64Val;
                }
                else
                {
                  //
                  *m_out=m_desc->value;
                }
                
              break;
          }
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_607C_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);
    
    int32	ltmp, sx;
    int64_t     i64Val;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            m_desc->value=input_value;
            
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //write ram
            ltmp=(int32_t)input_value;
            i64Val=((int64_t)ltmp)*(int64_t)m_enc_cfg->fbNorFactorDen;
            i64Val=i64Val/(int64_t)m_enc_cfg->in_rev;
            m_servo_obj->mfj.prm.home_pos_offset=(int32_t)i64Val;
            
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write32(0, SEV_OBJ_MFJ_PRM_HOME_POS_OFFSET, (Uint32 *)&m_servo_obj->mfj.prm.home_pos_offset);
            }
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            ltmp=(int32_t)input_value;
            i64Val=((int64_t)ltmp)*(int64_t)m_enc_cfg->fbNorFactorDen;
            i64Val=i64Val/(int64_t)m_enc_cfg->in_rev;
            
            
            if(i64Val!=m_servo_obj->mfj.prm.home_pos_offset)
            {
              i64Val=(int64_t)m_servo_obj->mfj.prm.home_pos_offset;
              i64Val=i64Val*(int64_t)m_enc_cfg->in_rev;
              i64Val=i64Val/(int64_t)m_enc_cfg->fbNorFactorDen;
              *m_out=(int32_t)i64Val;
            }
            else
            {
              *m_out=(int32_t)m_desc->value;
            }
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_6080_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    const gs_axis_cfg_t* m_axis_cfg=get_axis_cfg(m_axis);
    
    int32	ltmp, sx;
    uint64_t     u64Val;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            m_desc->value=input_value;
            
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.u32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.u32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //write ram
            
            u64Val=(uint64_t)input_value;
            u64Val=u64Val*(uint64_t)m_axis_cfg->motSpdLimitMole;
            u64Val=u64Val/(uint64_t)m_axis_cfg->motSpdLimitDeno;
            
            m_servo_obj->pos.seq.prm.ccld_spd_ulim=GS_VAL_LIMIT(u64Val,SERVO_OBJ_INNVEL_MAX,0);
            m_servo_obj->pos.seq.prm.ccld_spd_llim=GS_VAL_LIMIT(u64Val,SERVO_OBJ_INNVEL_MAX,0);
            
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write32(m_axis, SEV_OBJ_POS_SEQ_PRM_CCLD_SPD_ULIM, (Uint32 *)&m_servo_obj->pos.seq.prm.ccld_spd_ulim);
              SclFram_Write32(m_axis, SEV_OBJ_POS_SEQ_PRM_CCLD_SPD_LLIM, (Uint32 *)&m_servo_obj->pos.seq.prm.ccld_spd_llim);
            }
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            u64Val=(uint64_t)m_desc->value;
            u64Val=u64Val*(uint64_t)m_axis_cfg->motSpdLimitMole;
            u64Val=u64Val/(uint64_t)m_axis_cfg->motSpdLimitDeno;
            
            if((u64Val!=m_servo_obj->pos.seq.prm.ccld_spd_ulim))
            {
              u64Val=(uint64_t)m_servo_obj->pos.seq.prm.ccld_spd_ulim;
              u64Val=u64Val*(uint64_t)m_axis_cfg->motSpdLimitDeno;
              u64Val=u64Val/(uint64_t)m_axis_cfg->motSpdLimitMole;
              *m_out=(uint32_t)u64Val;
            }
            else if((u64Val!=m_servo_obj->pos.seq.prm.ccld_spd_llim))
            {
               u64Val=(uint64_t)m_servo_obj->pos.seq.prm.ccld_spd_llim;
              u64Val=u64Val*(uint64_t)m_axis_cfg->motSpdLimitDeno;
              u64Val=u64Val/(uint64_t)m_axis_cfg->motSpdLimitMole;
              *m_out=(uint32_t)u64Val;
            }
            else
            {
              *m_out=m_desc->value;
            }
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_2020_01_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);
    
    int32	ltmp, sx;
    uint64_t     u64Val;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
          {
            m_desc->value=input_value;
            
            m_servo_obj->ebap.apm.prm.sig_abs_enc_ofst=input_value;
            break;
          }
        case ACC_CMD_READ:
          {
            *m_out=m_servo_obj->ebap.apm.prm.sig_abs_enc_ofst;
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2020_02_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);
    
    int32	ltmp, sx;
    uint64_t     u64Val;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
          {
            m_desc->value=input_value;
            
            m_servo_obj->ebap.apm.prm.muti_abs_enc_ofst=input_value;
            
            break;
          }
        case ACC_CMD_READ:
          {
            *m_out=m_servo_obj->ebap.apm.prm.muti_abs_enc_ofst;
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2020_03_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);
    
    int32	ltmp, sx;
    uint64_t     u64Val;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
          {
            m_desc->value=input_value;
            
            
            break;
          }
        case ACC_CMD_READ:
          {
            
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2020_04_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);
    
    int32	ltmp, sx;
    uint64_t     u64Val;
    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
          {
            m_desc->value=input_value;
            
            
            break;
          }
        case ACC_CMD_READ:
          {
            
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_60E0_00_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0,u32Val;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    gs_axis_ctl_t* m_axis_ctl=get_axis_ctl(m_axis);
    const gs_axis_cfg_t* m_axis_cfg=get_axis_cfg(m_axis);
   
    int32	ltmp, sx;
    uint64_t     u64Val;
    int16_t i16Val;
    int32_t kx,ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            m_desc->value=input_value;
            
            m_axis_ctl->tqr.positive_limit_value=input_value;
            
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.u32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.u32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
           
            input_value=input_value<<12;
            input_value=input_value/m_axis_cfg->tqr.k_torque_para;
            
            if(m_servo_obj->pos.seq.prm.mask_flag.bit.LINC==0)
            {
              m_servo_obj->vel.ctl.prm.pos_rat_5=input_value;
              m_servo_obj->ebap.fpc.prm.tqr_ulim_rat_init    =   input_value;
              
              kx						=	(int32)(m_servo_obj->vel.ctl.prm.abs_rat_5) * \
                                                                      (int32)(m_servo_obj->vel.ctl.prm.pos_rat_5);				// Q24 = Q12 * Q12
              ky						=	-((int32)(m_servo_obj->vel.ctl.prm.abs_rat_5) * \
                                                                      (int32)(m_servo_obj->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

              m_servo_obj->vel.ctl.prm.vo_ulim		=	IQSatLimit(kx,0x04000000,0);
              m_servo_obj->vel.ctl.prm.vo_llim		=	IQSatLimit(ky,0,-0x04000000);

              m_servo_obj->vel.ctl.prm.vi_ulim		=	m_servo_obj->vel.ctl.prm.vo_ulim << 1;
              m_servo_obj->vel.ctl.prm.vi_llim		=	m_servo_obj->vel.ctl.prm.vo_llim << 1;		
            }
            else
            {
   
              m_servo_obj->vel.nlc.prm.pos_rat		=	i16Val;
                      
              kx						=	(int32)(m_servo_obj->vel.nlc.prm.abs_rat) * \
                                                                      (int32)(m_servo_obj->vel.nlc.prm.pos_rat);				// Q24 = Q12 * Q12
              ky						=	-((int32)(m_servo_obj->vel.nlc.prm.abs_rat) * \
                                                                      (int32)(m_servo_obj->vel.nlc.prm.neg_rat));				// Q24 = Q12 * Q12

              m_servo_obj->vel.nlc.prm.xo_ulim		=	IQSatLimit(kx,0x04000000,0);
              m_servo_obj->vel.nlc.prm.xo_llim		=	IQSatLimit(ky,0,-0x04000000);

              m_servo_obj->vel.nlc.prm.xi_ulim		=	m_servo_obj->vel.nlc.prm.xo_ulim << 1;
              m_servo_obj->vel.nlc.prm.xi_llim		=	m_servo_obj->vel.nlc.prm.xo_llim << 1;	
            }
            
            kx=(uint32_t)m_axis_ctl->tqr.max_current_limit*(uint32_t)m_axis_ctl->tqr.positive_limit_value;
            m_axis_ctl->tqr.limit_max=kx/3000;       
          
            
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write16(m_axis, SEV_OBJ_VEL_CTL_PRM_POS_RAT_5, &m_servo_obj->vel.ctl.prm.pos_rat_5);
            }
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            
            u32Val=(uint32_t)m_desc->value;
            u32Val=u32Val<<12;
            u32Val=u32Val/m_axis_cfg->tqr.k_torque_para;
            
            if((u32Val!=m_servo_obj->vel.ctl.prm.pos_rat_5))
            {
              u32Val=(uint32_t)m_servo_obj->vel.ctl.prm.pos_rat_5;
              u32Val=u32Val*m_axis_cfg->tqr.k_torque_para;
              u32Val=u32Val>>12;
              *m_out=u32Val;
            }
            else
            {
              *m_out=m_desc->value;
            }
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_60E1_00_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0,u32Val;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    gs_axis_ctl_t* m_axis_ctl=get_axis_ctl(m_axis);
    const gs_axis_cfg_t* m_axis_cfg=get_axis_cfg(m_axis);
   
    int32	ltmp, sx;
    uint64_t     u64Val;
    int16_t i16Val;
    int32_t kx,ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            m_desc->value=input_value;
            
            m_axis_ctl->tqr.negative_limit_value=input_value;
            
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.u32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.u32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
           
            input_value=input_value<<12;
            input_value=input_value/m_axis_cfg->tqr.k_torque_para;
            
            if(m_servo_obj->pos.seq.prm.mask_flag.bit.LINC==0)
            {
              m_servo_obj->vel.ctl.prm.neg_rat_5=i16Val;
              m_servo_obj->ebap.fpc.prm.tqr_llim_rat_init    =   i16Val;
              
              kx						=	(int32)(m_servo_obj->vel.ctl.prm.abs_rat_5) * \
                                                                      (int32)(m_servo_obj->vel.ctl.prm.pos_rat_5);				// Q24 = Q12 * Q12
              ky						=	-((int32)(m_servo_obj->vel.ctl.prm.abs_rat_5) * \
                                                                      (int32)(m_servo_obj->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

              m_servo_obj->vel.ctl.prm.vo_ulim		=	IQSatLimit(kx,0x04000000,0);
              m_servo_obj->vel.ctl.prm.vo_llim		=	IQSatLimit(ky,0,-0x04000000);

              m_servo_obj->vel.ctl.prm.vi_ulim		=	m_servo_obj->vel.ctl.prm.vo_ulim << 1;
              m_servo_obj->vel.ctl.prm.vi_llim		=	m_servo_obj->vel.ctl.prm.vo_llim << 1;		
            }
            else
            {
              //      
              m_servo_obj->vel.nlc.prm.neg_rat		=	i16Val;
              kx						=	(int32)(m_servo_obj->vel.nlc.prm.abs_rat) * \
                                                                      (int32)(m_servo_obj->vel.nlc.prm.pos_rat);				// Q24 = Q12 * Q12
              ky						=	-((int32)(m_servo_obj->vel.nlc.prm.abs_rat) * \
                                                                      (int32)(m_servo_obj->vel.nlc.prm.neg_rat));				// Q24 = Q12 * Q12

              m_servo_obj->vel.nlc.prm.xo_ulim		=	IQSatLimit(kx,0x04000000,0);
              m_servo_obj->vel.nlc.prm.xo_llim		=	IQSatLimit(ky,0,-0x04000000);

              m_servo_obj->vel.nlc.prm.xi_ulim		=	m_servo_obj->vel.nlc.prm.xo_ulim << 1;
              m_servo_obj->vel.nlc.prm.xi_llim		=	m_servo_obj->vel.nlc.prm.xo_llim << 1;
            }
            
            kx=(uint32_t)m_axis_ctl->tqr.max_current_limit*(uint32_t)m_axis_ctl->tqr.negative_limit_value;
            m_axis_ctl->tqr.limit_min=-(kx/3000);
          
            
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write16(m_axis, SEV_OBJ_VEL_CTL_PRM_NEG_RAT_5, &m_servo_obj->vel.ctl.prm.neg_rat_5);
            }
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            
            u32Val=(uint32_t)m_desc->value;
            u32Val=u32Val<<12;
            u32Val=u32Val/m_axis_cfg->tqr.k_torque_para;
            
            if((u32Val!=m_servo_obj->vel.ctl.prm.neg_rat_5))
            {
              u32Val=(uint32_t)m_servo_obj->vel.ctl.prm.neg_rat_5;
              u32Val=u32Val*m_axis_cfg->tqr.k_torque_para;
              u32Val=u32Val>>12;
              *m_out=u32Val;
            }
            else
            {
              *m_out=m_desc->value;
            }
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_6073_00_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0,u32Val;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    gs_axis_ctl_t* m_axis_ctl=get_axis_ctl(m_axis);
    const gs_axis_cfg_t* m_axis_cfg=get_axis_cfg(m_axis);
   
    int32	ltmp, sx;
    uint64_t     u64Val;
    int16_t i16Val;
    int32_t kx,ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            m_desc->value=input_value;
            
            m_axis_ctl->tqr.max_current_limit=input_value;
            
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.u32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.u32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
           
            input_value=input_value<<12;
            input_value=input_value/m_axis_cfg->tqr.k_torque_para;
            
            m_servo_obj->vel.ctl.prm.abs_rat_5=i16Val;
            m_servo_obj->mfj.prm.tqr_abs_rat_init  =   i16Val;
                    
            kx						=	(int32)(m_servo_obj->vel.ctl.prm.abs_rat_5) * \
                                                                    (int32)(m_servo_obj->vel.ctl.prm.pos_rat_5);				// Q24 = Q12 * Q12
            ky						=	-((int32)(m_servo_obj->vel.ctl.prm.abs_rat_5) * \
                                                                    (int32)(m_servo_obj->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

            m_servo_obj->vel.ctl.prm.vo_ulim		=	IQSatLimit(kx,0x04000000,0);
            m_servo_obj->vel.ctl.prm.vo_llim		=	IQSatLimit(ky,0,-0x04000000);

            m_servo_obj->vel.ctl.prm.vi_ulim		=	m_servo_obj->vel.ctl.prm.vo_ulim << 1;
            m_servo_obj->vel.ctl.prm.vi_llim		=	m_servo_obj->vel.ctl.prm.vo_llim << 1;	
            
            kx=(uint32_t)m_axis_ctl->tqr.max_current_limit*(uint32_t)m_axis_ctl->tqr.positive_limit_value;
            m_axis_ctl->tqr.limit_max=kx/3000;       
            
            ky=(uint32_t)m_axis_ctl->tqr.max_current_limit*(uint32_t)m_axis_ctl->tqr.negative_limit_value;
            m_axis_ctl->tqr.limit_min=-(ky/3000);
          
            
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write16(m_axis, SEV_OBJ_VEL_CTL_PRM_ABS_RAT_5, &m_servo_obj->vel.ctl.prm.abs_rat_5);
            }
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            
            u32Val=(uint32_t)m_desc->value;
            u32Val=u32Val<<12;
            u32Val=u32Val/m_axis_cfg->tqr.k_torque_para;
            
            if((u32Val!=m_servo_obj->vel.ctl.prm.abs_rat_5))
            {
              u32Val=(uint32_t)m_servo_obj->vel.ctl.prm.abs_rat_5;
              u32Val=u32Val*m_axis_cfg->tqr.k_torque_para;
              u32Val=u32Val>>12;
              *m_out=u32Val;
            }
            else
            {
              *m_out=m_desc->value;
            }
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_607F_00_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0,u32Val;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    const gs_enc_cfg_t*m_enc_cfg=get_axis_enc_cfg(m_axis,0);
   
    int32	ltmp, sx;
    uint64_t     u64Val;
    int16_t i16Val;
    int32_t kx,ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            m_desc->value=input_value;
            
            
            //usigned compare with sign will convert to usigned
            if(((int32_t)input_value) < m_desc->attr.llim.u32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.u32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            u64Val=(uint64_t)input_value;
            u64Val=u64Val<<12;
            u64Val=u64Val/m_enc_cfg->v_rfNorFactor;
            
            i16Val=GS_VAL_LIMIT(u64Val,32727,0);
            m_servo_obj->pos.ctl.prm.abs_rat_6=i16Val;
                                
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write16(m_axis, SEV_OBJ_POS_CTL_PRM_ABS_RAT_6, &m_servo_obj->pos.ctl.prm.abs_rat_6);
            }
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            
            u64Val=(uint64_t)m_desc->value;
            u64Val=u64Val<<12;
            u64Val=u64Val/m_enc_cfg->v_rfNorFactor;
            
            if((u64Val!=m_servo_obj->pos.ctl.prm.abs_rat_6))
            {
              u64Val=m_servo_obj->pos.ctl.prm.abs_rat_6;
              u64Val=u64Val*m_enc_cfg->v_rfNorFactor;
              u64Val=u64Val>>12;
              *m_out=(uint32_t)u64Val;
            }
            else
            {
              *m_out=m_desc->value;
            }
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}
                
uint32_t sdo_2400_01_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0,u32Val;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    gs_axis_ctl_t* m_axis_ctl=get_axis_ctl(m_axis);
    const gs_axis_cfg_t* m_axis_cfg=get_axis_cfg(m_axis);
   
    int32	ltmp, sx;
    uint64_t     u64Val;
    int16_t i16Val;
    int32_t kx,ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            m_axis_ctl->press.rx_craft_control_word=input_value;
            
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            
            
            {
              *m_out=m_axis_ctl->press.rx_craft_control_word;
            }
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_2400_02_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0,u32Val;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    gs_axis_ctl_t* m_axis_ctl=get_axis_ctl(m_axis);
    const gs_axis_cfg_t* m_axis_cfg=get_axis_cfg(m_axis);
   
    int32	ltmp, sx;
    uint64_t     u64Val;
    int16_t i16Val;
    int32_t kx,ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            
            
            
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            
            
            {
              *m_out=m_axis_ctl->press.tx_work_mode;
            }
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

                        
uint32_t sdo_60FE_01_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0,u32Val;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    AxisFpgaMap *fpga_map = gs_fpga_axis_map_get(m_axis);
    
   
    int32	ltmp, sx;
    uint64_t     u64Val;
    int16_t i16Val;
    int32_t kx,ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            
            *fpga_map->pfpga_output_io=input_value;
            
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            
            
            {
              *m_out=*fpga_map->pfpga_output_io;
            }
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_60FE_02_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0,u32Val;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    AxisFpgaMap *fpga_map = gs_fpga_axis_map_get(m_axis);
   
    int32	ltmp, sx;
    uint64_t     u64Val;
    int16_t i16Val;
    int32_t kx,ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            
            
            
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            
            
            {
              
            }
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_2024_01_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0,u32Val;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    AxisFpgaMap *fpga_map = gs_fpga_axis_map_get(m_axis);
   
    int32	ltmp, sx;
    uint64_t     u64Val;
    int16_t i16Val;
    int32_t kx,ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            
            
            
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            int32_t cur_single_val=0;

            cur_single_val			=	(uint32_t)(*(fpga_map->pfpga_enc_single[0] + 1)) << 16;
            cur_single_val			=	cur_single_val + (*fpga_map->pfpga_enc_single[0]);
            *m_out=cur_single_val;        
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_2024_02_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0,u32Val;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    AxisFpgaMap *fpga_map = gs_fpga_axis_map_get(m_axis);
   
    int32	ltmp, sx;
    uint64_t     u64Val;
    int16_t i16Val;
    int32_t kx,ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            
            
            
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            int32_t multipleVal;
            multipleVal			=	(uint32_t)(*(fpga_map->pfpga_enc_multi[0] + 1)) << 16;
            multipleVal			=	multipleVal + (*fpga_map->pfpga_enc_multi[0]);
           *m_out=multipleVal;  
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_2024_03_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0,u32Val;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    AxisFpgaMap *fpga_map = gs_fpga_axis_map_get(m_axis);
   
    int32	ltmp, sx;
    uint64_t     u64Val;
    int16_t i16Val;
    int32_t kx,ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            
            
            
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            
            *m_out=*fpga_map->pfpga_enc_single[1];        
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_2024_04_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0,u32Val;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    AxisFpgaMap *fpga_map = gs_fpga_axis_map_get(m_axis);
   
    int32	ltmp, sx;
    uint64_t     u64Val;
    int16_t i16Val;
    int32_t kx,ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            
            
            
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            
           *m_out=*fpga_map->pfpga_enc_multi[1];  
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

static uint32_t sdo_2020_param_rw_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    int16_t rtn = SERVO_OK;

    (void)p_servo;
    (void)m_axis;

    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }

            m_desc->value = input_value;
            _default_set_value_into_ram(m_desc, input_value);

            if((wrcmd == ACC_CMD_WRITE_FRAM) && (m_desc->attr.fram_addr != 0x0000))
            {
                rtn = _default_set_value_into_fram(m_desc, &input_value);
                if(rtn != SERVO_OK)
                {
                    return PARAM_PARV_STORE_ERROR;
                }
            }

            break;
        }

        case ACC_CMD_READ:
        {
            _default_get_value_from_ram(m_desc, m_out);
            break;
        }

        case ACC_CMD_READ_FRAM:
        {
            if(m_desc->attr.fram_addr != 0x0000)
            {
                rtn = _default_get_value_from_fram(m_desc, m_out);
                if(rtn != SERVO_OK)
                {
                    return PARAM_PARV_GENERAL_ERROR;
                }
            }
            else
            {
                _default_get_value_from_ram(m_desc, m_out);
            }

            break;
        }

        default:
        {
            return PARAM_PARV_CMD_UNSUPPORT;
        }
    }

    return PARAM_PARV_SUCCESS;
}


static uint32_t sdo_2020_param_ro_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int16_t rtn = SERVO_OK;

    (void)p_servo;
    (void)m_in;
    (void)m_axis;

    switch(wrcmd)
    {
        case ACC_CMD_READ:
        {
            _default_get_value_from_ram(m_desc, m_out);
            break;
        }

        case ACC_CMD_READ_FRAM:
        {
            if(m_desc->attr.fram_addr != 0x0000)
            {
                rtn = _default_get_value_from_fram(m_desc, m_out);
                if(rtn != SERVO_OK)
                {
                    return PARAM_PARV_GENERAL_ERROR;
                }
            }
            else
            {
                _default_get_value_from_ram(m_desc, m_out);
            }

            break;
        }

        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        default:
        {
            return PARAM_PARV_CMD_UNSUPPORT;
        }
    }

    return PARAM_PARV_SUCCESS;
}


uint32_t sdo_2020_05_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    return sdo_2020_param_rw_callback(m_cmd, m_desc, p_servo, m_in, m_out, m_axis);
}


uint32_t sdo_2020_06_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    return sdo_2020_param_rw_callback(m_cmd, m_desc, p_servo, m_in, m_out, m_axis);
}


uint32_t sdo_2020_07_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    return sdo_2020_param_rw_callback(m_cmd, m_desc, p_servo, m_in, m_out, m_axis);
}


uint32_t sdo_2020_08_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    return sdo_2020_param_rw_callback(m_cmd, m_desc, p_servo, m_in, m_out, m_axis);
}


uint32_t sdo_2020_09_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    return sdo_2020_param_ro_callback(m_cmd, m_desc, p_servo, m_in, m_out, m_axis);
}


uint32_t sdo_2020_0A_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    return sdo_2020_param_rw_callback(m_cmd, m_desc, p_servo, m_in, m_out, m_axis);
}


uint32_t sdo_2020_0B_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    return sdo_2020_param_rw_callback(m_cmd, m_desc, p_servo, m_in, m_out, m_axis);
}

uint32_t sdo_2024_05_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0,u32Val;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    AxisFpgaMap *fpga_map = gs_fpga_axis_map_get(m_axis);
   
    int32	ltmp, sx;
    uint64_t     u64Val;
    int16_t i16Val;
    int32_t kx,ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            if(input_value==1)
            {
              (*fpga_map->pfpga_enc_ctl[0])|=0x0400;
            }
            
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            
             
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_2024_06_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0,u32Val;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    AxisFpgaMap *fpga_map = gs_fpga_axis_map_get(m_axis);
   
    int32	ltmp, sx;
    uint64_t     u64Val;
    int16_t i16Val;
    int32_t kx,ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            
            
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            
             
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_2024_07_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0,u32Val;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    AxisFpgaMap *fpga_map = gs_fpga_axis_map_get(m_axis);
   
    int32	ltmp, sx;
    uint64_t     u64Val;
    int16_t i16Val;
    int32_t kx,ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            
            
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            
             
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_2024_08_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0,u32Val;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    AxisFpgaMap *fpga_map = gs_fpga_axis_map_get(m_axis);
   
    int32	ltmp, sx;
    uint64_t     u64Val;
    int16_t i16Val;
    int32_t kx,ky;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            
            
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            
             
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 
}

uint32_t sdo_2020_0E_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;

    (void)p_servo;
    (void)m_axis;

    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if(input_value > m_desc->attr.ulim.u32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            *pFPGA_ENC2_FB_SEL = (uint16_t)input_value;
            break;
        }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
        {
            if(m_out != NULL)
            {
                *m_out = (uint32_t)(*pFPGA_ENC2_FB_SEL);
            }
            break;
        }
        default:
        {
            return PARAM_PARV_CMD_UNSUPPORT;
        }
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2110_01_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    int16_t rtn = SERVO_OK;

    (void)p_servo;
    (void)m_axis;
    
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            switch(input_value)
            {
            case 4://    ģʽ
              {
                m_servo_obj->pos.seq.prm.psrc_sel=3;
                m_servo_obj->pos.seq.prm.cmd_src_sel=2;
                break;
              }
            case 16://        λ  ģʽ
              {
                m_servo_obj->pos.seq.prm.psrc_sel=9;
                m_servo_obj->pos.seq.prm.cmd_src_sel=1;
                break;
              }
            }
            
            break;
        }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
        {
            if((m_servo_obj->pos.seq.prm.psrc_sel==3)&&(m_servo_obj->pos.seq.prm.cmd_src_sel==2))
            {
              *m_out=4;
            }
            else if((m_servo_obj->pos.seq.prm.psrc_sel==9)&&(m_servo_obj->pos.seq.prm.cmd_src_sel==1))
            {
              *m_out=16;
            }
            
            break;
        }

        default:
        {
            return PARAM_PARV_CMD_UNSUPPORT;
        }
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2404_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    int16_t rtn = SERVO_OK;

    (void)p_servo;
    (void)m_axis;
    
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
           
            
            break;
        }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
        {
            
            
            break;
        }

        default:
        {
            return PARAM_PARV_CMD_UNSUPPORT;
        }
    }

    return PARAM_PARV_SUCCESS;
  
}

uint32_t sdo_2403_02_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int16_t rtn = SERVO_OK;

    (void)p_servo;
    (void)m_axis;
    
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    const gs_axis_cfg_t* m_axis_cfg=get_axis_cfg(m_axis);
    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            m_desc->value=input_value;
            
            int64_t i64Val;
            
            i64Val=(int64_t)input_value;
            i64Val=i64Val*(int64_t)m_axis_cfg->tqr.tqCtlPosResMole;
            i64Val=i64Val/(int64_t)m_axis_cfg->tqr.tqCtlPosResDeno;
            m_servo_obj->ebap.fpc.prm.ftc_tbl_ofst=(int32_t)i64Val;
            
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write32(m_axis, SEV_OBJ_EBAP_FPC_PRM_FTC_TBL_OFST, (Uint32 *)& m_servo_obj->ebap.fpc.prm.ftc_tbl_ofst);
            }
            break;
        }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
        {
            int64_t i64Val;
            int32_t i32Val;
            
            
            i64Val=(int64_t)m_desc->value;;
            i64Val=i64Val*(int64_t)m_axis_cfg->tqr.tqCtlPosResMole;
            i64Val=i64Val/(int64_t)m_axis_cfg->tqr.tqCtlPosResDeno;
            i32Val=(int32_t)i64Val;
            
            if(m_servo_obj->ebap.fpc.prm.ftc_tbl_ofst!=i32Val)
            {
              i64Val=(int64_t)m_servo_obj->ebap.fpc.prm.ftc_tbl_ofst;
              i64Val=i64Val*(int64_t)m_axis_cfg->tqr.tqCtlPosResDeno;
              i64Val=i64Val/(int64_t)m_axis_cfg->tqr.tqCtlPosResMole;
              *m_out=i64Val;
            }
            else
            {
              *m_out=m_desc->value;
            }
            
            break;
        }

        default:
        {
            return PARAM_PARV_CMD_UNSUPPORT;
        }
    }

    return PARAM_PARV_SUCCESS;
  
}

uint32_t sdo_2403_03_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    int16_t rtn = SERVO_OK;

    (void)p_servo;
    (void)m_axis;
    
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
           
            
            break;
        }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
        {
            
            
            break;
        }

        default:
        {
            return PARAM_PARV_CMD_UNSUPPORT;
        }
    }

    return PARAM_PARV_SUCCESS;
  
}

uint32_t sdo_2403_05_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
  uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int16_t rtn = SERVO_OK;

    (void)p_servo;
    (void)m_axis;
    
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_cfg(m_axis,0);
    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if(((int32_t)input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if(((int32_t)input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            m_desc->value=input_value;
            
            int64_t i64Val;
            
            i64Val=((int64_t)input_value)*((int64_t)m_enc_cfg->fbNorFactorDen);
            if(i64Val>=0)
            {
              i64Val=i64Val+(((int64_t)m_enc_cfg->in_rev)>>1);
            }
            else
            {
              i64Val=i64Val-(((int64_t)m_enc_cfg->in_rev)>>1);
            }
            
            i64Val=i64Val/(int64_t)m_enc_cfg->in_rev;
            m_servo_obj->cur.rsv.acc_enc_fb=i64Val;
            
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              
            }
            break;
        }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
        {
            //int64_t i64Val_q,i64Val_r,i64Val_o;
            
            //i64Val_q=m_servo_obj->cur.rsv.acc_enc_fb/((int64_t)m_enc_cfg->fbNorFactorDen);
            //i64Val_r=m_servo_obj->cur.rsv.acc_enc_fb%((int64_t)m_enc_cfg->fbNorFactorDen);
             
            //i64Val_o=i64Val_q*((int64_t)m_enc_cfg->in_rev)+(i64Val_r*((int64_t)m_enc_cfg->in_rev))/((int64_t)m_enc_cfg->fbNorFactorDen);
            int64_t i64Val_q, i64Val_r, i64Val_o;
            int64_t D = (int64_t)m_enc_cfg->fbNorFactorDen;
            int64_t R = (int64_t)m_enc_cfg->in_rev;

            i64Val_q = m_servo_obj->cur.rsv.acc_enc_fb / D;
            i64Val_r = m_servo_obj->cur.rsv.acc_enc_fb % D;

            if (i64Val_r >= 0)
            {
                i64Val_o = i64Val_q * R + (i64Val_r * R + D / 2) / D;
            }
            else
            {
                i64Val_o = i64Val_q * R + (i64Val_r * R - D / 2) / D;
            }

            
            *m_out=i64Val_o;
            
            
            break;
        }

        default:
        {
            return PARAM_PARV_CMD_UNSUPPORT;
        }
    }

    return PARAM_PARV_SUCCESS;
  
}

uint32_t sdo_2210_01_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(m_axis,0);
    
    int32	ltmp, sx;
    int64_t     i64Val;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
          {
            m_desc->value=input_value;
            
            //usigned compare with sign will convert to usigned
            if((input_value) < m_desc->attr.llim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }
            else if((input_value) > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //write ram
            
            input_value=input_value<<SERVO_TORQUE_CONSTNT_DENOMINATOR;
            input_value=input_value/SERVO_TORQUE_CONSTNT_MOLECULAR;
            m_servo_obj->pos.apio.prm.tqr_abs_rat_lim_sec=input_value;
            
            if(wrcmd==ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write16(m_axis, SEV_OBJ_POS_APIO_PRM_TQR_ABS_RAT_LIM_SEC, (Uint16 *)&m_servo_obj->pos.apio.prm.tqr_abs_rat_lim_sec);
            }
            break;
          }
        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
          {
            input_value=m_desc->value;
            input_value=input_value<<SERVO_TORQUE_CONSTNT_DENOMINATOR;
            input_value=input_value/SERVO_TORQUE_CONSTNT_MOLECULAR;
            
            if(input_value!=m_servo_obj->pos.apio.prm.tqr_abs_rat_lim_sec)
            {
              input_value=(uint32_t)m_servo_obj->pos.apio.prm.tqr_abs_rat_lim_sec;
              input_value=input_value*SERVO_TORQUE_CONSTNT_MOLECULAR;
              input_value=input_value>>SERVO_TORQUE_CONSTNT_DENOMINATOR;
              *m_out=input_value;
            }
            else
            {
              *m_out=m_desc->value;
            }
           
            break;
          }
        default:
          {
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
          }
    }


    return PARAM_PARV_SUCCESS; 


}
uint32_t sdo_2405_01_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xFFFF;
    SERVO_OBJ *obj;
    Uint16 mask = 1U << 6;
    Uint16 word = 0U;
    
    if ((p_servo == NULL) || (m_desc == NULL))
    {
        return PARAM_PARV_GENERAL_ERROR;
    }

    obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    switch (wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if (m_in == NULL)
                return PARAM_PARV_GENERAL_ERROR;
            if (*m_in > 1U)
                return PARAM_PARV_VALUE_TOO_HIGH;
            if (wrcmd == ACC_CMD_WRITE_FRAM &&
                m_desc->attr.fram_addr == 0U)
                return PARAM_PARV_STORE_ERROR;

            word = obj->pos.seq.prm.cfg_opt3.all;
            word = (Uint16)(word & (Uint16)~mask);
            if (*m_in != 0U)
                word = (Uint16)(word | mask);

            obj->pos.seq.prm.cfg_opt3.all = word;

            if (wrcmd == ACC_CMD_WRITE_FRAM)
                SclFram_Write16(m_axis, m_desc->attr.fram_addr, &word);
            break;
        }

        case ACC_CMD_READ:
            if (m_out == NULL)
                return PARAM_PARV_GENERAL_ERROR;

            word = obj->pos.seq.prm.cfg_opt3.all;
            *m_out = (word & mask) != 0U ? 1U : 0U;
            return PARAM_PARV_SUCCESS;

        case ACC_CMD_READ_FRAM:
            if (m_out == NULL || m_desc->attr.fram_addr == 0U)
                return PARAM_PARV_GENERAL_ERROR;

            SclFramInit_Read16(m_axis, m_desc->attr.fram_addr, &word);
            *m_out = (word & mask) != 0U ? 1U : 0U;
            return PARAM_PARV_SUCCESS;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2405_02_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xFFFF;
    SERVO_OBJ *obj;
    Uint16 mask = 1U << 1;
    Uint16 word = 0U;
    
    if ((p_servo == NULL) || (m_desc == NULL))
    {
        return PARAM_PARV_GENERAL_ERROR;
    }

    obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    switch (wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if (m_in == NULL)
                return PARAM_PARV_GENERAL_ERROR;
            if (*m_in > 1U)
                return PARAM_PARV_VALUE_TOO_HIGH;
            if (wrcmd == ACC_CMD_WRITE_FRAM &&
                m_desc->attr.fram_addr == 0U)
                return PARAM_PARV_STORE_ERROR;

            word = obj->ebap.fpc.prm.cfg_opt2.all;
            word = (Uint16)(word & (Uint16)~mask);
            if (*m_in != 0U)
                word = (Uint16)(word | mask);

            obj->ebap.fpc.prm.cfg_opt2.all = word;

            if (wrcmd == ACC_CMD_WRITE_FRAM)
                SclFram_Write16(m_axis, m_desc->attr.fram_addr, &word);
            break;
        }

        case ACC_CMD_READ:
            if (m_out == NULL)
                return PARAM_PARV_GENERAL_ERROR;

            word = obj->ebap.fpc.prm.cfg_opt2.all;
            *m_out = (word & mask) != 0U ? 1U : 0U;
            return PARAM_PARV_SUCCESS;

        case ACC_CMD_READ_FRAM:
            if (m_out == NULL || m_desc->attr.fram_addr == 0U)
                return PARAM_PARV_GENERAL_ERROR;

            SclFramInit_Read16(m_axis, m_desc->attr.fram_addr, &word);
            *m_out = (word & mask) != 0U ? 1U : 0U;
            return PARAM_PARV_SUCCESS;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2405_03_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xFFFF;
    SERVO_OBJ *obj;
    Uint16 mask = 1U << 2;
    Uint16 word = 0U;
    
    if ((p_servo == NULL) || (m_desc == NULL))
    {
        return PARAM_PARV_GENERAL_ERROR;
    }

    obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    
    switch (wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if (m_in == NULL)
                return PARAM_PARV_GENERAL_ERROR;
            if (*m_in > 1U)
                return PARAM_PARV_VALUE_TOO_HIGH;
            if (wrcmd == ACC_CMD_WRITE_FRAM &&
                m_desc->attr.fram_addr == 0U)
                return PARAM_PARV_STORE_ERROR;

            word = obj->ebap.fpc.prm.cfg_opt2.all;
            word = (Uint16)(word & (Uint16)~mask);
            if (*m_in != 0U)
                word = (Uint16)(word | mask);

            obj->ebap.fpc.prm.cfg_opt2.all = word;

            if (wrcmd == ACC_CMD_WRITE_FRAM)
                SclFram_Write16(m_axis, m_desc->attr.fram_addr, &word);
            break;
        }

        case ACC_CMD_READ:
            if (m_out == NULL)
                return PARAM_PARV_GENERAL_ERROR;

            word = obj->ebap.fpc.prm.cfg_opt2.all;
            *m_out = (word & mask) != 0U ? 1U : 0U;
            return PARAM_PARV_SUCCESS;

        case ACC_CMD_READ_FRAM:
            if (m_out == NULL || m_desc->attr.fram_addr == 0U)
                return PARAM_PARV_GENERAL_ERROR;

            SclFramInit_Read16(m_axis, m_desc->attr.fram_addr, &word);
            *m_out = (word & mask) != 0U ? 1U : 0U;
            return PARAM_PARV_SUCCESS;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2405_04_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xFFFF;
    int64_t input_value;
    int64_t scale_mg;
    SERVO_OBJ *obj;

    if ((p_servo == NULL) || (m_desc == NULL))
    {
        return PARAM_PARV_GENERAL_ERROR;
    }

    obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    scale_mg = (int64_t)obj->prft.prm.pre_max * 10000;
    
    switch (wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if (m_in == NULL)
            {
                return PARAM_PARV_GENERAL_ERROR;
            }

            input_value = (int32_t)(*m_in);

            if (input_value < -16777216)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }

            if (input_value > 16777216)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
  
            input_value = input_value * 16777216 / scale_mg;
            obj->ebap.fpc.pre_obs = (int32_t)input_value;

            if (wrcmd == ACC_CMD_WRITE_FRAM)
            {
                if (m_desc->attr.fram_addr == 0)
                {
                    return PARAM_PARV_STORE_ERROR;
                }
                
                uint32_t fram_value = (uint32_t)obj->ebap.fpc.pre_obs;

                SclFram_Write32(
                    m_axis,
                    m_desc->attr.fram_addr,
                    &fram_value);
            }

            break;
        }

        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
        {
            if (m_out == NULL)
            {
                return PARAM_PARV_GENERAL_ERROR;
            }

            *m_out = (uint32_t)(int32_t)((int64_t)obj->ebap.fpc.pre_obs* scale_mg / 16777216);
            break;
        }

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2405_05_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xFFFF;
    int64_t input_value;
    int64_t scale_mg;
    Uint32 fram_value;
    SERVO_OBJ *obj;

    if ((p_servo == NULL) || (m_desc == NULL))
    {
        return PARAM_PARV_GENERAL_ERROR;
    }

    obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    scale_mg = (int64_t)obj->prft.prm.pre_max * 10000;
     
    switch (wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if (m_in == NULL)
            {
                return PARAM_PARV_GENERAL_ERROR;
            }

            input_value = (int32_t)(*m_in);

            if (input_value < -16777216)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }

            if (input_value > 16777216)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
          
            input_value = input_value * 16777216 / scale_mg;
            obj->ebap.fpc.pre_obs_cmp = input_value;

            if (wrcmd == ACC_CMD_WRITE_FRAM)
            {
                if (m_desc->attr.fram_addr == 0)
                {
                    return PARAM_PARV_STORE_ERROR;
                }

                fram_value = (Uint32)input_value;
                SclFram_Write32(m_axis, m_desc->attr.fram_addr, &fram_value);
            }

            break;
        }

        case ACC_CMD_READ:
        case ACC_CMD_READ_FRAM:
        {
            if (m_out == NULL)
            {
                return PARAM_PARV_GENERAL_ERROR;
            }

            *m_out = (uint32_t)(int32_t)((int64_t)obj->ebap.fpc.pre_obs* scale_mg / 16777216);
            break;
        }
        
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2405_06_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xFFFF;
    int32_t input_value;
    int64_t i64Val;
    Uint32 fram_value;
    SERVO_OBJ *obj;

    if ((p_servo == NULL) || (m_desc == NULL))
    {
        return PARAM_PARV_GENERAL_ERROR;
    }

    obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];

    switch (wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if (m_in == NULL)
            {
                return PARAM_PARV_GENERAL_ERROR;
            }

            input_value = (int32_t)(*m_in);

            if (input_value < 0)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }

            if (input_value > m_desc->attr.ulim.i32Val)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }

            i64Val =(int64_t)input_value*65536;
            i64Val=i64Val/10000;
            
            obj->ebap.fpc.prm.k_pos_to_pre = i64Val;

            if (wrcmd == ACC_CMD_WRITE_FRAM)
            {
                if (m_desc->attr.fram_addr == 0)
                {
                    return PARAM_PARV_STORE_ERROR;
                }

                fram_value = (Uint32)input_value;
                SclFram_Write32(m_axis, m_desc->attr.fram_addr,
                                &fram_value);
            }

            break;
        }

        case ACC_CMD_READ:
	case ACC_CMD_READ_FRAM:
        {
            if (m_out == NULL)
            {
                return PARAM_PARV_GENERAL_ERROR;
            }
            i64Val=obj->ebap.fpc.prm.k_pos_to_pre;
            
            *m_out = (uint32_t)(int32_t)((i64Val*10000) / 65536);
            break;
        }

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2405_07_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis)
{
    uint16_t wrcmd = m_cmd & 0xFFFF;
    int64_t input_value;
    int64_t scale_mg;
    SERVO_OBJ *obj;

    if ((p_servo == NULL) || (m_desc == NULL))
    {
        return PARAM_PARV_GENERAL_ERROR;
    }

    obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    scale_mg = (int64_t)obj->prft.prm.pre_max * 10000;
    
    switch (wrcmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
        {
            if (m_in == NULL)
            {
                return PARAM_PARV_GENERAL_ERROR;
            }

            input_value = (int32_t)(*m_in);

            if (input_value < -16777216)
            {
                return PARAM_PARV_VALUE_TOO_LOW;
            }

            if (input_value > 16777216)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
  
            input_value = input_value * 16777216 / scale_mg;
            obj->ebap.fpc.prm.pre_obs_ofst = (int32_t)input_value;

            if (wrcmd == ACC_CMD_WRITE_FRAM)
            {
                if (m_desc->attr.fram_addr == 0)
                {
                    return PARAM_PARV_STORE_ERROR;
                }
                
                uint32_t fram_value = (uint32_t)obj->ebap.fpc.prm.pre_obs_ofst;

                SclFram_Write32(
                    m_axis,
                    m_desc->attr.fram_addr,
                    &fram_value);
            }

            break;
        }

        case ACC_CMD_READ:
	case ACC_CMD_READ_FRAM:
        {
            if (m_out == NULL)
            {
                return PARAM_PARV_GENERAL_ERROR;
            }

            *m_out = (uint32_t)(int32_t)((int64_t)obj->ebap.fpc.prm.pre_obs_ofst* scale_mg / 16777216);
            break;
        }

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    return PARAM_PARV_SUCCESS;
}

// Pressure reference ramp: tf_rmp is stored in milliseconds; delt_rmp is derived from
// the actual position/velocity interrupt period selected by parameter 0x209C.
#define     PRE_RMP_Q24_FULL_SCALE        ((int64)16777216)
#define     PRE_RMP_US_PER_MS             ((int64)1000)

int16_t   KpiUpdatePreRampStep(void * m_sev_obj)
{
  
    SERVO_OBJ * m_obj=(SERVO_OBJ *)m_sev_obj;
    int32   tf_ms;
    Uint16  ts_us;
    int64   numerator;
    int64   denominator;
    int64   delt_rmp;

    if (m_obj == 0)
    {
        return FALSE;
    }

    /* 0x2100:0A keeps its engineering unit as 1 ms. */
    tf_ms = m_obj->prec.prm.tf_rmp;
    if (tf_ms < 1)
    {
        tf_ms = 1;
        m_obj->prec.prm.tf_rmp = 1;
    }

    /*
     * The pressure ramp is executed in the position/velocity ISR.
     * HalHardResRZT2M.c currently configures that ISR as:
     *   0x209C == 50 us : 20 kHz
     *   otherwise       :  8 kHz (125 us)
     * 0x2800 selects current-loop/PWM timing; it is a configuration-pair
     * constraint, but it does not enter the pressure-ramp step formula directly.
     */
    if (m_obj->vel.ctl.prm.ts == 50)
    {
        ts_us = 50;
    }
    else
    {
        ts_us = 125;
    }

    /* delt_rmp = round(2^24 * Ts_us / (tf_ms * 1000)). */
    numerator   = PRE_RMP_Q24_FULL_SCALE * (int64)ts_us;
    denominator = (int64)tf_ms * PRE_RMP_US_PER_MS;
    delt_rmp    = (numerator + (denominator >> 1)) / denominator;

    if (delt_rmp < 1)
    {
        delt_rmp = 1;
    }
    else if (delt_rmp > PRE_RMP_Q24_FULL_SCALE)
    {
        delt_rmp = PRE_RMP_Q24_FULL_SCALE;
    }

    m_obj->prec.prm.delt_rmp = (int32)delt_rmp;

    return TRUE;
}

uint32_t sdo_2406_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    int32_t input_value;
    int32_t raw;
    Uint32 saved = 0U;

    switch (m_cmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            if (m_in == NULL)
                return PARAM_PARV_GENERAL_ERROR;

            input_value = (int32_t)*m_in;
            if (input_value < m_desc->attr.llim.i32Val)
                return PARAM_PARV_VALUE_TOO_LOW;
            if (input_value > m_desc->attr.ulim.i32Val)
                return PARAM_PARV_VALUE_TOO_HIGH;

            raw = (int32_t)(((int64_t)input_value * 16777216LL
                             + (input_value >= 0 ? 5000LL : -5000LL)) / 10000);
            m_servo_obj->pos.seq.prm.pre_cmd_set = raw;

            /* Both write commands persist the compensation setpoint. */
            saved = (Uint32)raw;
            SclFram_Write32(m_axis, m_desc->attr.fram_addr, &saved);
            return PARAM_PARV_SUCCESS;

        case ACC_CMD_READ:
            raw = m_servo_obj->pos.seq.prm.pre_cmd_set;
            break;

        case ACC_CMD_READ_FRAM:
            if (m_out == NULL)
                return PARAM_PARV_GENERAL_ERROR;

            SclFramInit_Read32(m_axis, m_desc->attr.fram_addr, &saved);
            raw = (int32_t)saved;
            break;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }

    if (m_out == NULL)
        return PARAM_PARV_GENERAL_ERROR;

    *m_out = (uint32_t)(int32_t)(((int64_t)raw * 10000
                                + (raw >= 0 ? 8388608LL : -8388608LL)) / 16777216LL);
    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_2406_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    const SERVO_OBJ *m_servo_obj = &((const SERVO_DRV *)p_servo)->sev_obj[m_axis];
    int32_t raw;

    (void)m_desc;
    (void)m_in;

    switch (m_cmd)
    {
        case ACC_CMD_READ:
            if (m_out == NULL)
                return PARAM_PARV_GENERAL_ERROR;

            raw = m_servo_obj->prec.pre_fb;
            *m_out = (uint32_t)(int32_t)(((int64_t)raw * 10000
                                        + (raw >= 0 ? 8388608LL : -8388608LL)) / 16777216LL);
            return PARAM_PARV_SUCCESS;

        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            return PARAM_PARV_READ_ONLY;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }
}

uint32_t sdo_2406_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis)
{
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[m_axis];
    tSeqCfgOption3 *cfg_opt3 = &m_servo_obj->pos.seq.prm.cfg_opt3;
    tSeqCfgOption3 saved = {0};
    int32_t input_value;

    switch (m_cmd)
    {
        case ACC_CMD_WRITE:
        case ACC_CMD_WRITE_FRAM:
            if (m_in == NULL)
                return PARAM_PARV_GENERAL_ERROR;

            input_value = (int32_t)*m_in;
            if (input_value < m_desc->attr.llim.i32Val)
                return PARAM_PARV_VALUE_TOO_LOW;
            if (input_value > m_desc->attr.ulim.i32Val)
                return PARAM_PARV_VALUE_TOO_HIGH;

            cfg_opt3->bit.PRECTLEN = (Uint16)input_value;
            if (m_cmd == ACC_CMD_WRITE_FRAM)
            {
                saved.all = cfg_opt3->all;
                SclFram_Write16(m_axis, m_desc->attr.fram_addr, &saved.all);
            }
            return PARAM_PARV_SUCCESS;

        case ACC_CMD_READ:
            if (m_out == NULL)
                return PARAM_PARV_GENERAL_ERROR;

            *m_out = cfg_opt3->bit.PRECTLEN;
            return PARAM_PARV_SUCCESS;

        case ACC_CMD_READ_FRAM:
            if (m_out == NULL)
                return PARAM_PARV_GENERAL_ERROR;

            SclFramInit_Read16(m_axis, m_desc->attr.fram_addr, &saved.all);
            *m_out = saved.bit.PRECTLEN;
            return PARAM_PARV_SUCCESS;

        default:
            return PARAM_PARV_CMD_UNSUPPORT;
    }
}
