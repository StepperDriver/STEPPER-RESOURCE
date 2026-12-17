#include "panel_op.h"
//#include "shm_api.h"
#include "EcatObjTrans.h"
#include "ph_res.h"
#include "d_shm_api.h"

min_hmi_ctl_t ghmi_ctl={.btn_ctl.btn_api.pbtnCheckOut=btnCheckOut,.btn_ctl.p_middle_handle=&ghmi_ctl,       \
  .p_min_hmi_cfg=&g_devices.hmi_instance.m_hmi_cfg,.p_min_hmi_api=&g_devices.hmi_instance.m_hmi_api,};

const int32_t LedEncoder[42] = { //0,	1,	2,	3,	4,	   5,	6,   7,  8,   9,    A,   b,  C,   D,   E,   F,
	0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F,0x77,0x7C,0x39,0x5E,0x79,0x71,
        //G,H, I,(b补充的)  J,
	0x3D,0x76,0x0D,0x1E,0xF1,0x38,0x4D,0x54,0x5C,0x73,0x67,0x50,0x6C,0x78,0x3E,0x5C,
        0x3A,0x19,0x6E,0x5B,0x80,0x08,0x40,0x01,0x00,0x46};


//   0,         1,        2,      3,      4,     5,  6,      7,       8, 9,
const int32_t    LedEncoder_num[10] = { 0,1,2,3,4,5,6,7,8,9};
void hmi_runtime_bind(hmi_instance_t *p_instance)
{
 p_instance->m_hmi_ctl = &ghmi_ctl;
 ghmi_ctl.p_min_hmi_cfg = &p_instance->m_hmi_cfg;
 ghmi_ctl.p_min_hmi_api = &p_instance->m_hmi_api;
}


void hmi_init(hmi_instance_t *p_instance)
{
 p_instance->m_hmi_api.hmi_display=led5SegDisPlay;
 p_instance->m_hmi_cfg.time_clk_cnt=PANEL_USE_TIME_ADD_BASE;
 ghmi_ctl.ledSegment8[PANEL_LED_LOGIC_E] =0xFF;
}

void btnCheckOutIdle(void *p_ctl)
{
  
}

void btnCheckOut(void *p_ctl)
{
  btn_ctl_t *btn_ctl=(btn_ctl_t *)p_ctl;
  
  if (GSLD_BTN_MODE)//这里处理消抖处理
  {
          btn_ctl->keyInputTimer[0]++;
          if (btn_ctl->keyInputTimer[0] > PANEL_BTN_DITHERING_TIME)
          {
                  //btn_ctl->keyInputTimer[0] = PANEL_BTN_DITHERING_TIME;
                  btn_ctl->btn_logic_input = PANEL_BTN_LOGIC_MODE;
          }
  }
  else
  {
          btn_ctl->btn_logic_input = btn_ctl->btn_logic_input&(PANEL_BTN_LOGIC_MODE_MASK);
          btn_ctl->keyInputTimer[0] = 0;
  }

  if (GSLD_BTN_SET)//这里处理消抖处理
  {
          btn_ctl->keyInputTimer[1]++;
          if (btn_ctl->keyInputTimer[1] > PANEL_BTN_DITHERING_TIME)
          {
                  //btn_ctl->keyInputTimer[1] = PANEL_BTN_DITHERING_TIME;
                  btn_ctl->btn_logic_input = PANEL_BTN_LOGIC_SEL;
          }
  }
  else
  {
          btn_ctl->btn_logic_input = btn_ctl->btn_logic_input&(PANEL_BTN_LOGIC_SEL_MASK);
          btn_ctl->keyInputTimer[1] = 0;
  }

  if (GSLD_BTN_UP)//这里处理消抖处理
  {
          btn_ctl->keyInputTimer[2]++;
          if (btn_ctl->keyInputTimer[2] > PANEL_BTN_DITHERING_TIME)
          {
                  //btn_ctl->keyInputTimer[2] = PANEL_BTN_DITHERING_TIME;
                  btn_ctl->btn_logic_input = PANEL_BTN_LOGIC_ADD;
          }
  }
  else
  {
          btn_ctl->btn_logic_input = btn_ctl->btn_logic_input&(PANEL_BTN_LOGIC_ADD_MASK);
          btn_ctl->keyInputTimer[2] = 0;
  }

  if (GSLD_BTN_DOWN)//这里处理消抖处理
  {
          btn_ctl->keyInputTimer[3]++;
          if (btn_ctl->keyInputTimer[3] > PANEL_BTN_DITHERING_TIME)
          {
                  //btn_ctl->keyInputTimer[3] = PANEL_BTN_DITHERING_TIME;
                  btn_ctl->btn_logic_input = PANEL_BTN_LOGIC_RED;
          }
  }
  else
  {
          btn_ctl->btn_logic_input = btn_ctl->btn_logic_input&(PANEL_BTN_LOGIC_RED_MASK);
          btn_ctl->keyInputTimer[3] = 0;
  }


  //前面单按钮触发操作。
  
  
  
  //这里只能处理一个按钮的处理，由于前面的操作只能允许一个按钮操作，如果两个按钮一直触发就很危险，这里就进入不了了，后面的事件应该也参数不了，有长按短按组合操作
	switch (btn_ctl->btn_logic_input & PANEL_BTN_LOGIC_ASSIGN)//这里处理消抖后是否需要长按还是短按
	{
	case PANEL_BTN_LOGIC_MODE:
	{
		if (btn_ctl->btn_time_input == 0)
		{
			btn_ctl->btn_time_input = PANEL_BTN_LOGIC_MODE;
		}
		else
		{
                  if (btn_ctl->keyInputTimer[0] > PANEL_BTN_KEEP_ON_TIME_2s)
                  {
			btn_ctl->btn_time_input = PANEL_BTN_LOGIC_MODE + PANEL_BTN_LOGIC_SHORTPRESS_FLAG;
                  }
                  
                  if(btn_ctl->keyInputTimer[0] > PANEL_BTN_KEEP_ON_TIME_4s)
                  {
                        btn_ctl->btn_time_input = PANEL_BTN_LOGIC_MODE + PANEL_BTN_LOGIC_LONGPRESS_FLAG;
                  }		
		}
	}break;

	case PANEL_BTN_LOGIC_SEL:
	{
                if (btn_ctl->btn_time_input == 0)
		{
			btn_ctl->btn_time_input = PANEL_BTN_LOGIC_SEL;//选位
		}
		else
		{
                  if (btn_ctl->keyInputTimer[1] > PANEL_BTN_KEEP_ON_TIME_1s)//组合位
                  {
			btn_ctl->btn_time_input = PANEL_BTN_LOGIC_SEL + PANEL_BTN_LOGIC_SHORTPRESS_FLAG;
                  }
                  
                  if(btn_ctl->keyInputTimer[1] > PANEL_BTN_KEEP_ON_TIME_2s)//确认
                  {
                        btn_ctl->btn_time_input = PANEL_BTN_LOGIC_SEL + PANEL_BTN_LOGIC_LONGPRESS_FLAG;
                  }
                  
                  if(btn_ctl->keyInputTimer[1] > PANEL_BTN_KEEP_ON_TIME_4s)//复位
                  {
                        btn_ctl->btn_time_input = PANEL_BTN_LOGIC_SEL + PANEL_BTN_LOGIC_LONG_LONGPRESS_FLAG;
                  }
		}
	}break;

	case PANEL_BTN_LOGIC_ADD:
	{
                if (btn_ctl->btn_time_input == 0)
		{
			btn_ctl->btn_time_input = PANEL_BTN_LOGIC_ADD;
		}
		else
		{
                  if (btn_ctl->keyInputTimer[2] > PANEL_BTN_KEEP_ON_TIME_2s)
                  {
			btn_ctl->btn_time_input = PANEL_BTN_LOGIC_ADD + PANEL_BTN_LOGIC_LONGPRESS_FLAG;
                  }
                  
                  if(btn_ctl->keyInputTimer[2] > PANEL_BTN_KEEP_ON_TIME_4s)
                  {
                        btn_ctl->btn_time_input = PANEL_BTN_LOGIC_ADD + PANEL_BTN_LOGIC_LONGPRESS_FLAG;
                  }			
		}
	}break;

	case PANEL_BTN_LOGIC_RED:
	{
                if (btn_ctl->btn_time_input == 0)
		{
			btn_ctl->btn_time_input = PANEL_BTN_LOGIC_RED;
		}
		else
		{
                  if (btn_ctl->keyInputTimer[3] > PANEL_BTN_KEEP_ON_TIME_2s)
                  {
			btn_ctl->btn_time_input = PANEL_BTN_LOGIC_RED + PANEL_BTN_LOGIC_LONGPRESS_FLAG;
                  }
                  
                  if(btn_ctl->keyInputTimer[3] > PANEL_BTN_KEEP_ON_TIME_4s)
                  {
                        btn_ctl->btn_time_input = PANEL_BTN_LOGIC_RED + PANEL_BTN_LOGIC_LONGPRESS_FLAG;
                  }			
		}
	}break;

	default:
	{
		btn_ctl->btn_time_input = 0;
	}break;
	}

          ((min_hmi_ctl_t *)btn_ctl->p_middle_handle)->btn_time_input_post_process=btn_ctl->btn_time_input;
        
   
#if (HMI_BTN_OBSERVE_OPEN==1)
        
#endif
        
}

void led1SegDisPlay(uint8_t * tx_buf)
{
  
}

void led5SegDisPlay(uint8_t * tx_buf)
{
  *pFPGA_LED_STATE_DISP_AXIS0=(uint16_t)tx_buf[4];
  *pFPGA_LED_STATE_DISP_AXIS1=(uint16_t)tx_buf[3]|((uint16_t)tx_buf[2])<<8; 
  *pFPGA_LED_STATE_DISP_AXIS2=(uint16_t)tx_buf[1]|((uint16_t)tx_buf[0])<<8; 
}

