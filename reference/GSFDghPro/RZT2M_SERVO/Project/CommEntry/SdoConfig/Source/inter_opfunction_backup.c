#include "inter_opfunction.h"
#include "inter_access.h"

#include	"SevObjMang.h"
#include	"SevTaskSched.h"
#include "spiFramOpt.h"
#include    "wave_record_flash.h"
#include "gs_ph_res.h"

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
            if(m_obj->attr.ram_addr != NULL)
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
            if(m_obj->attr.ram_addr != NULL)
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

uint32_t sdo_default_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
	SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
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

uint32_t sdo_2000_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;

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
            //m_servo->sev_obj->ebap.fpc.prm.ext_mode = (int16_t)input_value;
            input_value = (*m_in + 5) / 10;
            _default_set_value_into_ram(m_desc,input_value);
            
            
            break;
            
        case ACC_CMD_READ:
            
            //*m_out = (uint32_t)(m_servo->sev_obj->ebap.fpc.prm.ext_mode);
          _default_get_value_from_ram(m_desc,&input_value);
          *m_out = input_value * 10;
           
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


    return PARAM_PARV_SUCCESS; 
    
    
}
uint32_t sdo_3100_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
    switch (wrcmd)
    {
        case  ACC_CMD_READ:
            if(m_servo->sev_obj->ebap.fpc.prm.cfg_opt.bit.FASTDETC)
            {
              static uint16_t force_sts=0;
              switch(m_servo->sev_obj->ebap.fpc.work_mode)
              {
                case INIT_STAGE_FPCM:
                case READY_PP_STAGE_FPCM:
                case CSP_EXM_STAGE_FPCM:
                  {
                    force_sts=m_servo->sev_obj->ebap.fpc.work_mode;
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
                    if(m_servo->sev_obj->ebap.fpc.stop_flag)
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
              
              if(m_servo->sev_obj->ebap.fpc.pre_reach_flag)
              {
                force_sts=4;
              }
              
              *m_out = (uint32_t)force_sts;
            }
            else
            {
              //*m_out = *(uint16_t*)m_desc->ram_addr;
              *m_out = (uint32_t)m_servo->sev_obj->ebap.fpc.work_mode;
            }
            
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
        
    }
    
    m_servo->sev_obj->prft.qua_insp_data[0]=*m_out;
      
    return PARAM_PARV_SUCCESS;
    
}



uint32_t sdo_3100_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;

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
            m_servo->sev_obj->ebap.fpc.prm.ext_mode = (int16_t)input_value;
            
            break;
            
        case ACC_CMD_READ:
            
            *m_out = (uint32_t)(m_servo->sev_obj->ebap.fpc.prm.ext_mode);
           
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


    return PARAM_PARV_SUCCESS; 
    
    
}

uint32_t sdo_3100_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;

    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }
    


    static uint16_t ctl_word=0;
    
    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
            if(m_servo->sev_obj->ebap.fpc.prm.cfg_opt.bit.FASTDETC)
            {
              if((input_value&0x0001)==0x0001)
              {
                m_servo->sev_obj->ebap.ctl_word.bit.EO = 1;
              }
              else
              {
                m_servo->sev_obj->ebap.ctl_word.bit.EO = 0;
              }
              
              if((input_value&0x0002)==0x0002)
              {
                 m_servo->sev_obj->ebap.fpc.prm.ext_mode=CSP_FP_MODE_FPEM;
              }
             
              if((input_value&0x0004)==0x0004)
              {
                 m_servo->sev_obj->ebap.fpc.usr_retra_flag=1;
              }
              
              ctl_word=input_value;
            }
            else
            {
              if((input_value&0xFF) == 0x00)
              {
                  //*(uint16_t*)m_desc->ram_addr &= 0xFFFD;
                  //m_servo->sev_obj->pos.seq.ctl_word.bit.EO = 0;
                  m_servo->sev_obj->ebap.ctl_word.bit.EO = 0;
              }
              else if ((input_value&0xFF) == 0x02)
              {
                  //m_servo->sev_obj->pos.seq.ctl_word.bit.EO = 1;
                   m_servo->sev_obj->ebap.ctl_word.bit.EO = 1;
              }
              else 
              {
                  return PARAM_PARV_VALUE_INVAILD;
              }
            }
              break;
            
        case ACC_CMD_READ:
            if(m_servo->sev_obj->ebap.fpc.prm.cfg_opt.bit.FASTDETC)
            {
              *m_out=ctl_word;
            }
            else
            {
              *m_out = (uint32_t)(m_servo->sev_obj->ebap.ctl_word.all & 0x02);
            }
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    
    return PARAM_PARV_SUCCESS; 
    
}

