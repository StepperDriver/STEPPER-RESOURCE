#include "gs_enc.h"
#include "gs_drv_registry.h"
#include "gs_device_manager.h"
#include  "shm_io.h"
#include "gs_param_store.h"
#include "gs_device_port.h"
#include "gs_press_easy_craft.h"

#include  "PrmMacroDef.h"
#include "spiFramOpt.h"
#include "SeqCtlKernel.h"

#include "HalHardResRZT2M.h"
#include "SevObjMang.h"

gs_device_t g_devices={.axis_enc[0]={
  .fieldbus_map1=&g_devices.axis_enc[0].dev_enc[0].handle,
  .fieldbus_map2=&g_devices.axis_enc[0].dev_enc[1].handle,
},

};

gs_device_t * gs_device_root(void)
{
  return &g_devices;
}

static void setup_enc_out(int16_t axis_num,int16_t enc_num,gs_enc_cfg_t *enc_cfg)
{
  uint16_t u16_a,u16_b,u16_c,u16_d, max_vel,interploateTim,cmd_input_rate;
  uint32_t u32,pulseOut_den,pulseOut_num,pulseIn_den,pulseIn_num,m_enc_res,acc_res;
  uint64_t in_encrev,vfb_gear;
  
  SclFramInit_Read16(axis_num, SEV_OBJ_POS_SEQ_PRM_PCMD_IP_TIM, &interploateTim);
  SclFramInit_Read16(axis_num, SEV_OBJ_CUR_MOT_NOS_1, &max_vel);//直线电机的r/min就是最大转速除以极距乘以60就是了。
  SclFramInit_Read16(axis_num, SEV_OBJ_POS_MKR_PRM_MASK_FLAG, &cmd_input_rate);	//这个是电流分辨率的PRM_ENC_CFG_EXT_PULSE_SHIFT_NUM
  SclFramInit_Read32(axis_num, SEV_OBJ_POS_MKR_PRM_ROT_RES, &acc_res);//2158
  
  if(cmd_input_rate & 0x01)
  {
      enc_cfg->high_resolution=1;
      enc_cfg->pulse_shift = 1<<24;
  }
  else
  {
      enc_cfg->high_resolution=0;
      enc_cfg->pulse_shift = 1<<16;
  }
  
  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_PULSE_SHIFT_NUM, &u16_a);		
  if(u16_a & 0x01)
  {
      enc_cfg->fieldbus_pulse_shift=1<<24;
      enc_cfg->fieldbus_high_resolution=1;
  }
  else
  {
     enc_cfg->fieldbus_pulse_shift=1<<16;
     enc_cfg->fieldbus_high_resolution=0;
  }

  
  //AB脉冲输出分辨率主编配置及第二路编码器
  u32=(enc_num==0 ?PRM_PULSE_SCALING_DENOMINATOR_LOW:PRM_PULSE_SCALING_DENOMINATOR_LOW_SEC);
  SclFramInit_Read16(axis_num, u32, &u16_a);
  u32=(enc_num==0 ?PRM_PULSE_SCALING_DENOMINATOR_HIGH:PRM_PULSE_SCALING_DENOMINATOR_HIGH_SEC);
  SclFramInit_Read16(axis_num, u32, &u16_b);
  u32=u16_b;
  u32=((u32<<16)|(uint32_t)u16_a);
  pulseOut_den=u32;
  
  u32=(enc_num==0 ?PRM_PULSE_SCALING_NUMERATOR_LOW:PRM_PULSE_SCALING_NUMERATOR_LOW_SEC);
  SclFramInit_Read16(axis_num, u32, &u16_a);
  u32=(enc_num==0 ?PRM_PULSE_SCALING_NUMERATOR_HIGH:PRM_PULSE_SCALING_NUMERATOR_HIGH_SEC);
  SclFramInit_Read16(axis_num, u32, &u16_b);
  u32=u16_b;
  u32=((u32<<16)|(uint32_t)u16_a);
  pulseOut_num=u32;
  //////////
 
  
   //AB脉冲输入分辨率主编配置及第二路编码器
  SclFramInit_Read32(axis_num, SEV_OBJ_POS_GEAR_PRM_C, &u32);
  pulseIn_num=u32;
  
  SclFramInit_Read32(axis_num, SEV_OBJ_POS_GEAR_PRM_D, &u32);
  pulseIn_den=u32;
  
  u16_a=(enc_num==0?SEV_OBJ_CUR_RSV_PRM_LINE_NUM_3:SEV_OBJ_CUR_RSV_PRM_LINE_NUM_SEC);
  SclFramInit_Read32(axis_num,u16_a,&u32);
  
  if(u32==0)
  {
    u32=0xFFFFFFFF;
  }
  
  m_enc_res=u32;
        
  //编码器输出分辨率计算
  uint64_t out_encrev=((uint64_t)m_enc_res)*(uint64_t)pulseOut_num;
  out_encrev=out_encrev/pulseOut_den;
  out_encrev=out_encrev>>4;
  
  enc_cfg->fbNorFactorNum=out_encrev;
  enc_cfg->fbNorFactorDen=m_enc_res;
  enc_cfg->fbNorFactorDenHalf=m_enc_res>>1;
  enc_cfg->fbNorFactorNumHalf=out_encrev>>1;
  
  
    
  
  //编码器输入分辨率计算
  in_encrev=enc_cfg->fieldbus_pulse_shift;
  in_encrev=in_encrev*(uint64_t)pulseIn_num;
  in_encrev=in_encrev/(uint64_t)interploateTim;
  in_encrev=in_encrev/(uint64_t)pulseIn_den;
  enc_cfg->in_rev=(int32_t)in_encrev;
  
  vfb_gear=(uint64_t)max_vel;
  vfb_gear=vfb_gear*(uint64_t)out_encrev;
  enc_cfg->v_fbNorFactor=(int32_t)(vfb_gear/60);
  
  
  vfb_gear=(uint64_t)max_vel;
  vfb_gear=vfb_gear*(uint64_t)in_encrev;
  enc_cfg->v_rfNorFactor=(int32_t)(vfb_gear/60);
  
  enc_cfg->mt_acc_feed_b=(int64_t)in_encrev*SERVO_OBJ_INNACC_REF;
  enc_cfg->mt_acc_feed_a=(int64_t)acc_res;
  
}