void btnEventProvide(min_hmi_ctl_t *p_ctl)
{
  
  //这里是组合处理因为有长按短按什么的所以得用if来处理，提取有用信息出来的。
        
	if ((p_ctl->btn_time_input_post_process&PANEL_BTN_LOGIC_ASSIGN) == 0) {//没有按时
		p_ctl->btn_click_flag = 0;
		p_ctl->btn_sel_click_flag = 0;
                p_ctl->btn_comb_click_flag=0;
	}

	if (p_ctl->btn_time_input_post_process&PANEL_BTN_LOGIC_MODE)
	{

		if (!p_ctl->btn_click_flag)//防止一直触发的。得松开按钮后，再按一下才可以
		{
			p_ctl->btn_click_flag = 1;
			p_ctl->btn_event = PANEL_BTN_EVENT_MODE;//主界面选择功能区域
		}
	}

	if (p_ctl->btn_time_input_post_process&PANEL_BTN_LOGIC_ADD)
	{
		if ((p_ctl->btn_time_input_post_process & PANEL_BTN_LOGIC_LONGPRESS_MASK) == 0)//
		{
			if (!p_ctl->btn_click_flag)//只有松开后才能继续发生加事件//否则就是一直按的累加事件
			{
				p_ctl->btn_event = PANEL_BTN_EVENT_NORMAL_ADD;
				p_ctl->btn_click_flag = 1;
			}
		}
		else
		{
			if ((p_ctl->btn_time_input_post_process & PANEL_BTN_LOGIC_LONGPRESS_MASK) == PANEL_BTN_LOGIC_SHORTPRESS_FLAG)//2s
			{
				p_ctl->btn_event = PANEL_BTN_EVENT_FULL_ADD;//缓慢加1  
			}
			else
			{
				p_ctl->btn_event = PANEL_BTN_EVENT_QUICK_ADD;//快速加1  4S
			}
		}
	}

	if (p_ctl->btn_time_input_post_process&PANEL_BTN_LOGIC_RED)
	{
		if ((p_ctl->btn_time_input_post_process & PANEL_BTN_LOGIC_LONGPRESS_MASK) ==0)
		{
			if (!p_ctl->btn_click_flag)
			{
				p_ctl->btn_event = PANEL_BTN_EVENT_NORMAL_RED;
				p_ctl->btn_click_flag = 1;
			}
		}
		else
		{
			if ((p_ctl->btn_time_input_post_process & PANEL_BTN_LOGIC_LONGPRESS_MASK) ==PANEL_BTN_LOGIC_SHORTPRESS_FLAG)
			{
				p_ctl->btn_event = PANEL_BTN_EVENT_FULL_RED;//缓慢减1  
			}
			else
			{
				p_ctl->btn_event = PANEL_BTN_EVENT_QUICK_RED;//快速减1  
			}
		}
	}

	if (p_ctl->btn_time_input_post_process&PANEL_BTN_LOGIC_SEL)
	{
		if ((p_ctl->btn_time_input_post_process & PANEL_BTN_LOGIC_LONGPRESS_MASK) == 0)//
		{
			if (!p_ctl->btn_sel_click_flag)
			{
				p_ctl->btn_sel_click_flag = 1;//
				p_ctl->btn_event = PANEL_BTN_EVENT_SEL;//选位
			}
		}
		else
		{
#if (HMI_BTN_OBSERVE_OPEN==1)
                        pGS_SHMDATA->Info_Data.ecatPacketErr=p_ctl->btn_time_input_post_process;
#endif
                        if ((p_ctl->btn_time_input_post_process & PANEL_BTN_LOGIC_LONGPRESS_MASK) ==PANEL_BTN_LOGIC_SHORTPRESS_FLAG)
			{
                          if(!p_ctl->btn_comb_click_flag)
                          {
                            p_ctl->btn_comb_click_flag=1;
                            p_ctl->btn_event = PANEL_BTN_EVENT_BTNCOMB_CHANGE;//组合位，选位模式改变
                          }
                        }
			else if ((p_ctl->btn_time_input_post_process & PANEL_BTN_LOGIC_LONGPRESS_MASK) == PANEL_BTN_LOGIC_LONGPRESS_FLAG)//
			{
                          if (!p_ctl->btn_click_flag)//确认
                          {
                            p_ctl->btn_event = PANEL_BTN_EVENT_ACCESS;
                            p_ctl->btn_click_flag = 1;
                          }
			}
                        else if((p_ctl->btn_time_input_post_process & PANEL_BTN_LOGIC_LONGPRESS_MASK) == PANEL_BTN_LOGIC_LONG_LONGPRESS_FLAG)
                        {
                           p_ctl->btn_event = PANEL_BTN_EVENT_RESET;//复位
                        }
		}
	}
        
}


static void dataIdModify(min_hmi_ctl_t *p_ctl,int32_t *cur_id,uint16_t limit)
{
	switch (p_ctl->btn_event)
	{
	case PANEL_BTN_EVENT_NORMAL_ADD:
	{
		*cur_id += 1;
		if (*cur_id > limit)
		{
			*cur_id = 0;
		}
		p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
		break;
	}
	case PANEL_BTN_EVENT_FULL_ADD:
	{
		p_ctl->slow_add_buffer++;
		if (p_ctl->slow_add_buffer > PANEL_SLOW_ADD_WINDOWS)
		{
			p_ctl->slow_add_buffer = 0;
			*cur_id += 1;
			if (*cur_id > limit)
			{
				*cur_id = 0;
			}
		}
		p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
		break;
	}
	case PANEL_BTN_EVENT_QUICK_ADD:
	{
		*cur_id += PANEL_BTN_QUICK_ADD_STEP;
		if (*cur_id > limit)
		{
			*cur_id = 0;
		}
		p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
		break;
	}
	case PANEL_BTN_EVENT_NORMAL_RED:
	{
		if (*cur_id == 0)
		{
			*cur_id = limit;
		}
		else
		{
			*cur_id -= 1;
		}
		p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
		break;
	}
	case PANEL_BTN_EVENT_QUICK_RED:
	{
		p_ctl->slow_red_buffer++;//
		if (p_ctl->slow_red_buffer > PANEL_SLOW_ADD_WINDOWS)
		{
			p_ctl->slow_red_buffer = 0;
                        *cur_id -= 1;
                        
			if (*cur_id < 0)
			{
				*cur_id = limit;
			}
		}
		p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
		break;
	}
	case PANEL_BTN_EVENT_FULL_RED:
	{
                *cur_id -= PANEL_BTN_QUICK_ADD_STEP;
                
		if (*cur_id < 0)
		{
			*cur_id = limit;
		}
		
		p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
		break;
	}
	case PANEL_BTN_EVENT_SEL:
	{
		if (p_ctl->selValid)
		{
			
			if (p_ctl->selCurBit >= PANEL_LED_BLINK_BIT3)
			{
				p_ctl->selCurBit = PANEL_LED_BLINK_BIT0;
				p_ctl->selCount = 0;
			}
			else
			{
				p_ctl->selCount++;
			}

			p_ctl->selCurBit = 1 << p_ctl->selCount;
		}

		p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
		break;
	}
	default:
	{
		break;
	}
	}
}

uint8_t getHmiDisplayPageCnt(uint16_t size)
{
  switch(size)
  {
  case    DEFTYPE_INTEGER8:
  case    DEFTYPE_UNSIGNED8:
    {
      return HMI_PAFE_CNT_1;
      break;
    }
  case   DEFTYPE_INTEGER16:
  case DEFTYPE_UNSIGNED16:
    {
      return HMI_PAFE_CNT_2;
      break;
    }
  case   DEFTYPE_INTEGER32:
  case DEFTYPE_UNSIGNED32:
    {
      return HMI_PAFE_CNT_3;
      break;
    }
  default:
    {
      return HMI_PAFE_CNT_1;
      break;
    }
  }
}