uint32_t sdo_3100_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;

    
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


uint32_t sdo_3100_07_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }
    

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
           
            if(((int32_t)input_value) == 1)
            {
                m_servo->sev_obj->ebap.fpc.prm.cfg_opt.all&=0xFFFB;
            }
            else if(((int32_t)input_value) == 2)
            {
                m_servo->sev_obj->ebap.fpc.prm.cfg_opt.all|=0x0004;
            }
            else 
            {
                return PARAM_PARV_VALUE_INVAILD;
            }
            break;
            
        case ACC_CMD_READ:
            
            if((m_servo->sev_obj->ebap.fpc.prm.cfg_opt.all)&0x0004)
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


uint32_t sdo_3100_08_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }
    

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
           
            if(((int32_t)input_value) == 1)
            {
                m_servo->sev_obj->cur.pro.prm.alm_mask_flag.all |= 0x0000800;
            }
            else if(((int32_t)input_value) == 0)
            {
                m_servo->sev_obj->cur.pro.prm.alm_mask_flag.all &= 0xFFFFF7FF;
            }
            else
            {
                return PARAM_PARV_VALUE_INVAILD;
            }
            break;
            
        case ACC_CMD_READ:
            
            if((m_servo->sev_obj->cur.pro.prm.alm_mask_flag.all)&0x0000800)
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

