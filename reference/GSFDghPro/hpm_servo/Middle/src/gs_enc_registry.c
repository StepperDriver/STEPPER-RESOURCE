#include "gs_drv_registry.h"
#include "gs_enc.h"
#include "gs_device_port.h"
#include "gs_param_store.h"
#include <stdlib.h>
//这里进行ec初始化工作

#define DEFC_REVERSEVALUE(value,flag) (flag==0? value:-value)//value和输出变量的宽度不一致时value得先强制转换到相同的宽度才行,数值小转大会有问题

static int64_t gs_div_round_nearest(int64_t value, int64_t divisor)
{
  int64_t half;

  if(divisor <= 0)
  {
    return 0;
  }

  half=divisor>>1;
  return (value >= 0) ? ((value + half) / divisor) : ((value - half) / divisor);
}
static int64_t gs_scale_abs_comp(const gs_enc_cfg_t *cfg, int32_t comp)
{
  if((cfg == NULL) || (cfg->fbNorFactorNum == 0u) || (cfg->fbNorFactorDen == 0u))
  {
    return 0;
  }

  return ((int64_t)comp * (int64_t)cfg->fbNorFactorNum) / (int64_t)cfg->fbNorFactorDen;
}
gs_enc_err_e gs_enc_init(void *ctx,gs_enc_cfg_t *cfg){ 
  
  //uint32_t utmp;
  gs_enc_ctx_t *gs_ctx=(gs_enc_ctx_t *)ctx;
  gs_ctx->pcfg=cfg;
  
  AxisFpgaMap *fpga_map=gs_fpga_axis_map_get(cfg->n_axis);
  
  switch(gs_ctx->pcfg->enc_type)
  {
  default:
    {
      break;
    }
  case GS_ENC_TYPE_INC:
    {
      //gs_ctx->singlelst      =(uint16_t)(*fpga_map->pfpga_enc_inc[cfg->n_enc_chl]);
        
      break;
    }
  case GS_ENC_TYPE_ABS:
    {
      
//      utmp			=	(uint32_t)(*(fpga_map->pfpga_enc_single[cfg->n_enc_chl] + 1)) << 16;
//      utmp			=	utmp + (*fpga_map->pfpga_enc_single[cfg->n_enc_chl]);
//      
//      gs_ctx->singlelst         =utmp;
//      
//      utmp			=	(uint32_t)(*(fpga_map->pfpga_enc_multi[cfg->n_enc_chl] + 1)) << 16;
//      utmp			=	utmp + (*fpga_map->pfpga_enc_multi[cfg->n_enc_chl]);
//                
//      gs_ctx->multilst          =utmp;
      break;
    }
  }
  
  
  return GS_ENC_OK; 
}

//gs_enc_err_e gs_get_gear_inc_enc_out(void *ctx, int32_t *pos_raw)
//{
//  int32_t delta,cur_single_val;
//  int64_t posTmp,remainderVal,multipleVal,compVal;
//  gs_enc_ctx_t *gs_ctx=(gs_enc_ctx_t *)ctx;
//  AxisFpgaMap *fpga_map=gs_fpga_axis_map_get(gs_ctx->pcfg->n_axis);
  
//  //cur_single_val=0;//(uint16_t)(*fpga_map->pfpga_enc_inc[gs_ctx->pcfg->n_enc_chl]);
//  cur_single_val			=	(uint32_t)(*(fpga_map->pfpga_enc_single[gs_ctx->pcfg->n_enc_chl] + 1)) << 16;
//  cur_single_val			=	cur_single_val + (*fpga_map->pfpga_enc_single[gs_ctx->pcfg->n_enc_chl]);
  
//  delta=cur_single_val-gs_ctx->singlelst;
//  gs_ctx->singlelst=cur_single_val;

//  if( gs_ctx->pcfg->fbNorFactorDenHalf< abs(delta))
//    delta = (delta > 0) ? (delta - gs_ctx->pcfg->fbNorFactorDen) : (delta + gs_ctx->pcfg->fbNorFactorDen);
  
//  gs_ctx->accAbsFedPosInc+=(int64_t)delta;