static int16_t read1OrderDataInfo(min_hmi_ctl_t *p_ctl)
{
        uint16_t m_index,validSize,bit_count;
	int64_t validData=0;
        uint8_t objCode;
        uint8_t *volatile pu8;
        
        OBJCONST TOBJECT OBJMEM * volatile pObjEntry=NULL;//这个警告是说未被使用，可能被优化掉了，导致后面的函数输出赋值给了莫名其妙的地址变量，导致进入硬件错误中断里面
        
        m_index=(p_ctl->main_para_id_buf.bit.array[3]<<12)|(p_ctl->main_para_id_buf.bit.array[2]<<8)|(p_ctl->main_para_id_buf.bit.array[1]<<4)|(p_ctl->main_para_id_buf.bit.array[0]);
        p_ctl->accessActionOld=p_ctl->accessAction;
        if((m_index<ECAT_USER_OBJECT_START_INDEX)&&(m_index!=ECAT_USER_OBJECT_OTHER_INDEX))
        {
          return MODBUS_ERR_INVALID_REGISTER_ADDR;
        }
        
        //
        if((m_index>=OBJ_ADPOINTPOS_START_ADDR)&&(m_index<=OBJ_ADPOINTPOS_END_ADDR))
        {
          pObjEntry=OBJ_GetObjectHandle(OBJ_ADPOINTPOS_START_ADDR);//这个得加互斥锁
        }
        else
        {
          pObjEntry=OBJ_GetObjectHandle(m_index);//这个得加互斥锁
        }
        
        if( pObjEntry==NULL)
        {
          return MODBUS_ERR_ECAT_ADDR_NULL;
        }
        
        p_ctl->dataInfo.m_index=m_index;
        p_ctl->dataInfo.m_subindex=0;
        ecatReadObjTrans(p_ctl->dataInfo.m_index,p_ctl->dataInfo.m_subindex,0);
        
        objCode = (pObjEntry->ObjDesc.ObjFlags & OBJFLAGS_OBJCODEMASK) >> OBJFLAGS_OBJCODESHIFT;
        validSize = OBJ_GetObjectLength(m_index, 0, (OBJCONST TOBJECT OBJMEM *)pObjEntry, ((objCode==OBJCODE_VAR)?0:1));
        //maxSubindex = (pObjEntry->ObjDesc.ObjFlags & OBJFLAGS_MAXSUBINDEXMASK) >> OBJFLAGS_MAXSUBINDEXSHIFT;
  
        if((objCode == OBJCODE_VAR)||((m_index>=OBJ_ADPOINTPOS_START_ADDR)&&(m_index<=OBJ_ADPOINTPOS_END_ADDR)))
        {
          p_ctl->dataInfo.ObjAccess=pObjEntry->pEntryDesc->ObjAccess;
          p_ctl->dataInfo.dataType=pObjEntry->ObjDesc.DataType;
          
          if(pObjEntry->pEntryDesc->core_share_method.bit.ptr_remote==0)
          {
            
            if(pObjEntry->pVarPtr==NULL)
            {
              return MODBUS_ERR_DATA_NULL_POINTER;
            }
            
            p_ctl->dataInfo.pObjEntry=NULL;
            p_ctl->dataInfo.pVarPtr=pObjEntry->pVarPtr;
            
              switch(p_ctl->dataInfo.dataType)
            {
            case    DEFTYPE_INTEGER8:
              {
                int8_t tmpBuf;
                memcpy((uint8_t *)&tmpBuf,(uint8_t *)pObjEntry->pVarPtr,validSize);
                validData=tmpBuf;
                break;
              }
            case    DEFTYPE_UNSIGNED8:
              {
                uint8_t tmpBuf;
                memcpy((uint8_t *)&tmpBuf,(uint8_t *)pObjEntry->pVarPtr,validSize);
                validData=tmpBuf;
                break;
              }
            case  DEFTYPE_INTEGER16:
              {
                int16_t tmpBuf;
                memcpy((uint8_t *)&tmpBuf,(uint8_t *)pObjEntry->pVarPtr,validSize);
                validData=tmpBuf;
                break;
              }
            case  DEFTYPE_UNSIGNED16:
              {
                uint16_t tmpBuf;
                memcpy((uint8_t *)&tmpBuf,(uint8_t *)pObjEntry->pVarPtr,validSize);
                validData=tmpBuf;
                break;
              }
            case   DEFTYPE_INTEGER32:
              {
                int32_t tmpBuf;
                memcpy((uint8_t *)&tmpBuf,(uint8_t *)pObjEntry->pVarPtr,validSize);
                validData=tmpBuf;
                break;
              }
            case   DEFTYPE_UNSIGNED32:
              {
                uint32_t tmpBuf;
                memcpy((uint8_t *)&tmpBuf,(uint8_t *)pObjEntry->pVarPtr,validSize);
                validData=tmpBuf;
                break;
              }
            default:
              {
                return MODBUS_ERR_INVALID_DATA_SIZE;
                break;
              }
            }
          }
          else
          {
            p_ctl->dataInfo.pObjEntry=pObjEntry;
            p_ctl->dataInfo.pVarPtr=NULL;
            
            if(p_ctl->dataInfo.pObjEntry->AdRead!=NULL)
            {
              if(p_ctl->dataInfo.pObjEntry->AdRead(p_ctl->dataInfo.m_index,p_ctl->dataInfo.m_subindex,0,0,(uint8_t *)&validData,(void *)p_ctl->dataInfo.pObjEntry))
              {
                return INTER_CORE_COMM_ERR_READ;
              }
            }
            else
            {
              return ECAT_OBJ_READ_FUNC_ERR_NULL; 
            }
          }
          
          p_ctl->dataInfo.dataPage=getHmiDisplayPageCnt(p_ctl->dataInfo.dataType);
        }
        else
        {
          p_ctl->dataInfo.dataType=0;
          return DRIVER_SUCCESS;
        }
        
	if (validData< 0)
	{
            validData *= -1;//若data为负数，利用变量将负号保存起来，并且将data变为正数
            p_ctl->dataInfo.curSymbol=PANEL_SYMBOL_MINUS;
	}
        else
        {
           p_ctl->dataInfo.curSymbol=PANEL_SYMBOL_POSITIVE;
        }
        
        p_ctl->dataInfo.data_whole.all=validData;
        
	for (bit_count = 0; validData != 0; bit_count++)//第一个for循环
	{
		p_ctl->dataInfo.data_field.field[bit_count] = validData % 10;//取余后保存在数组内
		validData /= 10;//消除各位，为下一次
	}
        
        if(bit_count==0)
        {
          p_ctl->dataInfo.curSymbolBit = bit_count+1;
        }
        else
        {
          p_ctl->dataInfo.curSymbolBit = bit_count;
        }
        
        return DRIVER_SUCCESS;

}

static int16_t read2OrderDataInfo(min_hmi_ctl_t *p_ctl)
{
  uint16_t maxSubindex,m_subIndex,dataSize,bitOffset,bit_count;
  OBJCONST TOBJECT OBJMEM * volatile pObjEntry=NULL;
  uint8_t *volatile pu8;
  volatile void MBXMEM *pData;
  int64_t validData=0;
  OBJCONST TSDOINFOENTRYDESC OBJMEM *pObjEntryDesc;
  pObjEntry=OBJ_GetObjectHandle(p_ctl->dataInfo.m_index);//这个得加互斥锁
  maxSubindex = (pObjEntry->ObjDesc.ObjFlags & OBJFLAGS_MAXSUBINDEXMASK) >> OBJFLAGS_MAXSUBINDEXSHIFT;
  m_subIndex=((p_ctl->subindex_para_id.bit.array[2]<<8)|(p_ctl->subindex_para_id.bit.array[1]<<4)|(p_ctl->subindex_para_id.bit.array[0]));
  
  if(m_subIndex>maxSubindex)
  {
    return DRIVER_ERR_HMI_SUBINDEX_BIG;
  }
  
  //for (int16_t i = maxSubindex; i >= m_subIndex; i--)//数组和结构体得考虑对齐，所以得用指针指向，而变量不需要了
  p_ctl->dataInfo.m_subindex=m_subIndex;
  pu8=((uint8_t *)pObjEntry->pVarPtr);
  bitOffset = OBJ_GetEntryOffset((UINT8)m_subIndex, pObjEntry);//跳过前面的子索引subindex0的大小
  pu8 += (bitOffset >> 3);
  pData=pu8;
  
  
  pObjEntryDesc=OBJ_GetEntryDesc(pObjEntry, (UINT8)m_subIndex);
  dataSize=(pObjEntryDesc->BitLength)>>3;//获取当前的数据的大小
  p_ctl->dataInfo.dataType=pObjEntryDesc->DataType;
  p_ctl->dataInfo.ObjAccess=pObjEntryDesc->ObjAccess;
  
  p_ctl->dataInfo.m_subindex=m_subIndex;
  
  if(pObjEntryDesc->core_share_method.bit.ptr_remote==0)
  {
    if(pObjEntry->pVarPtr==NULL)
    {
      return MODBUS_ERR_DATA_NULL_POINTER;
    }
    
    p_ctl->dataInfo.pObjEntry=NULL;
    p_ctl->dataInfo.pVarPtr=pData;      
  
    switch(p_ctl->dataInfo.dataType)
      {
      case    DEFTYPE_INTEGER8:
        {
          int8_t tmpBuf;
          memcpy((uint8_t *)&tmpBuf,(uint8_t *)pData,dataSize);
          validData=tmpBuf;
          break;
        }
      case    DEFTYPE_UNSIGNED8:
        {
          uint8_t tmpBuf;
          memcpy((uint8_t *)&tmpBuf,(uint8_t *)pData,dataSize);
          validData=tmpBuf;
          break;
        }
      case  DEFTYPE_INTEGER16:
        {
          int16_t tmpBuf;
          memcpy((uint8_t *)&tmpBuf,(uint8_t *)pData,dataSize);
          validData=tmpBuf;
          break;
        }
      case  DEFTYPE_UNSIGNED16:
        {
          uint16_t tmpBuf;
          memcpy((uint8_t *)&tmpBuf,(uint8_t *)pData,dataSize);
          validData=tmpBuf;
          break;
        }
      case   DEFTYPE_INTEGER32:
        {
          int32_t tmpBuf;
          memcpy((uint8_t *)&tmpBuf,(uint8_t *)pData,dataSize);
          validData=tmpBuf;
          break;
        }
      case   DEFTYPE_UNSIGNED32:
        {
          uint32_t tmpBuf;
          memcpy((uint8_t *)&tmpBuf,(uint8_t *)pData,dataSize);
          validData=tmpBuf;
          break;
        }
      default:
        {
          return MODBUS_ERR_INVALID_DATA_SIZE;
          break;
        }
      }
  }
  else
  {
    p_ctl->dataInfo.pVarPtr=NULL;
    p_ctl->dataInfo.pObjEntry=pObjEntry;
    
    
     if(p_ctl->dataInfo.pObjEntry->AdRead!=NULL)
    {
      if(p_ctl->dataInfo.pObjEntry->AdRead(p_ctl->dataInfo.m_index,p_ctl->dataInfo.m_subindex,0,0,(uint8_t *)&validData,(void *)p_ctl->dataInfo.pObjEntry))
      {
        return INTER_CORE_COMM_ERR_READ;
      }
    }
    else
    {
      return ECAT_OBJ_READ_FUNC_ERR_NULL; 
    }
  }

    p_ctl->dataInfo.dataPage=getHmiDisplayPageCnt(p_ctl->dataInfo.dataType);
 
  
  if (validData< 0)
  {
      validData *= -1;//若data为负数，利用变量将负号保存起来，并且将data变为正数
      p_ctl->dataInfo.curSymbol=PANEL_SYMBOL_MINUS;
  }
  else
  {
     p_ctl->dataInfo.curSymbol=PANEL_SYMBOL_POSITIVE;
  }
  
  p_ctl->dataInfo.data_whole.all=validData;
  
  for (bit_count = 0; validData != 0; bit_count++)//第一个for循环
  {
          p_ctl->dataInfo.data_field.field[bit_count] = validData % 10;//取余后保存在数组内
          validData /= 10;//消除各位，为下一次
  }
  
  if(bit_count==0)
  {
    p_ctl->dataInfo.curSymbolBit = bit_count+1;
  }
  else
  {
    p_ctl->dataInfo.curSymbolBit = bit_count;
  }
  
  return DRIVER_SUCCESS;
}