uint32_t sdo_3100_09_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int32_t ltmp;
    int32_t ltmp1;
    Uint16 utmp;
    uint8_t shift = 16;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);
    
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
            lltmp = (int64_t)((int64_t)input_value * (int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo->sev_obj->pos.gear.prm.d;
            
            lltmp = lltmp / ((int64_t)m_servo->sev_obj->pos.gear.prm.c << shift);
            ltmp  = IQSatLimit(lltmp,2147483646,0);
            
            //remainder
            ltmp1 = (int32_t)((int64_t)((int64_t)input_value * (int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo->sev_obj->pos.gear.prm.d % ((int64_t)m_servo->sev_obj->pos.gear.prm.c << shift));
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
            ltmp = (int32_t)(((int64_t)ltmp * (int64_t)m_servo->sev_obj->pos.gear.prm.c << shift)/ \
                             ((int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res * (int64_t)m_servo->sev_obj->pos.gear.prm.d));
            *m_out = (uint32_t)ltmp;
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_3100_0B_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
    if(m_in != NULL)
    {
        input_value = *m_in;
    }
    

    switch(wrcmd)
    {
        
           

            
        case ACC_CMD_READ:
            
            //TODO：add code
            if(m_servo->sev_obj->ebap.fpc.pml_flag)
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


uint32_t sdo_3101_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int32_t ltmp;
    int32_t ltmp1;
    Uint16 utmp;
    uint8_t shift = 16;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;

    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }

    
    
    //read 21d1
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);		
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
            lltmp = (int64_t)((int64_t)input_value * (int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo->sev_obj->pos.gear.prm.d;
            
            lltmp = lltmp / ((int64_t)m_servo->sev_obj->pos.gear.prm.c << shift);
            ltmp  = IQSatLimit(lltmp,2147483646,0);
            //remainder
            ltmp1 = (int32_t)((int64_t)((int64_t)input_value * (int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo->sev_obj->pos.gear.prm.d % ((int64_t)m_servo->sev_obj->pos.gear.prm.c << shift));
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
            ltmp = (int32_t)(((int64_t)ltmp * (int64_t)m_servo->sev_obj->pos.gear.prm.c << shift)/ \
                             ((int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res * (int64_t)m_servo->sev_obj->pos.gear.prm.d));
            *m_out = (uint32_t)ltmp;
            
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;

}

uint32_t sdo_3101_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int32_t ltmp;
    int32_t ltmp1;
    Uint16 utmp;
    uint8_t shift = 16;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;

    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }

    
    //read 21d1
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);		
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
            lltmp = (int64_t)((int64_t)input_value * (int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo->sev_obj->pos.gear.prm.d;
            
            lltmp = lltmp / ((int64_t)m_servo->sev_obj->pos.gear.prm.c << shift);
            ltmp  = IQSatLimit(lltmp,2147483646,0);
//            ltmp  = (int32_t)((int64_t)((int64_t)input_value * (int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res)*\
//                              (int64_t)m_servo->sev_obj->pos.gear.prm.d / ((int64_t)m_servo->sev_obj->pos.gear.prm.c << shift));
//            ltmp  = (int32_t)((int64_t)((int64_t)input_value * (int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res)*\
//                              (int64_t)m_servo->sev_obj->pos.gear.prm.d / ((int64_t)m_servo->sev_obj->pos.gear.prm.c << shift));
//            
            //remainder
//            lltmp = (int64_t)((int64_t)input_value * (int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res)*\
//                              (int64_t)m_servo->sev_obj->pos.gear.prm.d;
//            
//            ltmp1 = lltmp % ((int64_t)m_servo->sev_obj->pos.gear.prm.c << shift);
            ltmp1 = (int32_t)((int64_t)((int64_t)input_value * (int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo->sev_obj->pos.gear.prm.d % ((int64_t)m_servo->sev_obj->pos.gear.prm.c << shift));
            //remainder != 0
            if(ltmp1 != 0)
            {
                ltmp += ((ltmp >0) ? (1):(-1));
            }
            
            if(ltmp >= m_servo->sev_obj->ebap.fpc.prm.pos_mv_lim)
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
            ltmp = (int32_t)(((int64_t)ltmp * (int64_t)m_servo->sev_obj->pos.gear.prm.c << shift)/ \
                             ((int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res * (int64_t)m_servo->sev_obj->pos.gear.prm.d));
            *m_out = (uint32_t)ltmp;
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;

}


uint32_t sdo_3101_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int32_t ltmp;
    int32_t ltmp1;
    Uint16 utmp;
    uint8_t shift = 16;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;

    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }

    
    
    //read 21d1
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);		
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
            lltmp = (int64_t)((int64_t)input_value * (int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo->sev_obj->pos.gear.prm.d;
            
            lltmp = lltmp / ((int64_t)m_servo->sev_obj->pos.gear.prm.c << shift);
            ltmp  = IQSatLimit(lltmp,2147483646,0);
            
            //remainder
            ltmp1 = (int32_t)((int64_t)((int64_t)input_value * (int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo->sev_obj->pos.gear.prm.d % ((int64_t)m_servo->sev_obj->pos.gear.prm.c << shift));
            //remainder != 0
            if(ltmp1 != 0)
            {
                ltmp += ((ltmp >0) ? (1):(-1));
            }
            
            if(ltmp >= m_servo->sev_obj->ebap.fpc.prm.vcmd_sw_pos_thd)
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
            ltmp = (int32_t)(((int64_t)ltmp * (int64_t)m_servo->sev_obj->pos.gear.prm.c << shift)/ \
                             ((int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res * (int64_t)m_servo->sev_obj->pos.gear.prm.d));
            *m_out = (uint32_t)ltmp;
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;

}


uint32_t sdo_3101_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int32_t ltmp;
    int32_t ltmp1;
    Uint16 utmp;
    uint8_t shift = 16;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }

    
    
    //read 21d1
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);		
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
            lltmp = (int64_t)((int64_t)input_value * (int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo->sev_obj->pos.gear.prm.d;
            
            lltmp = lltmp / ((int64_t)m_servo->sev_obj->pos.gear.prm.c << shift);
            
            ltmp  = IQSatLimit(lltmp,2147483646,0);
            //remainder
            ltmp1 = (int32_t)((int64_t)((int64_t)input_value * (int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo->sev_obj->pos.gear.prm.d % ((int64_t)m_servo->sev_obj->pos.gear.prm.c << shift));
            //remainder != 0
            if(ltmp1 != 0)
            {
                ltmp += ((ltmp >0) ? (1):(-1));
            }
            
            if(ltmp >= m_servo->sev_obj->ebap.fpc.prm.ffwd_pos_cmd)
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
            ltmp = (int32_t)(((int64_t)ltmp * (int64_t)m_servo->sev_obj->pos.gear.prm.c << shift)/ \
                             ((int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res * (int64_t)m_servo->sev_obj->pos.gear.prm.d));
            *m_out = (uint32_t)ltmp;
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;

}

uint32_t sdo_3101_05_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t lutmp;
    int32_t input_value = 0;
    int64_t lltmp;
    Uint16 utmp;
    uint8_t shift = 16;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    

    
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);		
    if(m_enc_cfg->high_resolution)
    {
        shift = 24;
    }
    
    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
            
            //usigned compare with sign will convert to usigned

            

            //convert pulse/ms --> unit[2^24/Nos]
            lltmp = (int64_t)((((int64_t)input_value << (24-shift)) * (int64_t)m_servo->sev_obj->pos.gear.prm.d *60) / ((int64_t)m_servo->sev_obj->pos.gear.prm.c)); //r/min
            
            //round off
            lltmp = (lltmp + (m_servo->sev_obj->cur.mot.Nos_1 >> 1))/ (int64_t)m_servo->sev_obj->cur.mot.Nos_1;      //[2^24/Nos]
            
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
            lltmp = (int64_t)lutmp * (int64_t)m_servo->sev_obj->cur.mot.Nos_1;
            lltmp = (lltmp * ((int64_t)m_servo->sev_obj->pos.gear.prm.c) / (((int64_t)m_servo->sev_obj->pos.gear.prm.d *60) << (24-shift)));
            *m_out = (uint32_t)lltmp;
            
            break;
            
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;  
}


uint32_t sdo_3101_09_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int32_t ltmp;
    Uint16 utmp;
    uint8_t shift = 16;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }

    
    
    //read 21d1
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);		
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
            lltmp = (int64_t)((int64_t)input_value * (int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res)*\
                              (int64_t)m_servo->sev_obj->pos.gear.prm.d;
            
            lltmp = lltmp / ((int64_t)m_servo->sev_obj->pos.gear.prm.c << shift);
            
            //round off
            lltmp = (lltmp + 5000) / 10000;
            ltmp  = IQSatLimit(lltmp,2147483646,0);
            
            
//            ltmp  = (int32_t)((int64_t)((int64_t)input_value * (int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res)*\
//                              (int64_t)m_servo->sev_obj->pos.gear.prm.d / ((int64_t)m_servo->sev_obj->pos.gear.prm.c << shift)) / 100;
//            
            //ltmp  = IQSatLimit(lltmp,2147483646,0);
            //remainder
//            ltmp1 = (int32_t)((int64_t)((int64_t)input_value * (int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res)*\
//                              (int64_t)m_servo->sev_obj->pos.gear.prm.d % ((int64_t)m_servo->sev_obj->pos.gear.prm.c << shift));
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
            
            ltmp = (int32_t)(((int64_t)ltmp *10000 * (int64_t)m_servo->sev_obj->pos.gear.prm.c << shift)/ \
                             ((int64_t)m_servo->sev_obj->pos.mkr.prm.rot_res * (int64_t)m_servo->sev_obj->pos.gear.prm.d));
            *m_out = (uint32_t)ltmp;
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }

    return PARAM_PARV_SUCCESS;
    
}


//uint32_t sdo_int16_noconvert_callback(uint16_t m_cmd,aux_object_desc_t* m_desc,SERVO_DRV* m_servo,uint32_t *m_in,uint32_t *m_out)
//{
//    uint16_t wrcmd = m_cmd & 0xffff;
//    uint16_t utmp;
//    uint32_t input_value = 0;
// 
//    
//    if(m_in != NULL)
//    {
//        input_value = *m_in;
//    }
//    
//    //check command
//    if(((m_desc->flag == ATYPE_RO) && (wrcmd & ACC_CMD_WRITE_BIT_MASK)) ||
//       ((m_desc->flag == ATYPE_WO) && (wrcmd & ACC_CMD_READ_BIT_MASK)))
//    {
//        return PARAM_PARV_CMD_UNSUPPORT;
//    }
//    
//    switch(wrcmd)
//    {
//        case ACC_CMD_WRITE:
//            //usigned compare with sign will convert to usigned
//            if(((int32_t)input_value) < m_desc->llim)
//            {
//                return PARAM_PARV_VALUE_TOO_LOW;
//            }
//            else if(((int32_t)input_value) > m_desc->ulim)
//            {
//                return PARAM_PARV_VALUE_TOO_HIGH;
//            }
//            
//            //write ram
//            *(int16_t*)m_desc->ram_addr = (int16_t)input_value;
//            
//            break;
//            
//        case ACC_CMD_READ:
//
//            utmp = (uint32_t)(*(int16_t*)m_desc->ram_addr);
//            *m_out = (uint32_t)utmp;
//            break;
//        default:
//            return PARAM_PARV_CMD_UNSUPPORT;
//            break;
//    }   
//
//    return PARAM_PARV_SUCCESS; 
//       
//}


uint32_t sdo_3101_0F_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    uint16_t utmp;
    uint32_t input_value = 0;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
 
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


uint32_t sdo_3101_11_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    uint16_t utmp;
    uint32_t input_value = 0;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
 
    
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

uint32_t sdo_3101_12_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t ltmp;
    int32_t input_value = 0;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
 
    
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

uint32_t sdo_3101_13_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
 
    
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
            lltmp = ((((int64_t)m_servo->sev_obj->ebap.fpc.prm.k_g_to_tqr * input_value * 15) >> 26) + 1) >> 1;
            *(int32_t*)m_desc->attr.ram_addr = (int32_t)lltmp;

            break;
            
        case ACC_CMD_READ:
             lltmp =  ((int64_t)*(int32_t*)m_desc->attr.ram_addr << 27) /(15 * m_servo->sev_obj->ebap.fpc.prm.k_g_to_tqr );
             
             *m_out = (uint32_t)lltmp;

            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;
    
    
}

uint32_t sdo_3101_14_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
 



     switch(wrcmd)
    {
        case ACC_CMD_READ:
             lltmp =  ((int64_t)m_servo->sev_obj->ebap.fpc.prm.pre_g_cmd * m_servo->sev_obj->cur.ctl.iq_ref*1000) / m_servo->sev_task->iq_ref;
             if(0x04 == m_servo->sev_obj->ebap.fpc.work_mode)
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


uint32_t sdo_3103_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
 
    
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


uint32_t sdo_3103_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
 
    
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
            
            if((m_servo->sev_obj->prft.prm.pre_max * 6667) < input_value)
            {
                return PARAM_PARV_VALUE_TOO_HIGH;
            }
            
            //201d
            lltmp = ((int64_t)input_value << 12) / ((int64_t)m_servo->sev_obj->prft.prm.pre_max * 1000);
            *(int16*)m_desc->attr.ram_addr = (int16)lltmp;

            break;
            
        case ACC_CMD_READ:
            
            lltmp = (((int64_t)(*(int16*)m_desc->attr.ram_addr) * ((int64_t)1000 * m_servo->sev_obj->prft.prm.pre_max)) >> 12);
            *m_out = (uint32_t)lltmp;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;    
    

}


uint32_t sdo_3103_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
 
    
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
            lltmp = ((int64_t)input_value << 24) / ((int64_t)10000 * m_servo->sev_obj->prft.prm.pre_max);
            
            lltmp = (lltmp << 15) / m_servo->sev_obj->ebap.fpc.prm.k_g_to_tqr;
            
            if(lltmp <= 0 || lltmp >= 2147483647)
            {
                return PARAM_PARV_VALUE_INVAILD;
            }
            
            lltmp = IQSatLimit(lltmp,2147483647,0);

            *(int32*)m_desc->attr.ram_addr = (int32)lltmp;

            break;
            
        case ACC_CMD_READ:
            
            //lltmp = ((int64_t)(*(int32*)m_desc->attr.ram_addr) * ((int64_t)10000 * m_servo->sev_obj->prft.prm.pre_max *  m_servo->sev_obj->ebap.fpc.prm.k_g_to_tqr)) >> 39;
            lltmp = ((int64_t)(*(int32*)m_desc->attr.ram_addr) * (((int64_t)625 * m_servo->sev_obj->prft.prm.pre_max *  m_servo->sev_obj->ebap.fpc.prm.k_g_to_tqr)) >> 15) >> 20;

            *m_out = (uint32_t)lltmp;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;    
    
    
}


uint32_t sdo_3103_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
 
    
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


uint32_t sdo_3103_05_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
 
    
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



uint32_t sdo_3103_06_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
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
            lltmp = ((int64_t)input_value << 24) / ((int64_t)m_servo->sev_obj->prft.prm.pre_max *(-10000));
            
            lltmp = (lltmp << 15)/ (int64_t)m_servo->sev_obj->ebap.fpc.prm.k_g_to_tqr;
            
            *(int32*)m_desc->attr.ram_addr = (int32)lltmp;

            break;
            
        case ACC_CMD_READ:
            
            //lltmp = ((int64_t)(*(int32*)m_desc->attr.ram_addr) * ((int64_t)m_servo->sev_obj->prft.prm.pre_max * (int64_t)m_servo->sev_obj->ebap.fpc.prm.k_g_to_tqr) * (-10000)) >> 39;
            lltmp = ((int64_t)(*(int32*)m_desc->attr.ram_addr) * (((int64_t)m_servo->sev_obj->prft.prm.pre_max * (int64_t)m_servo->sev_obj->ebap.fpc.prm.k_g_to_tqr) * (-625)) >> 15) >> 20;
                 
            *m_out = (uint32_t)lltmp;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;   
    
    
    
}


uint32_t sdo_3103_07_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
 
    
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
uint32_t sdo_3103_08_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
 
    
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
            lltmp = (((int64_t)input_value << 24)  + 5000) / 10000;

            *(int32*)m_desc->attr.ram_addr = (int32)lltmp;

            break;
            
        case ACC_CMD_READ:
            
            lltmp = ((*(int32*)m_desc->attr.ram_addr) *10000) >> 24;
                    
            *m_out = (uint32_t)lltmp;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;   
    
    
}



uint32_t sdo_3103_09_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
   uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
 
    
    if(m_in != NULL)
    {
        input_value = (int32_t)*m_in;
    }
    


     switch(wrcmd)
    {
        case ACC_CMD_READ:
            
//            lltmp = (((int64_t)(*(int16*)m_desc->attr.ram_addr) - m_servo->sev_obj->cur.adc.prm.pre_ofst) * 20000 \
//                    * m_servo->sev_obj->prft.prm.pre_max * m_servo->sev_obj->cur.adc.prm.kpre* m_servo->sev_obj->ebap.fpc.prm.k_g_to_tqr) >> 43;
          
            lltmp = (((int64_t)(*(int16*)m_desc->attr.ram_addr) - m_servo->sev_obj->cur.adc.prm.pre_ofst) * (int64_t)625 \
                    * (((int64_t)m_servo->sev_obj->prft.prm.pre_max * (int64_t)m_servo->sev_obj->cur.adc.prm.kpre* m_servo->sev_obj->ebap.fpc.prm.k_g_to_tqr) >> 15)) >> 23;    
            
            *m_out = (uint32_t)lltmp;
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 


    return PARAM_PARV_SUCCESS;   
    
    
    
    
}


uint32_t sdo_3103_0A_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
 
    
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
uint32_t sdo_3103_0B_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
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



uint32_t sdo_3103_0D_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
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
            lltmp = ((int64_t)(((int64_t)(lltmp << 30) / m_servo->sev_obj->ebap.fpc.prm.k_g_to_tqr) << 12)) / ((int64_t)m_servo->sev_obj->prft.prm.pre_max * m_servo->sev_obj->cur.adc.prm.kpre * 10000);
            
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
//                    * m_servo->sev_obj->prft.prm.pre_max * m_servo->sev_obj->cur.adc.prm.kpre* m_servo->sev_obj->ebap.fpc.prm.k_g_to_tqr) >> 43;
//                         
            lltmp = (((int64_t)(*(int16*)m_desc->attr.ram_addr)) * (int64_t)625 \
                    * (((int64_t)m_servo->sev_obj->prft.prm.pre_max * (int64_t)m_servo->sev_obj->cur.adc.prm.kpre* (int64_t)m_servo->sev_obj->ebap.fpc.prm.k_g_to_tqr) >> 15)) >> 23;    
            
            *m_out = (uint32_t)(-lltmp);
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 

    return PARAM_PARV_SUCCESS;    
}

uint32_t sdo_3103_0E_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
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
            lltmp = (int64_t)((int64_t)(lltmp << 14) / ((int64_t)m_servo->sev_obj->prft.prm.pre_max * 10000));
            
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
//                    * m_servo->sev_obj->prft.prm.pre_max * m_servo->sev_obj->cur.adc.prm.kpre* m_servo->sev_obj->ebap.fpc.prm.k_g_to_tqr) >> 43;
//                         
            lltmp = ((int64_t)(*(int16*)m_desc->attr.ram_addr))* (((int64_t)m_servo->sev_obj->prft.prm.pre_max * 10000)) >> 14;    
            
            *m_out = (uint32_t)(lltmp);
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 

    return PARAM_PARV_SUCCESS;    
}

uint32_t sdo_3103_0F_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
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

uint32_t sdo_3104_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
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


uint32_t sdo_3104_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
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
uint32_t sdo_3104_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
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



uint32_t sdo_3104_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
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


uint32_t sdo_5000_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    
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

uint32_t sdo_5000_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    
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

uint32_t sdo_2050_10_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    int64_t lltmp;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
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


//uint32_t sdo_2050_11_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
//{
//  
//  
//    return PARAM_PARV_SUCCESS;    
//}


uint32_t sdo_2050_12_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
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
            
            m_servo->sev_obj[0].pos.seq.prm.cfg_opt2.bit.MOTHEATING = input_value & 0x1;
            
            
            
            
            break;
            
        case ACC_CMD_READ:
            
            *m_out = m_servo->sev_obj[0].pos.seq.prm.cfg_opt2.bit.MOTHEATING;
            
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 
  
    return PARAM_PARV_SUCCESS;     
}


uint32_t sdo_2050_13_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    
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
            
            m_servo->sev_obj[0].pos.seq.prm.cfg_opt2.bit.IDPLUSEN = input_value & 0x1;
            
            break;
            
        case ACC_CMD_READ:
            
            *m_out = m_servo->sev_obj[0].pos.seq.prm.cfg_opt2.bit.IDPLUSEN;
            
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 
  
    return PARAM_PARV_SUCCESS;     
}


uint32_t sdo_2050_14_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    SERVO_DRV* m_servo =(SERVO_DRV*) p_servo;
    

     switch(wrcmd)
    {
        case ACC_CMD_WRITE:
             //usigned compare with sign will convert to usigned
            return PARAM_PARV_CMD_UNSUPPORT;
            
            break;
            
        case ACC_CMD_READ:
            
            *m_out = m_servo->sev_obj[0].pos.seq.prm.cfg_opt2.bit.IDPLUSEN & m_servo->sev_obj[0].pos.seq.prm.cfg_opt2.bit.MOTHEATING;
            
  
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    } 
  
    return PARAM_PARV_SUCCESS;  
    
}

