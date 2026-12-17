#include "gs_enc.h"
#include "gs_drv_registry.h"
#include "gs_device_manager.h"
#include  "shm_io.h"
#include "gs_param_store.h"
#include "gs_pos_cmp.h"
#include "gs_device_port.h"
#include "gs_press_easy_craft.h"

#include  "PrmMacroDef.h"
#include "spiFramOpt.h"
#include "SeqCtlKernel.h"

#include "HalHardResRZT2M.h"
#include "SevObjMang.h"

static gs_enc_ops_t ops1 = {
    .init = gs_enc_init,
    //.read_inc=gs_get_gear_inc_enc_out,
    //.read_abs=gs_get_gear_abs_enc_out
};

static gs_enc_ops_t ops2 = {
    .init = gs_enc_init,
    //.read_inc=gs_get_gear_inc_enc_out,
    //.read_abs=gs_get_gear_abs_enc_out
};

static const gs_enc_driver_t g_driver_enc_1 = {
    .name = "axis1_first_enc",
    .ops = &ops1,
    .ctx_size=sizeof(gs_enc_ctx_t),
  
};

static const gs_enc_driver_t g_driver_enc_2 = {
    .name = "axis1_second_enc",
    .ops = &ops2,
    .ctx_size=sizeof(gs_enc_ctx_t),
  
};


gs_device_t g_devices={.axis_enc[0]={
  .fieldbus_map1=&g_devices.axis_enc[0].dev_enc[0].handle,
  .fieldbus_map2=&g_devices.axis_enc[0].dev_enc[1].handle,
  .dev_enc[0].drv=&g_driver_enc_1,
  .dev_enc[1].drv=&g_driver_enc_2,
},

};

/*
 * Touch-probe IO mapping transferred to the COMM core through shared memory.
 *
 * PRM_TRIG_CFG_TRIG_CFG_A_ALL (21D7) D[7:0] is the product-level
 * Trig_Source selection used by the old Cortex-R4 implementation:
 *   36 (0x24) : single probe -> input 5
 *   37 (0x25) : single probe -> input 6
 *   42 (0x2A) : single probe -> input 11
 *   0x21      : dual probe   -> probe 1/input 5, probe 2/input 6
 *
 * The COMM FPGA register uses D[7:0] = 32 + IO position, where input 1 has
 * position 0.  Therefore input 5/6/11 become position 4/5/10.
 *
 * SHM_F_TOUCH_PROBE_IO_NUM packing:
 *   bits [7:0]  : probe 1 IO position
 *   bits [15:8] : probe 2 IO position
 *   0xFF        : this probe has no valid external IO in the selected mode
 */
#define TOUCH_PROBE_TRIG_SRC_INPUT5       (36u)
#define TOUCH_PROBE_TRIG_SRC_INPUT6       (37u)
#define TOUCH_PROBE_TRIG_SRC_INPUT11      (42u)
#define TOUCH_PROBE_TRIG_SRC_DUAL_5_6     (0x21u)

#define TOUCH_PROBE_IO_POS_INPUT5         (4u)
#define TOUCH_PROBE_IO_POS_INPUT6         (5u)
#define TOUCH_PROBE_IO_POS_INPUT11        (10u)
#define TOUCH_PROBE_IO_POS_INVALID        (0xFFu)

static uint16_t gs_touch_probe_pack_io_pos(uint16_t trig_cfg_a)
{
  uint8_t probe1_pos = TOUCH_PROBE_IO_POS_INVALID;
  uint8_t probe2_pos = TOUCH_PROBE_IO_POS_INVALID;
  const uint8_t trig_source = (uint8_t)(trig_cfg_a & 0x00FFu);

  switch (trig_source)
  {
    case TOUCH_PROBE_TRIG_SRC_INPUT5:
      probe1_pos = TOUCH_PROBE_IO_POS_INPUT5;
      break;

    case TOUCH_PROBE_TRIG_SRC_INPUT6:
      probe1_pos = TOUCH_PROBE_IO_POS_INPUT6;
      break;

    case TOUCH_PROBE_TRIG_SRC_INPUT11:
      probe1_pos = TOUCH_PROBE_IO_POS_INPUT11;
      break;

    case TOUCH_PROBE_TRIG_SRC_DUAL_5_6:
      probe1_pos = TOUCH_PROBE_IO_POS_INPUT5;
      probe2_pos = TOUCH_PROBE_IO_POS_INPUT6;
      break;

    default:
      /* Invalid/unconfigured value: do not silently fall back to input 1. */
      break;
  }

  return (uint16_t)((uint16_t)probe1_pos | ((uint16_t)probe2_pos << 8));
}