static void hmiRefeshData(min_hmi_ctl_t *p_ctl)
{
          uint8_t bit_count;
          int64_t validData=0;
          
          if(p_ctl->dataInfo.pVarPtr!=NULL)
          {
            switch(p_ctl->dataInfo.dataType)
            {
            case    DEFTYPE_INTEGER8:
              {
                int8_t tmpBuf;
                memcpy((uint8_t *)&tmpBuf,(uint8_t *)p_ctl->dataInfo.pVarPtr,1);
                validData=tmpBuf;
                break;
              }
            case    DEFTYPE_UNSIGNED8:
              {
                uint8_t tmpBuf;
                memcpy((uint8_t *)&tmpBuf,(uint8_t *)p_ctl->dataInfo.pVarPtr,1);
                validData=tmpBuf;
                break;
              }
            case  DEFTYPE_INTEGER16:
              {
                int16_t tmpBuf;
                memcpy((uint8_t *)&tmpBuf,(uint8_t *)p_ctl->dataInfo.pVarPtr,2);
                validData=tmpBuf;
                break;
              }
            case  DEFTYPE_UNSIGNED16:
              {
                uint16_t tmpBuf;
                memcpy((uint8_t *)&tmpBuf,(uint8_t *)p_ctl->dataInfo.pVarPtr,2);
                validData=tmpBuf;
                break;
              }
            case   DEFTYPE_INTEGER32:
              {
                int32_t tmpBuf;
                memcpy((uint8_t *)&tmpBuf,(uint8_t *)p_ctl->dataInfo.pVarPtr,4);
                validData=tmpBuf;
                break;
              }
            case   DEFTYPE_UNSIGNED32:
              {
                uint32_t tmpBuf;
                memcpy((uint8_t *)&tmpBuf,(uint8_t *)p_ctl->dataInfo.pVarPtr,4);
                validData=tmpBuf;
                break;
              }
            default:
              {
                return ;
                break;
              }
            }
          }
          else
          {
             if(p_ctl->dataInfo.pObjEntry->AdRead!=NULL)
            {
              if(p_ctl->dataInfo.pObjEntry->AdRead(p_ctl->dataInfo.m_index,p_ctl->dataInfo.m_subindex,0,0,(uint8_t *)&validData,(void *)p_ctl->dataInfo.pObjEntry))
              {
                //return INTER_CORE_COMM_ERR_READ;
              }
            }
            else
            {
              //return ECAT_OBJ_READ_FUNC_ERR_NULL; 
            }
          }
          p_ctl->dataInfo.dataPage=getHmiDisplayPageCnt(p_ctl->dataInfo.dataType);
        
       
	if (validData< 0)
	{
            validData *= -1;//若data为负数，利用变量将负号保存起来，并且将data变为正数
            p_ctl->dataInfo.curSymbol=PANEL_SYMBOL_MINUS;
	}
        else
        {
           p_ctl->dataInfo.curSymbol=PANEL_SYMBOL_POSITIVE;
        }
        
        p_ctl->dataInfo.data_whole.all=validData;
        
        if(validData==0)
        {
          p_ctl->dataInfo.data_field.all=0;
        }
        else
        {
          for (bit_count = 0; validData != 0; bit_count++)//第一个for循环
          {
                  p_ctl->dataInfo.data_field.field[bit_count] = validData % 10;//取余后保存在数组内
                  validData /= 10;//消除各位，为下一次
          }
        }
	
        
        if(bit_count==0)
        {
          p_ctl->dataInfo.curSymbolBit = bit_count+1;
        }
        else
        {
          p_ctl->dataInfo.curSymbolBit = bit_count;
        }
}

static void  hmiQuitOp(min_hmi_ctl_t *p_ctl)
{
  switch(p_ctl->accessAction)
  {
  case PANEL_BTN_ACCESS_DEPTH_ID:
    {
      p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_DEPTH_0;
      break;
    }
  case PANEL_BTN_ACCESS_DATA_DEPTH_1:
    {
      p_ctl->selCount = 0;
      p_ctl->accessAction=PANEL_BTN_ACCESS_DEPTH_ID;
      break;
    }
  case PANEL_BTN_ACCESS_DATA_DEPTH_2:
    {
      p_ctl->accessAction=PANEL_BTN_ACCESS_DEPTH_ID;
      break;
    }
  case PANEL_BTN_ACCESS_DATA_DEPTH_1_1:
    {
      p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_DEPTH_2;
      break;
    }
  case PANEL_BTN_ACCESS_DATA_DEPTH_STS_ERROR:
    {
      p_ctl->accessAction=p_ctl->accessActionOld;
      break;
    }
  
  case PANEL_BTN_ACCESS_DATA_ONLY_READ:
    {
      p_ctl->accessAction=p_ctl->accessActionOld;
      break;
    }
  case PANEL_BTN_ACCESS_DATA_WRITE_DONE:
    {
      p_ctl->accessAction=p_ctl->accessActionOld;
      break;
    }
  case PANEL_BTN_MONITORING_DATA:
    {
      p_ctl->accessAction=PANEL_BTN_ACCESS_DEPTH_ID;
      break;
    }
  }
}


static void mainFuncIDPop(min_hmi_ctl_t *p_ctl)
{
//  uint16_t id_tmp;
//  id_tmp=p_ctl->main_para_id.all;
//  for (uint16_t i = 0; i < PANEL_LED_COUNT-1; i++)
//  {
//    p_ctl->main_para_id_buf.bit.array[i] = id_tmp % 10;
//    id_tmp = id_tmp / 10;
//  }
  
  dec_to_hex(p_ctl->main_para_id.all,PANEL_LED_COUNT,p_ctl->main_para_id_buf.bit.array);
}

static void subIndexFuncIDPop(min_hmi_ctl_t *p_ctl)
{
  dec_to_hex(p_ctl->subindex_para_id.all,PANEL_LED_COUNT,p_ctl->subindex_para_id_buf.bit.array);
}

static void mainFuncIDNop(min_hmi_ctl_t *p_ctl)
{
//   uint16_t id_tmp=p_ctl->main_para_id_buf.bit.array[0];
//   
//  for (uint16_t i = 1; i < PANEL_LED_COUNT-1; i++)
//  {
//    id_tmp = id_tmp+((uint16_t)p_ctl->main_para_id_buf.bit.array[i])*(uint16_t)pow(10,i);
//  }
//  
//  p_ctl->main_para_id.all=id_tmp;
  
  p_ctl->main_para_id.all=(p_ctl->main_para_id_buf.bit.array[3]<<12)|(p_ctl->main_para_id_buf.bit.array[2]<<8)|(p_ctl->main_para_id_buf.bit.array[1]<<4)|(p_ctl->main_para_id_buf.bit.array[0]);
}

static void subIndexFuncIDNop(min_hmi_ctl_t *p_ctl)
{
  p_ctl->subindex_para_id.all=((p_ctl->subindex_para_id_buf.bit.array[2]<<8)|(p_ctl->subindex_para_id_buf.bit.array[1]<<4)|(p_ctl->subindex_para_id_buf.bit.array[0]));
}

static void mainFuncDataPop(min_hmi_ctl_t *p_ctl)
{
  uint16_t bit_count;
  int64_t validData=p_ctl->dataInfo.data_whole.all;
  
  for (bit_count = 0; validData != 0; bit_count++)//第一个for循环
  {
          p_ctl->dataInfo.data_field.field[bit_count] = validData % 10;//取余后保存在数组内
          validData /= 10;//消除各位，为下一次
  }
  
  if(p_ctl->dataInfo.data_whole.all==0)
  {
    for(bit_count=0;bit_count<PANEL_DATA_WHOLE_ARR_CNT;bit_count++)
    {
      p_ctl->dataInfo.data_field.field[bit_count]=0;
    }
    p_ctl->dataInfo.curSymbolBit=PANEL_MIN_SEL_BIT;
  }
  else
  {
    p_ctl->dataInfo.curSymbolBit = bit_count;
    
    for(uint16_t j=bit_count;j<PANEL_DATA_WHOLE_ARR_CNT;j++)
    {
      p_ctl->dataInfo.data_field.field[j]=0;
    }
  }
}

static void mainFuncDataNop(min_hmi_ctl_t *p_ctl)
{
  int64_t validData=0;
  
  for(int16_t i=p_ctl->dataInfo.curSymbolBit-1;i>=0;i--)
  {
    validData=validData*10;
    validData=validData+p_ctl->dataInfo.data_field.field[i];
  }
  
  p_ctl->dataInfo.data_whole.all=validData;
}

static void servoStsArea(min_hmi_ctl_t *p_ctl)
{
  switch (p_ctl->accessAction)
  {
    case PANEL_BTN_ACCESS_DATA_DEPTH_0://在确认选择哪种模式阶段
    {
      p_ctl->displayCmd[PANEL_LED_CMD_A]= PANEL_PARA_DISPLAY_CMD_CUR_MODE_STS;
      break;
    }
  }
}