//  /*
//   * Keep the accumulated encoder position uncompensated. For INC the R4 path
//   * feedback gear ratio. Subtract the home-time compensation baseline here so
//   * one-count difference caused by scaling base position and compensation
//   * separately with integer division.
//   */
//  compVal=0;
//  if(gs_ctx->pcfg->pos_err_comp_src != NULL)
//  {
//    compVal=(int64_t)(*gs_ctx->pcfg->pos_err_comp_src);
//  }
//  posTmp=gs_ctx->accAbsFedPosInc-gs_ctx->accAbsFedPosIncOffset+compVal;

//  multipleVal=posTmp/(int64_t)gs_ctx->pcfg->fbNorFactorDen;
//  remainderVal=posTmp-multipleVal*(int64_t)gs_ctx->pcfg->fbNorFactorDen;
//  remainderVal=remainderVal*(int64_t)gs_ctx->pcfg->fbNorFactorNum;
//  remainderVal=remainderVal/(int64_t)gs_ctx->pcfg->fbNorFactorDen;

//  gs_ctx->accAbsFedPos=(int32_t)(multipleVal*(int64_t)gs_ctx->pcfg->fbNorFactorNum+remainderVal);
//  *pos_raw=DEFC_REVERSEVALUE(gs_ctx->accAbsFedPos,gs_ctx->pcfg->pulseOutRev);

//  return GS_ENC_OK;
//}

gs_enc_err_e gs_get_gear_inc_enc_out(void *ctx, int32_t *pos_raw)
{
  int32_t delta,cur_single_val;
  int64_t posTmp,remainderVal,multipleVal,compVal;
  gs_enc_ctx_t *gs_ctx=(gs_enc_ctx_t *)ctx;
  AxisFpgaMap *fpga_map=gs_fpga_axis_map_get(gs_ctx->pcfg->n_axis);
  
  //cur_single_val=0;//(uint16_t)(*fpga_map->pfpga_enc_inc[gs_ctx->pcfg->n_enc_chl]);
  cur_single_val			=	(uint32_t)(*(fpga_map->pfpga_enc_single[gs_ctx->pcfg->n_enc_chl] + 1)) << 16;
  cur_single_val			=	cur_single_val + (*fpga_map->pfpga_enc_single[gs_ctx->pcfg->n_enc_chl]);
  
  delta=cur_single_val-gs_ctx->singlelst;
  gs_ctx->singlelst=cur_single_val;

  if( gs_ctx->pcfg->fbNorFactorDenHalf< abs(delta))
    delta = (delta > 0) ? (delta - gs_ctx->pcfg->fbNorFactorDen) : (delta + gs_ctx->pcfg->fbNorFactorDen);
  
  gs_ctx->accAbsFedPosInc+=(int64_t)delta;

  /*
   * Keep the accumulated encoder position uncompensated. For INC the R4 path
   * feedback gear ratio. Subtract the home-time compensation baseline here so
   * one-count difference caused by scaling base position and compensation
   * separately with integer division.
   */
  /* Raw INC position: no position-error compensation here. */
  posTmp=gs_ctx->accAbsFedPosInc-gs_ctx->accAbsFedPosIncOffset;

  multipleVal=posTmp/(int64_t)gs_ctx->pcfg->fbNorFactorDen;
  remainderVal=posTmp-multipleVal*(int64_t)gs_ctx->pcfg->fbNorFactorDen;
  remainderVal=remainderVal*(int64_t)gs_ctx->pcfg->fbNorFactorNum;
  remainderVal=remainderVal/(int64_t)gs_ctx->pcfg->fbNorFactorDen;
  posTmp=multipleVal*(int64_t)gs_ctx->pcfg->fbNorFactorNum+remainderVal;

  /* accAbsFedPos carries compensation, same semantic as ABS. */
  compVal=0;
  if(gs_ctx->pcfg->pos_err_comp_src != NULL)
  {
    compVal=gs_scale_abs_comp(gs_ctx->pcfg,*gs_ctx->pcfg->pos_err_comp_src);
  }
  gs_ctx->accAbsFedPos=(int32_t)(posTmp+compVal);//带补偿的，位置比较探针用的，凯哥也是带补偿

  /* pos_raw must remain uncompensated; commit_sample generates pos_out. */
  //*pos_raw=DEFC_REVERSEVALUE((int32_t)posTmp,gs_ctx->pcfg->pulseOutRev);//原始总线的，后面有带补偿的
  
  *pos_raw = (int32_t)DEFC_REVERSEVALUE((uint32_t)posTmp, gs_ctx->pcfg->pulseOutRev);

  return GS_ENC_OK;
}