gs_device_t * gs_device_root(void)
{
  return &g_devices;
}

static void setup_enc_out(int16_t axis_num,int16_t enc_num,gs_enc_cfg_t *enc_cfg)
{
  uint16_t u16_a,u16_b,u16_c,u16_d, max_vel,interploateTim,cmd_input_rate,srcSel;
  uint32_t u32,pulseOut_den,pulseOut_num,pulseIn_den,pulseIn_num,m_enc_res,acc_res;
  uint64_t in_encrev,vfb_gear;
  
  SclFramInit_Read16(axis_num, SEV_OBJ_POS_SEQ_PRM_PCMD_IP_TIM, &interploateTim);
  SclFramInit_Read16(axis_num, SEV_OBJ_CUR_MOT_NOS_1, &max_vel);//直线电机的r/min就是最大转速除以极距乘以60就是了。
  SclFramInit_Read16(axis_num, SEV_OBJ_POS_MKR_PRM_MASK_FLAG, &cmd_input_rate);	//这个是电流分辨率的PRM_ENC_CFG_EXT_PULSE_SHIFT_NUM
  SclFramInit_Read32(axis_num, SEV_OBJ_POS_MKR_PRM_ROT_RES, &acc_res);//2158

  enc_cfg->fieldbus_shift=0;

  if((interploateTim==0xFFFF)||(enc_cfg->pcmd!=8))//NET_SYNC_INTERP_PCMD==8
  {
    interploateTim=1;
  }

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
  
  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_PULSE_SHIFT_NUM, &u16_a);//高分辨率		
  if(u16_a & 0x01)
  {
      enc_cfg->fieldbus_pulse_shift=1<<24;
      enc_cfg->fieldbus_high_resolution=1;
  }
  else
  {
    if((enc_cfg->set_22E1&0x08)!=0)
    {
      enc_cfg->fieldbus_pulse_shift=1<<24;
      enc_cfg->fieldbus_shift=enc_cfg->fieldbus_pulse_shift/interploateTim;
    }
    else 
    {
      enc_cfg->fieldbus_pulse_shift=1<<16;
    }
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
  
  uint16_t	u16Val,cmd_src,app_src,sf_mb_ad_or,axis_num,uEncInfo,max_vel,cur_enc_out_channel,Imax_1,Irat_1,mot_type,polar_dist;
  uint16_t      enc_sel_cfg,hard_cfg,pre_cfg,vel_win,vel_win_time,vel_zero_win,vel_zero_win_time,cfd_23FC,pcmd,comp1_io;
  uint16_t      touch_probe_cfg_a,touch_probe_io_pos,set_22E1;
  int16_t       bus_pos_out_path=0,gear_en;
  uint32_t	u32Val;
  int32_t       abs_single_offset,abs_multi_offset,loadRes;
  int64_t       i64Val;
  u_home_ext_info home_ext={0};
  u_ecat_ext_info ecat_ext={0};
  gs_enc_cfg_t mcfg;
  memset(&mcfg,0,sizeof(mcfg));
  

  //ecat
  dev->m_ecat_ctl.net_bus_type=(*g_fpga_map.dev.pfpga_fieldbus_type);

  //gs_enc_driver_registry();
  //const gs_drv_registry_view_t *reg =
  //    gs_drv_get_registry(GS_DRV_CLASS_AXIS1_FIRST_ENCODER);

  //if (reg->count > 0) 
  //{
  //    dev->axis_enc[0].dev_enc[0].drv = (const gs_enc_driver_t*)reg->items[0];//这里就是注册后的驱动
  //}
  
  //const gs_drv_registry_view_t *reg2 =
  //    gs_drv_get_registry(GS_DRV_CLASS_AXIS1_SECOND_ENCODER);

  //if (reg2->count > 0) 
  //{
  //    dev->axis_enc[0].dev_enc[1].drv = (const gs_enc_driver_t*)reg2->items[0];//这里就是注册后的驱动
  //}
  
  ///////////////////////////////////////////////////////////////////////////////////////////////////////axis
  for (axis_num = 0; axis_num < DEVICE_AXIS_NUM; axis_num++)
  {

    SERVO_OBJ *p_sev_obj=&(((SERVO_OBJ *)ext_para)[axis_num]);

    SclFramInit_Read16(axis_num, SEV_OBJ_CUR_MOT_NOS_1, &max_vel);
    SclFramInit_Read16(axis_num, PRM_STATION_MOTOR_TYPE, &mot_type);
    SclFramInit_Read16(axis_num, PRM_STATION_MOTOR_POLAR_DISTANCE, &polar_dist);
    SclFramInit_Read32(axis_num, SEV_OBJ_EBAP_APM_PRM_LOAD_CIRCLE_RES, &loadRes);
    SclFramInit_Read16(axis_num, ETH_PRM_RESERVE_FOR_DEVP_9, &gear_en);//串口通讯设置
    SclFramInit_Read16(axis_num, PRM_ABS_ENC_CFG_HIGH, &enc_sel_cfg);//测试2296
    SclFramInit_Read16(axis_num, SEV_OBJ_POS_APIO_PRM_HWP_CFG_OPT_ALL, &hard_cfg);
    SclFramInit_Read16(axis_num, SEV_OBJ_EBAP_FPC_PRM_CFG_OPT_ALL, &pre_cfg);

    SclFramInit_Read16(axis_num, ETH_PRM_RESERVE_FOR_DEVP_ONE,&vel_win);//2305
    SclFramInit_Read16(axis_num, ETH_PRM_RESERVE_FOR_DEVP_THREE,&vel_zero_win);//23D4
    SclFramInit_Read16(axis_num, ETH_PRM_RESERVE_FOR_DEVP_TWO,&vel_win_time);//2306
    SclFramInit_Read16(axis_num, ETH_PRM_RESERVE_FOR_DEVP_FOUR,&vel_zero_win_time);//23D5
    SclFramInit_Read16(axis_num, ETH_PRM_RESERVE_FOR_DEVP_14,&cfd_23FC);

    SclFramInit_Read16(axis_num, PC_PRM_RESERVE_AS_STANDBY_THREE,&set_22E1);
    //pcmd
    SclFramInit_Read16(axis_num, SEV_OBJ_POS_SEQ_PRM_PSRC_SEL, &pcmd);

    gs_axis_cfg_t *paxis_cfg=&dev->axis_enc[axis_num].axis_cfg;
    gs_axis_ctl_t *paxis_ctl=&dev->axis_enc[axis_num].axis_ctl;
    gs_axis_api_t *paxis_api=&dev->axis_enc[axis_num].axis_api;
    AxisFpgaMap *fpga_map=gs_fpga_axis_map_get((int16_t)axis_num);

    gs_axis_cfg_init(paxis_cfg, (uint8_t)axis_num);
    memset(paxis_ctl, 0, sizeof(*paxis_ctl));
    /* Load position comparison point arrays after axis_ctl was reset.
     * This also programs both mapped FPGA compare modules through g_fpga_map. */
    gs_pos_cmp_init((int16_t)axis_num);


    

    paxis_ctl->tqr.p_cfg = &paxis_cfg->tqr;
    paxis_ctl->vel.p_cfg = &paxis_cfg->vel;

    gs_axis_api_init(paxis_api);
    
    *fpga_map->psev_ctl_word=0;
    
    
#if (GS_ENABLE_PRESS_CRAFT == 1)
    
    SclFramInit_Read16(axis_num, SEV_OBJ_POS_SEQ_PRM_CMD_SRC_SEL, &cmd_src);
    SclFramInit_Read16(axis_num, SEV_OBJ_EBAP_PRM_APP_SEL, &app_src);
    SclFramInit_Read16(axis_num, ETH_PRM_RESERVE_FOR_DEVP_12, &sf_mb_ad_or);//modbus的软件站号设置
    
    if(((sf_mb_ad_or&0x0300)>>8)==0)
    {
      p_sev_obj->ebap.fpc.prm.ext_mode=AUTO_FP_MODE_FPEM;
    }
    else
    {
      p_sev_obj->ebap.fpc.prm.ext_mode=CSP_FP_MODE_FPEM;
      ecat_craft_ctl_word_t tmp_craft_ctl={0};
      tmp_craft_ctl.BIT.d_mode=1;
      paxis_ctl->press.rx_craft_control_word=tmp_craft_ctl.ALL;
    }

    if((cmd_src==4)&&(app_src==1)&&(dev->m_ecat_ctl.net_bus_type==FIELDBUS_TYPE_ETHERCAT))
    {
      
      //paxis_cfg->press.craft_type=((sf_mb_ad_or&0x0C00)>>10);
      if(pre_cfg&0x2000)
      {
        paxis_cfg->press.craft_type=GS_PRESS_CRAFT_TYPE_FLEXIBLE;
      }
      paxis_api->press_craft_process = gs_press_craft_select_process(paxis_cfg->press.craft_type);
    }
#else
    paxis_api->press_craft_process = (gs_axis_press_craft_process_t)0;
#endif
    
    mcfg.n_axis=axis_num;
    mcfg.set_22E1=set_22E1;
    mcfg.pcmd=pcmd;
    cur_enc_out_channel=(enc_sel_cfg&0x3000)>>12;
    shm_write_u16(axis_num,SHM_F_ENC_SEL_CFG,cur_enc_out_channel);

    /*
     * Convert 21D7 Trig_Source into the IO-position representation expected
     * by the COMM core.  Only D[7:0] participates in the IO-source mapping;
     * the upper bits of 21D7 are deliberately ignored here.
     */
    SclFramInit_Read16(axis_num, PRM_TRIG_CFG_TRIG_CFG_A_ALL, &touch_probe_cfg_a);
    touch_probe_io_pos = gs_touch_probe_pack_io_pos(touch_probe_cfg_a);
    shm_write_u16(axis_num, SHM_F_TOUCH_PROBE_IO_NUM, touch_probe_io_pos);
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
  

    if(gear_en&0x1000)
    {
        paxis_cfg->vel.home_acc_mask=1;
    }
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
      /*
       * R4 only compensates p_firstFieldBusFed. In HPM, field_out_path == 0 is
       * that primary fieldbus feedback path. maf_pfb_cnt is already signed by
       * ECDIR in SeqCtlKernel, so no extra ECDIR state is required here.
       */
      mcfg.pos_err_comp_src = (mcfg.field_out_path == 0) ?
                              &p_sev_obj->cur.rsv.maf_pfb_cnt : &p_sev_obj->cur.rsv.maf_pfb_cnt;
      /* mcfg is reused between channels; clear type-specific multi-turn data. */
      mcfg.gs_abs_multi_flag = 0u;
      mcfg.multiReso = 0u;
      mcfg.multiResoHalf = 0;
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
          mdrv->ops->read_abs=gs_get_gear_abs_enc_out;
          
          if(((uEncInfo&0x1000u)!=0u))//是直线电机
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
          mdrv->ops->read_abs=gs_get_gear_abs_enc_out;
          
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
      
      if(gear_en&0x0800)
     {
      //pGS_Para->sev_para[axis_num].innDriverMode=INN_MODE_APP_PRO_POS;
      mcfg.feed_a=loadRes;
     }
     else
     {
       mcfg.feed_a=mcfg.in_rev;
     }

     

    SclFramInit_Read16(axis_num, SEV_OBJ_POS_APIO_PRM_POS_CMP_FST_IOO_MASK, &comp1_io);
    *pFPGA_DIGIT_IO_CFG_ADDR			=		FPGA_IO_OUT_COMPARE_OFST_1;
    *pFPGA_DIGIT_IO_CFG_DATA			=		comp1_io;
    
    SclFramInit_Read16(axis_num, SEV_OBJ_POS_APIO_PRM_POS_CMP_SEC_IOO_MASK, &comp1_io);
    *pFPGA_DIGIT_IO_CFG_ADDR			=		FPGA_IO_OUT_COMPARE_OFST_2;
    *pFPGA_DIGIT_IO_CFG_DATA			=		comp1_io;


      if (gs_enc_handle_create(&dev->axis_enc[axis_num].dev_enc[n_enc].handle, (gs_axis_id_t)axis_num, &mcfg) != GS_ENC_OK)
      {
         return;
      }
    }
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////enc
    
    if(pcmd==PROF_POS_NET_SET_PCMD)
    {
      *fpga_map->pfpga_cmd_cfg=0x0001; //指令来自DSP
       gs_set_sev_mode_chg_method(axis_num,1);//
    }
    else if(dev->m_ecat_ctl.net_bus_type==FIELDBUS_TYPE_ETHERCAT)//ecat用的
    {
      *fpga_map->pfpga_cmd_cfg=0x0011; //开插值和指令来自DSP
    }
    shm_write_u16(axis_num,SHM_F_PCMD_SRC,pcmd);
    //home
    shm_write_u16(axis_num,SHM_F_HOME_TYPE,p_sev_obj->mfj.prm.home_type);
    //tqr
    SclFramInit_Read16(axis_num, SEV_OBJ_CUR_MOT_IRAT_1, &Irat_1);
    SclFramInit_Read16(axis_num, SEV_OBJ_CUR_MOT_IMAX_1, &Imax_1);
             
    paxis_cfg->tqr.k_torque_para=(((uint32_t)Imax_1)*1000)/(uint32_t)Irat_1;
    

    i64Val=(int64_t)p_sev_obj->vel.ctl.prm.abs_rat_5*(int64_t)p_sev_obj->vel.ctl.prm.pos_rat_5;
    i64Val=i64Val*1000;
    i64Val=i64Val*(int64_t)p_sev_obj->cur.mot.Imax_1;
    i64Val=i64Val/(int64_t)p_sev_obj->cur.mot.Irat_1;
    i64Val=i64Val>>24;
    paxis_ctl->tqr.limit_max=i64Val;
    
    i64Val=(int64_t)p_sev_obj->vel.ctl.prm.abs_rat_5*(int64_t)p_sev_obj->vel.ctl.prm.neg_rat_5;
    i64Val=i64Val*1000;
    i64Val=i64Val*(int64_t)p_sev_obj->cur.mot.Imax_1;
    i64Val=i64Val/(int64_t)p_sev_obj->cur.mot.Irat_1;
    i64Val=i64Val>>24;
    paxis_ctl->tqr.limit_min =-i64Val;


    if(p_sev_obj->pos.seq.prm.mask_flag.bit.LINC==0)
    {
      u32Val=p_sev_obj->vel.ctl.prm.abs_rat_5;
    }
    else
    {
      u32Val=p_sev_obj->vel.nlc.prm.abs_rat;
    }
    
    u32Val=u32Val*paxis_cfg->tqr.k_torque_para;
    u32Val=u32Val>>12;
    paxis_ctl->tqr.max_current_limit=(uint16_t)u32Val;

    if(p_sev_obj->pos.seq.prm.mask_flag.bit.LINC==0)
    {
      u32Val=p_sev_obj->vel.ctl.prm.pos_rat_5;
    }
    else
    {
      u32Val=p_sev_obj->vel.nlc.prm.pos_rat;
    }
//    u64Val=u64Val*1000;
//    u64Val=u64Val*gSevDrv.sev_obj[axis_num].cur.mot.Imax_1;
//    u64Val=u64Val/gSevDrv.sev_obj[axis_num].cur.mot.Irat_1;
//    u64Val=u64Val>>12;
    
    u32Val=u32Val*paxis_cfg->tqr.k_torque_para;
    u32Val=u32Val>>12;
    paxis_ctl->tqr.positive_limit_value=(uint16_t)u32Val;
     
    if(p_sev_obj->pos.seq.prm.mask_flag.bit.LINC==0)
    {
      u32Val=p_sev_obj->vel.ctl.prm.neg_rat_5;
    }
    else
    {
      u32Val=p_sev_obj->vel.nlc.prm.neg_rat;
    }
    //    u64Val=u64Val*1000;
//    u32Val=u64Val*gSevDrv.sev_obj[axis_num].cur.mot.Imax_1;
//    u64Val=u64Val/gSevDrv.sev_obj[axis_num].cur.mot.Irat_1;
//    u64Val=u64Val>>12;
    u32Val=u32Val*paxis_cfg->tqr.k_torque_para;
    u32Val=u32Val>>12;
    paxis_ctl->tqr.negative_limit_value=(uint16_t)u32Val;

    //modbus 22DF
    SclFramInit_Read16(axis_num, PC_PRM_RESERVE_AS_STANDBY_ONE, &u16Val);


     if((u16Val&0x0020))
     {
       shm_write_u16(axis_num,SHM_F_MODBUS_INV_DATA,0x01);//22DF 填32
     }
     else
     {
       shm_write_u16(axis_num,SHM_F_MODBUS_INV_DATA,0x00);
     }

     //ecat
     if(u16Val&0x0010)
     {
      ecat_ext.bit.save_flash=1;
     }

      //ecat
     if(u16Val&0x0001)
     {
      ecat_ext.bit.cmd_esi=1;
     }

     //if((p_sev_obj->pos.apio.prm.mask_flag.bit.ECPS==1)&&(p_sev_obj->pos.apio.prm.mask_flag.bit.ABSPS==1))
     if(cfd_23FC&0x0001)
     {
      ecat_ext.bit.csp_pos_sync_en=1;
     }

     shm_write_u32(axis_num,SHM_F_ECAT_EXT_CFG,ecat_ext.all);
     
     SclFramInit_Read16(axis_num, SEV_OBJ_CUR_MOT_NOS_1, &max_vel);
     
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


     paxis_cfg->hard_cfg.adse_chl=hard_cfg&0x0003;

     
     
     SclFramInit_Read16(axis_num, ETH_PRM_RESERVE_FOR_DEVP_12, &u16Val);//modbus的软件站号设置
   
     if(u16Val!=0xFFFF)
     {
       shm_write_u16(axis_num,SHM_F_SF_MODBUS_STATION,u16Val);
     }
      shm_write_u16(axis_num,SHM_F_DIP_SWITCH,*fpga_map->pfpga_dip_switch);
      

      SclFramInit_Read16(axis_num, SEV_OBJ_CUR_RSV_PRM_MASK_FLAG_ALL, &u16Val);//
      if(u16Val&0x0100)
      {
        home_ext.bit.ZSEL=1;
        shm_write_u16(axis_num,SHM_F_INDEX_SEL , home_ext.all);
      }

      paxis_cfg->vel.velWindow=vel_win;
      paxis_cfg->vel.velWindowTime=vel_win_time;
      paxis_cfg->vel.velThreshold=vel_zero_win;
      paxis_cfg->vel.velThresholdTime=vel_zero_win_time;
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


gs_axis_cfg_t* get_axis_cfg(int16_t n_axis)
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
  
gs_enc_cfg_t* get_axis_enc_cfg(int16_t n_axis,int16_t chl)
{
  return &g_devices.axis_enc[n_axis].dev_enc[chl].handle.cfg;
}