static void dataFieldModify(min_hmi_ctl_t *p_ctl,uint16_t limit)
{
  switch (p_ctl->btn_event)
  {
  case PANEL_BTN_EVENT_NORMAL_ADD:
  {
          //大小先不判断，后面再写限制大小判断
          if(p_ctl->selCount>=(PANEL_DATA_WHOLE_ARR_CNT-1))//得留一个符号位。
            break;
          
          if(p_ctl->selCount>p_ctl->dataInfo.curSymbolBit)//如果当前修改的位超过符号位是不允许的
          {
              p_ctl->dataInfo.data_field.field[p_ctl->selCount]++;
              if(p_ctl->dataInfo.data_field.field[p_ctl->selCount]>limit)
              {
                p_ctl->dataInfo.data_field.field[p_ctl->selCount]=0;
              }
              
              p_ctl->dataInfo.data_field.field[p_ctl->dataInfo.curSymbolBit]=0;//原先符号位等于0
              p_ctl->dataInfo.curSymbolBit=p_ctl->selCount+1; //符号位加1
          }
          else if(p_ctl->selCount==p_ctl->dataInfo.curSymbolBit)//符号位判断
          {
            if(p_ctl->dataInfo.curSymbol==PANEL_SYMBOL_POSITIVE)
            {
              p_ctl->dataInfo.curSymbol=PANEL_SYMBOL_MINUS;
            }
            else// if(p_ctl->dataInfo.curSymbol==PANEL_SYMBOL_MINUS)
            {
              p_ctl->dataInfo.curSymbol=PANEL_SYMBOL_POSITIVE;
              p_ctl->dataInfo.data_field.field[p_ctl->dataInfo.curSymbolBit]=0;
              p_ctl->dataInfo.curSymbolBit++;
            }
          }
          else //这里不是符号位了,可以提前修改符号位
          {
            p_ctl->dataInfo.data_field.field[p_ctl->selCount]++;
            
            if(p_ctl->dataInfo.data_field.field[p_ctl->selCount]>limit)
            {
              p_ctl->dataInfo.data_field.field[p_ctl->selCount]=0;
            }
            
          }
          p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
          break;
  }
  case PANEL_BTN_EVENT_FULL_ADD:
  {
          
          p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
          break;
  }
  case PANEL_BTN_EVENT_QUICK_ADD:
  {
          
          p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
          break;
  }
  case PANEL_BTN_EVENT_NORMAL_RED:
  {
          if(p_ctl->selCount>=(PANEL_DATA_WHOLE_ARR_CNT-1))//得留一个符号位。
            break;
          
          //大小先不判断，后面再写限制大小判断
          if(p_ctl->selCount>p_ctl->dataInfo.curSymbolBit)//如果当前修改的位超过符号位是不允许的
          {
              p_ctl->dataInfo.data_field.field[p_ctl->selCount]--;
              if(p_ctl->dataInfo.data_field.field[p_ctl->selCount]<0)
              {
                p_ctl->dataInfo.data_field.field[p_ctl->selCount]=limit;
              }
              
              p_ctl->dataInfo.data_field.field[p_ctl->dataInfo.curSymbolBit]=0;//原先符号位等于0
              p_ctl->dataInfo.curSymbolBit=p_ctl->selCount+1; //符号位加1
          }
          else if(p_ctl->selCount==p_ctl->dataInfo.curSymbolBit)//符号位判断
          {
            if(p_ctl->dataInfo.curSymbol==PANEL_SYMBOL_POSITIVE)
            {
              p_ctl->dataInfo.curSymbol=PANEL_SYMBOL_POSITIVE;
              p_ctl->dataInfo.data_field.field[p_ctl->dataInfo.curSymbolBit]=limit;
              p_ctl->dataInfo.curSymbolBit++;
              
            }
            else// if(p_ctl->dataInfo.curSymbol==PANEL_SYMBOL_MINUS)
            {
              p_ctl->dataInfo.curSymbol=PANEL_SYMBOL_POSITIVE;
            }
          }
          else //这里不是符号位了
          {
            p_ctl->dataInfo.data_field.field[p_ctl->selCount]--;
            
            if(p_ctl->dataInfo.data_field.field[p_ctl->selCount]<0)
            {
              p_ctl->dataInfo.data_field.field[p_ctl->selCount]=limit;
            }
//            if(p_ctl->dataInfo.data_field.field[p_ctl->selCount]<0)
//            {
//               p_ctl->dataInfo.curSymbol=PANEL_SYMBOL_MINUS;
//              for(uint16_t i=p_ctl->selCount;i<p_ctl->dataInfo.curSymbolBit;i++)
//              {
//                p_ctl->dataInfo.data_field.field[i]=0;
//              }
//              if(p_ctl->selCount==0)
//              {
//                p_ctl->dataInfo.data_field.field[p_ctl->selCount]=limit;
//                p_ctl->dataInfo.curSymbolBit=PANEL_MIN_SEL_BIT;
//              }
//              else
//              {
//                p_ctl->dataInfo.curSymbolBit=p_ctl->selCount;
//              }
//            }
          }
          
          p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
          break;
  }
  case PANEL_BTN_EVENT_QUICK_RED:
  {
          
          p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
          break;
  }
  case PANEL_BTN_EVENT_FULL_RED:
  {
          
          p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
          break;
  }
  case PANEL_BTN_EVENT_SEL:
  {
          if(p_ctl->selValid)
          {
            if (p_ctl->selCount >= PANEL_DATA_WHOLE_ARR_CNT)
            {
                    p_ctl->selCount = 0;
            }
            else
            {
                    p_ctl->selCount++;
                    
                    p_ctl->curPage=p_ctl->selCount>>2;
                   
                    if(p_ctl->curPage>p_ctl->dataInfo.dataPage)
                    {
                      p_ctl->curPage=HMI_PAFE_CNT_1;
                      p_ctl->selCount=0;
                    }
            }//更新页显示状态包括翻页
            
            p_ctl->selCurBit = 1<<(p_ctl->selCount%(PANEL_LED_CURSYMBOL));
          }

          p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
          break;
  }
  default:
  {
          break;
  }
  }
  
  switch(p_ctl->curPage)
  {
  case HMI_PAFE_CNT_1:
    {
      
      break;
    }
  case HMI_PAFE_CNT_2:
    {
      
      break;
    }
  case HMI_PAFE_CNT_3:
    {
      
      break;
    }
  }
}

static void dataWholeModify(min_hmi_ctl_t *p_ctl)
{
  switch (p_ctl->btn_event)
  {
  case PANEL_BTN_EVENT_NORMAL_ADD:
  {
    if(p_ctl->dataInfo.curSymbol==PANEL_SYMBOL_POSITIVE)
    {
          p_ctl->dataInfo.data_whole.all++;
    }
    else
    {
          if(p_ctl->dataInfo.data_whole.all!=0)
          {
            p_ctl->dataInfo.data_whole.all--;
          }
          
          if(p_ctl->dataInfo.data_whole.all>=0)
          {
            p_ctl->dataInfo.curSymbol=PANEL_SYMBOL_POSITIVE;
          }
    }
          
          
          break;
  }
  case PANEL_BTN_EVENT_FULL_ADD:
  {
          
          
          break;
  }
  case PANEL_BTN_EVENT_QUICK_ADD:
  {
          
          
          break;
  }
  case PANEL_BTN_EVENT_NORMAL_RED:
  {
          if(p_ctl->dataInfo.curSymbol==PANEL_SYMBOL_POSITIVE)
          {
                if(p_ctl->dataInfo.data_whole.all!=0)
                {
                  p_ctl->dataInfo.data_whole.all--;
                }
                
                if(p_ctl->dataInfo.data_whole.all<0)
                {
                  p_ctl->dataInfo.data_whole.all*=-1;
                  p_ctl->dataInfo.curSymbol=PANEL_SYMBOL_MINUS;
                }
                
          }
          else
          {
                p_ctl->dataInfo.data_whole.all++;
          }
          
          
          break;
  }
  case PANEL_BTN_EVENT_QUICK_RED:
  {
          
          
          break;
  }
  case PANEL_BTN_EVENT_FULL_RED:
  {
          
          
          break;
  }
  case PANEL_BTN_EVENT_SEL:
  {
          
          
          break;
  }
  default:
  {
          break;
  }
  }
  
  switch(p_ctl->curPage)
  {
  case HMI_PAFE_CNT_1:
    {
      
      break;
    }
  case HMI_PAFE_CNT_2:
    {
      
      break;
    }
  case HMI_PAFE_CNT_3:
    {
      
      break;
    }
  }
  
  if(p_ctl->btn_event!=PANEL_BTN_EVENT_NONE)
  {
    mainFuncDataPop(p_ctl);//更新下led显示部分，这个跟ID显示处理不一样，反正都行,同时更新一下符号位在哪？
    p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
  }
}

static int16_t dataWriteCheck(min_hmi_ctl_t *p_ctl)
{
  int16_t axisId=0;
  if((p_ctl->dataInfo.ObjAccess&ACCESS_WRITE)==0)//只读
  {
    p_ctl->accessActionOld=p_ctl->accessAction;
    p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_ONLY_READ;
  }
  else
  {
    
    if(p_ctl->dataInfo.pObjEntry->pEntryDesc[p_ctl->dataInfo.m_subindex].core_share_method.bit.ptr_remote==0)
    {
      switch(p_ctl->dataInfo.dataType)
      {
      case    DEFTYPE_INTEGER8:
        {
          if((p_ctl->dataInfo.data_whole.all<CHAR_MIN)||(p_ctl->dataInfo.data_whole.all>CHAR_MAX))
          {
            p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_DEPTH_STS_ERROR;
          }
          else
          {
            uint8_t u8Tmp=p_ctl->dataInfo.data_whole.all;
            if(p_ctl->dataInfo.curSymbol==PANEL_SYMBOL_MINUS)
            {
              u8Tmp*=-1;
            }
            p_ctl->accessActionOld=p_ctl->accessAction;
            
            if(p_ctl->dataInfo.pVarPtr!=NULL)
            {
              memcpy((uint8_t *)p_ctl->dataInfo.pVarPtr,(uint8_t *)&u8Tmp,1);
            }
            
            
            p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_WRITE_DONE;
          }
          break;
        }
      case    DEFTYPE_UNSIGNED8:
        {
          if((p_ctl->dataInfo.data_whole.all<0)||(p_ctl->dataInfo.data_whole.all>UCHAR_MAX))
          {
            p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_DEPTH_STS_ERROR;
          }
          else
          {
            int8_t i8Tmp=p_ctl->dataInfo.data_whole.all;
            if(p_ctl->dataInfo.curSymbol==PANEL_SYMBOL_MINUS)
            {
              i8Tmp*=-1;
            }
            p_ctl->accessActionOld=p_ctl->accessAction;
            
            if(p_ctl->dataInfo.pVarPtr!=NULL)
            {
              memcpy((uint8_t *)p_ctl->dataInfo.pVarPtr,(uint8_t *)&p_ctl->dataInfo.data_whole,1);
            }
            
            p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_WRITE_DONE;
          }
          break;
        }
      case    DEFTYPE_INTEGER16:
        {
          if((p_ctl->dataInfo.data_whole.all<SHRT_MIN)||(p_ctl->dataInfo.data_whole.all>SHRT_MAX))
          {
            p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_DEPTH_STS_ERROR;
          }
          else
          {
            int16_t i16Tmp=p_ctl->dataInfo.data_whole.all;
            if(p_ctl->dataInfo.curSymbol==PANEL_SYMBOL_MINUS)
            {
              i16Tmp*=-1;
            }
            p_ctl->accessActionOld=p_ctl->accessAction;
            
            if(p_ctl->dataInfo.pVarPtr!=NULL)
            {
              memcpy((uint8_t *)p_ctl->dataInfo.pVarPtr,(uint8_t *)&i16Tmp,2);
            }
            
            p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_WRITE_DONE;
          }
          break;
        }
      case    DEFTYPE_UNSIGNED16:
        {
          if((p_ctl->dataInfo.data_whole.all<0)||(p_ctl->dataInfo.data_whole.all>USHRT_MAX))
          {
            p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_DEPTH_STS_ERROR;
          }
          else
          {
            uint16_t u16Tmp=p_ctl->dataInfo.data_whole.all;
            if(p_ctl->dataInfo.curSymbol==PANEL_SYMBOL_MINUS)
            {
              u16Tmp*=-1;
            }
            p_ctl->accessActionOld=p_ctl->accessAction;
            if(p_ctl->dataInfo.pVarPtr!=NULL)
            {
              memcpy((uint8_t *)p_ctl->dataInfo.pVarPtr,(uint8_t *)&u16Tmp,2);
            }
            
            p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_WRITE_DONE;
          }
          break;
        }
      case   DEFTYPE_INTEGER32:
        {
          if((p_ctl->dataInfo.data_whole.all<INT_MIN)||(p_ctl->dataInfo.data_whole.all>INT_MAX))
          {
            p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_DEPTH_STS_ERROR;
          }
          else
          {
            int32_t i32Tmp=p_ctl->dataInfo.data_whole.all;
            if(p_ctl->dataInfo.curSymbol==PANEL_SYMBOL_MINUS)
            {
              i32Tmp*=-1;
            }
            p_ctl->accessActionOld=p_ctl->accessAction;
             if(p_ctl->dataInfo.pVarPtr!=NULL)
            {
              memcpy((uint8_t *)p_ctl->dataInfo.pVarPtr,(uint8_t *)&i32Tmp,4);
            }
            
            p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_WRITE_DONE;
          }
          break;
        }
      case   DEFTYPE_UNSIGNED32:
        {
          if((p_ctl->dataInfo.data_whole.all<0)||(p_ctl->dataInfo.data_whole.all>ULONG_MAX))
          {
            p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_DEPTH_STS_ERROR;
          }
          else
          {
            uint32_t u32Tmp=p_ctl->dataInfo.data_whole.all;
            if(p_ctl->dataInfo.curSymbol==PANEL_SYMBOL_MINUS)
            {
              u32Tmp*=-1;
            }
            p_ctl->accessActionOld=p_ctl->accessAction;
            
            if(p_ctl->dataInfo.pVarPtr!=NULL)
            {
              memcpy((uint8_t *)p_ctl->dataInfo.pVarPtr,(uint8_t *)&u32Tmp,4);
            }
            
            p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_WRITE_DONE;
          }
          break;
        }
      default:
        {
          
          break;
        }
      }
    }
    else
    {
      
      if(p_ctl->dataInfo.pObjEntry->AdWrite!=NULL)
      {
        if(p_ctl->dataInfo.pObjEntry->AdWrite(p_ctl->dataInfo.m_index,p_ctl->dataInfo.m_subindex,0,0,(uint8_t *)&p_ctl->dataInfo.data_whole.all,(void *)p_ctl->dataInfo.pObjEntry))
        {
          return INTER_CORE_COMM_ERR_WRITE;
        }
        else
        {
          p_ctl->accessActionOld=p_ctl->accessAction;
          p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_WRITE_DONE;
        }
      }
      else
      {
        return ECAT_OBJ_WRITE_FUNC_ERR_NULL; 
      }
    }
    
    ecatWriteObjTrans(p_ctl->dataInfo.m_index,p_ctl->dataInfo.m_subindex,0);
  }
  
  return DRIVER_SUCCESS;
}