//gs_enc_err_e gs_get_gear_inc_enc_out(void *ctx, int32_t *pos_raw)
//{
//    int32_t delta, cur_single_val;
//    int64_t posTmp, remainderVal, multipleVal, compVal;

//    gs_enc_ctx_t *gs_ctx = (gs_enc_ctx_t *)ctx;

//    AxisFpgaMap *fpga_map =
//        gs_fpga_axis_map_get(gs_ctx->pcfg->n_axis);

//    /* 读取单圈编码器值 */
//    cur_single_val =
//        (uint32_t)(*(
//            fpga_map->pfpga_enc_single[
//                gs_ctx->pcfg->n_enc_chl
//            ] + 1
//        )) << 16;

//    cur_single_val +=
//        *fpga_map->pfpga_enc_single[
//            gs_ctx->pcfg->n_enc_chl
//        ];

//    /* 单周期增量 */
//    delta = cur_single_val - gs_ctx->singlelst;
//    gs_ctx->singlelst = cur_single_val;

//    /* 单圈回绕处理，保持原工程逻辑 */
//    if (gs_ctx->pcfg->fbNorFactorDenHalf < abs(delta))
//    {
//        delta = (delta > 0)
//              ? (delta - gs_ctx->pcfg->fbNorFactorDen)
//              : (delta + gs_ctx->pcfg->fbNorFactorDen);
//    }

//    /* 保持原始编码器计数累计，不进行缩放 */
//    gs_ctx->accAbsFedPosInc += (int64_t)delta;

//    /* 减去回零位置 */
//    posTmp = gs_ctx->accAbsFedPosInc
//           - gs_ctx->accAbsFedPosIncOffset;

//    /*
//     * 齿轮比转换
//     * 第一步：整数除法，不四舍五入
//     * 第二步：保留原始余数
//     * 第三步：只对最终的小数部分取整一次
//     */
//    multipleVal =
//        posTmp / (int64_t)gs_ctx->pcfg->fbNorFactorDen;

//    remainderVal =
//        posTmp % (int64_t)gs_ctx->pcfg->fbNorFactorDen;

//    remainderVal *=
//        (int64_t)gs_ctx->pcfg->fbNorFactorNum;

//    remainderVal = gs_div_round_nearest(
//        remainderVal,
//        (int64_t)gs_ctx->pcfg->fbNorFactorDen
//    );

//    posTmp =
//        multipleVal * (int64_t)gs_ctx->pcfg->fbNorFactorNum
//        + remainderVal;

//    /* 位置误差补偿 */
//    compVal = 0;

//    if (gs_ctx->pcfg->pos_err_comp_src != NULL)
//    {
//        compVal = gs_scale_abs_comp(
//            gs_ctx->pcfg,
//            *gs_ctx->pcfg->pos_err_comp_src
//        );
//    }

//    /* 内部带补偿位置 */
//    gs_ctx->accAbsFedPos =
//        (int32_t)(posTmp + compVal);

//    /* 总线原始位置，不加位置补偿 */
//    *pos_raw = DEFC_REVERSEVALUE(
//        (int32_t)posTmp,
//        gs_ctx->pcfg->pulseOutRev
//    );

//    return GS_ENC_OK;
//}