uint32_t sdo_2060_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];
	
	int32	sx, sy, kx, ky;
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
            m_servo_obj->vel.ctl.prm.fn_fst_5 = (int32_t)input_value;
            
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
            
            *m_out = (uint32_t)(m_servo_obj->vel.ctl.prm.fn_fst_5);
           
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


    return PARAM_PARV_SUCCESS; 
    
    
}

uint32_t sdo_2060_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];
	
	int32	sx, sy, kx, ky;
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
            m_servo_obj->vel.ctl.prm.ti_fst_5 = ((int32_t)input_value)/10;
            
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
            
            *m_out = (uint32_t)(m_servo_obj->vel.ctl.prm.ti_fst_5);
           
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


    return PARAM_PARV_SUCCESS; 
    
    
}

uint32_t sdo_2062_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];

	int32	ltmp, sx;	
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
            m_servo_obj->pos.ctl.prm.fn_fst_6 = (int32_t)input_value;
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
            
            *m_out = (uint32_t)m_servo_obj->pos.ctl.prm.fn_fst_6;
           
            break;
        default:
            return PARAM_PARV_CMD_UNSUPPORT;
            break;
    }


    return PARAM_PARV_SUCCESS; 
    
    
}


uint32_t sdo_6098_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    int32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];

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

uint32_t sdo_60B8_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    (void)p_servo;
    (void)m_desc;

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