static void mainFuncArea(min_hmi_ctl_t *p_ctl)
{
        //页面深度状态机
        switch (p_ctl->btn_event)
	{
	case PANEL_BTN_EVENT_ACCESS:
	{
                switch(p_ctl->accessAction)
                {
                  case PANEL_BTN_ACCESS_DATA_DEPTH_0:
                  {
                    p_ctl->selCount = 0;
                    p_ctl->selCurBit=PANEL_LED_BLINK_BIT0;//每进入一个新的层次都得复位一下，因为这个之前操作遗留有可能
                    
                    p_ctl->dataIdSelOp=PANEL_BTN_OP_SINGLE;
                    p_ctl->accessAction=PANEL_BTN_ACCESS_DEPTH_ID;
                    break;
                  }
                case PANEL_BTN_ACCESS_DEPTH_ID:
                  {
                    int16_t dataSts;
                    p_ctl->operateSts = PANEL_OPERATION_MAIN_FUNC;//确认了，进去主功能区
                    //这里读取数据信息
                    //这里包含ecat东西
                    p_ctl->dataInfo.data_field.all=0;
                    p_ctl->dataInfo.data_whole.all=0;
                            
                    dataSts=read1OrderDataInfo(p_ctl);
                    if(dataSts)
                    {
                      p_ctl->accessAction =PANEL_BTN_ACCESS_DATA_DEPTH_STS_ERROR;
                    }
                    else
                    {
                      p_ctl->curPage=0;
                      p_ctl->selCount = 0;
                      p_ctl->selCurBit=PANEL_LED_BLINK_BIT0;
                      p_ctl->dataIdSelOp=PANEL_BTN_OP_SINGLE;
                      if(p_ctl->dataInfo.dataType!=0)
                      {
                        switch(p_ctl->cur_para_area)
                        {
                          case PANEL_PARA_AREA_MAINFUNC:
                          {
                            p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_DEPTH_1;
                            break;
                          }
                        case PANEL_PARA_AREA_MONITORING:
                          {
                            p_ctl->dataInfo.ObjAccess&=ACCESS_READ;
                            p_ctl->accessAction=PANEL_BTN_MONITORING_DATA;
                            break;
                          }
                          default:
                          {
                            p_ctl->accessAction =PANEL_BTN_ACCESS_DATA_DEPTH_STS_ERROR;
                            break;
                          }
                        }
                      }
                      else
                      {
                        p_ctl->accessAction = PANEL_BTN_ACCESS_DATA_DEPTH_2;//这里还得改一下才行，有好几级数据深度的。
                        p_ctl->accessActionOld=p_ctl->accessAction;
                      }
                    }
                    
                    break;
                  }
                case PANEL_BTN_ACCESS_DATA_DEPTH_1_1:
                case PANEL_BTN_ACCESS_DATA_DEPTH_1:
                  {
                    int16_t dataSts;
                    //这里做数据大小的判断，是否可以写入，写入就返回成功，不行就返回
                    dataSts=dataWriteCheck(p_ctl);
                    if(dataSts)
                    {
                      p_ctl->accessAction =PANEL_BTN_ACCESS_DATA_DEPTH_STS_ERROR;//这里改了下
                    }
                    break;
                  }
                case PANEL_BTN_ACCESS_DATA_DEPTH_2:
                  {
                    int16_t dataSts;
                    p_ctl->operateSts = PANEL_OPERATION_MAIN_SEC_FUNC;//确认了，进去主功能区
                    //这里读取数据信息
                    //这里包含ecat东西
                    p_ctl->dataInfo.data_field.all=0;
                    p_ctl->dataInfo.data_whole.all=0;
                    
                    dataSts=read2OrderDataInfo(p_ctl);
                    if(dataSts)
                    {
                      p_ctl->accessAction =PANEL_BTN_ACCESS_DATA_DEPTH_STS_ERROR;
                    }
                    else
                    {
                      p_ctl->curPage=0;
                      p_ctl->selCount = 0;
                      p_ctl->selCurBit=PANEL_LED_BLINK_BIT0;
                      p_ctl->dataIdSelOp=PANEL_BTN_OP_SINGLE;
                      
                      switch(p_ctl->cur_para_area)
                        {
                          case PANEL_PARA_AREA_MAINFUNC:
                          {
                            p_ctl->accessAction=PANEL_BTN_ACCESS_DATA_DEPTH_1_1;
                            break;
                          }
                        case PANEL_PARA_AREA_MONITORING:
                          {
                            p_ctl->dataInfo.ObjAccess&=ACCESS_READ;
                            p_ctl->accessAction=PANEL_BTN_MONITORING_DATA;
                            break;
                          }
                        default:
                          {
                            p_ctl->accessAction =PANEL_BTN_ACCESS_DATA_DEPTH_STS_ERROR;
                            break;
                          }
                        }
                    }
                    break;
                  }
                }
                
		p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
		
		break;
	}
        case PANEL_BTN_EVENT_BTNCOMB_CHANGE:
        {
          
          if(p_ctl->dataIdSelOp==PANEL_BTN_OP_SINGLE)
          {
            if(p_ctl->accessAction==PANEL_BTN_ACCESS_DEPTH_ID)
            {
              mainFuncIDNop(p_ctl);
            }
            else if((p_ctl->accessAction==PANEL_BTN_ACCESS_DATA_DEPTH_1)||(p_ctl->accessAction==PANEL_BTN_ACCESS_DATA_DEPTH_1_1))
            {
              mainFuncDataNop(p_ctl);
            }
            else if(p_ctl->accessAction==PANEL_BTN_ACCESS_DATA_DEPTH_2)
            {
              subIndexFuncIDNop(p_ctl);
            }
            p_ctl->selValid=0;
            p_ctl->dataIdSelOp=PANEL_BTN_OP_MULTI;
            
          }
          else
          {
            if(p_ctl->accessAction==PANEL_BTN_ACCESS_DEPTH_ID)
            {
              mainFuncIDPop(p_ctl);
            }
            else if((p_ctl->accessAction==PANEL_BTN_ACCESS_DATA_DEPTH_1)||(p_ctl->accessAction==PANEL_BTN_ACCESS_DATA_DEPTH_1_1))
            {
              mainFuncDataPop(p_ctl);
            }
            else if(p_ctl->accessAction==PANEL_BTN_ACCESS_DATA_DEPTH_2)
            {
              subIndexFuncIDPop(p_ctl);
            }
            p_ctl->selValid=1;
            p_ctl->dataIdSelOp=PANEL_BTN_OP_SINGLE;
          }
          
          p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
          break;
        }
	default:
		break;
	}
        
	switch (p_ctl->accessAction)
	{
          case PANEL_BTN_ACCESS_DATA_DEPTH_0://在确认选择哪种模式阶段
          {
            switch(p_ctl->cur_para_area)
            {
              case PANEL_PARA_AREA_MAINFUNC:
              {
                      p_ctl->displayCmd[PANEL_LED_CMD_A]= PANEL_PARA_DISPLAY_CMD_CUR_MODE_MAINFUNC;
                      p_ctl->displayCmd[PANEL_LED_CMD_E]=0;
                      break;
              }
              case PANEL_PARA_AREA_MONITORING:
              {
                     p_ctl->displayCmd[PANEL_LED_CMD_A]= PANEL_PARA_DISPLAY_CMD_CUR_MODE_MONITORING;
                     p_ctl->displayCmd[PANEL_LED_CMD_E]=0;
                     break;
              }
            }
            break;
          }
          case PANEL_BTN_ACCESS_DEPTH_ID:
          {
            if(p_ctl->dataIdSelOp==PANEL_BTN_OP_SINGLE)
            {
              p_ctl->selValid=1;
            }
            
            if(p_ctl->dataIdSelOp==PANEL_BTN_OP_MULTI)
            {
              dataIdModify(p_ctl, (int32_t *)&p_ctl->main_para_id.all, PANEL_PARA_AREA_MONITORING_ID_SUM);
              p_ctl->displayCmd[PANEL_LED_CMD_E]=0;
              p_ctl->displayCmd[PANEL_LED_CMD_A]=PANEL_PARA_DISPLAY_CMD_MAINFUNC_DATA_ID;
            }
            else
            {
              dataIdModify(p_ctl, (int32_t *)&p_ctl->main_para_id_buf.bit.array[p_ctl->selCount], 0xF);
              p_ctl->displayCmd[PANEL_LED_CMD_E] = p_ctl->selCurBit;
              p_ctl->displayCmd[PANEL_LED_CMD_A]=PANEL_PARA_DISPLAY_CMD_MAINFUNC_DATA_ID_SINGLE;
            }
            break;
          }
          case PANEL_BTN_ACCESS_DATA_DEPTH_1_1:
          case PANEL_BTN_ACCESS_DATA_DEPTH_1://这里处理要显示数据用的。
          {
            
            if((p_ctl->dataInfo.ObjAccess&ACCESS_WRITE)!=0)
            {
              if(p_ctl->dataIdSelOp==PANEL_BTN_OP_SINGLE)
              {
                p_ctl->selValid=1;
              }
            
              if(p_ctl->dataIdSelOp==PANEL_BTN_OP_MULTI)
              {
                p_ctl->displayCmd[PANEL_LED_CMD_E]=0;
                dataWholeModify(p_ctl);
              }
              else
              {
                p_ctl->displayCmd[PANEL_LED_CMD_E] = p_ctl->selCurBit;
                dataFieldModify(p_ctl,PANEL_LED_MAX_VALUE);
              }
            }
            else
            {
              p_ctl->dataIdSelOp=PANEL_BTN_OP_SINGLE;
              p_ctl->selValid=1;
              
              if(p_ctl->btn_event==PANEL_BTN_EVENT_SEL)
              {
                dataFieldModify(p_ctl,PANEL_LED_MAX_VALUE);
              }
              
              p_ctl->displayCmd[PANEL_LED_CMD_E] = p_ctl->selCurBit;
            }
            
            p_ctl->displayCmd[PANEL_LED_CMD_A]= PANEL_PARA_DISPLAY_CMD_DATA_DEPTH_1;
            break;
          }
          case PANEL_BTN_ACCESS_DATA_DEPTH_2:
          {
            if(p_ctl->dataIdSelOp==PANEL_BTN_OP_SINGLE)
            {
              p_ctl->selValid=1;
            }
            
            if(p_ctl->dataIdSelOp==PANEL_BTN_OP_MULTI)
            {
              dataIdModify(p_ctl, (int32_t *)&p_ctl->subindex_para_id.all, PANEL_PARA_AREA_SON_ID_SUM);
              p_ctl->displayCmd[PANEL_LED_CMD_E]=0;
              p_ctl->displayCmd[PANEL_LED_CMD_A]=PANEL_PARA_DISPLAY_CMD_MAINFUNC_DATA_SUB_ID;
            }
            else
            {
              dataIdModify(p_ctl, (int32_t *)&p_ctl->subindex_para_id_buf.bit.array[p_ctl->selCount], 0xF);
              p_ctl->displayCmd[PANEL_LED_CMD_E] = p_ctl->selCurBit;
              p_ctl->displayCmd[PANEL_LED_CMD_A]=PANEL_PARA_DISPLAY_CMD_MAINFUNC_DATA_SUB_ID_SINGLE;
            }
            break;
          }
          case PANEL_BTN_ACCESS_DATA_DEPTH_STS_ERROR:
          {
            p_ctl->displayCmd[PANEL_LED_CMD_E]=0;
            p_ctl->displayCmd[PANEL_LED_CMD_A]= PANEL_PARA_DISPLAY_CMD_ERR;
            break;
          }
          case PANEL_BTN_ACCESS_DATA_ONLY_READ:
          {
            p_ctl->displayCmd[PANEL_LED_CMD_E]=0;
            p_ctl->displayCmd[PANEL_LED_CMD_A]= PANEL_PARA_DISPLAY_CMD_READ;
            break;
          }
        case PANEL_BTN_ACCESS_DATA_WRITE_DONE:
          {
            p_ctl->displayCmd[PANEL_LED_CMD_E]=0;
            p_ctl->displayCmd[PANEL_LED_CMD_A]= PANEL_PARA_DISPLAY_CMD_WRITE_DONE;
            break;
          }
        case PANEL_BTN_MONITORING_DATA:
          {
            if(p_ctl->dataIdSelOp==PANEL_BTN_OP_SINGLE)
            {
              p_ctl->selValid=1;
              p_ctl->displayCmd[PANEL_LED_CMD_E] = p_ctl->selCurBit;
            }
            else
            {
              p_ctl->displayCmd[PANEL_LED_CMD_E]=0;
            }
            
            if(p_ctl->btn_event==PANEL_BTN_EVENT_SEL)
            {
              dataFieldModify(p_ctl,PANEL_LED_MAX_VALUE);
            }
            
            hmiRefeshData(p_ctl);
            ecatReadObjTrans(p_ctl->dataInfo.m_index,p_ctl->dataInfo.m_subindex,0);
            
            p_ctl->displayCmd[PANEL_LED_CMD_A]= PANEL_PARA_DISPLAY_CMD_DATA_DEPTH_1;
            break;
          }
          default://显示需要监控ID用的,这里就是第一层
          {

            break;
          }
	}
}