gs_enc_err_e gs_get_gear_abs_enc_out(void *ctx, int32_t *pos_raw)
{
  int64_t pos_inns,pos_inm,posTmp,compVal;
  int32_t delta,cur_single_val;//,pos_single_out;
  uint32_t multipleVal;
  gs_enc_ctx_t *gs_ctx=(gs_enc_ctx_t *)ctx;
  AxisFpgaMap *fpga_map=gs_fpga_axis_map_get(gs_ctx->pcfg->n_axis);
  
  
  cur_single_val			=	(uint32_t)(*(fpga_map->pfpga_enc_single[gs_ctx->pcfg->n_enc_chl] + 1)) << 16;
  cur_single_val			=	cur_single_val + (*fpga_map->pfpga_enc_single[gs_ctx->pcfg->n_enc_chl]);

  pos_inns=(int64_t)cur_single_val-(int64_t)gs_ctx->pcfg->singleOffset;
  pos_inns=gs_div_round_nearest(pos_inns*(int64_t)gs_ctx->pcfg->fbNorFactorNum,
                               (int64_t)gs_ctx->pcfg->fbNorFactorDen);

  if(gs_ctx->pcfg->gs_abs_multi_flag)
  {
    multipleVal			=	(uint32_t)(*(fpga_map->pfpga_enc_multi[gs_ctx->pcfg->n_enc_chl] + 1)) << 16;
    multipleVal			=	multipleVal + (*fpga_map->pfpga_enc_multi[gs_ctx->pcfg->n_enc_chl]);
   
    pos_inm=(int64_t)multipleVal;
    if(pos_inm>=gs_ctx->pcfg->multiResoHalf)
    {
        pos_inm=(int64_t)multipleVal-(int64_t)gs_ctx->pcfg->multiReso;
    }
    else 
    {
        pos_inm=(int64_t)multipleVal;
    }
    
    pos_inm-=(int64_t)gs_ctx->pcfg->multiOffset;
    
    gs_ctx->accAbsFedPosInc=(int64_t)pos_inm*(int64_t)gs_ctx->pcfg->fbNorFactorNum+pos_inns;
    
  }
  else
  {
    delta=pos_inns-gs_ctx->singlelst;
    gs_ctx->singlelst=pos_inns;
    
    if(gs_ctx->pcfg->fbNorFactorNumHalf< abs(delta))
      delta = (delta > 0) ? (delta - gs_ctx->pcfg->fbNorFactorNum) : (delta + gs_ctx->pcfg->fbNorFactorNum);
      
    gs_ctx->accAbsFedPosInc+=(int64_t)delta;
    
  }
  
  posTmp=gs_ctx->accAbsFedPosInc-gs_ctx->accAbsFedPosIncOffset;
  compVal=0;
  if(gs_ctx->pcfg->pos_err_comp_src != NULL)
  {
    compVal=gs_scale_abs_comp(gs_ctx->pcfg,*gs_ctx->pcfg->pos_err_comp_src);
  }
  
   gs_ctx->accAbsFedPos=(int32_t)(posTmp+compVal);
  
  gs_ctx->accAbsFedPos = posTmp + compVal;  // 带补偿 给位置比较探针用的
 //*pos_raw=DEFC_REVERSEVALUE((int32_t)posTmp,gs_ctx->pcfg->pulseOutRev);//原始总线的，后面有带补偿的
  *pos_raw = (int32_t)DEFC_REVERSEVALUE((uint32_t)posTmp, gs_ctx->pcfg->pulseOutRev);

  return GS_ENC_OK;
}