uint32_t sdo_60B9_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    (void)m_cmd;
    (void)m_desc;
    (void)p_servo;
    (void)m_in;
    
    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_60BA_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];
    (void)m_desc;
    (void)m_in;

    if((m_cmd & 0xffff) != ACC_CMD_READ)
    {
        return PARAM_PARV_CMD_UNSUPPORT;
    }

    *m_out = (uint32_t)m_servo_obj->prft.prob_pos;
    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_60BB_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    (void)m_desc;
    (void)p_servo;
    (void)m_in;

    if((m_cmd & 0xffff) != ACC_CMD_READ)
    {
        return PARAM_PARV_CMD_UNSUPPORT;
    }

    
    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_60BC_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    (void)m_desc;
    (void)p_servo;
    (void)m_in;

    if((m_cmd & 0xffff) != ACC_CMD_READ)
    {
        return PARAM_PARV_CMD_UNSUPPORT;
    }

    
    return PARAM_PARV_SUCCESS;
}

uint32_t sdo_60BD_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    (void)m_desc;
    (void)p_servo;
    (void)m_in;

    if((m_cmd & 0xffff) != ACC_CMD_READ)
    {
        return PARAM_PARV_CMD_UNSUPPORT;
    }

    
    return PARAM_PARV_SUCCESS;
}
uint32_t sdo_6081_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];
    
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);
    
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
            
            MPY3232(((int64)(m_servo_obj->pos.mkr.prm.osvpm) << 4), ((int64)(m_servo_obj->pos.mkr.prm.maxspd) << 4),xx);
            m_servo_obj->pos.mkr.prm.maxvp		=	xx[1] >> (8 - m_servo_obj->pos.mkr.prm.pshlx);				
            
            break;
            
        case ACC_CMD_READ:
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