void btnEventConsumer(min_hmi_ctl_t *p_ctl)
{
	switch (p_ctl->btn_event)
	{
	case PANEL_BTN_EVENT_MODE:
	{
		if (p_ctl->accessAction!=PANEL_BTN_ACCESS_DATA_DEPTH_0)//如果有读写操作，就停止下来，但是这时还不进行切换，后面目前操作的都停止下来，显示需要停止下来切到一个上次的页面才行，如果还需要切模式得再按一下
		{
			hmiQuitOp(p_ctl);
		}
		else
		{
			p_ctl->cur_para_area++;//
			if (p_ctl->cur_para_area >= PANEL_PARA_AREA_SUM)
				p_ctl->cur_para_area = 0;

			p_ctl->accessAction = PANEL_BTN_ACCESS_DATA_DEPTH_0;
                        p_ctl->operateSts = PANEL_OPERATION_NONE;
		}
		
		p_ctl->btn_event = PANEL_BTN_EVENT_NONE;
		break;
	}
	}

        
        switch (p_ctl->cur_para_area)
	{
	case PANEL_PARA_AREA_SERVO_STS:
	{
		servoStsArea(p_ctl);
		break;
	}
	case PANEL_PARA_AREA_MAINFUNC:
	{
		mainFuncArea(p_ctl);
		break;
	}
        case PANEL_PARA_AREA_MONITORING:
        {
                mainFuncArea(p_ctl);
          break;
        }
	default:
		break;
	}
        
}


void hmi_process(min_hmi_ctl_t *p_ctl)
{
  btnEventProvide(p_ctl);
  
  p_ctl->timer_distributor=p_ctl->btn_ctl.timer_flag;
  
  //2ms
  if(p_ctl->timer_distributor&0x0001)
  {
    if(p_ctl->timer_flag_2ms_action==0)
      p_ctl->timer_flag_2ms=1;
  }
  else
  {
    p_ctl->timer_flag_2ms_action=0;
  }
  
  if(p_ctl->timer_flag_2ms==1)
  {
    p_ctl->timer_flag_2ms_action=1;
    p_ctl->timer_flag_2ms=0;
#if (HMI_BTN_OBSERVE_OPEN==1)
    ;
#endif
    btnEventConsumer(p_ctl);
  }
  
  //100ms处理
  if(p_ctl->timer_distributor&0x0002)
  {
    if(p_ctl->timer_flag_100m_action==0)
      p_ctl->timer_flag_100ms=1;
  }
  else
  {
    p_ctl->timer_flag_100m_action=0;
  }
  
  if(p_ctl->timer_flag_100ms==1)
  {
    p_ctl->timer_flag_100m_action=1;
    p_ctl->timer_flag_100ms=0;
    
    panelLedDisplay(p_ctl);
    p_ctl->p_min_hmi_api->hmi_display(p_ctl->ledSegment8);
  }
  
}

void decToSeg(min_hmi_ctl_t *p_ctl,int32_t dec)//转换函数（十进制数据转换为显示数据）  注释于：20170818 Sakura飘
{
	for (uint16_t i = 0; i < PANEL_LED_DIVIDE_DATA_SUM; i++)
	{
		p_ctl->dataDivide[i] = LedEncoder_num[dec % 10];
		dec = dec / 10;
	}
}