void gs_device_manager_init(gs_device_t *dev,void *ext_para)
{
  
  uint16_t	u16Val,cmd_src,app_src,sf_mb_ad_or,axis_num,uEncInfo,max_vel,cur_enc_out_channel,Imax_1,Irat_1,mot_type,polar_dist,cfg_22df;
  int16_t       bus_pos_out_path=0;
  uint32_t	u32Val;
  int32_t       abs_single_offset,abs_multi_offset,rot_res;
  u_home_ext_info home_ext={0};
  u_ecat_ext_info ecat_ext={0};
  
  gs_enc_cfg_t mcfg;
  memset(&mcfg,0,sizeof(mcfg));
   
  
  //ecat
  dev->m_ecat_ctl.net_bus_type=(*g_fpga_map.dev.pfpga_fieldbus_type);
  
  const gs_drv_registry_view_t *reg =
      gs_drv_get_registry(GS_DRV_CLASS_AXIS1_FIRST_ENCODER);

  if (reg->count > 0) {
      dev->axis_enc[0].dev_enc[0].drv = (const gs_enc_driver_t*)reg->items[0];//这里就是注册后的驱动
  }
  
  const gs_drv_registry_view_t *reg2 =
      gs_drv_get_registry(GS_DRV_CLASS_AXIS1_SECOND_ENCODER);

  if (reg2->count > 0) {
      dev->axis_enc[0].dev_enc[1].drv = (const gs_enc_driver_t*)reg2->items[0];//这里就是注册后的驱动
  }
  
  ///////////////////////////////////////////////////////////////////////////////////////////////////////axis
  for (axis_num = 0; axis_num < DEVICE_AXIS_NUM; axis_num++)
  {
    SERVO_OBJ *p_sev_obj=&(((SERVO_OBJ *)ext_para)[axis_num]);
    
    SclFramInit_Read16(axis_num, SEV_OBJ_CUR_MOT_NOS_1, &max_vel);
    SclFramInit_Read16(axis_num, PRM_STATION_MOTOR_TYPE, &mot_type);
    SclFramInit_Read16(axis_num, PRM_STATION_MOTOR_POLAR_DISTANCE, &polar_dist);
    //modbus
    SclFramInit_Read16(axis_num, PC_PRM_RESERVE_AS_STANDBY_ONE, &cfg_22df);
    
    SclFramInit_Read16(axis_num, SEV_OBJ_CUR_MOT_IRAT_1, &Irat_1);
    SclFramInit_Read16(axis_num, SEV_OBJ_CUR_MOT_IMAX_1, &Imax_1);
    SclFramInit_Read32(axis_num, SEV_OBJ_POS_MKR_PRM_ROT_RES, (Uint32 *)&rot_res);//2158
    
    gs_axis_cfg_t *paxis_cfg=&dev->axis_enc[axis_num].axis_cfg;
    gs_axis_ctl_t *paxis_ctl=&dev->axis_enc[axis_num].axis_ctl;
    gs_axis_api_t *paxis_api=&dev->axis_enc[axis_num].axis_api;
    AxisFpgaMap *fpga_map=gs_fpga_axis_map_get((int16_t)axis_num);

    gs_axis_cfg_init(paxis_cfg, (uint8_t)axis_num);
    memset(paxis_ctl, 0, sizeof(*paxis_ctl));
    gs_axis_api_init(paxis_api);
    
    
    
#if (GS_ENABLE_PRESS_CRAFT == 1)
    
    SclFramInit_Read16(axis_num, SEV_OBJ_POS_SEQ_PRM_CMD_SRC_SEL, &cmd_src);
    SclFramInit_Read16(axis_num, SEV_OBJ_EBAP_PRM_APP_SEL, &app_src);
    SclFramInit_Read16(axis_num, ETH_PRM_RESERVE_FOR_DEVP_12, &sf_mb_ad_or);//modbus的软件站号设置
    
    if((cmd_src==4)&&(app_src==1)&&(dev->m_ecat_ctl.net_bus_type==FIELDBUS_TYPE_ETHERCAT))
    {
      paxis_cfg->press.craft_type=((sf_mb_ad_or&0x0C00)>>10);
      paxis_api->press_craft_process = gs_press_craft_select_process(paxis_cfg->press.craft_type);
    }
#else
    paxis_api->press_craft_process = (gs_axis_press_craft_process_t)0;
#endif
    
    mcfg.n_axis=axis_num;
    
    
    SclFramInit_Read16(axis_num, PRM_ABS_ENC_CFG_HIGH, &u16Val);//测试2296
    cur_enc_out_channel=(u16Val&0x3000)>>12;
    if(cur_enc_out_channel==0)
    {
      
    }
    else
    {
      bus_pos_out_path=1;
      g_devices.axis_enc[axis_num].fieldbus_map1=&g_devices.axis_enc[axis_num].dev_enc[1].handle;
      g_devices.axis_enc[axis_num].fieldbus_map2=&g_devices.axis_enc[axis_num].dev_enc[0].handle;
    }
    
    /* Absolute encoder offsets must be part of cfg before the handle copies it. */
    SclFramInit_Read32(axis_num, SEV_OBJ_EBAP_APM_PRM_SIG_ABS_ENC_OFST, (Uint32 *)&abs_single_offset);
    SclFramInit_Read32(axis_num, SEV_OBJ_EBAP_APM_PRM_MUTI_ABS_ENC_OFST, (Uint32 *)&abs_multi_offset);
    mcfg.singleOffset = abs_single_offset;
    mcfg.multiOffset = (uint32_t)abs_multi_offset;
  
    /////////////////////////////////////////////////////////////////////////////////////////////////////enc
    for(int16_t n_enc=0;n_enc<DEVICE_ENC_NUM;n_enc++)
    {
      const gs_enc_driver_t *mdrv= dev->axis_enc[axis_num].dev_enc[n_enc].drv;
      mcfg.n_enc_chl=n_enc;
      
      if(bus_pos_out_path)
      {
        if(n_enc==0)
          mcfg.field_out_path=1;
        else
          mcfg.field_out_path=0;
      }
      else
      {
        if(n_enc==0)
          mcfg.field_out_path=0;
        else
          mcfg.field_out_path=1;
      }
      u32Val=(n_enc==0)?PRM_ENC_CFG_EXT_ENC_COMB_TYPE:PRM_ENC_CFG_EXT_ENC_COMB_TYPE_SEC;//21C2
      SclFramInit_Read16(axis_num, u32Val, &u16Val);//第一路编码器，还有辅编，先搞一路吧
      u32Val=(n_enc==0?PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH:PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH_SEC);//后面的单圈和多圈数据
      SclFramInit_Read16(axis_num, u32Val, &uEncInfo);
          
      if((u16Val==0u)||(u16Val==1u))//两大类，增量和绝对值，绝对值还得细分一下单圈和多圈才行2=SIN_COS_PLUS_ABS_COMB_TYPE 0=ABS_ONLY_COMB_TYPE AB_PLUS_ABS_COMB_TYPE=6
      {
        mcfg.enc_type=GS_ENC_TYPE_ABS;
      }
      else if(u16Val==2u)
      {
        mcfg.enc_type=GS_ENC_TYPE_SINCOS_ABS;
      }
      else if(u16Val==5u)
      {
        mcfg.enc_type=GS_ENC_TYPE_INC;
      }
      else
      {
        mcfg.enc_type=GS_ENC_TYPE_VIRTUAL_ABS;
      }
      
      switch(mcfg.enc_type)
      {
      case GS_ENC_TYPE_VIRTUAL_ABS:
      case GS_ENC_TYPE_ABS:
        {
          if((cfg_22df&0x0002))
          {
            mdrv->ops->read_abs=gs_get_gear_sig_abs_enc_out;
          }
          else
          {
            mdrv->ops->read_abs=gs_get_gear_abs_enc_out;
          }
          
          if(((uEncInfo&0x1000u)==1u))//是直线电机
          {
            mcfg.gs_abs_multi_flag=32u;
          }
          else if(mcfg.enc_type==GS_ENC_TYPE_VIRTUAL_ABS)//正余弦+绝对值
          {
            mcfg.gs_abs_multi_flag=0u;
          }
          else
          {
            mcfg.gs_abs_multi_flag=(uint16_t)((uEncInfo>>6)&0x003F);
          }
          
          mcfg.multiReso=(uint32_t)GS_BIT(mcfg.gs_abs_multi_flag);
          mcfg.multiResoHalf=mcfg.multiReso>>1;
          
          break;
        }
      case GS_ENC_TYPE_SINCOS_ABS:
        {
          if((cfg_22df&0x0002))
          {
            mdrv->ops->read_abs=gs_get_gear_sig_abs_enc_out;
          }
          else
          {
            mdrv->ops->read_abs=gs_get_gear_abs_enc_out;
          }
          
          mcfg.gs_abs_multi_flag=(uint16_t)((uEncInfo>>6)&0x003F);
          
          if(mcfg.gs_abs_multi_flag!=0u)
          {
            mcfg.multiReso=INCENC_OUTRES_MASKBIT;
            mcfg.multiResoHalf=mcfg.multiReso>>1;
          }
          break;
        }
      case GS_ENC_TYPE_INC:
        {
          mcfg.gs_abs_multi_flag=0;
          
          mdrv->ops->read_inc=gs_get_gear_inc_enc_out;
          break;
        }
      default:
        {
          
          break;
        }
      }
      setup_enc_out(axis_num,n_enc,&mcfg);
      
      u32Val=(n_enc==0?PRM_ENC_CFG_EXT_PULSE_AB_MODEL:PRM_ENC_CFG_EXT_PULSE_AB_MODEL_SEC);
      SclFramInit_Read16(axis_num, u32Val, &u16Val);		
      mcfg.pulseOutRev=(u16Val&0x0004)>>2;
      
      
      SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_AUX_ENC_CFG_ALL, &u16Val);
      mcfg.pcmd_dir=(u16Val&0x0100)>>8;
      mcfg.vfb_dir=mcfg.pcmd_dir;
      shm_write_u16(axis_num,SHM_F_CFG_PCMD_DIR,mcfg.pcmd_dir);
      
      
      if (gs_enc_handle_create(&dev->axis_enc[axis_num].dev_enc[n_enc].handle, (gs_axis_id_t)axis_num, &mcfg) != GS_ENC_OK)
      {
         return;
      }
    }
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////enc
    //pcmd
    SclFramInit_Read16(axis_num, SEV_OBJ_POS_SEQ_PRM_PSRC_SEL, &u16Val);
    if(u16Val==PROF_POS_NET_SET_PCMD)
    {
      *fpga_map->pfpga_cmd_cfg=0x0001; //指令来自DSP
       gs_set_sev_mode_chg_method(axis_num,1);//
    }
    else if((u16Val==LINK_NET_PCMD)&&(dev->m_ecat_ctl.net_bus_type==1))//ecat用的
    {
      *fpga_map->pfpga_cmd_cfg=0x0003; //开插值和指令来自DSP
    }
    shm_write_u16(axis_num,SHM_F_PCMD_SRC,u16Val);
    
   
    
    //tqr
    
    paxis_cfg->tqr.k_torque_para=(((uint32_t)Imax_1)*1000)/(uint32_t)Irat_1;
    
    
    paxis_cfg->tqr.tqCtlPosResMole=rot_res;
    paxis_cfg->tqr.tqCtlPosResDeno=mcfg.in_rev;
    
     if((cfg_22df&0x0020))
     {
       shm_write_u16(axis_num,SHM_F_MODBUS_INV_DATA,0x01);//22DF 填32
     }
     
     //ecat
     if(cfg_22df&0x0010)
     {
      ecat_ext.bit.save_flash=1;
     }

     shm_write_u16(axis_num,SHM_F_SDO_FLASH,ecat_ext.all);
     
     
     if((mot_type==0)||(mot_type==2))//旋转电机
      {
         paxis_cfg->motSpdLimitMole=SERVO_OBJ_INNVEL_MAX;
         paxis_cfg->motSpdLimitDeno=max_vel;
      }
      else
      {
         paxis_cfg->motSpdLimitMole=SERVO_OBJ_INNVEL_MAX;
         paxis_cfg->motSpdLimitDeno=(((int32_t)max_vel)*((int32_t)polar_dist))/6000;
      }
     
     //wu.jianya add for force controller
          
      if(((sf_mb_ad_or&0x0300)>>8)==0)
      {
        p_sev_obj->ebap.fpc.prm.ext_mode=AUTO_FP_MODE_FPEM;
      }
      else
      {
        p_sev_obj->ebap.fpc.prm.ext_mode=CSP_FP_MODE_FPEM;
      }
          
     if(sf_mb_ad_or!=0xFFFF)
     {
       shm_write_u16(axis_num,SHM_F_SF_MODBUS_STATION,sf_mb_ad_or);
     }
      shm_write_u16(axis_num,SHM_F_DIP_SWITCH,*fpga_map->pfpga_dip_switch);
      
      SclFramInit_Read16(axis_num, SEV_OBJ_CUR_RSV_PRM_MASK_FLAG_ALL, &u16Val);//
      if(u16Val&0x0100)
      {
        home_ext.bit.ZSEL=1;
        shm_write_u16(axis_num,SHM_F_INDEX_SEL , home_ext.all);
      }

	   //modbusTCP
  }
  //////////////////////////////////////////////////////////////////////////////////////////////////////////////////axis
     //led init 8.
  for(int16_t i=0;i<SHM_AXIS_MAX;i++)
  {
    shm_write_u16(i,SHM_F_LED1_DATA,0xFF);
    shm_write_u16(i,SHM_F_MAIN_CORE_INIT,0x01);
  }
  
	//gs_udp_init();
}


gs_enc_handle_t* get_axis_enc_handle(int16_t n_axis,int16_t chl)
{
  return &g_devices.axis_enc[n_axis].dev_enc[chl].handle;
}


const gs_enc_cfg_t* get_axis_enc_handle_cfg(int16_t n_axis,int16_t chl)
{
  return &g_devices.axis_enc[n_axis].dev_enc[chl].handle.cfg;
}


const gs_axis_cfg_t* get_axis_cfg(int16_t n_axis)
{
  return &g_devices.axis_enc[n_axis].axis_cfg;
}


const void* get_axis_enc_handle_ctx(int16_t n_axis,int16_t chl)
{
  return g_devices.axis_enc[n_axis].dev_enc[chl].handle.ctx;
}

gs_axis_ctl_t* get_axis_ctl(int16_t n_axis)
{
  return &g_devices.axis_enc[n_axis].axis_ctl;
}

gs_axis_api_t* get_axis_api(int16_t n_axis)
{
  return &g_devices.axis_enc[n_axis].axis_api;
}
  
const gs_enc_cfg_t* get_axis_enc_cfg(int16_t n_axis,int16_t chl)
{
  return &g_devices.axis_enc[n_axis].dev_enc[chl].handle.cfg;
}