uint32_t sdo_6083_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);
    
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

uint32_t sdo_6084_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
  
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);
	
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


uint32_t sdo_6099_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);
    
    int32	ltmp, sx;
    int64_t     i64Val;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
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
            
            m_servo_obj->mfj.prm.home_sw_sch_vel_cmd=(int32_t)i64Val;
            
            break;
          }
        case ACC_CMD_READ:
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

uint32_t sdo_6099_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);
    
    int32	ltmp, sx;
    int64_t     i64Val;
    if(m_in != NULL)
    {
        input_value = *m_in;
    }

    switch(wrcmd)
    {
        case ACC_CMD_WRITE:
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
            
            m_servo_obj->mfj.prm.home_index_sch_vel_cmd=(int32_t)i64Val;
            
            break;
          }
        case ACC_CMD_READ:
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

uint32_t sdo_609A_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);
    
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
                 SclFram_Write32(0, SEV_OBJ_VEL_VRF_PRM_TF_RMP, (Uint32 *)&m_servo_obj->vel.vrf.prm.tf_rmp);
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
                  i64Val=i64Val/(int64_t)m_servo_obj->vel.vrf.prm.tf_rmp;;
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

uint32_t sdo_607C_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);
    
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

uint32_t sdo_6080_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];
    const gs_axis_cfg_t* m_axis_cfg=get_axis_cfg(0);
    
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
            
            if(ACC_CMD_WRITE_FRAM)
            {
              SclFram_Write32(0, SEV_OBJ_POS_SEQ_PRM_CCLD_SPD_ULIM, (Uint32 *)&m_servo_obj->pos.seq.prm.ccld_spd_ulim);
              SclFram_Write32(0, SEV_OBJ_POS_SEQ_PRM_CCLD_SPD_LLIM, (Uint32 *)&m_servo_obj->pos.seq.prm.ccld_spd_llim);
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
                           uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);
    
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
                           uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);
    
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
                           uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);
    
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
                           uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xffff;
    uint32_t input_value = 0;
    SERVO_OBJ *m_servo_obj = &((SERVO_DRV *)p_servo)->sev_obj[0];
    const gs_enc_cfg_t* m_enc_cfg=get_axis_enc_handle_cfg(0,0);
    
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