gs_enc_err_e gs_get_gear_sincos_abs_enc_out(void *ctx, int32_t *pos_raw)
{
  int64_t pos_inns,pos_inm;
  int32_t delta,cur_single_val;
  uint32_t multipleVal;
  gs_enc_ctx_t *gs_ctx=(gs_enc_ctx_t *)ctx;
  AxisFpgaMap *fpga_map=gs_fpga_axis_map_get(gs_ctx->pcfg->n_axis);
  
  
  cur_single_val			=	(uint32_t)(*(fpga_map->pfpga_enc_single[gs_ctx->pcfg->n_enc_chl] + 1)) << 16;
  cur_single_val			=	cur_single_val + (*fpga_map->pfpga_enc_single[gs_ctx->pcfg->n_enc_chl]);
  
  pos_inns=(int64_t)cur_single_val-(int64_t)gs_ctx->pcfg->singleOffset;
  pos_inns=pos_inns*(int64_t)gs_ctx->pcfg->fbNorFactorNum;
  pos_inns=(pos_inns+(((int64_t)gs_ctx->pcfg->fbNorFactorDen)>>1))/(int64_t)gs_ctx->pcfg->fbNorFactorDen;
        
  switch(gs_ctx->iStep)
  {
  case 0:
    {
      int16_t finish_enc;
      finish_enc=gs_get_abs_enc_finish(gs_ctx->pcfg->n_axis,gs_ctx->pcfg->n_enc_chl);
      if(finish_enc)
      {
  
        multipleVal			=	(uint32_t)(*(fpga_map->pfpga_enc_multi[gs_ctx->pcfg->n_enc_chl] + 1)) << 16;
        multipleVal			=	multipleVal + (*fpga_map->pfpga_enc_multi[gs_ctx->pcfg->n_enc_chl]);
       
        pos_inm=(int64_t)multipleVal;
        if(pos_inm>=gs_ctx->pcfg->multiResoHalf)
        {
            pos_inm=(int64_t)multipleVal-(int64_t)gs_ctx->pcfg->multiReso;
        }
        else 
        {
            pos_inm=(int64_t)multipleVal;
        }
        
        pos_inm-=(int64_t)gs_ctx->pcfg->multiOffset;
        
        gs_ctx->accAbsFedPosInc=pos_inm*(int64_t)gs_ctx->pcfg->fbNorFactorNum+pos_inns;
        gs_ctx->accAbsFedPos=(int32_t)(gs_ctx->accAbsFedPosInc-gs_ctx->accAbsFedPosIncOffset);
        
        gs_ctx->iStep++;
      }
      
      break;
    }
  case 2:
    {
      delta=pos_inns-gs_ctx->singlelst;
      gs_ctx->singlelst=pos_inns;
    
      if(gs_ctx->pcfg->fbNorFactorNumHalf< abs(delta))
        delta = (delta > 0) ? (delta - gs_ctx->pcfg->fbNorFactorNum) : (delta + gs_ctx->pcfg->fbNorFactorNum);
      
      gs_ctx->accAbsFedPosInc+=(int64_t)delta;
      gs_ctx->accAbsFedPos=(int32_t)(gs_ctx->accAbsFedPosInc-gs_ctx->accAbsFedPosIncOffset);
      
      break;
    }
    default:
    {
      gs_ctx->iStep=0;
      break;
    }
  }
  //gs_set_touch_init_pos(gs_ctx->pcfg->n_axis,(int32_t)gs_ctx->accAbsFedPos);
  //*pos_raw=DEFC_REVERSEVALUE(gs_ctx->accAbsFedPos,gs_ctx->pcfg->pulseOutRev);
  *pos_raw = (gs_ctx->accAbsFedPos == (-2147483648)) ?gs_ctx->accAbsFedPos :DEFC_REVERSEVALUE(gs_ctx->accAbsFedPos,gs_ctx->pcfg->pulseOutRev);
  return GS_ENC_OK;
}

gs_enc_err_e gs_csp_gear_in(const void *ctx,int32_t *csp_in,int64_t *csp_out)
{
  int64_t csp_gear_out=0;
  gs_enc_ctx_t *gs_ctx=(gs_enc_ctx_t *)ctx;
  
  csp_gear_out=(((int64_t)(*csp_in))<<16);//48位，16位小数
   
  *csp_out=csp_gear_out;//DEFC_REVERSEVALUE(csp_gear_out,gs_ctx->pcfg->pcmd_dir);GLKDIR这个参数跟输入分辨率关联上来，现在总线也能取反
  
  return GS_ENC_OK;
}

gs_enc_err_e gs_csv_gear_out(const void *ctx,int32_t *vel_in,int32_t *vel_out)
{
  gs_enc_ctx_t *gs_ctx=(gs_enc_ctx_t *)ctx;
  
  int64_t m_vel;
  
  m_vel=((int64_t)(*vel_in))*((int64_t)gs_ctx->pcfg->v_fbNorFactor);
  m_vel=m_vel>>24;
  
  *vel_out=DEFC_REVERSEVALUE(m_vel,gs_ctx->pcfg->vfb_dir);
  
  return GS_ENC_OK;
}

gs_enc_err_e gs_csv_gear_in(const void *ctx,int32_t *vel_in,int32_t *vel_out)
{
  gs_enc_ctx_t *gs_ctx=(gs_enc_ctx_t *)ctx;
  
  int64_t m_vel;
  
  m_vel=*vel_in;
  m_vel=m_vel<<24;
  m_vel=m_vel/((int64_t)gs_ctx->pcfg->v_rfNorFactor);
  
  *vel_out=DEFC_REVERSEVALUE(m_vel,gs_ctx->pcfg->pcmd_dir);
  
  return GS_ENC_OK;
}

gs_enc_err_e gs_pp_gear_in(const void *ctx,int32_t *pp_in,int64_t *pp_out)
{
int64_t m_pp;

  gs_enc_ctx_t *gs_ctx=(gs_enc_ctx_t *)ctx;
  m_pp=(int64_t)(*pp_in);
  m_pp=m_pp<<8;
  *pp_out=DEFC_REVERSEVALUE(m_pp,gs_ctx->pcfg->pcmd_dir);
  
  return GS_ENC_OK;
}