//这里面本身1s显示
void panelLedDisplay(min_hmi_ctl_t *p_ctl)
{
	switch (p_ctl->displayCmd[PANEL_LED_CMD_A])//显示功能区
	{
        case PANEL_PARA_DISPLAY_CMD_CUR_MODE_STS:
          {
            //按刚哥LED显示
            p_ctl->ledSegment8[PANEL_LED_LOGIC_A] = LedEncoder[PANEL_LED_S];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_B] = LedEncoder[PANEL_LED_0];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_C] = LedEncoder[PANEL_LED_0];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_D] = LedEncoder[PANEL_LED_0];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_E] = pGS_SHMDATA->region[0].rd_region.led1_data;
            break;
          }
        case PANEL_PARA_DISPLAY_CMD_CUR_MODE_MONITORING:
          {
            p_ctl->ledSegment8[PANEL_LED_LOGIC_A] = LedEncoder[PANEL_LED_M];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_B] = LedEncoder[PANEL_LED_0];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_C] = LedEncoder[PANEL_LED_0];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_D] = LedEncoder[PANEL_LED_0];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_E] = LedEncoder[PANEL_LED_0];
            break;
          }
        case PANEL_PARA_DISPLAY_CMD_CUR_MODE_MAINFUNC:
          {
            p_ctl->ledSegment8[PANEL_LED_LOGIC_A] = LedEncoder[PANEL_LED_A];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_B] = LedEncoder[PANEL_LED_0];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_C] = LedEncoder[PANEL_LED_0];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_D] = LedEncoder[PANEL_LED_0];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_E] = LedEncoder[PANEL_LED_0];
            break;
          }
        case PANEL_PARA_DISPLAY_CMD_MAINFUNC_DATA_ID:
          {
            p_ctl->ledSegment8[PANEL_LED_LOGIC_A] = LedEncoder[PANEL_LED_H];
            dec_to_hex(p_ctl->main_para_id.all,PANEL_LED_COUNT,p_ctl->dataDivide);
            
//            decToSeg(p_ctl, p_ctl->main_para_id.all);
            p_ctl->ledSegment8[PANEL_LED_LOGIC_B] = LedEncoder[p_ctl->dataDivide[3]];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_C] = LedEncoder[p_ctl->dataDivide[2]];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_D] = LedEncoder[p_ctl->dataDivide[1]];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_E] = LedEncoder[p_ctl->dataDivide[0]];
            break;
          }
        case PANEL_PARA_DISPLAY_CMD_MAINFUNC_DATA_SUB_ID:
          {
            p_ctl->ledSegment8[PANEL_LED_LOGIC_A] = LedEncoder[PANEL_LED_H];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_B] = LedEncoder[PANEL_LED_MIDLINE];
            
            dec_to_hex(p_ctl->subindex_para_id.all,PANEL_LED_COUNT,p_ctl->dataDivide);
            
            p_ctl->ledSegment8[PANEL_LED_LOGIC_C] = LedEncoder[p_ctl->dataDivide[2]];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_D] = LedEncoder[p_ctl->dataDivide[1]];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_E] = LedEncoder[p_ctl->dataDivide[0]];
            
            break;
          }
        case PANEL_PARA_DISPLAY_CMD_MAINFUNC_DATA_ID_SINGLE:
          {
            p_ctl->ledSegment8[PANEL_LED_LOGIC_A] = LedEncoder[PANEL_LED_H];
            
            p_ctl->ledSegment8[PANEL_LED_LOGIC_B] = LedEncoder[p_ctl->main_para_id_buf.bit.array[3]];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_C] = LedEncoder[p_ctl->main_para_id_buf.bit.array[2]];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_D] = LedEncoder[p_ctl->main_para_id_buf.bit.array[1]];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_E] = LedEncoder[p_ctl->main_para_id_buf.bit.array[0]];
            break;
          }
        case PANEL_PARA_DISPLAY_CMD_MAINFUNC_DATA_SUB_ID_SINGLE:
          {
            p_ctl->ledSegment8[PANEL_LED_LOGIC_A] = LedEncoder[PANEL_LED_H];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_B] = LedEncoder[PANEL_LED_MIDLINE];
            
            p_ctl->ledSegment8[PANEL_LED_LOGIC_C] = LedEncoder[p_ctl->subindex_para_id_buf.bit.array[2]];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_D] = LedEncoder[p_ctl->subindex_para_id_buf.bit.array[1]];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_E] = LedEncoder[p_ctl->subindex_para_id_buf.bit.array[0]];
            break;
          }
        case PANEL_PARA_DISPLAY_CMD_ERR:
          {
            p_ctl->ledSegment8[PANEL_LED_LOGIC_A] = LedEncoder[PANEL_LED_E];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_B] = LedEncoder[PANEL_LED_R];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_C] = LedEncoder[PANEL_LED_R];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_D] = LedEncoder[PANEL_LED_O];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_E] = LedEncoder[PANEL_LED_R];
            break;
          }
        case PANEL_PARA_DISPLAY_CMD_READ:
          {
            p_ctl->ledSegment8[PANEL_LED_LOGIC_A] = LedEncoder[PANEL_LED_MIDLINE];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_B] = LedEncoder[PANEL_LED_R];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_C] = LedEncoder[PANEL_LED_E];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_D] = LedEncoder[PANEL_LED_A];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_E] = LedEncoder[PANEL_LED_D];
            break;
          }
        case PANEL_PARA_DISPLAY_CMD_WRITE_DONE:
          {
            p_ctl->ledSegment8[PANEL_LED_LOGIC_A] = LedEncoder[PANEL_LED_MIDLINE];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_B] = LedEncoder[PANEL_LED_D];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_C] = LedEncoder[PANEL_LED_O];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_D] = LedEncoder[PANEL_LED_N];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_E] = LedEncoder[PANEL_LED_E];
            break;
          }
        case PANEL_PARA_DISPLAY_CMD_DATA_DEPTH_1:
          {
            p_ctl->ledSegment8[PANEL_LED_LOGIC_A] = LedEncoder[PANEL_LED_LLINE+p_ctl->curPage];
            
            uint8_t pageAdr;
            pageAdr=p_ctl->curPage<<2;
            
            p_ctl->ledSegment8[PANEL_LED_LOGIC_B] = LedEncoder[p_ctl->dataInfo.data_field.field[3+pageAdr]];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_C] = LedEncoder[p_ctl->dataInfo.data_field.field[2+pageAdr]];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_D] = LedEncoder[p_ctl->dataInfo.data_field.field[1+pageAdr]];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_E] = LedEncoder[p_ctl->dataInfo.data_field.field[0+pageAdr]];
            
            if((p_ctl->dataInfo.curSymbolBit>>2)==p_ctl->curPage)//符号位在当前页的时候
            {
              if(p_ctl->dataInfo.curSymbol==PANEL_SYMBOL_MINUS)
              {
                p_ctl->ledSegment8[PANEL_LED_LOGIC_E-p_ctl->dataInfo.curSymbolBit%PANEL_LED_CURSYMBOL] = LedEncoder[PANEL_LED_MIDLINE];
              }
              else
              {
                p_ctl->ledSegment8[PANEL_LED_LOGIC_E-p_ctl->dataInfo.curSymbolBit%PANEL_LED_CURSYMBOL] = LedEncoder[PANEL_LED_POSITIVE];
              }
            }
            break;
          }
        default:
          {
            p_ctl->ledSegment8[PANEL_LED_LOGIC_A] = LedEncoder[PANEL_LED_0];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_B] = LedEncoder[PANEL_LED_0];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_C] = LedEncoder[PANEL_LED_0];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_D] = LedEncoder[PANEL_LED_0];
            p_ctl->ledSegment8[PANEL_LED_LOGIC_E] = LedEncoder[PANEL_LED_0];
            break;
          }
	}
        
        //闪烁位选择 1s
        p_ctl->blink_count++;
        
        if(p_ctl->blink_count>PANEL_LED_BLINK_TIMER)
        {
          p_ctl->blink_count=0;
          p_ctl->blink_flag=(p_ctl->blink_flag==1?0:1);
        }
        
        if(p_ctl->blink_flag==1)
        {
//        if(p_ctl->timer_distributor&0x0004)
//        {
            switch (p_ctl->displayCmd[PANEL_LED_CMD_E])
            {
            case PANEL_LED_BLINK_BIT0:
            {
                    p_ctl->ledSegment8[PANEL_LED_LOGIC_E] = LedEncoder[PANEL_LED_BLANK];
                    break;
            }
            case PANEL_LED_BLINK_BIT1:
            {
                    p_ctl->ledSegment8[PANEL_LED_LOGIC_D] = LedEncoder[PANEL_LED_BLANK];
                    break;
            }
            case PANEL_LED_BLINK_BIT2:
            {
                    p_ctl->ledSegment8[PANEL_LED_LOGIC_C] = LedEncoder[PANEL_LED_BLANK];
                    break;
            }
            case PANEL_LED_BLINK_BIT3:
            {
                    p_ctl->ledSegment8[PANEL_LED_LOGIC_B] = LedEncoder[PANEL_LED_BLANK];
                    break;
            }
            case PANEL_LED_BLINK_BIT4:
            {
                    p_ctl->ledSegment8[PANEL_LED_LOGIC_A] = LedEncoder[PANEL_LED_BLANK];
                    break;
            }
            }
		
	}
}

void *panel_led_handler(void *arg)
{
    /* TODO: add your own code here */
    
    
    min_hmi_ctl_t *hmi_ctl=((hmi_instance_t *)arg)->m_hmi_ctl;
    
    uint16_t time_dispatch_val[2]={(2/hmi_ctl->p_min_hmi_cfg->time_clk_cnt),100/hmi_ctl->p_min_hmi_cfg->time_clk_cnt};//2ms 100ms
    
//    data = 240;
//    inter_master_write_two_bytes_fram(&ginter_master, 0x4f00,0x01, data,0);
//    data = 0;
    
    //while(1)
    {
        hmi_ctl->time_cnt[0]+=1;
        hmi_ctl->time_cnt[1]+=1;
        
        if(hmi_ctl->time_cnt[0]>=time_dispatch_val[0])
        {
           hmi_ctl->btn_ctl.timer_flag|=0x0001;
           hmi_ctl->time_cnt[0]=0;
        }
        else
        {
          hmi_ctl->btn_ctl.timer_flag&=(~0x0001);
        }
        
        if(hmi_ctl->time_cnt[1]>=time_dispatch_val[1])
        {
           hmi_ctl->btn_ctl.timer_flag|=0x0002;
           hmi_ctl->time_cnt[1]=0;
        }
        else
        {
          hmi_ctl->btn_ctl.timer_flag&=(~0x0002);
        }
        
        if((hmi_ctl->btn_ctl.timer_flag&0x0001)!=0)//2ms
        {
          hmi_ctl->btn_ctl.btn_api.pbtnCheckOut(&hmi_ctl->btn_ctl);
          //btnEventConsumer(hmi_ctl);
        }
        
        if((hmi_ctl->btn_ctl.timer_flag&0x0002)!=0)//100ms
        {
          
          btnEventProvide(hmi_ctl);
          btnEventConsumer(hmi_ctl);
          panelLedDisplay(hmi_ctl);
          
          hmi_ctl->p_min_hmi_api->hmi_display(hmi_ctl->ledSegment8);
        }
        
        
        //inter_master_read_bytes_fram(&ginter_master, 0x4f00,0x01, (uint32_t *)&data,0);
        
        //2ms
        // vTaskDelay(2/portTICK_PERIOD_MS);
        //_pthread_sleepms(2);
        
    }
    
//    vTaskDelete(NULL);
}