gs_enc_err_e gs_cst_gear_in(const void *ctx,int16_t *cst_in,int16_t *cst_out)
{
  int16_t cst_gear_out;
  gs_enc_ctx_t *gs_ctx=(gs_enc_ctx_t *)ctx;
  
  cst_gear_out=(*cst_in);
   
  *cst_out=(int32_t)DEFC_REVERSEVALUE(cst_gear_out,gs_ctx->pcfg->pcmd_dir);
  
  return GS_ENC_OK;
}

gs_enc_err_e gs_cst_gear_out(const void *ctx,int16_t cst_in,int16_t *cst_out)
{
  gs_enc_ctx_t *gs_ctx=(gs_enc_ctx_t *)ctx;
  
  *cst_out=DEFC_REVERSEVALUE(cst_in,gs_ctx->pcfg->pcmd_dir);
  
  return GS_ENC_OK;
}


gs_enc_err_e gs_set_home_finish_action(void *ctx)
{
  gs_enc_ctx_t *gs_ctx=(gs_enc_ctx_t *)ctx;
  
  gs_ctx->accAbsFedPosIncOffset=gs_ctx->accAbsFedPosInc;
  
  return GS_ENC_OK;
}

gs_enc_err_e gs_get_enc_gear_err(void *ctx,int32_t err,int32_t *out)
{
  int64_t i64Val;
  gs_enc_ctx_t *gs_ctx=(gs_enc_ctx_t *)ctx;
  
  i64Val=(int64_t)err;
  i64Val=i64Val*(int64_t)gs_ctx->pcfg->in_rev;
  i64Val=i64Val/(int64_t)gs_ctx->pcfg->fbNorFactorDen;
  
  *out=(int32_t)i64Val;
  
  return GS_ENC_OK;
}


//static gs_enc_ops_t ops1 = {
//    .init = gs_enc_init,
//    //.read_inc=gs_get_gear_inc_enc_out,
//    //.read_abs=gs_get_gear_abs_enc_out
//};

//static gs_enc_ops_t ops2 = {
//    .init = gs_enc_init,
//    //.read_inc=gs_get_gear_inc_enc_out,
//    //.read_abs=gs_get_gear_abs_enc_out
//};

//static const gs_enc_driver_t g_driver_enc_1 = {
//    .name = "axis1_first_enc",
//    .ops = &ops1,
//    .ctx_size=sizeof(gs_enc_ctx_t),
  
//};

//static const gs_enc_driver_t g_driver_enc_2 = {
//    .name = "axis1_second_enc",
//    .ops = &ops2,
//    .ctx_size=sizeof(gs_enc_ctx_t),
  
//};

//GS_DRV_REGISTER(GS_DRV_CLASS_AXIS1_FIRST_ENCODER, &g_driver_enc_1);
//GS_DRV_REGISTER(GS_DRV_CLASS_AXIS1_SECOND_ENCODER, &g_driver_enc_2);




void gs_enc_driver_registry()
{
  //gs_drv_register(GS_DRV_CLASS_AXIS1_FIRST_ENCODER,&g_driver_enc_1);
  //gs_drv_register(GS_DRV_CLASS_AXIS1_SECOND_ENCODER,&g_driver_enc_2);
}
/* Self-register the default encoder driver(s) at link-time. */

//static const gs_drv_record_t __drv_reg_enc_abz
//__attribute__((section("gsdrv")))
//=
//{
//    GS_DRV_CLASS_ENCODER,
//    &g_driver_abz
//};

//同时调用gs_drv_register
//GS_DRV_REGISTER
//      ↓
//生成 gsdrv_rec section
//      ↓
//ICF place section
//      ↓
//链接器保留 section
//      ↓
//运行时
//__section_begin("gsdrv_rec")
//__section_end("gsdrv_rec")
//      ↓
//扫描 driver
//      ↓
//找到 g_driver_abz

//如何验证是否成功
//const gs_drv_registry_view_t *reg =
//    gs_drv_get_registry(GS_DRV_CLASS_ENCODER);
//
//printf("encoder drivers = %d\n", reg->count);
