#include "inter_objtable.h"
#include "inter_obj_opfunc.h"
#include "inter_slave.h"
#include "app_servo_driver.h"
#include "inter_memory_list.h"

//extern inter_slave_t      ginter_slave;
extern app_servo_driver_t gservo_driver;
extern hardware_check_t   ghardware_check;

static const char sdo_name_1000[]		= "PARAM_SAVE";
static const char sdo_name_1000_01[]	= "Param_index";
static const char sdo_name_1000_02[]	= "Index_flag";
static const char sdo_name_1000_03[]	= "All_falg";
static const char sdo_name_1000_04[]	= "Vmain";
static const char sdo_name_1000_05[]	= "Vmini";
static const char sdo_name_1000_06[]	= "Vtiny";

static const char sdo_name_1018[]		= "Identity_Object";
static const char sdo_name_1018_01[]    = "VendordId";
static const char sdo_name_1018_02[]    = "ProductCode";
static const char sdo_name_1018_03[]    = "RevisionNumber";
static const char sdo_name_1018_04[]    = "SerialNumber";

static const char sdo_name_1800[]		= "TPDO_PARAM";
static const char sdo_name_1800_01[]    = "STATUS";
static const char sdo_name_1800_02[]    = "INTERVAL";
static const char sdo_name_1800_03[]    = "PERIOD";

static const char sdo_name_1600[]		= "RPDO";
static const char sdo_name_1600_00[]    = "Num_entries";

static const char sdo_name_1A00[]		= "TPDO";
static const char sdo_name_1A00_00[]    = "Num_entries";

static const char sdo_name_1C10[]       = "D_TPDO_Assignment";
static const char sdo_name_1C10_00[]	= "Max_SubIndex";
static const char sdo_name_1C10_01[]	= "PDO_MAPPING";

static const char sdo_name_1C11[]       = "D_RPDO_Assignment";
static const char sdo_name_1C11_00[]	= "Max_SubIndex";
static const char sdo_name_1C11_01[]	= "PDO_MAPPING";

static const char sdo_name_1C12[]       = "C_TPDO_Assignment";
static const char sdo_name_1C12_00[]	= "Max_SubIndex";
static const char sdo_name_1C12_01[]	= "PDO_MAPPING";

static const char sdo_name_1C13[]       = "C_RPDO_Assignment";
static const char sdo_name_1C13_00[]	= "Max_SubIndex";
static const char sdo_name_1C13_01[]	= "PDO_MAPPING";

static const char sdo_name_2000[]		= "MOTOR_PARAM";
static const char sdo_name_2000_01[]    = "Irate";
static const char sdo_name_2000_02[]    = "Imax";
static const char sdo_name_2000_03[]    = "Srate";
static const char sdo_name_2000_04[]    = "Sratio";
static const char sdo_name_2000_05[]    = "NOS";
static const char sdo_name_2000_06[]    = "Trate";
static const char sdo_name_2000_07[]    = "PPN";
static const char sdo_name_2000_08[]    = "Vmax";
static const char sdo_name_2000_09[]    = "EMF";
static const char sdo_name_2000_0A[]    = "Ldm";
static const char sdo_name_2000_0B[]    = "Lqm";
static const char sdo_name_2000_0C[]    = "Rm";
static const char sdo_name_2000_0D[]    = "Jm";
static const char sdo_name_2000_0E[]    = "Jrate";
static const char sdo_name_2000_0F[]    = "Fm";
static const char sdo_name_2000_10[]    = "TS";
static const char sdo_name_2000_11[]    = "DT";
static const char sdo_name_2000_12[]    = "Mtype";
static const char sdo_name_2000_13[]    = "PPD";
static const char sdo_name_2000_14[]    = "Mass";
static const char sdo_name_2000_15[]    = "Srate_liner";
static const char sdo_name_2000_16[]    = "Nos_liner";
static const char sdo_name_2000_17[]    = "PHIm_liner";

static const char sdo_name_2001[]		= "ADC_PARAM";
static const char sdo_name_2001_01[]    = "Phase_sel";
static const char sdo_name_2001_02[]    = "Kia";
static const char sdo_name_2001_03[]    = "Kib";
static const char sdo_name_2001_04[]    = "Kic";
static const char sdo_name_2001_05[]    = "Kia_adj";
static const char sdo_name_2001_06[]    = "Kib_adj";
static const char sdo_name_2001_07[]    = "Kic_adj";
static const char sdo_name_2001_08[]    = "Ia_ofst";
static const char sdo_name_2001_09[]    = "Ib_ofst";
static const char sdo_name_2001_0A[]    = "Ic_ofst";
static const char sdo_name_2001_0B[]    = "Kvdc";
static const char sdo_name_2001_0C[]    = "Vdc_ofst";
static const char sdo_name_2001_0D[]    = "Kana";
static const char sdo_name_2001_0E[]    = "Ana_ofst";
static const char sdo_name_2001_0F[]    = "Kmos";
static const char sdo_name_2001_10[]    = "Mos_ofst";
static const char sdo_name_2001_11[]    = "Kv_uv";
static const char sdo_name_2001_12[]    = "uv_ofst";
static const char sdo_name_2001_13[]    = "Kv_vw";
static const char sdo_name_2001_14[]    = "vw_ofst";
static const char sdo_name_2001_15[]    = "kpre";
static const char sdo_name_2001_16[]    = "pre_ofst";
static const char sdo_name_2001_17[]    = "kpre_lpf";


static const char sdo_name_2002[]		= "ENC_PARAM";
static const char sdo_name_2002_01[]    = "Enc_mask";
static const char sdo_name_2002_02[]    = "Enc_type";
static const char sdo_name_2002_03[]    = "Phase_seq";
static const char sdo_name_2002_04[]    = "Maf_num";
static const char sdo_name_2002_05[]    = "lpf_bd";
static const char sdo_name_2002_06[]    = "Klpf";
static const char sdo_name_2002_07[]    = "Pofst";
static const char sdo_name_2002_08[]    = "Enc_res1";
static const char sdo_name_2002_09[]    = "Enc_res2";
static const char sdo_name_2002_0A[]    = "Pctrl_res2";
static const char sdo_name_2002_0B[]    = "Kpos";
static const char sdo_name_2002_0C[]    = "Kspd";
static const char sdo_name_2002_0D[]    = "Kspd2";
static const char sdo_name_2002_0E[]    = "Pcom2_inv";
static const char sdo_name_2002_0F[]    = "Pcom2_num";
static const char sdo_name_2002_10[]    = "Pcom3_inv";
static const char sdo_name_2002_11[]    = "Pcom3_num";
static const char sdo_name_2002_12[]    = "Enc_res3";
static const char sdo_name_2002_13[]    = "Enc_alm_lim";
static const char sdo_name_2002_14[]    = "Enc_multi_0";
static const char sdo_name_2002_15[]    = "Enc_multi_1";
static const char sdo_name_2002_16[]    = "Enc_multi_2";


static const char sdo_name_2003[]		= "ALM_PARAM";
static const char sdo_name_2003_01[]    = "Alm_mask";
static const char sdo_name_2003_02[]    = "Tf_ol";
static const char sdo_name_2003_03[]    = "Tf_oc";
static const char sdo_name_2003_04[]    = "Kf_oc";
static const char sdo_name_2003_05[]    = "Kf_ol";
static const char sdo_name_2003_06[]    = "Kg_oc";
static const char sdo_name_2003_07[]    = "Kg_ol";
static const char sdo_name_2003_08[]    = "Ts";
static const char sdo_name_2003_09[]    = "Oc_ulim";
static const char sdo_name_2003_0A[]    = "Ol_ulim";
static const char sdo_name_2003_0B[]    = "Kf_vdc";
static const char sdo_name_2003_0C[]    = "Vdc_ulim";
static const char sdo_name_2003_0D[]    = "Vdc_llim";
static const char sdo_name_2003_0E[]    = "Uv_dt";
static const char sdo_name_2003_0F[]    = "Kf_os";
static const char sdo_name_2003_10[]    = "Os_ulim";
static const char sdo_name_2003_11[]    = "Os_llim";
static const char sdo_name_2003_12[]    = "Self_ct";
static const char sdo_name_2003_13[]    = "Pos_err_win";
static const char sdo_name_2003_14[]    = "Pos_err_time";
static const char sdo_name_2003_15[]    = "Kf_mos";
static const char sdo_name_2003_16[]    = "mos_temp_lim";

static const char sdo_name_2004[]		= "PWR_PARAM";
static const char sdo_name_2004_01[]    = "Pwr_mask";
static const char sdo_name_2004_02[]    = "Kf_Vbus";
static const char sdo_name_2004_03[]    = "Dv_lim";
static const char sdo_name_2004_04[]    = "Vbus_dt";
static const char sdo_name_2004_05[]    = "Soft_on_thd";
static const char sdo_name_2004_06[]    = "Soft_off_thd";
static const char sdo_name_2004_07[]    = "Bk_dt";


static const char sdo_name_2005[]		= "DB_PARAM";
static const char sdo_name_2005_01[]    = "Db_mode";
static const char sdo_name_2005_02[]    = "Db_cur";
static const char sdo_name_2005_03[]    = "Db_fnc";
static const char sdo_name_2005_04[]    = "Db_tic";
static const char sdo_name_2005_05[]    = "Db_kpc";
static const char sdo_name_2005_06[]    = "Db_Kic";
static const char sdo_name_2005_07[]    = "Co_ulim";
static const char sdo_name_2005_08[]    = "Co_llim";
static const char sdo_name_2005_09[]    = "Ci_ulim";
static const char sdo_name_2005_0A[]    = "Ci_llim";
static const char sdo_name_2005_0B[]    = "Stop_spd_lim";

static const char sdo_name_2006[]		= "CUR_LPF_PARAM";
static const char sdo_name_2006_01[]    = "Cur_lpf_mask";
static const char sdo_name_2006_02[]    = "Cur_lpf_tfd";
static const char sdo_name_2006_03[]    = "Cur_lpf_tfq";
static const char sdo_name_2006_04[]    = "Cur_lpf_kfd";
static const char sdo_name_2006_05[]    = "Cur_lpf_kfq";

static const char sdo_name_2007[]		= "CUR_CTRL_PARAM";
static const char sdo_name_2007_01[]    = "Cur_ctrl_dc";
static const char sdo_name_2007_02[]    = "Cur_ctrl_fac";
static const char sdo_name_2007_03[]    = "Cur_ctrl_tid";
static const char sdo_name_2007_04[]    = "Cur_ctrl_tiq";
static const char sdo_name_2007_05[]    = "Cur_ctrl_bwd";
static const char sdo_name_2007_06[]    = "Cur_ctrl_bwq";
static const char sdo_name_2007_07[]    = "Cur_ctrl_kpd";
static const char sdo_name_2007_08[]    = "Cur_ctrl_kpq";
static const char sdo_name_2007_09[]    = "Cur_ctrl_kid";
static const char sdo_name_2007_0A[]    = "Cur_ctrl_kiq";
static const char sdo_name_2007_0B[]    = "Cur_ctrl_ukid";
static const char sdo_name_2007_0C[]    = "Cur_ctrl_lkid";
static const char sdo_name_2007_0D[]    = "Cur_ctrl_ukiq";
static const char sdo_name_2007_0E[]    = "Cur_ctrl_lkiq";
static const char sdo_name_2007_0F[]    = "Cur_ctrl_ukpd";
static const char sdo_name_2007_10[]    = "Cur_ctrl_lkpd";
static const char sdo_name_2007_11[]    = "Cur_ctrl_ukpq";
static const char sdo_name_2007_12[]    = "Cur_ctrl_lkpq";

static const char sdo_name_2008[]		= "CUR_FWK_PARAM";
static const char sdo_name_2008_01[]    = "Cur_fwk_kv";
static const char sdo_name_2008_02[]    = "Cur_fwk_tv";
static const char sdo_name_2008_03[]    = "Cur_fwo_ulim";
static const char sdo_name_2008_04[]    = "Cur_fwo_llim";
static const char sdo_name_2008_05[]    = "Cur_fwi_ulim";
static const char sdo_name_2008_06[]    = "Cur_fwi_ulim";
static const char sdo_name_2008_07[]    = "Cur_fwk_vsat";
static const char sdo_name_2008_08[]    = "Cur_fwk_vfac";
static const char sdo_name_2008_09[]    = "Cur_fwk_klpf";
static const char sdo_name_2008_0A[]    = "Cur_fwk_klpfi";

static const char sdo_name_2009[]		= "CUR_PWM_PARAM";
static const char sdo_name_2009_01[]    = "Cur_pwm_mask";
static const char sdo_name_2009_02[]    = "Cur_pwm_ulim";
static const char sdo_name_2009_03[]    = "Cur_pwm_llim";

static const char sdo_name_200A[]		= "CUR_DCP_PARAM";
static const char sdo_name_200A_01[]    = "Cur_dcp_mask";
static const char sdo_name_200A_02[]    = "Cur_dcp_tf";

static const char sdo_name_200B[]		= "CUR_DZ_PARAM";
static const char sdo_name_200B_01[]    = "Cur_dz_isw";
static const char sdo_name_200B_02[]    = "Cur_dz_isp";
//static const char sdo_name_200B_03[]    = "Cur_dz_odlvl";
//static const char sdo_name_200B_04[]    = "Cur_dz_slope";
//static const char sdo_name_200B_05[]    = "Cur_dz_comp";
//static const char sdo_name_200B_06[]    = "Cur_dz_ulim";
//static const char sdo_name_200B_07[]    = "Cur_dz_llim";

static const char sdo_name_200C[]		= "CUR_OBJ_PARAM";
static const char sdo_name_200C_01[]    = "Cur_obj_mask";

static const char sdo_name_200D[]		= "VEL_FIL_PARAM";
static const char sdo_name_200D_01[]    = "Mask";
static const char sdo_name_200D_02[]    = "Ts";
static const char sdo_name_200D_03[]    = "Ramp_time";
static const char sdo_name_200D_04[]    = "Ramp_delta";
static const char sdo_name_200D_05[]    = "Fil0_sel";
static const char sdo_name_200D_06[]    = "Fil0_sel_lpf1";
static const char sdo_name_200D_07[]    = "Fil0_sel_lpf2";
static const char sdo_name_200D_08[]    = "Fil0_sel_nf";
static const char sdo_name_200D_09[]    = "Fil0_fn1";
static const char sdo_name_200D_0A[]    = "Fil0_fn2";
static const char sdo_name_200D_0B[]    = "Fil0_qx2";
static const char sdo_name_200D_0C[]    = "Fil0_fn_nch";
static const char sdo_name_200D_0D[]    = "Fil0_qx_nch";
static const char sdo_name_200D_0E[]    = "Fil0_gm_nch";
static const char sdo_name_200D_0F[]    = "Fil1_sel";
static const char sdo_name_200D_10[]    = "Fil1_sel_lpf1";
static const char sdo_name_200D_11[]    = "Fil1_sel_lpf2";
static const char sdo_name_200D_12[]    = "Fil1_sel_nf";
static const char sdo_name_200D_13[]    = "Fil1_fn1";
static const char sdo_name_200D_14[]    = "Fil1_fn2";
static const char sdo_name_200D_15[]    = "Fil1_qx2";
static const char sdo_name_200D_16[]    = "Fil1_fn_nch";
static const char sdo_name_200D_17[]    = "Fil1_qx_nch";
static const char sdo_name_200D_18[]    = "Fil1_gm_nch";


static const char sdo_name_200E[]		= "VEL_SW_PARAM";
static const char sdo_name_200E_01[]    = "Mode_sel";
static const char sdo_name_200E_02[]    = "Trq_level";
static const char sdo_name_200E_03[]    = "Spd_level";
static const char sdo_name_200E_04[]    = "Acc_level";
static const char sdo_name_200E_05[]    = "Pos_level";


static const char sdo_name_200F[]		= "VEL_CTRL_PARAM";
static const char sdo_name_200F_01[]    = "Ts";
static const char sdo_name_200F_02[]    = "Ki_keep";
static const char sdo_name_200F_03[]    = "Kfil_integral";
static const char sdo_name_200F_04[]    = "Fbw";
static const char sdo_name_200F_05[]    = "Ti";
static const char sdo_name_200F_06[]    = "Kv";
static const char sdo_name_200F_07[]    = "Ki";
static const char sdo_name_200F_08[]    = "Kv_ulim";
static const char sdo_name_200F_09[]    = "Kv_llim";
static const char sdo_name_200F_0A[]    = "Ki_ulim";
static const char sdo_name_200F_0B[]    = "Ki_llim";
static const char sdo_name_200F_0C[]    = "trq_rat_abs";
static const char sdo_name_200F_0D[]    = "trq_rat_pos";
static const char sdo_name_200F_0E[]    = "trq_rat_neg";
static const char sdo_name_200F_0F[]    = "vel_cfg";
static const char sdo_name_200F_10[]    = "Fbw_sec";
static const char sdo_name_200F_11[]    = "Ti_sec";
static const char sdo_name_200F_12[]    = "Kv_dec";
static const char sdo_name_200F_13[]    = "Ki_dec";
static const char sdo_name_200F_14[]    = "Sm_time";
static const char sdo_name_200F_15[]    = "Wa_time";
static const char sdo_name_200F_16[]    = "Sw_spd_llim";
static const char sdo_name_200F_17[]    = "Sw_spd_ulim";





static const char sdo_name_2010[]		= "VEL_FIL_PARAM";
static const char sdo_name_2010_01[]    = "Ts";
static const char sdo_name_2010_02[]    = "Fil0_sel";
static const char sdo_name_2010_03[]    = "Fil0_sel_lpf1";
static const char sdo_name_2010_04[]    = "Fil0_sel_lpf2";
static const char sdo_name_2010_05[]    = "Fil0_sel_nf";
static const char sdo_name_2010_06[]    = "Fil0_fn1";
static const char sdo_name_2010_07[]    = "Fil0_fn2";
static const char sdo_name_2010_08[]    = "Fil0_qx2";
static const char sdo_name_2010_09[]    = "Fil0_fn_nch";
static const char sdo_name_2010_0A[]    = "Fil0_qx_nch";
static const char sdo_name_2010_0B[]    = "Fil0_gm_nch";
static const char sdo_name_2010_0C[]    = "Fil1_sel";
static const char sdo_name_2010_0D[]    = "Fil1_sel_lpf1";
static const char sdo_name_2010_0E[]    = "Fil1_sel_lpf2";
static const char sdo_name_2010_0F[]    = "Fil1_sel_nf";
static const char sdo_name_2010_10[]    = "Fil1_fn1";
static const char sdo_name_2010_11[]    = "Fil1_fn2";
static const char sdo_name_2010_12[]    = "Fil1_qx2";
static const char sdo_name_2010_13[]    = "Fil1_fn_nch";
static const char sdo_name_2010_14[]    = "Fil1_qx_nch";
static const char sdo_name_2010_15[]    = "Fil1_gm_nch";
static const char sdo_name_2010_16[]    = "Fil2_sel";
static const char sdo_name_2010_17[]    = "Fil2_sel_lpf1";
static const char sdo_name_2010_18[]    = "Fil2_sel_lpf2";
static const char sdo_name_2010_19[]    = "Fil2_sel_nf";
static const char sdo_name_2010_1A[]    = "Fil2_fn1";
static const char sdo_name_2010_1B[]    = "Fil2_fn2";
static const char sdo_name_2010_1C[]    = "Fil2_qx2";
static const char sdo_name_2010_1D[]    = "Fil2_fn_nch";
static const char sdo_name_2010_1E[]    = "Fil2_qx_nch";
static const char sdo_name_2010_1F[]    = "Fil2_gm_nch";
static const char sdo_name_2010_20[]    = "Fil3_sel";
static const char sdo_name_2010_21[]    = "Fil3_sel_lpf1";
static const char sdo_name_2010_22[]    = "Fil3_sel_lpf2";
static const char sdo_name_2010_23[]    = "Fil3_sel_nf";
static const char sdo_name_2010_24[]    = "Fil3_fn1";
static const char sdo_name_2010_25[]    = "Fil3_fn2";
static const char sdo_name_2010_26[]    = "Fil3_qx2";
static const char sdo_name_2010_27[]    = "Fil3_fn_nch";
static const char sdo_name_2010_28[]    = "Fil3_qx_nch";
static const char sdo_name_2010_29[]    = "Fil3_gm_nch";
static const char sdo_name_2010_2A[]    = "Fil4_sel";
static const char sdo_name_2010_2B[]    = "Fil4_sel_lpf1";
static const char sdo_name_2010_2C[]    = "Fil4_sel_lpf2";
static const char sdo_name_2010_2D[]    = "Fil4_sel_nf";
static const char sdo_name_2010_2E[]    = "Fil4_fn1";
static const char sdo_name_2010_2F[]    = "Fil4_fn2";
static const char sdo_name_2010_30[]    = "Fil4_qx2";
static const char sdo_name_2010_31[]    = "Fil4_fn_nch";
static const char sdo_name_2010_32[]    = "Fil4_qx_nch";
static const char sdo_name_2010_33[]    = "Fil4_gm_nch";
static const char sdo_name_2010_34[]    = "Fil5_sel";
static const char sdo_name_2010_35[]    = "Fil5_sel_lpf1";
static const char sdo_name_2010_36[]    = "Fil5_sel_lpf2";
static const char sdo_name_2010_37[]    = "Fil5_sel_nf";
static const char sdo_name_2010_38[]    = "Fil5_fn1";
static const char sdo_name_2010_39[]    = "Fil5_fn2";
static const char sdo_name_2010_3A[]    = "Fil5_qx2";
static const char sdo_name_2010_3B[]    = "Fil5_fn_nch";
static const char sdo_name_2010_3C[]    = "Fil5_qx_nch";
static const char sdo_name_2010_3D[]    = "Fil5_gm_nch";

static const char sdo_name_2012[]		= "POS_OBJ_PARAM";
static const char sdo_name_2012_01[]    = "Pos_obj_mask";

static const char sdo_name_2013[]		= "POS_FIL_PARAM";
static const char sdo_name_2013_01[]    = "Pos_fil_mask";
static const char sdo_name_2013_02[]    = "Pos_fil_ts";
static const char sdo_name_2013_03[]    = "Pos_smooth_time";
static const char sdo_name_2013_04[]    = "Pos_smooth_lim";
static const char sdo_name_2013_05[]    = "Pos_smooth_num";
static const char sdo_name_2013_06[]    = "Fil0_sel";
static const char sdo_name_2013_07[]    = "Fil0_sel_lpf1";
static const char sdo_name_2013_08[]    = "Fil0_sel_lpf2";
static const char sdo_name_2013_09[]    = "Fil0_sel_nf";
static const char sdo_name_2013_0A[]    = "Fil0_fn1";
static const char sdo_name_2013_0B[]    = "Fil0_fn2";
static const char sdo_name_2013_0C[]    = "Fil0_qx2";
static const char sdo_name_2013_0D[]    = "Fil0_fn_nch";
static const char sdo_name_2013_0E[]    = "Fil0_qx_nch";
static const char sdo_name_2013_0F[]    = "Fil0_gm_nch";
static const char sdo_name_2013_10[]    = "Fil1_sel";
static const char sdo_name_2013_11[]    = "Fil1_sel_lpf1";
static const char sdo_name_2013_12[]    = "Fil1_sel_lpf2";
static const char sdo_name_2013_13[]    = "Fil1_sel_nf";
static const char sdo_name_2013_14[]    = "Fil1_fn1";
static const char sdo_name_2013_15[]    = "Fil1_fn2";
static const char sdo_name_2013_16[]    = "Fil1_qx2";
static const char sdo_name_2013_17[]    = "Fil1_fn_nch";
static const char sdo_name_2013_18[]    = "Fil1_qx_nch";
static const char sdo_name_2013_19[]    = "Fil1_gm_nch";
static const char sdo_name_2013_1A[]    = "Fil2_sel";
static const char sdo_name_2013_1B[]    = "Fil2_sel_lpf1";
static const char sdo_name_2013_1C[]    = "Fil2_sel_lpf2";
static const char sdo_name_2013_1D[]    = "Fil2_sel_nf";
static const char sdo_name_2013_1E[]    = "Fil2_fn1";
static const char sdo_name_2013_1F[]    = "Fil2_fn2";
static const char sdo_name_2013_20[]    = "Fil2_qx2";
static const char sdo_name_2013_21[]    = "Fil2_fn_nch";
static const char sdo_name_2013_22[]    = "Fil2_qx_nch";
static const char sdo_name_2013_23[]    = "Fil2_gm_nch";

static const char sdo_name_2014[]		= "POS_CTRL_PARAM";
static const char sdo_name_2014_01[]    = "Ts";
static const char sdo_name_2014_02[]    = "Fbw";
static const char sdo_name_2014_03[]    = "Kp";
static const char sdo_name_2014_04[]    = "Po_ulim";
static const char sdo_name_2014_05[]    = "Po_llim";

static const char sdo_name_2014_06[]    = "Pos_cfg";
static const char sdo_name_2014_07[]    = "Fbw_sec";
static const char sdo_name_2014_08[]    = "Kp_sec";
static const char sdo_name_2014_09[]    = "diff_coff";
static const char sdo_name_2014_0A[]    = "Kd";
static const char sdo_name_2014_0B[]    = "Kd_fre";
static const char sdo_name_2014_0C[]    = "Kd_zeta";
static const char sdo_name_2014_0D[]    = "Abs_rat";
static const char sdo_name_2014_0E[]    = "Pos_rat";
static const char sdo_name_2014_0F[]    = "Neg_rat";
static const char sdo_name_2014_10[]    = "Sm_time";
static const char sdo_name_2014_11[]    = "Wa_time";
static const char sdo_name_2014_12[]    = "Sw_spd_llim";
static const char sdo_name_2014_13[]    = "Sw_spd_ulim";


static const char sdo_name_2015[]		= "POS_FFD_PARAM";
static const char sdo_name_2015_01[]    = "Mask";
static const char sdo_name_2015_02[]    = "Ts";
static const char sdo_name_2015_03[]    = "Ffgv";
static const char sdo_name_2015_04[]    = "Ffga";
static const char sdo_name_2015_05[]    = "Kv";
static const char sdo_name_2015_06[]    = "Ka";
static const char sdo_name_2015_07[]    = "Un_sel";
static const char sdo_name_2015_08[]    = "Tfv";
static const char sdo_name_2015_09[]    = "Tfa";
static const char sdo_name_2015_0A[]    = "Kfv";
static const char sdo_name_2015_0B[]    = "Kfa";


static const char sdo_name_2016[]		= "POS_EGEAR_IN_PARAM";
static const char sdo_name_2016_01[]    = "Anu_sel";
static const char sdo_name_2016_02[]    = "Anu_0";
static const char sdo_name_2016_03[]    = "Anu_1";
static const char sdo_name_2016_04[]    = "Aun_2";
static const char sdo_name_2016_05[]    = "A";
static const char sdo_name_2016_06[]    = "B";
static const char sdo_name_2016_07[]    = "K1";
static const char sdo_name_2016_08[]    = "K2";
static const char sdo_name_2016_09[]    = "g1";
static const char sdo_name_2016_0A[]    = "g2";

static const char sdo_name_2017[]		= "POS_EGEAR_EX_PARAM";

static const char sdo_name_2018[]		= "POS_TRAJ_PARAM";
static const char sdo_name_2018_01[]    = "Unit";
static const char sdo_name_2018_02[]    = "Mode";

static const char sdo_name_2019[]		= "FLUX_ADJ_PARAM";
static const char sdo_name_2019_01[]    = "Mask";
static const char sdo_name_2019_02[]    = "Mode";
static const char sdo_name_2019_03[]    = "Times";
static const char sdo_name_2019_04[]    = "Pbd_mes_time";
static const char sdo_name_2019_05[]    = "Pbd_mes_lim";
static const char sdo_name_2019_06[]    = "Pbd_ud_lim";
static const char sdo_name_2019_07[]    = "Pbd_delay_tim";
static const char sdo_name_2019_08[]    = "Pbd_lim_divs";
static const char sdo_name_2019_09[]    = "klpf_dfpe";
static const char sdo_name_2019_0A[]    = "fp_stop_spd_lim";
static const char sdo_name_2019_0B[]    = "dfpe_lim";
static const char sdo_name_2019_0C[]    = "fp_err_lim";
static const char sdo_name_2019_0D[]    = "fp_delay_time";
static const char sdo_name_2019_0E[]    = "kpf";
static const char sdo_name_2019_0F[]    = "kif";
static const char sdo_name_2019_10[]    = "kdf";
static const char sdo_name_2019_11[]    = "do_fp_lim";
static const char sdo_name_2019_12[]    = "dp_fp_lim";
static const char sdo_name_2019_13[]    = "di_fp_lim";

static const char sdo_name_201A[]		= "JRATE_PARAM";
static const char sdo_name_201A_01[]	= "Jrate_ramptf";
static const char sdo_name_201A_02[]	= "Jrate_delay";
static const char sdo_name_201A_03[]	= "JRATE_Mjrate";

static const char sdo_name_201B[]		= "USER_PARAM";
static const char sdo_name_201B_01[]    = "User_mode";
static const char sdo_name_201B_02[]    = "Cmd_src";
static const char sdo_name_201B_03[]    = "Pos_window";
static const char sdo_name_201B_04[]    = "Pos_win_time";
static const char sdo_name_201B_05[]    = "Pos_max_pv";
static const char sdo_name_201B_06[]    = "Pos_max_acc";
static const char sdo_name_201B_07[]    = "Pos_max_dec";
static const char sdo_name_201B_08[]    = "Vel_window";
static const char sdo_name_201B_09[]    = "Vel_win_time";
static const char sdo_name_201B_0A[]    = "vel_threshold";
static const char sdo_name_201B_0B[]    = "vel_thd_time";
static const char sdo_name_201B_0C[]    = "Kvcmd_to_pu";
static const char sdo_name_201B_0D[]    = "Kpu_to_vcmd";
static const char sdo_name_201B_0E[]    = "Spd_shlx";
static const char sdo_name_201B_0F[]    = "Trq_slope";
static const char sdo_name_201B_10[]    = "Kicmd_to_pu";
static const char sdo_name_201B_11[]    = "Kpu_to_icmd";
static const char sdo_name_201B_12[]    = "Trq_shlx";
static const char sdo_name_201B_13[]    = "Trq_dec_qs";
static const char sdo_name_201B_14[]    = "Spd_dec_qs";
static const char sdo_name_201B_15[]    = "Qs_stop_lim";
static const char sdo_name_201B_16[]    = "Spd_stop_lim";
static const char sdo_name_201B_17[]    = "Qs_mode";
static const char sdo_name_201B_18[]    = "Hm_mode";
static const char sdo_name_201B_19[]    = "hm_enc_mul";
static const char sdo_name_201B_1A[]    = "hm_enc_sig";
static const char sdo_name_201B_1B[]    = "Trq_max";
static const char sdo_name_201B_1C[]    = "Cur_max";
static const char sdo_name_201B_1D[]    = "Cur_rate";
static const char sdo_name_201B_1E[]    = "Trq_rate";
static const char sdo_name_201B_1F[]    = "Pos_max_range";
static const char sdo_name_201B_20[]    = "Pos_min_range";
static const char sdo_name_201B_21[]    = "Home_offset";
static const char sdo_name_201B_22[]    = "Pos_soft_max";
static const char sdo_name_201B_23[]    = "Pos_soft_min";
static const char sdo_name_201B_24[]    = "Cmd_polarity";
static const char sdo_name_201B_25[]    = "Mask_flag";
static const char sdo_name_201B_26[]    = "Max_mv";
static const char sdo_name_201B_27[]    = "Qs_dec";
static const char sdo_name_201B_28[]    = "Can_id";
static const char sdo_name_201B_29[]    = "Sup_mode";
//static const char sdo_name_201B_2A[]    = "Qs_mode";

static const char sdo_name_201C[]		= "TASK_PARAM";
static const char sdo_name_201C_01[]    = "MASK";
static const char sdo_name_201C_02[]    = "Vol_mode";
static const char sdo_name_201C_03[]    = "Spd_stop_lim";
static const char sdo_name_201C_04[]    = "Ccld_spd_ulim";
static const char sdo_name_201C_05[]    = "Ccld_spd_llim";
static const char sdo_name_201C_06[]    = "Rpc_int";
static const char sdo_name_201C_07[]    = "Uq_del";

static const char sdo_name_201D[]		= "IO_PARAM";
static const char sdo_name_201D_01[]    = "PLIM_SW_IOI_INDEX";
static const char sdo_name_201D_02[]    = "NLIM_SW_IOI_INDEX";
static const char sdo_name_201D_03[]    = "SRC_IOO_SELECT";
static const char sdo_name_201D_04[]    = "ALM_IOO_INDEX";
static const char sdo_name_201D_05[]    = "RUNNING_IOO_INDEX";
static const char sdo_name_201D_06[]    = "HOME_IOO_INDEX";
static const char sdo_name_201D_07[]    = "SPD_REACH_IOO_INDEX";
static const char sdo_name_201D_08[]    = "PHASE_FIND_IOO_INDEX";
static const char sdo_name_201D_09[]    = "SRV_READY_IOO)INDEX";
static const char sdo_name_201D_0A[]    = "BRAKE_HOLD_IOO_INDEX";
static const char sdo_name_201D_0B[]    = "SPD_ERR_ULIM";
static const char sdo_name_201D_0C[]    = "SPD_ERR_LLIM";
static const char sdo_name_201D_0D[]    = "HOME_SW_IOI_INDEX";
static const char sdo_name_201D_0E[]    = "SERVO_SW_IOI_INDEX";
static const char sdo_name_201D_0F[]    = "CLEAR_SW_IOI_INDEX";
static const char sdo_name_201D_10[]    = "PARAM_SW_IOI_INDEX";
static const char sdo_name_201D_11[]    = "TOGGLE_IOI_MASK";
static const char sdo_name_201D_12[]    = "TOGGLE_IOO_MASK";

static const char sdo_name_201E[]		= "HC_PARAM";
static const char sdo_name_201E_01[]    = "DI_MODE";
static const char sdo_name_201E_02[]    = "ENC_TYPE_1ST";
static const char sdo_name_201E_03[]    = "ENC_RATE_1ST";
static const char sdo_name_201E_04[]    = "ENC_MT_1ST";
static const char sdo_name_201E_05[]    = "ENC_ST_1ST";
static const char sdo_name_201E_06[]    = "ENC_TYPE_2ND";
static const char sdo_name_201E_07[]    = "ENC_RATE_2ND";
static const char sdo_name_201E_08[]    = "ENC_MT_2ND";
static const char sdo_name_201E_09[]    = "ENC_ST_2ND";
static const char sdo_name_201E_0A[]    = "BRAKE_TYPE";
static const char sdo_name_201E_0B[]    = "Can_id";
static const char sdo_name_201E_0C[]    = "ENC_TYPE_3RD";
static const char sdo_name_201E_0D[]    = "ENC_RATE_3RD";
static const char sdo_name_201E_0E[]    = "ENC_MT_3RD";
static const char sdo_name_201E_0F[]    = "ENC_ST_3RD";
static const char sdo_name_201E_10[]    = "Modbus_id";
static const char sdo_name_201E_11[]    = "pulout_src";
static const char sdo_name_201E_12[]    = "pulout_type";
static const char sdo_name_201E_13[]    = "pulout_fre";
static const char sdo_name_201E_14[]    = "pulout_abz_res";
static const char sdo_name_201E_15[]    = "pulin_type";
static const char sdo_name_201E_16[]    = "pulin_res";

static const char sdo_name_201F[]		= "OBV_PARAM";

static const char sdo_name_201F_01[]    = "Dobbw";
static const char sdo_name_201F_02[]    = "Dobgn";
static const char sdo_name_201F_03[]    = "Dobjgn";
static const char sdo_name_201F_04[]    = "Dtrqgn";
static const char sdo_name_201F_05[]    = "Dlpf";

static const char sdo_name_201F_06[]    = "Vobbw";
static const char sdo_name_201F_07[]    = "Vobjgn";
static const char sdo_name_201F_08[]    = "Vlpf";

static const char sdo_name_201F_09[]    = "Vibbw";
static const char sdo_name_201F_0A[]    = "Vibjgn";
static const char sdo_name_201F_0B[]    = "Vibbw2";
static const char sdo_name_201F_0C[]    = "Vibdamp";
static const char sdo_name_201F_0D[]    = "Vibdamp2";
static const char sdo_name_201F_0E[]    = "Vibfil1";
static const char sdo_name_201F_0F[]    = "Vibfil2";

static const char sdo_name_2020[]		= "HOME_PARAM";
static const char sdo_name_2020_01[]	= "Home_delay";
static const char sdo_name_2020_02[]	= "Home_Stall_trq_lim_";
static const char sdo_name_2020_03[]	= "Home_Stall_delay";
static const char sdo_name_2020_04[]	= "Home_Stall_spd_lim";

static const char sdo_name_2021[]		= "PRECTRL_PARAM";
static const char sdo_name_2021_01[]	= "pre_maskflag";
static const char sdo_name_2021_02[]	= "pre_lim";
static const char sdo_name_2021_03[]	= "pre_kpp";
static const char sdo_name_2021_04[]	= "pre_kip";
static const char sdo_name_2021_05[]	= "pre_kdp";
static const char sdo_name_2021_06[]	= "pre_fre";
static const char sdo_name_2021_07[]	= "pre_zeta";
static const char sdo_name_2021_08[]	= "pre_lpf_tf";
static const char sdo_name_2021_09[]	= "pre_rmp_tf";
static const char sdo_name_2021_0A[]	= "err_ulim";
static const char sdo_name_2021_0B[]	= "err_llim";
static const char sdo_name_2021_0C[]	= "acc_lpf_tf";
static const char sdo_name_2021_0D[]	= "vel_rmp_tf";

static const char sdo_name_2022[]		= "PD_TASK_PARAM";
static const char sdo_name_2022_01[]	= "Pd_mask";
static const char sdo_name_2022_02[]	= "Pd_delay";
static const char sdo_name_2022_03[]	= "Pd_mipa_ref";

static const char sdo_name_2023[]		= "IF_TASK_PARAM";
static const char sdo_name_2023_01[]	= "IF_cur_ref";
static const char sdo_name_2023_02[]	= "IF_wr_ref";
static const char sdo_name_2023_03[]	= "IF_ramp_tf";


static const char sdo_name_3000[]		= "FSM_PARAM";
static const char sdo_name_3000_01[]    = "Control_word";
static const char sdo_name_3000_02[]    = "Status_word";
static const char sdo_name_3000_03[]    = "Cmd_app_id";
static const char sdo_name_3000_04[]    = "User_mode";
static const char sdo_name_3000_05[]    = "Pos_demand";
static const char sdo_name_3000_06[]    = "Pos_act_inl";
static const char sdo_name_3000_07[]    = "Pos_act";
static const char sdo_name_3000_08[]    = "Vel_sensor";
static const char sdo_name_3000_09[]    = "Spd_cmd_buf";
static const char sdo_name_3000_0A[]    = "Spd_act";
static const char sdo_name_3000_0B[]    = "Trq_cmd_buf";
static const char sdo_name_3000_0C[]    = "Trq_out";
static const char sdo_name_3000_0D[]    = "Trq_act";
static const char sdo_name_3000_0E[]    = "Cur_act";
static const char sdo_name_3000_0F[]    = "V_bus";
static const char sdo_name_3000_10[]    = "Pos_target_buf";
static const char sdo_name_3000_11[]    = "Vmax_ref_buf";
static const char sdo_name_3000_12[]    = "Vend_ref_buf";
static const char sdo_name_3000_13[]    = "Acc_ref_buf";
static const char sdo_name_3000_14[]    = "Dec_ref_buf";
static const char sdo_name_3000_15[]    = "Qs_dec_buf";
static const char sdo_name_3000_16[]    = "Trq_slope_buf";
static const char sdo_name_3000_17[]    = "Hm_spd_buf";
static const char sdo_name_3000_18[]    = "Hm_acc_buf";
static const char sdo_name_3000_19[]    = "Pos_oft_buf";
static const char sdo_name_3000_1A[]    = "Spd_oft_buf";
static const char sdo_name_3000_1B[]    = "Trq_oft_buf";
static const char sdo_name_3000_1C[]    = "Pos_err";
static const char sdo_name_3000_1D[]    = "Dig_input";
static const char sdo_name_3000_1E[]    = "Dig_output";
static const char sdo_name_3000_1F[]    = "Dig_output_in";


static const char sdo_name_3001[]		= "PC_CMD_PARAM";
static const char sdo_name_3001_01[]    = "Flux_adjr";
static const char sdo_name_3001_02[]    = "Jrate_spdr";
static const char sdo_name_3001_03[]    = "Udr";
static const char sdo_name_3001_04[]    = "Uqr";
static const char sdo_name_3001_05[]    = "Uar";
static const char sdo_name_3001_06[]    = "Ubr";
static const char sdo_name_3001_07[]    = "Ucr";
static const char sdo_name_3001_08[]    = "Idr";
static const char sdo_name_3001_09[]    = "Iqr";
static const char sdo_name_3001_0A[]    = "Spdr";
static const char sdo_name_3001_0B[]    = "Pos_stop_ref";
static const char sdo_name_3001_0C[]    = "Vel_stop_ref";
static const char sdo_name_3001_0D[]    = "Vmax";
static const char sdo_name_3001_0E[]    = "Acc";
static const char sdo_name_3001_0F[]    = "Dec";
static const char sdo_name_3001_10[]    = "pref";


static const char sdo_name_3002[]		= "ADC_VARIABLES";
static const char sdo_name_3002_01[]    = "Adc_Ia_in";
static const char sdo_name_3002_02[]    = "Adc_Ib_in";
static const char sdo_name_3002_03[]    = "Adc_Ic_in";
static const char sdo_name_3002_04[]    = "Adc_Ia";
static const char sdo_name_3002_05[]    = "Adc_Ib";
static const char sdo_name_3002_06[]    = "Adc_Ic";
static const char sdo_name_3002_07[]    = "Adc_vdc_in";
static const char sdo_name_3002_08[]    = "Adc_vdc";
static const char sdo_name_3002_09[]    = "Adc_ana_in";
static const char sdo_name_3002_0A[]    = "Adc_ana";
static const char sdo_name_3002_0B[]    = "Chip_temp";
static const char sdo_name_3002_0C[]    = "Mos_temp";
static const char sdo_name_3002_0D[]    = "Mos_in";
static const char sdo_name_3002_0E[]    = "Pre_in";
static const char sdo_name_3002_0F[]    = "Pre_val";


static const char sdo_name_3003[]		= "ENC_VARIABLES";
static const char sdo_name_3003_01[]    = "Enc_PosIn";
static const char sdo_name_3003_02[]    = "Enc_Epos";
static const char sdo_name_3003_03[]    = "Enc_MSpd";
static const char sdo_name_3003_04[]    = "Enc_MSpdFil";
static const char sdo_name_3003_05[]    = "Enc_APos";
static const char sdo_name_3003_06[]    = "Enc_Pos2In";
static const char sdo_name_3003_07[]    = "Enc_APos2";
static const char sdo_name_3003_08[]    = "pos2_cmp";
static const char sdo_name_3003_09[]    = "pos2_org";
static const char sdo_name_3003_0A[]    = "pos3_cmp";
static const char sdo_name_3003_0B[]    = "pos3_org";
static const char sdo_name_3003_0C[]    = "Enc_Pos3In";
static const char sdo_name_3003_0D[]    = "Enc_APos3";
static const char sdo_name_3003_0E[]    = "pos2_mul";

static const char sdo_name_3004[]		= "ALM_VARIABLES";
static const char sdo_name_3004_01[]    = "Alm_Code";
static const char sdo_name_3004_02[]    = "Alm_Flag";
static const char sdo_name_3004_03[]    = "Err_code";
static const char sdo_name_3004_04[]    = "Enc_sta";

static const char sdo_name_3005[]		= "PWR_VARIABLES";
static const char sdo_name_3005_01[]    = "Pwr_Soft";
static const char sdo_name_3005_02[]    = "Ex_brake";
static const char sdo_name_3005_03[]    = "Brake_flag";

static const char sdo_name_3006[]		= "DYB_VARIABLES";
static const char sdo_name_3006_01[]    = "Dyb_flag";


static const char sdo_name_3007[]		= "DQF_VARIABLES";
static const char sdo_name_3007_01[]    = "Dqf_IdIn";
static const char sdo_name_3007_02[]    = "Dqf_IqIn";
static const char sdo_name_3007_03[]    = "Dqf_IdOut";
static const char sdo_name_3007_04[]    = "Dqf_IqOut";

static const char sdo_name_3008[]		= "CC_VARIABLES";
static const char sdo_name_3008_01[]    = "Cc_Idfed";
static const char sdo_name_3008_02[]    = "Cc_Iqed";
static const char sdo_name_3008_03[]    = "Cc_UdOut";
static const char sdo_name_3008_04[]    = "Cc_UqOut";
static const char sdo_name_3008_05[]    = "Cc_id_obs";
static const char sdo_name_3008_06[]    = "Cc_id_fre";
static const char sdo_name_3008_07[]    = "Cc_id_dis";
static const char sdo_name_3008_08[]    = "Cc_iq_obs";
static const char sdo_name_3008_09[]    = "Cc_iq_fre";
static const char sdo_name_3008_0A[]    = "Cc_iq_dis";

static const char sdo_name_3009[]		= "SVPWM_VARIABLES";
static const char sdo_name_3009_01[]    = "Svpwm_Sn";
static const char sdo_name_3009_02[]    = "Svpwm_Ta";
static const char sdo_name_3009_03[]    = "Svpwm_Tb";
static const char sdo_name_3009_04[]    = "Svpwm_Tc";
static const char sdo_name_3009_05[]    = "Svpwm_V1";
static const char sdo_name_3009_06[]    = "Svpwm_V2";

static const char sdo_name_300B[]		= "DTCP_VARIABLES";
static const char sdo_name_300B_01[]    = "Dtcp_da";
static const char sdo_name_300B_02[]    = "Dtcp_db";
static const char sdo_name_300B_03[]    = "Dtcp_dc";

static const char sdo_name_300C[]		= "FWK_VARIABLES";
static const char sdo_name_300C_01[]    = "Fwk_ud_fil";
static const char sdo_name_300C_02[]    = "Fwk_uq_fil";
static const char sdo_name_300C_03[]    = "Fwk_uroot";
static const char sdo_name_300C_04[]    = "Fwk_idr";
static const char sdo_name_300C_05[]    = "Fwk_kp_out";
static const char sdo_name_300C_06[]    = "Fwk_ki_out";
static const char sdo_name_300C_07[]    = "Fwk_idc";
static const char sdo_name_300C_08[]    = "Fwk_iqc";
static const char sdo_name_300C_09[]    = "Fwk_vmax";

static const char sdo_name_300D[]		= "VFIL_VARIABLES";
static const char sdo_name_300D_01[]    = "Vfil_ramp";
static const char sdo_name_300D_02[]    = "Vfil_In";
static const char sdo_name_300D_03[]    = "Vfil_out0";
static const char sdo_name_300D_04[]    = "Vfil_out1";

static const char sdo_name_300E[]		= "VCTRL_VARIABLES";
static const char sdo_name_300E_01[]    = "Vctrl_SpdFb";
static const char sdo_name_300E_02[]    = "Vctrl_SpdRef";
static const char sdo_name_300E_03[]    = "Vctrl_SpdErr";
static const char sdo_name_300E_04[]    = "Vctrl_Sw";
static const char sdo_name_300E_05[]    = "Vctrl_KiOn";
static const char sdo_name_300E_06[]    = "Vctrl_LimOn";
static const char sdo_name_300E_07[]    = "Vctrl_PiOut";
static const char sdo_name_300E_08[]    = "Vctrl_Kvact";
static const char sdo_name_300E_09[]    = "Vctrl_Kiact";

static const char sdo_name_300F[]		= "TFIL_VARIABLES";
static const char sdo_name_300F_01[]    = "Tfil_Tin";
static const char sdo_name_300F_02[]    = "Tfil_Tout1";
static const char sdo_name_300F_03[]    = "Tfil_Tout2";
static const char sdo_name_300F_04[]    = "Tfil_Tout3";
static const char sdo_name_300F_05[]    = "Tfil_Tout4";
static const char sdo_name_300F_06[]    = "Tfil_Tout5";
static const char sdo_name_300F_07[]    = "Tfil_Tout6";

static const char sdo_name_3010[]		= "PFIL_VARIABLES";
static const char sdo_name_3010_01[]    = "Pfil_MafIn";
static const char sdo_name_3010_02[]    = "Pfil_MafOut";
static const char sdo_name_3010_03[]    = "Pfil_IirIn";
static const char sdo_name_3010_04[]    = "Pfil_IirOut0";
static const char sdo_name_3010_05[]    = "Pfil_IirOut1";
static const char sdo_name_3010_06[]    = "Pfil_IirOut2";

static const char sdo_name_3011[]		= "PCTRL_VARIABLES";
static const char sdo_name_3011_01[]    = "Pctrl_Perro";
static const char sdo_name_3011_02[]    = "Pctrl_PrefAcc";
static const char sdo_name_3011_03[]    = "Pctrl_PfbAcc";
static const char sdo_name_3011_04[]    = "Pctrl_PrefDta";
static const char sdo_name_3011_05[]    = "Pctrl_PfbDta";
static const char sdo_name_3011_06[]    = "Pctrl_spdref";
static const char sdo_name_3011_07[]    = "Pctrl_spddiff";
static const char sdo_name_3011_08[]    = "Pctrl_kpact";
static const char sdo_name_3011_09[]    = "Pctrl_kplst";
static const char sdo_name_3011_0A[]    = "Pctrl_kpout";
static const char sdo_name_3011_0B[]    = "Pctrl_kdout";
static const char sdo_name_3011_0C[]    = "Pctrl_kpcnt";
static const char sdo_name_3011_0D[]    = "Pctrl_kpswflg";
static const char sdo_name_3011_0E[]    = "Pctrl_kpswex";
static const char sdo_name_3011_0F[]    = "Pctrl_spdpu";

static const char sdo_name_3012[]		= "FFD_VARIABLES";
static const char sdo_name_3012_01[]    = "Ffd_Vref";
static const char sdo_name_3012_02[]    = "Ffd_Aref";

static const char sdo_name_3013[]		= "EGIN_VARIABLES";
static const char sdo_name_3013_01[]    = "Egin_Pcmda";
static const char sdo_name_3013_02[]    = "Egin_Pcmdb";
static const char sdo_name_3013_03[]    = "Egin_Vcmda";
static const char sdo_name_3013_04[]    = "Egin_Vcmdb";
static const char sdo_name_3013_05[]    = "Egin_PulsIn";
static const char sdo_name_3013_06[]    = "Egin_PulsOut";
static const char sdo_name_3013_07[]    = "Egin_Per32s";
static const char sdo_name_3013_08[]    = "Egin_Per32a";
static const char sdo_name_3013_09[]    = "Egin_Per32sx";
static const char sdo_name_3013_0A[]    = "Egin_Per32ax";
static const char sdo_name_3013_0B[]    = "Egin_Per32mx";
static const char sdo_name_3013_0C[]    = "Egin_Perb";

static const char sdo_name_3014[]		= "EGEX_VARIABLES";
static const char sdo_name_3014_01[]    = "Egex_Pcmda";
static const char sdo_name_3014_02[]    = "Egex_Pcmdb";
static const char sdo_name_3014_03[]    = "Egex_Vcmda";
static const char sdo_name_3014_04[]    = "Egex_Vcmdb";
static const char sdo_name_3014_05[]    = "Egex_PulsIn";
static const char sdo_name_3014_06[]    = "Egex_PulsOut";
static const char sdo_name_3014_07[]    = "Egex_Per32s";
static const char sdo_name_3014_08[]    = "Egex_Per32a";
static const char sdo_name_3014_09[]    = "Egex_Per32sx";
static const char sdo_name_3014_0A[]    = "Egex_Per32ax";
static const char sdo_name_3014_0B[]    = "Egex_Per32mx";
static const char sdo_name_3014_0C[]    = "Egex_Perb";

static const char sdo_name_3015[]		= "TRAJ_VARIABLES";
static const char sdo_name_3015_01[]    = "Traj_Pref";
static const char sdo_name_3015_02[]    = "Traj_Vref";
static const char sdo_name_3015_03[]    = "Traj_Aref";

static const char sdo_name_3016[]		= "JRAT_VARIABLES";
static const char sdo_name_3016_01[]    = "Jrat_mvfb";
static const char sdo_name_3016_02[]    = "Jrat_mtrf";
static const char sdo_name_3016_03[]    = "Jrat_jrate";
static const char sdo_name_3016_04[]    = "Jrat_Pref";
static const char sdo_name_3016_05[]    = "Jrat_Vref";

static const char sdo_name_3017[]		= "PREC_VARIABLES";
static const char sdo_name_3017_01[]    = "Prec_preref";
static const char sdo_name_3017_02[]    = "Prec_prefd";
static const char sdo_name_3017_03[]    = "Prec_preerr";
static const char sdo_name_3017_04[]    = "Prec_kpout";
static const char sdo_name_3017_05[]    = "Prec_kiout";
static const char sdo_name_3017_06[]    = "Prec_kdout";
static const char sdo_name_3017_07[]    = "Prec_ctrlout";
static const char sdo_name_3017_08[]    = "Prec_lpfout";
static const char sdo_name_3017_09[]    = "Prec_rmpout";
static const char sdo_name_3017_0A[]    = "Prec_kiulim";
static const char sdo_name_3017_0B[]    = "Prec_killim";
static const char sdo_name_3017_0C[]    = "Prec_vel_lpf";


static const char sdo_name_3018[]		= "FLUX_ADJ_VARIABLES";
static const char sdo_name_3018_01[]    = "flux_adj_flag";
static const char sdo_name_3018_02[]    = "flux_adj_start";

static const char sdo_name_3019[]		= "IOI_VARIABLES";
static const char sdo_name_3019_01[]    = "Plim_flag";
static const char sdo_name_3019_02[]    = "Nlim_flag";
static const char sdo_name_3019_03[]    = "Io_max";
static const char sdo_name_3019_04[]    = "Io_output";

static const char sdo_name_301A[]		= "DOB_VARIABLES";
static const char sdo_name_301A_01[]    = "Dob_spdobs";
static const char sdo_name_301A_02[]    = "Dob_distrq";
static const char sdo_name_301A_03[]    = "Dob_trqlpf";
static const char sdo_name_301A_04[]    = "Dob_trqcmp";

//motor parameter group
const inter_object_desc_t SDO_1000[] = 
{
    //0x1000 00
    {
	   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1000[0],
		.value     = 0x06,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x06, 
		.callback = sdo_default_callback,
    }, 
    //0x1000 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_1000_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = (uint32_t)&gsave.index,
		.attr.ulim      = 0x2FFF,
		.attr.llim      = 0x2000,
		.attr.default_value = 0x0000, 
		.callback = sdo_1000_AL_callback,
    }, 
    //0x1000 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_1000_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = (uint32_t)&gsave.save_index,
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_1000_AL_callback,
    }, 
    //0x1000 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_1000_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = (uint32_t)&gsave.save_all,
		.attr.ulim      = 0x0001,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_1000_AL_callback,
    }, 
	//0x1000 04 SERVO_SOFTWARE_MAIN_VERSION
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1000_04[0],
		.value     = SERVO_SOFTWARE_MAIN_VERSION,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_1000_AL_callback,
    }, 
	//0x1000 05 SERVO_SOFTWARE_MIN_VERSION
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1000_05[0],
		.value     = SERVO_SOFTWARE_MINI_VERSION,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_1000_AL_callback,
    }, 
	//0x1000 06 SERVO_SOFTWARE_TINY_VERSION 
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1000_06[0],
		.value     = SERVO_SOFTWARE_TINY_VERSION,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_1000_AL_callback,
    }, 
};

const inter_object_desc_t SDO_1018[] = 
{
    //0x1018 00
    {
	   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1018[0],
		.value     = 0x04,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x04, 
		.callback = sdo_1000_AL_callback,
		
		
    }, 
    //0x1018 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1018_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = (uint32_t)&ghardware_check.info.code.vid,
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0001, 
		.callback = sdo_1000_AL_callback,
    }, 
    //0x1018 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1018_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = (uint32_t)&ghardware_check.info.code.product_code,
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_1000_AL_callback,
    }, 
    //0x1018 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1018_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = (uint32_t)&ghardware_check.info.code.revision_number,
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_1000_AL_callback,
    }, 
    //0x1018 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1018_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = (uint32_t)&ghardware_check.info.code.serial_number,
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_1000_AL_callback,
    }, 
};

//motor parameter group
//core communcation pdo mapping
const inter_object_desc_t SDO_1800[] = 
{
    //0x1800 00
    {
	   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1800[0],
		.value     = 0x03,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x03, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x1800 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_1800_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = (uint32_t)&ginter_slaves[1].tpdo_status,
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0001, 
		.callback = sdo_default_callback,
    }, 
    //0x1800 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_1800_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = (uint32_t)&ginter_slaves[1].tpdo_interval,
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x1800 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_1800_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = (uint32_t)&ginter_slaves[1].tpdo_period,
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x000A, 
		.callback = sdo_default_callback,
    }, 

};

const inter_object_desc_t SDO_1600[] =
{

    //0x1600 00
    { 0x00,DTYPE_UNSIGNED8, 8,  ATYPE_RW,&sdo_name_1600_00[0],0x00,{0},sdo_1A000_default_callback},
	//0x1600 01
	{ 0x01,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1600 02
	{ 0x02,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1600 03
	{ 0x03,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1600 04
	{ 0x04,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1600 05
	{ 0x05,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1600 06
	{ 0x06,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1600 07
	{ 0x07,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1600 08
	{ 0x08,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1600 09
	{ 0x09,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1600 0A
	{ 0x0A,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000,{0},sdo_1A000_default_callback},

};

const inter_object_desc_t SDO_1A00[] =
{
    //0x1A00 00
    { 0x00,DTYPE_UNSIGNED8, 8,  ATYPE_RW,&sdo_name_1A00_00[0],0x00,{0},sdo_1A000_default_callback},
	//0x1A00 01
	{ 0x01,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1A00 02
	{ 0x02,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1A00 03
	{ 0x03,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1A00 04
	{ 0x04,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1A00 05
	{ 0x05,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1A00 06
	{ 0x06,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1A00 07
	{ 0x07,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1A00 08
	{ 0x08,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1A00 09
	{ 0x09,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1A00 0A
	{ 0x0A,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000,{0},sdo_1A000_default_callback},

};

//debug pdo mapping
const inter_object_desc_t SDO_1900[] = 
{
    //0x1900 00
    {
	   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1800[0],
		.value     = 0x03,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x03, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x1900 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_1800_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = (uint32_t)&ginter_slaves[0].tpdo_status,
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0001, 
		.callback = sdo_default_callback,
    }, 
    //0x1900 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_1800_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = (uint32_t)&ginter_slaves[0].tpdo_interval,
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x1900 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_1800_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = (uint32_t)&ginter_slaves[0].tpdo_period,
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x000A, 
		.callback = sdo_default_callback,
    }, 

};

const inter_object_desc_t SDO_1700[] =
{

    //0x1700 00
    { 0x00,DTYPE_UNSIGNED8, 8,  ATYPE_RW,&sdo_name_1600[0],0x00,{0},sdo_1A000_default_callback},
	//0x1700 01
	{ 0x01,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600_00[0],0x18000110,{0},sdo_1A000_default_callback},
};

const inter_object_desc_t SDO_1B00[] =
{
    //0x1B00 00
    { 0x00,DTYPE_UNSIGNED8, 8,  ATYPE_RW,&sdo_name_1A00_00[0],0x00,{0},sdo_1A000_default_callback},
	//0x1B00 01
	{ 0x01,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1B00 02
	{ 0x02,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1B00 03
	{ 0x03,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1B00 04
	{ 0x04,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1B00 05
	{ 0x05,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1B00 06
	{ 0x06,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1B00 07
	{ 0x07,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1B00 08
	{ 0x08,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1B00 09
	{ 0x09,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x00000000,{0},sdo_1A000_default_callback},
	//0x1B00 0A
	{ 0x0A,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x00000000,{0},sdo_1A000_default_callback},
};

//debug RPDO entry
const inter_object_desc_t SDO_1C10[] =
{
    //0x1C10 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C10_00[0],
		.value     = 0x01,
        .callback = sdo_default_callback,
    },
    //0x1C10 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C10_01[0],
		.value     = 0x1700,
        .callback = sdo_default_callback,
    },

};

//debug TPDO entry
const inter_object_desc_t SDO_1C11[] =
{
    //0x1C11 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C11_00[0],
		.value     = 0x01,
        .callback = sdo_default_callback,
    },
    //0x1C11 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C11_01[0],
		.value     = 0x1B00,
        .callback = sdo_default_callback,
    },

};

//core communication RPDO entry
const inter_object_desc_t SDO_1C12[] =
{
    //0x1C12 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C12_00[0],
		.value     = 0x01,
        .callback = sdo_default_callback,
    },
    //0x1C12 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C12_01[0],
		.value     = 0x1600,
        .callback = sdo_default_callback,
    },

};

//core communication TPDO entry
const inter_object_desc_t SDO_1C13[] =
{
    //0x1C13 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C13_00[0],
		.value     = 0x01,
        .callback = sdo_default_callback,
    },
    //0x1C13 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C13_01[0],
		.value     = 0x1A00,
        .callback = sdo_default_callback,
    },

};


//motor parameter group
const inter_object_desc_t SDO_2000[] = 
{
    //0x2000 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2000[0],
		.value     = 0x17,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].cur.mot),//start ram
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(motor_params_t), 
		.callback = sdo_default_callback,
    }, 
    //0x2000 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Irat),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2000 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Imax),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2000 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Sct),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2000 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Srat),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2000 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Nos),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Tqr),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.PPN),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Vmax),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.PHIm),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Ldm),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Lqm),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_0C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Rm),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_0D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Jm),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_0E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Jrat),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_0F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Fm),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_10_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.TS),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_11_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.DT),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_12_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Mtype),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_13_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.PPD),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 14
    {   
        .subindex  = 0x14,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_14[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_14_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Mass),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 15
    {   
        .subindex  = 0x15,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_15[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_15_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Sct_liner),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 16
    {   
        .subindex  = 0x16,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_16[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_16_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Nos_liner),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2000 17
    {   
        .subindex  = 0x17,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_17[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2000_17_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.PHIm_liner),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
};

    
//adc measure parameter group
const inter_object_desc_t SDO_2001[] = 
{
    //0x2001 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2001[0],
		.value     = 0x17,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].cur.adc.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(adc_measure_param_t), 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2001 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.phase_sel),
		.attr.ulim      = 0x0003,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.kia),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.kib),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
	//0x2001 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.kic),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.kia_adj),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.kib_adj),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.kic_adj),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.ia_ofst),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.ib_ofst),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.ic_ofst),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.kvdc),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_0C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.vdc_ofst),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_0D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.kana),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_0E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.ana_offset),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_0F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.kmos),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_10_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.mos_ofst),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_11_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.kv_uv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_12_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.vuv_ofst),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_13_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.kv_vw),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 14
    {   
        .subindex  = 0x14,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_14[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_14_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.vvw_ofst),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 15
    {   
        .subindex  = 0x15,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_15[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_15_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.kpre),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 16
    {   
        .subindex  = 0x16,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_16[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_16_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.pre_ofst),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2001 17
    {   
        .subindex  = 0x17,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2001_17[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2001_17_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.kpre_lpf),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
};

//adc measure parameter group
const inter_object_desc_t SDO_2002[] = 
{
    //0x2002 00
    {   

        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2002[0],
		.value     = 0x16,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(resv_enc_param_t), 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2002 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_BITARR32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.maskflag.all),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2002 02
    {   

        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.type),
		.attr.ulim      = 0x0002,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2002 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.phase_seq),
		.attr.ulim      = 1,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
	//0x2002 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.acc_num),
		.attr.ulim      = 32,
		.attr.llim      = 1,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2002 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.lpf_fre),
		.attr.ulim      = 16777216,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2002_05_callback,
    }, 
    //0x2002 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.klpf_spd_fb),
		.attr.ulim      = 16777216,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2002 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.pos_ofst),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2002 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.line_num),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2002 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.line_num_sec),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2002 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.line_num_pctl),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2002 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.kpos_to_ephi),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 1,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2002 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_0C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.kspd),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 1,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2002 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_0D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.kspd2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2002 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_0E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.pcom2_intv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2002 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_0F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.pcom2_num),
		.attr.ulim      = SERVO_ERR_CMP_LEN,
		.attr.llim      = 36,
		.attr.default_value = 0x0000, 
		.callback = sdo_2002_0F_callback,
    }, 
    //0x2002 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_10_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.pcom3_intv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2002 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_11_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.pcom3_num),
		.attr.ulim      = SERVO_ERR_CMP_LEN,
		.attr.llim      = 36,
		.attr.default_value = 0x0000, 
		.callback = sdo_2002_11_callback,
    }, 
    //0x2002 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_12_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.line_num_trd),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_13_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.error_cnt_lim),
		.attr.ulim      = 0x00007FFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2002 14
    {   
        .subindex  = 0x14,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_14[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_14_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.mul0),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2002 15
    {   
        .subindex  = 0x15,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_15[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_15_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.mul1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2002 16
    {   
        .subindex  = 0x16,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_16[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2002_16_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.mul2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
};

//adc measure parameter group
const inter_object_desc_t SDO_2003[] = 
{
    //0x2003 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2003[0],
		.value     = 0x16,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].cur.alm.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(alarm_param_t), 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2003 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_BITARR32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.mask_flag.all),
		.attr.ulim      = 0x7fffffff,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2003 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.tf_oc),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2003_02_callback,
    }, 
    //0x2003 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.tf_ol),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2003_03_callback,
    },  
	//0x2003 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.kf_oc),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
	//0x2003 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.kf_ol),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2003 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.kg_oc),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2003_06_callback,
    },
    //0x2003 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.kg_ol),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2003_07_callback,
    },
    //0x2003 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.Ts),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2003 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.oc_ulim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
	//0x2003 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.ol_ulim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2003 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.kf_vdc),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2003 0c
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_0C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.vdc_ulim),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2003 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_0D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.vdc_llim),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2003 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_0E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.uv_delay_time),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2003 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_0F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.kf_os),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2003 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_10_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.os_ulim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2003 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_11_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.os_llim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2003 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_12_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.self_check_time),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2003 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_13_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.perr_win),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2003 14
    {   
        .subindex  = 0x14,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_14[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_14_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.perr_win_time),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2003 15
    {   
        .subindex  = 0x15,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_15[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_15_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.kf_mos),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2003 16
    {   
        .subindex  = 0x16,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_16[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2003_16_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.mos_temp_lim),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
};

//pwr manage parameter group
const inter_object_desc_t SDO_2004[] = 
{
    //0x2004 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2004[0],
		.value     = 0x07,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2004_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].cur.pwr.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(aux_power_paramt_t), 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2004 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2004_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2004_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.pwr.param.mask_flag.all),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2004 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2004_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2004_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.pwr.param.kf_vbus),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2004 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2004_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2004_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.pwr.param.dv_lim),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },  
	//0x2004 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2004_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2004_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.pwr.param.vbus_detec_time),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
	//0x2004 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2004_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2004_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.pwr.param.soft_on_thd),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2004 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2004_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2004_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.pwr.param.soft_off_thd),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2004 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2004_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2004_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.pwr.param.brake_disc_delay),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = OBJ_MEM_2004_07_ADDR, 
		.callback = sdo_default_callback,
    },

};

//dynamic brake parameter group
const inter_object_desc_t SDO_2005[] = 
{
    //0x2005 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2005[0],
		.value     = 0x0B,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2005_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].cur.db.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(aux_dynamic_brake_param_t), 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2005 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2005_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2005_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.db.param.db_mode),
		.attr.ulim      = 0x0004,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2005 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2005_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2005_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.db.param.db_cur_lim),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2005 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2005_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2005_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.db.param.fnc),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2005_03_callback,
    },  
    //0x2005 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2005_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2005_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.db.param.tic),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2005_04_callback,
    },  
	//0x2005 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2005_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2005_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.db.param.kpc),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2005 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2005_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2005_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.db.param.kic),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2005 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2005_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2005_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.db.param.co_ulim),
		.attr.ulim      = 0x00007FFF,
		.attr.llim      = 0xFFFF8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2005 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2005_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2005_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.db.param.co_llim),
		.attr.ulim      = 0x00007FFF,
		.attr.llim      = 0xFFFF8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2005 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2005_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2005_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.db.param.ci_ulim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
   //0x2005 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2005_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2005_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.db.param.ci_llim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
   //0x2005 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2005_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2005_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.db.param.stop_spd_lim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
};


//current control parameter group
const inter_object_desc_t SDO_2006[] = 
{
    //0x2006 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2006[0],
		.value     = 0x05,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2006_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].cur.lpf.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(idqr_filter_param_t), 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2006 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2006_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.lpf.param.maskflag.all),
		.attr.ulim      = 0xff,
		.attr.llim      = 0x00,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2006 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2006_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.lpf.param.tfd),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2006_02_callback,
    }, 
    //0x2006 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2006_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.lpf.param.tfq),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2006_03_callback,
    },   
    //0x2006 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2006_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.lpf.param.kfd),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2006 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2006_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.lpf.param.kfq),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 

};

const inter_object_desc_t SDO_2007[] = 
{
    //0x2007 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2007[0],
		.value     = 0x12,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(cur_ctrl_param_t), 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2007 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.delay_cop),
		.attr.ulim      = 0xff,
		.attr.llim      = 0x00,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2007 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.factor),
		.attr.ulim      = 0x7fffffff,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2007 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.Ti_d),
		.attr.ulim      = 0x7fffffff,
		.attr.llim      = 0x1,
		.attr.default_value = 0x0000, 
		.callback = sdo_2007_03_callback,
    },
    //0x2007 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.Ti_q),
		.attr.ulim      = 0x7fffffff,
		.attr.llim      = 0x1,
		.attr.default_value = 0x0000, 
		.callback = sdo_2007_04_callback,
    },
    //0x2007 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.fbw_d),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2007_05_callback,
    }, 
    //0x2007 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.fbw_q),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2007_06_callback,
    }, 
    //0x2007 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.kp_d),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2007 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.kp_q),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2007 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.ki_d),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2007 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.ki_q),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2007 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.ulim_ki_d),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2007 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_0C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.llim_ki_d),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2007 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_0D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.ulim_ki_q),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2007 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_0E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.llim_ki_q),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2007 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_0F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.ulim_do),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2007 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_10_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.llim_do),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2007 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_11_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.ulim_qo),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2007 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2007_12_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.llim_qo),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },

};

//current control parameter group
const inter_object_desc_t SDO_2008[] = 
{
    //0x2008 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2008[0],
		.value     = 0x0A,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2008_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].cur.fwk.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(fw_cmp_param_t), 
		.callback = sdo_default_callback,
    }, 
    //0x2008 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2008_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.param.kv),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_01_callback,
    }, 
     //0x2008 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2008_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.param.tv),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_01_callback,
    }, 
    //0x2008 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2008_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2008_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.param.fwo_ulim),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2008 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2008_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2008_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.param.fwo_llim),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2008 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2008_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.param.fwi_ulim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2008 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2008_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.param.fwi_llim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
     //0x2008 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2008_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.param.v_sat),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
     //0x2008 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2008_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.param.v_fac),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
     //0x2008 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2008_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.param.klpf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
     //0x2008 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2008_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.param.kl_iqr),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
};


const inter_object_desc_t SDO_2009[] =
{
    //0x2009 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2009[0],
		.value     = 0x03,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2009_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].cur.svpwm.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(svpwm_param_t), 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2009 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2009_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2009_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.svpwm.param.mask_flag.all),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
     //0x2009 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2009_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2009_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.svpwm.param.vol_ulim),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
     //0x2009 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2009_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2009_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.svpwm.param.vol_llim),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
};

const inter_object_desc_t SDO_200A[] =
{
    //0x200A 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_200A[0],
		.value     = 0x02,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200A_00_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.dcop.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(dcp_cop_param_t), 
		.callback = sdo_default_callback,
    }, 
    //0x200A 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200A_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200A_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.dcop.param.mask_flag.all),
		.attr.ulim      = 0xFF,
		.attr.llim      = 0x00,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
     //0x200A 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200A_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200A_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.dcop.param.Tfil),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 

};

const inter_object_desc_t SDO_200B[] =
{
    //0x200B 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_200B[0],
		.value     = 0x02,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200B_00_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.dtcp.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(dead_zone_param_t), 
		.callback = sdo_default_callback,
    }, 
    //0x200B 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200B_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.dtcp.param.i_sw),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x200B 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200B_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.dtcp.param.i_sp),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
  //  //0x200B 03
  //  {   
  //      .subindex  = 0x03,
  //      .datatype  = DTYPE_UNSIGNED16,
  //      .bitlength = 8,
  //      .flag      = ATYPE_RW,
  //      .name      = &sdo_name_200B_03[0],
		//.value     = 0x00,
		//.attr.attr.all  = 0x00,
		//.attr.fram_addr = 0x0000,
		//.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.dtcp.param.od_lvl),
		//.attr.ulim      = 0xFFFF,
		//.attr.llim      = 0x0000,
		//.attr.default_value = 0x0000, 
		//.callback = sdo_default_callback,
  //  },
  //  //0x200B 04
  //  {   
  //      .subindex  = 0x04,
  //      .datatype  = DTYPE_UNSIGNED32,
  //      .bitlength = 8,
  //      .flag      = ATYPE_RW,
  //      .name      = &sdo_name_200B_04[0],
		//.value     = 0x00,
		//.attr.attr.all  = 0x00,
		//.attr.fram_addr = 0x0000,
		//.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.dtcp.param.slope),
		//.attr.ulim      = 0x7FFFFFFF,
		//.attr.llim      = 0x80000000,
		//.attr.default_value = 0x0000, 
		//.callback = sdo_default_callback,
  //  },
  //  //0x200B 05
  //  {   
  //      .subindex  = 0x05,
  //      .datatype  = DTYPE_UNSIGNED32,
  //      .bitlength = 8,
  //      .flag      = ATYPE_RW,
  //      .name      = &sdo_name_200B_05[0],
		//.value     = 0x00,
		//.attr.attr.all  = 0x00,
		//.attr.fram_addr = 0x0000,
		//.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.dtcp.param.comp),
		//.attr.ulim      = 0x7FFFFFFF,
		//.attr.llim      = 0x80000000,
		//.attr.default_value = 0x0000, 
		//.callback = sdo_default_callback,
  //  },
  //  //0x200B 06
  //  {   
  //      .subindex  = 0x06,
  //      .datatype  = DTYPE_UNSIGNED32,
  //      .bitlength = 8,
  //      .flag      = ATYPE_RW,
  //      .name      = &sdo_name_200B_06[0],
		//.value     = 0x00,
		//.attr.attr.all  = 0x00,
		//.attr.fram_addr = 0x0000,
		//.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.dtcp.param.dt_ulim),
		//.attr.ulim      = 0x7FFFFFFF,
		//.attr.llim      = 0x80000000,
		//.attr.default_value = 0x0000, 
		//.callback = sdo_default_callback,
  //  },
  //  //0x200B 07
  //  {   
  //      .subindex  = 0x07,
  //      .datatype  = DTYPE_UNSIGNED32,
  //      .bitlength = 8,
  //      .flag      = ATYPE_RW,
  //      .name      = &sdo_name_200B_07[0],
		//.value     = 0x00,
		//.attr.attr.all  = 0x00,
		//.attr.fram_addr = 0x0000,
		//.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.dtcp.param.dt_llim),
		//.attr.ulim      = 0x7FFFFFFF,
		//.attr.llim      = 0x80000000,
		//.attr.default_value = 0x0000, 
		//.callback = sdo_default_callback,
  //  },

};


const inter_object_desc_t SDO_200C[] =
{
    //0x200C 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_200C[0],
		.value     = 0x01,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200C_00_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(curctrl_object_param_t), 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x200C 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200C_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200C_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.param.maskflag.all),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },

};

const inter_object_desc_t SDO_200D[] =
{
    //0x200D 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_200D[0],
		.value     = 0x18,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_00_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(velr_fil_param_t), 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x200D 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.maskflag.all),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200D 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.TS),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200D 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.ramp_tf),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_03_callback,
    },
    //0x200D 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.ramp_delta),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200D 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_05_callback,
    },
    //0x200D 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_05_callback,
    },
    //0x200D 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_05_callback,
    },
    //0x200D 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_05_callback,
    },
    //0x200D 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_05_callback,
    },
    //0x200D 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_05_callback,
    },
    //0x200D 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_05_callback,
    },
    //0x200D 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_0C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_05_callback,
    },
    //0x200D 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_0D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_05_callback,
    },
    //0x200D 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_0E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_05_callback,
    },
    //0x200D 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_0F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_0F_callback,
    },
    //0x200D 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_10_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_0F_callback,
    },
    //0x200D 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_11_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_0F_callback,
    },
    //0x200D 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_12_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_0F_callback,
    },
    //0x200D 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_13_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_0F_callback,
    },
    //0x200D 14
    {   
        .subindex  = 0x14,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_14[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_14_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_0F_callback,
    },
    //0x200D 15
    {   
        .subindex  = 0x15,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_15[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_15_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_0F_callback,
    },
    //0x200D 16
    {   
        .subindex  = 0x16,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_16[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_16_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_0F_callback,
    },
    //0x200D 17
    {   
        .subindex  = 0x17,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_17[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_17_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_0F_callback,
    },
    //0x200D 18
    {   
        .subindex  = 0x18,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_18[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200D_18_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200D_0F_callback,
    },
};


const inter_object_desc_t SDO_200E[] =
{
    //0x200E 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_200E[0],
		.value     = 0x05,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200E_00_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.sw.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(mode_switch_param_t), 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x200E 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200E_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.sw.param.mode_sel),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200E 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200E_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.sw.param.trq_level),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_02_callback,
    },
    //0x200E 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200E_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.sw.param.spd_level),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_02_callback,
    },
    //0x200E 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200E_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.sw.param.acc_level),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_02_callback,
    },
    //0x200E 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200E_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.sw.param.pos_level),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },

};


const inter_object_desc_t SDO_200F[] =
{
    //0x200F 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_200F[0],
		.value     = 0x17,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_00_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(vel_ctrl_param_t), 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x200F 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.TS),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200F 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.ki_keep),
		.attr.ulim      = 0x01,
		.attr.llim      = 0x00,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200F 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.kfil_integral),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200F 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.fbw),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200F_04_callback,
    },
    //0x200F 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.ti),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200F_04_callback,
    },
    //0x200F 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.kv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x200F 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.ki),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x200F 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.ulim_kv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x200F 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.llim_kv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x200F 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.ulim_ki),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x200F 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.llim_ki),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200F 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_0C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.abs_rat),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200F_0C_callback,
    },
    //0x200F 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_0D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.pos_rat),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200F_0C_callback,
    },
    //0x200F 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_0E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.neg_rat),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200F_0C_callback,
    },
	//0x200F 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_0F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.cfg.all),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200F 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_10_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.fbw_sec),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200F_10_callback,
    },
    //0x200F 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_11_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.ti_sec),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200F_10_callback,
    },
    //0x200F 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_12_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.kv_sec),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x200F 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_13_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.ki_sec),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200F 14
    {   
        .subindex  = 0x14,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_14[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_14_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.kvi_sm_time),
		.attr.ulim      = 0x7D0,//2000ms
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200F 15
    {   
        .subindex  = 0x15,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_15[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_15_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.kvi_wa_time),
		.attr.ulim      = 0x7D0,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200F_15_callback,
    },
    //0x200F 16
    {   
        .subindex  = 0x16,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_16[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_16_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.kvi_sw_spd_llim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_rpm_Q24_callback,
    },
    //0x200F 17
    {   
        .subindex  = 0x17,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_17[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_200F_17_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.kvi_sw_spd_ulim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_rpm_Q24_callback,
    },
};

const inter_object_desc_t SDO_2010[] =
{
    //0x2010 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_200D[0],
		.value     = 0x3D,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(trqr_filter_param_t), 
		.callback = sdo_default_callback,
    }, 
    //0x2010 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.TS),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2010 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_02_callback,
    },
    //0x2010 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_02_callback,
    },
    //0x2010 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_02_callback,
    },
    //0x2010 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_02_callback,
    },
    //0x2010 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_02_callback,
    },
    //0x2010 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_02_callback,
    },
    //0x2010 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_02_callback,
    },
    //0x2010 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_02_callback,
    },
    //0x2010 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_02_callback,
    },
    //0x2010 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_02_callback,
    },
    //0x2010 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_0C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_0C_callback,
    },
    //0x2010 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_0D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_0C_callback,
    },
    //0x2010 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_0E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_0C_callback,
    },
    //0x2010 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_0F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_0C_callback,
    },
    //0x2010 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_10_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_0C_callback,
    },
    //0x2010 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_11_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_0C_callback,
    },
    //0x2010 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_12_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_0C_callback,
    },
    //0x2010 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_13_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_0C_callback,
    },
    //0x2010 14
    {   
        .subindex  = 0x14,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_14[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_14_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_0C_callback,
    },
    //0x2010 15
    {   
        .subindex  = 0x15,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_15[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_15_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_0C_callback,
    },
    //0x2010 16
    {   
        .subindex  = 0x16,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_16[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_16_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_16_callback,
    },
    //0x2010 17
    {   
        .subindex  = 0x17,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_17[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_17_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_16_callback,
    },
    //0x2010 18
    {   
        .subindex  = 0x18,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_18[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_18_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_16_callback,
    },
    //0x2010 19
    {   
        .subindex  = 0x19,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_19[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_19_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_16_callback,
    },
    //0x2010 1A
    {   
        .subindex  = 0x1A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_1A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_1A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_16_callback,
    },
    //0x2010 1B
    {   
        .subindex  = 0x1B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_1B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_1B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_16_callback,
    },
    //0x2010 1C
    {   
        .subindex  = 0x1C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_1C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_1C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_16_callback,
    },
    //0x2010 1D
    {   
        .subindex  = 0x1D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_1D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_1D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_16_callback,
    },
    //0x2010 1E
    {   
        .subindex  = 0x1E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_1E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_1E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_16_callback,
    },
    //0x2010 1F
    {   
        .subindex  = 0x1F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_1F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_1F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_16_callback,
    },
    //0x2010 20
    {   
        .subindex  = 0x20,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_20[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_20_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_20_callback,
    },
    //0x2010 21
    {   
        .subindex  = 0x21,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_21[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_21_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_20_callback,
    },
    //0x2010 22
    {   
        .subindex  = 0x22,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_22[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_22_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_20_callback,
    },
    //0x2010 23
    {   
        .subindex  = 0x23,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_23[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_23_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_20_callback,
    },
    //0x2010 24
    {   
        .subindex  = 0x24,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_24[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_24_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_20_callback,
    },
    //0x2010 25
    {   
        .subindex  = 0x25,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_25[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_25_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_20_callback,
    },
    //0x2010 26
    {   
        .subindex  = 0x26,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_26[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_26_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_20_callback,
    },
    //0x2010 27
    {   
        .subindex  = 0x27,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_27[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_27_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_20_callback,
    },
    //0x2010 28
    {   
        .subindex  = 0x28,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_28[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_28_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_20_callback,
    },
    //0x2010 29
    {   
        .subindex  = 0x29,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_29[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_29_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_20_callback,
    },
    //0x2010 2A
    {   
        .subindex  = 0x2A,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_2A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_2A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_2A_callback,
    },
    //0x2010 2B
    {   
        .subindex  = 0x2B,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_2B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_2B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_2A_callback,
    },
    //0x2010 2C
    {   
        .subindex  = 0x2C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_2C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_2C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_2A_callback,
    },
    //0x2010 2D
    {   
        .subindex  = 0x2D,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_2D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_2D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_2A_callback,
    },
    //0x2010 2E
    {   
        .subindex  = 0x2E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_2E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_2E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_2A_callback,
    },
    //0x2010 2F
    {   
        .subindex  = 0x2F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_2F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_2F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_2A_callback,
    },
    //0x2010 30
    {   
        .subindex  = 0x30,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_30[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_30_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_2A_callback,
    },
    //0x2010 31
    {   
        .subindex  = 0x31,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_31[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_31_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_2A_callback,
    },
    //0x2010 32
    {   
        .subindex  = 0x32,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_32[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_32_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_2A_callback,
    },
    //0x2010 33
    {   
        .subindex  = 0x33,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_33[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_33_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_2A_callback,
    },
    //0x2010 34
    {   
        .subindex  = 0x34,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_34[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_34_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_34_callback,
    },
    //0x2010 35
    {   
        .subindex  = 0x35,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_35[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_35_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_34_callback,
    },
    //0x2010 36
    {   
        .subindex  = 0x36,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_36[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_36_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_34_callback,
    },
    //0x2010 37
    {   
        .subindex  = 0x37,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_37[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_37_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_34_callback,
    },
    //0x2010 38
    {   
        .subindex  = 0x38,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_38[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_38_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_34_callback,
    },
    //0x2010 39
    {   
        .subindex  = 0x39,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_39[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_39_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_34_callback,
    },
    //0x2010 3A
    {   
        .subindex  = 0x3A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_3A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_3A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_34_callback,
    },
    //0x2010 3B
    {   
        .subindex  = 0x3B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_3B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_3B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_34_callback,
    },
    //0x2010 3C
    {   
        .subindex  = 0x3C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_3C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_3C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_34_callback,
    },
    //0x2010 3D
    {   
        .subindex  = 0x3D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_3D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2010_3D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_34_callback,
    },
};

const inter_object_desc_t SDO_2012[] =
{
    //0x2012 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2012[0],
		.value     = 0x01,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2012_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].pos.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(posctrl_object_param_t), 
		.callback = sdo_default_callback,
    }, 
    //0x2012 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2012_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2012_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.param.mask.all),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },

};

const inter_object_desc_t SDO_2013[] =
{
    //2013 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2013[0],
		.value     = 0x23,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].pos.filter.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(posr_fil_param_t), 
		.callback = sdo_default_callback,
    }, 
    //2013 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.mask.all),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //2013 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.TS),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //2013 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.smooth_time),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_03_callback,
    },
    //2013 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.smooth_ulim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //2013 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.maf_num),
		.attr.ulim      = SERVO_PCMD_MAF_NUM,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //2013 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_06_callback,
    },
    //2013 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_06_callback,
    },
    //2013 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_06_callback,
    },
    //2013 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_06_callback,
    },
    //2013 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_06_callback,
    },
    //2013 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_06_callback,
    },
    //2013 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_0C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_06_callback,
    },
    //2013 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_0D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_06_callback,
    },
    //2013 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_0E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_06_callback,
    },
    //2013 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_0F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_06_callback,
    },
    //2013 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_10_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_10_callback,
    },
    //2013 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_11_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_10_callback,
    },
    //2013 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_12_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_10_callback,
    },
    //2013 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_13_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_10_callback,
    },
    //2013 14
    {   
        .subindex  = 0x14,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_14[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_14_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_10_callback,
    },
    //2013 15
    {   
        .subindex  = 0x15,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_15[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_15_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_10_callback,
    },
    //2013 16
    {   
        .subindex  = 0x16,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_16[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_16_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_10_callback,
    },
    //2013 17
    {   
        .subindex  = 0x17,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_17[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_17_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_10_callback,
    },
    //2013 18
    {   
        .subindex  = 0x18,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_18[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_18_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_10_callback,
    },
    //2013 19
    {   
        .subindex  = 0x19,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_19[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_19_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_10_callback,
    },
    //2013 1A
    {   
        .subindex  = 0x1A,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_1A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_1A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_1A_callback,
    },
    //2013 1B
    {   
        .subindex  = 0x1B,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_1B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_1B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_1A_callback,
    },
    //2013 1C
    {   
        .subindex  = 0x1C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_1C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_1C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_1A_callback,
    },
    //2013 1D
    {   
        .subindex  = 0x1D,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_1D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_1D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_1A_callback,
    },
    //2013 1E
    {   
        .subindex  = 0x1E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_1E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_1E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_1A_callback,
    },
    //2013 1F
    {   
        .subindex  = 0x1F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_1F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_1F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_1A_callback,
    },
    //2013 20
    {   
        .subindex  = 0x20,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_20[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_20_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_1A_callback,
    },
    //2013 21
    {   
        .subindex  = 0x21,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_21[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_21_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_1A_callback,
    },
    //2013 22
    {   
        .subindex  = 0x22,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_22[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_22_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_1A_callback,
    },
    //2013 23
    {   
        .subindex  = 0x23,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_23[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2013_23_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2013_1A_callback,
    },
};


const inter_object_desc_t SDO_2014[] =
{
    //0x2014 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2014[0],
		.value     = 0x13,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(pos_ctrl_param_t), 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2014 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.TS),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2014 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.fbw),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2014_02_callback,
    },
    //0x2014 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.kp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2014 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.po_ulim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2014 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.po_llim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2014 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.cfg.all),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2014 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.fbw_sec),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2014_07_callback,
    },
    //0x2014 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.kp_sec),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2014 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.diff_coff),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2014_09_callback,
    },
    //0x2014 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.kd),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2014 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.fre),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2014_0B_callback,
    },
    //0x2014 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_0C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.zeta),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2014_0B_callback,
    },
    //0x2014 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_0D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.abs_rat),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2014_0D_callback,
    },
    //0x2014 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_0E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.pos_rat),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2014_0D_callback,
    },
    //0x2014 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_0F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.neg_rat),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2014_0D_callback,
    },
    //0x2014 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_10_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.kp_sm_time),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2014 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_11_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.kp_wa_time),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2014_11_callback,
    },
    //0x2014 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_12_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.kp_sw_spd_ulim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_rpm_Q24_callback,
    },
    //0x2014 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2014_13_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.kp_sw_spd_llim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_rpm_Q24_callback,
    },
};

const inter_object_desc_t SDO_2015[] =
{
    //0x2015 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2015[0],
		.value     = 0x0B,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2015_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(ffdctrl_param_t), 
		.callback = sdo_default_callback,
    }, 
    //0x2015 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2015_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2015_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.mask.all),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2015 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2015_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2015_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.ts),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2015 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2015_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2015_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.ffgv),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2015_03_callback,
    },
    //0x2015 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2015_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2015_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.ffga),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2015_04_callback,
    },
	//0x2015 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2015_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2015_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.kv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2015 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2015_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2015_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.ka),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2015 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2015_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2015_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.un_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2015_07_callback,
    },
	//0x2015 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2015_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2015_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.tfv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2015_07_callback,
    },
	//0x2015 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2015_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2015_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.tfa),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2015_07_callback,
    },
	//0x2015 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2015_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2015_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.kfv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2015 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2015_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2015_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.kfa),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
};

const inter_object_desc_t SDO_2016[] =
{
    //0x2016 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2016[0],
		.value     = 0x0A,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2016_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(pos_egear_param_t), 
		.callback = sdo_default_callback,
    }, 
    //0x2016 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2016_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.anu_sel),
		.attr.ulim      = 0x00007FFF,
		.attr.llim      = 0xFFFF8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2016_AL_callback,
    },
    //0x2016 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2016_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.anu[0]),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2016_AL_callback,
    },
    //0x2016 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2016_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.anu[1]),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2016_AL_callback,
    },
    //0x2016 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2016_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.anu[2]),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2016_AL_callback,
    },
    //0x2016 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2016_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.A),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2016_AL_callback,
    },
    //0x2016 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2016_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.B),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2016_AL_callback,
    },
    //0x2016 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2016_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.k1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2016_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.k2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2016_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.g1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2016_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.g2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
};

const inter_object_desc_t SDO_2017[] =
{
    //0x2017 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2017[0],
		.value     = 0x0A,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2017_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(pos_egear_param_t), 
		.callback = sdo_default_callback,
    }, 
    //0x2017 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2017_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.anu_sel),
		.attr.ulim      = 0x00007FFF,
		.attr.llim      = 0xFFFF8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2017_AL_callback,
    },
    //0x2017 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2017_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.anu[0]),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2017_AL_callback,
    },
    //0x2017 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2017_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.anu[1]),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2017_AL_callback,
    },
    //0x2017 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2017_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.anu[2]),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2017_AL_callback,
    },
    //0x2017 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2017_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.A),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2017_AL_callback,
    },
    //0x2017 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2017_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.B),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2017_AL_callback,
    },
    //0x2017 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2017_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.k1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2017 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2017_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.k2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2017 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2017_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.g1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2017 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2017_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.g2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },

};

const inter_object_desc_t SDO_2018[] =
{
    //0x2018 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2018[0],
		.value     = 0x02,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2018_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].pos.traj.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(traj_plan_param_t), 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2018 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2018_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2018_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.traj.param.unit),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2018 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2018_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2018_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.traj.param.mode),
		.attr.ulim      = 0x0001,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },

};

const inter_object_desc_t SDO_2019[] =
{
    //0x2019 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2019[0],
		.value     = 0x13,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].fpj.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(flux_adjust_param_t), 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2019 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.mask.all),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2019 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.mode),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2019 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.times),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2019 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.pbd_mes_times),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2019 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.pbd_mes_lim),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2019 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.pbd_ud_ulim),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2019 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.pbd_delay_tim),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2019 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.pbd_lim_divs),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2019 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.klpf_dfpe),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
        //0x2019 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.fp_stop_spd_lim),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
        //0x2019 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.dfpe_lim),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
        //0x2019 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_0C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.fp_err_lim),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
        //0x2019 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_0D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.fp_delay_time),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
        //0x2019 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_0E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.kpf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
        //0x2019 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_0F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.kif),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
        //0x2019 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_10_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.kdf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2019 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_11_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.do_fp_lim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2019 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_12_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.dp_fp_lim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2019 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2019_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2019_13_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.di_fp_lim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
};

const inter_object_desc_t SDO_201A[] =
{
    //0x201A 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_201A[0],
		.value     = 0x03,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201A_00_ADDR,
		.attr.ram_addr  = 0,//(uint32_t)&gservo_driver.servo_object[0].jrat.param,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x00, 
		.callback = sdo_default_callback,
	
    }, 
    //0x201A 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201A_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201A_01_ADDR,
		.attr.ram_addr  = (uint32_t)&gservo_driver.servo_object[0].jrat.param.ramp_tf,
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201A 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201A_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201A_02_ADDR,
		.attr.ram_addr  = (uint32_t)&gservo_driver.servo_object[0].jrat.param.delay,
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201A 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201A_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201A_03_ADDR,
		.attr.ram_addr  = (uint32_t)&gservo_driver.servo_object[0].jrat.param.mjrate,
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
};

const inter_object_desc_t SDO_201B[] =
{
    //0x201B 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_201B[0],
		.value     = 0x29,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_00_ADDR,
		.attr.ram_addr  =  0,//((uint32_t)&gservo_driver.servo_object[0].seq.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(app_user_param_t), 
		.callback = sdo_default_callback,
	
    }, 
    //0x201B 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_01_ADDR,
        //FIXME:just for test
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.user_mode_tmp),
		.attr.ulim      = 0x0000007F,
		.attr.llim      = 0xFFFFFF80,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201B 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.cmd_src),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201B 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.pos_window),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201B 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.pos_win_time),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_201B_04_callback,
    },
    //0x201B 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.max_pv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201B 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.max_acc),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.max_dec),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201B 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.vel_window),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201B 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.vel_win_time),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_201B_04_callback,
    },
    //0x201B 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.vel_threshold),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201B 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.vel_thd_time),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_201B_04_callback,
    },

    //0x201B 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_0C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.kvcmd_to_pu),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201B 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_0D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.kpu_to_vcmd),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201B 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_0E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.v_slope.shlx),
		.attr.ulim      = 0x0000001D,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201B 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_0F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.trq_slope),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201B 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_10_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.kicmd_to_pu),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201B 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_11_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.kpu_to_icmd),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201B 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_12_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.i_slope.shlx),
		.attr.ulim      = 0x0000001D,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_13_ADDR,
		.attr.ram_addr  = 0x00,//((uint32_t)&gservo_driver.servo_object[0].seq.param.trq_slope_qs),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 14
    {   
        .subindex  = 0x14,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_14[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_14_ADDR,
		.attr.ram_addr  = 0x00,//((uint32_t)&gservo_driver.servo_object[0].seq.param.spd_dec_qs),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 15
    {   
        .subindex  = 0x15,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_15[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_15_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.qs_spd_lim),
		.attr.ulim      = 0x01000000,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 16
    {   
        .subindex  = 0x16,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_16[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_16_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.stop_spd_lim),
		.attr.ulim      = 0x01000000,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 17
    {   
        .subindex  = 0x17,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_17[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_17_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.qs_mode),
		.attr.ulim      = 0x00000007,
		.attr.llim      = 0xFFFFFFFE,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 18
    {   
        .subindex  = 0x18,
        .datatype  = DTYPE_INTEGER8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_18[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_18_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.hm_mode),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201B 19
    {   
        .subindex  = 0x19,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_19[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_19_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.hm_enc_mul),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 1A
    {   
        .subindex  = 0x1A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_1A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_1A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.hm_enc_sig),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 1B
    {   
        .subindex  = 0x1B,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_201B_1B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_1B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.trq_max),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 1C
    {   
        .subindex  = 0x1C,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_201B_1C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_1C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.cur_max),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 1D
    {   
        .subindex  = 0x1D,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_201B_1D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_1D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.cur_rate),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 1E
    {   
        .subindex  = 0x1E,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_201B_1E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_1E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.trq_rate),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 1F
    {   
        .subindex  = 0x1F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_1F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_1F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.pos_max_range),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 20
    {   
        .subindex  = 0x20,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_20[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_20_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.pos_min_range),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
		//0x201B 21
    {   
        .subindex  = 0x21,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_21[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_21_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.pos_home_offset),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
		//0x201B 22
    {   
        .subindex  = 0x22,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_22[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_22_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.pos_soft_max),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 23
    {   
        .subindex  = 0x23,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_23[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_23_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.pos_soft_min),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 24
    {   
        .subindex  = 0x24,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_24[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_24_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.cmd_dir),
		.attr.ulim      = 1,
		.attr.llim      = 0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 25
    {   
        .subindex  = 0x25,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_25[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_25_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.mask_flag.all),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 26
    {   
        .subindex  = 0x26,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_201B_26[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_26_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.max_mv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 27
    {   
        .subindex  = 0x27,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_27[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_27_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.motion_mode),
		.attr.ulim      = 0x1,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 28
    {   
        .subindex  = 0x28,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201B_28[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_28_ADDR,
		.attr.ram_addr  = 0x00,//((uint32_t)&gservo_driver.servo_object[0].seq.param.can_id),
		.attr.ulim      = 0x7F,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201B 29
    {   
        .subindex  = 0x29,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_201B_29[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201B_29_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.sup_mode.all),
		.attr.ulim      = 0x00000001,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },

};

const inter_object_desc_t SDO_201C[] =
{
    //0x201C 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_201C[0],
		.value     = 0x07,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201C_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_task[0].param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(servo_task_param_t), 
		.callback = sdo_default_callback,
	
    }, 
    //0x201C 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201C_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201C_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_task[0].param.maskflag.all),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201C 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201C_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201C_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_task[0].param.vol_mode),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201C 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201C_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201C_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_task[0].param.spd_stop_lim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201C 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201C_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201C_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_task[0].param.ccld_spd_ulim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201C 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201C_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201C_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_task[0].param.ccld_spd_llim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201C 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201C_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201C_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_task[0].param.rpc_interval),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_201C_06_callback,
    },
    //0x201C 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201C_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201C_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_task[0].param.uq_delta),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },

};

const inter_object_desc_t SDO_201D[] =
{
    //0x201D 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_201D[0],
		.value     = 0x12,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].io.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(app_io_param_t), 
		.callback = sdo_default_callback,
	
    }, 
    //0x201D 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.plim_sw_ioi_index),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.nlim_sw_ioi_index),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.src_ioo_select),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.alarm_ioo_index),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.running_ioo_index),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.home_ioo_index),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.spd_reach_ioo_index),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.phase_find_ioo_index),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.srv_ready_ioo_index),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.brake_hold_ioo_index),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.spd_err_ulim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_0C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.spd_err_llim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_0D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.home_sw_ioi_index),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_0E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.servo_sw_ioi_index),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_0F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.clear_sw_ioi_index),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_10_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.param_sw_ioi_index),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_11_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.toggle_ioi_mask),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201D 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201D_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201D_12_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.param.toggle_ioo_mask),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
};

const inter_object_desc_t SDO_201E[] =
{
    //0x201E 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_201E[0],
		.value     = 0x16,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].cur.hc.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(hardware_config_param_t), 
		.callback = sdo_default_callback,
	
    }, 
    //0x201E 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.di_mode),
		.attr.ulim      = 0x00007FFF,
		.attr.llim      = 0xFFFF8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201E 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.enc_type_1st),
		.attr.ulim      = 0x00007FFF,
		.attr.llim      = 0xFFFF8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201E 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.bd_rate_1st),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201E 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.mt_bits_1st),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201E 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.st_bits_1st),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201E 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.enc_type_2nd),
		.attr.ulim      = 0x00007FFF,
		.attr.llim      = 0xFFFF8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201E 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.bd_rate_2nd),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201E 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.mt_bits_2nd),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201E 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.st_bits_2nd),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201E 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.brake_type),
		.attr.ulim      = 0x00007FFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201E 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.can_id),
		.attr.ulim      = 0x7F,
		.attr.llim      = 0x1,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201E 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_0C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.enc_type_3rd),
		.attr.ulim      = 0x00007FFF,
		.attr.llim      = 0xFFFF8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201E 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_0D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.bd_rate_3rd),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201E 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_0E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.mt_bits_3rd),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201E 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_0F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.st_bits_3rd),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201E 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_10_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.modbus_id),
		.attr.ulim      = 0x7F,
		.attr.llim      = 0x1,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201E 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_11_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.pulout_src),
		.attr.ulim      = 0x7F,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201E 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_12_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.pulout_type),
		.attr.ulim      = 0x00007FFF,
		.attr.llim      = 0xFFFF8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201E 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_13_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.pulout_fre),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201E 14
    {   
        .subindex  = 0x14,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_14[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_14_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.pulout_abz_res),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201E 15
    {   
        .subindex  = 0x15,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_15[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_15_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.pulin_type),
		.attr.ulim      = 0x00007FFF,
		.attr.llim      = 0xFFFF8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201E 16
    {   
        .subindex  = 0x16,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201E_16[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201E_16_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.hc.param.pulin_res),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
};


const inter_object_desc_t SDO_201F[] =
{
    //0x201F 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_201F[0],
		.value     = 0x0F,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201F_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].vel.dob.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(dob_param_t), 
		.callback = sdo_default_callback,
	
    }, 
    //0x201F 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201F_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201F_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.dob.param.dobbw),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201F 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201F_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201F_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.dob.param.dobgn),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201F 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201F_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201F_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.dob.param.dobjgn),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201F 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201F_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201F_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.dob.param.dtrqgn),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201F 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201F_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201F_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.dob.param.dlpf),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x201F 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201F_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201F_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vob.param.vobbw),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },    
	//0x201F 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201F_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201F_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vob.param.vobjgn),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },    
	//0x201F 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201F_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201F_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vob.param.vlpf),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201F 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201F_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201F_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.avob.param.bw),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201F 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201F_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201F_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.avob.param.jgn),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201F 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201F_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201F_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.avob.param.bw2),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201F 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201F_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201F_0C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.avob.param.damp),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201F 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201F_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201F_0D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.avob.param.damp2),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201F 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201F_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201F_0E_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.avob.param.fil1),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x201F 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_201F_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_201F_0F_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.avob.param.fil2),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },


};


const inter_object_desc_t SDO_2020[] =
{
    //0x2020 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2020[0],
		.value     = 0x04,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2020_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].seq.home),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(app_servo_home_param_t), 
		.callback = sdo_default_callback,
	
    }, 
    //0x2020 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2020_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2020_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.home.param.home_delay_tim),
		.attr.ulim      = 0x00007FFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 1600, 
		.callback = sdo_default_callback,
    },
    //0x2020 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2020_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2020_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.home.param.stall_trq_rat),
		.attr.ulim      = 0x00007FFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 409, 
		.callback = sdo_default_callback,
    },
    //0x2020 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2020_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2020_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.home.param.stall_jdg_tim),
		.attr.ulim      = 0x00007FFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 3200, 
		.callback = sdo_default_callback,
    },
    //0x2020 04
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2020_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2020_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.home.param.stall_spd_lim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
};

const inter_object_desc_t SDO_2021[] =
{
    //0x2021 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2021[0],
		.value     = 0x0D,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2021_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].pre.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(app_servo_home_param_t), 
		.callback = sdo_default_callback,
	
    }, 
    //0x2021 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2021_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2021_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.param.maskflag.all),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0, 
		.callback = sdo_default_callback,
    },
    //0x2021 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2021_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2021_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.param.pre_lim),
		.attr.ulim      = 0x0000FFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0, 
		.callback = sdo_default_callback,
    },
    //0x2021 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2021_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2021_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.param.kpp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2021 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2021_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2021_04_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.param.kip),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2021 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2021_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2021_05_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.param.kdp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2021 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2021_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2021_06_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.param.fre),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2021_06_callback,
    },
    //0x2021 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2021_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2021_07_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.param.zeta),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2021_07_callback,
    },
    //0x2021 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2021_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2021_08_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.param.cmd_lpf_tf),
		.attr.ulim      = 214748,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2021_08_callback,
    },
    //0x2021 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2021_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2021_09_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.param.cmd_rmp_tf),
		.attr.ulim      = 214748,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2021_09_callback,
    },
    //0x2021 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2021_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2021_0A_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.param.err_ulim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0064, 
		.callback = sdo_default_callback,
    },
    //0x2021 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2021_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2021_0B_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.param.err_llim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0064,
		.callback = sdo_default_callback,
    },
    //0x2021 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2021_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2021_0C_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.param.acc_lpf_tf),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x01F4,
		.callback = sdo_2021_0C_callback,
    },
    //0x2021 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2021_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2021_0D_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.param.vel_lpf),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x03E8,
		.callback = sdo_2021_0D_callback,
    },
};

const inter_object_desc_t SDO_2022[] =
{
    //0x2022 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2022[0],
		.value     = 0x03,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2022_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].seq.pd_task.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(app_pd_task_param_t), 
		.callback = sdo_default_callback,
	
    }, 
    //0x2022 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2022_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2022_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.pd_task.param.mask.all),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2022 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2022_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2022_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.pd_task.param.delay_time),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2022 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2022_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2022_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.pd_task.param.mipa_cur_ref),
		.attr.ulim      = 0x00000064,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0, 
		.callback = sdo_2022_03_callback,
    },


};

const inter_object_desc_t SDO_2023[] =
{
    //0x2023 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2023[0],
		.value     = 0x03,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2022_00_ADDR,
		.attr.ram_addr  = 0,//((uint32_t)&gservo_driver.servo_object[0].seq.pd_task.param),
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = sizeof(ifctrl_param_t), 
		.callback = sdo_default_callback,
	
    }, 
    //0x2023 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2023_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2023_01_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].ift.param.ir),
		.attr.ulim      = 0x00000064,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2022_03_callback,
    },
    //0x2023 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2023_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2023_02_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].ift.param.wr),
		.attr.ulim      = 0x00000064,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2023_02_callback,
    },
    //0x2023 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2023_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = OBJ_MEM_2023_03_ADDR,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].ift.param.ramp_tf),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0, 
		.callback = sdo_2023_03_callback,
    },


};


const inter_object_desc_t SDO_3000[] =
{
    //0x3000 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3000[0],
		.value     = 0x1F,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x03, 
		.callback = pdo_default_callback,
	
    }, 
    //0x3000 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].control_word_temp.all),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
    //0x3000 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3000_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].status_word),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
    //0x3000 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].cmd_app_id_tmp),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
    //0x3000 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.user_mode_ex),
		.attr.ulim      = 0x0000007F,
		.attr.llim      = 0xFFFFFF80,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
    //0x3000 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3000_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.pos_demand),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
    //0x3000 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3000_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.pos_act_inl),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
    //0x3000 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3000_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.pos_act),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
    //0x3000 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3000_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.mot_spd),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
    //0x3000 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.spd_ref_can_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3000_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.spd_act),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.trq_ref_can_tmp),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0xFFFF8000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3000_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.trq_out),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0xFFFF8000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3000_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.trq_act),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0xFFFF8000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3000_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.cur_act),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0xFFFF8000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3000_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.vbus),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.pos_stop_ref_can_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.vmax_ref_can_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.vel_stop_ref_can_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.acc_ref_can_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 14
    {   
        .subindex  = 0x14,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_14[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.dec_ref_can_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 15
    {   
        .subindex  = 0x15,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_15[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.qs_dec_can_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 16
    {   
        .subindex  = 0x16,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_16[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.trq_acc_can_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 17
    {   
        .subindex  = 0x17,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_17[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.hm_spd_search_sw_can_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 18
    {   
        .subindex  = 0x18,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_18[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.hm_acc_can_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 19
    {   
        .subindex  = 0x19,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_19[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.pos_offset_can_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 1A
    {   
        .subindex  = 0x1A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_1A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.spd_offset_can_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 1B
    {   
        .subindex  = 0x1B,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_1B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.trq_offset_can_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 1C
    {   
        .subindex  = 0x1C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3000_1C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.var.pos_err),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 1D
    {   
        .subindex  = 0x1D,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3000_1D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.var.io_input),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 1E
    {   
        .subindex  = 0x1E,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_1E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.var.io_output_ex_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
	//0x3000 1F
    {   
        .subindex  = 0x1F,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_1F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.var.io_output_in_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
};

const inter_object_desc_t SDO_3001[] =
{
    //0x3001 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3001[0],
		.value     = 0x0F,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x10, 
		.callback = pdo_default_callback,
	
    }, 
    //0x3001 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3001_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].pos_adjr_tmp),
		.attr.ulim      = 0xC8,
		.attr.llim      = -0xC8,
		.attr.default_value = 0x00, 
		.callback = sdo_3001_Percent_to_Cur_callback,
	
    }, 
    //0x3001 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3001_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].jrate_ref_tmp),
		.attr.ulim      = 0xC8,
		.attr.llim      = -0xC8,
		.attr.default_value = 0x00, 
		.callback = sdo_3001_Percent_to_SPD_callback,
	
    },
    //0x3001 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3001_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].udr_tmp),
		.attr.ulim      = 0xC8,
		.attr.llim      = -0xC8,
		.attr.default_value = 0x00, 
		.callback = sdo_3001_Percent_to_Vol_callback,
	
    },
    //0x3001 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3001_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].uqr_tmp),
		.attr.ulim      = 0xC8,
		.attr.llim      = -0xC8,
		.attr.default_value = 0x00, 
		.callback = sdo_3001_Percent_to_Vol_callback,
	
    },
    //0x3001 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3001_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].uar_tmp),
		.attr.ulim      = 0xC8,
		.attr.llim      = -0xC8,
		.attr.default_value = 0x00, 
		.callback = sdo_3001_Percent_to_Vol_callback,
	
    },
    //0x3001 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3001_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].ubr_tmp),
		.attr.ulim      = 0xC8,
		.attr.llim      = -0xC8,
		.attr.default_value = 0x00, 
		.callback = sdo_3001_Percent_to_Vol_callback,
	
    },
    //0x3001 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3001_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].ucr_tmp),
		.attr.ulim      = 0xC8,
		.attr.llim      = -0xC8,
		.attr.default_value = 0x00, 
		.callback = sdo_3001_Percent_to_Vol_callback,
	
    },
    //0x3001 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3001_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].idr_tmp),
		.attr.ulim      = 0xC8,
		.attr.llim      = -0xC8,
		.attr.default_value = 0x00, 
		.callback = sdo_3001_Percent_to_Cur_callback,
	
    },
    //0x3001 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3001_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].iqr_tmp),
		.attr.ulim      = 0xC8,
		.attr.llim      = -0xC8,
		.attr.default_value = 0x00, 
		.callback = sdo_3001_Percent_to_Cur_callback,
	
    },
    //0x3001 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3001_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].spdr_tmp),
		.attr.ulim      = 0xC8,
		.attr.llim      = -0xC8,
		.attr.default_value = 0x00, 
		.callback = sdo_3001_Percent_to_SPD_callback,
	
    },
    //0x3001 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3001_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].pos_stop_ref_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x3001 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3001_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].vel_stop_ref_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x3001 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3001_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].vmax_ref_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x3001 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3001_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].acc_ref_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x3001 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3001_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].dec_ref_tmp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x3001 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3001_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].pre_ref_tmp),
		.attr.ulim      = 0xC8,
		.attr.llim      = -0xC8,
		.attr.default_value = 0x00, 
		.callback = sdo_3001_Percent_to_SPD_callback,
	
    },
};


const inter_object_desc_t SDO_3002[] =
{
    //0x3002 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3002[0],
		.value     = 0x0F,
		.attr.default_value = 0x0F, 
		.callback = pdo_default_callback,
    }, 
    //0x3002 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3002_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.ia_in),
		.callback = pdo_default_callback,
    }, 
    //0x3002 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3002_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.ib_in),
		.callback = pdo_default_callback,
    }, 
    //0x3002 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3002_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.ic_in),
		.callback = pdo_default_callback,
    }, 
    //0x3002 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3002_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.ia),
		.callback = pdo_default_callback,
    },
    //0x3002 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3002_05[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.ib),
		.callback = pdo_default_callback,
    },
    //0x3002 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3002_06[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.ic),
		.callback = pdo_default_callback,
    },
    //0x3002 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3002_07[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.vdc_in),
		.callback = pdo_default_callback,
    }, 
    //0x3002 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3002_08[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.vdc),
		.callback = pdo_default_callback,
    },
    //0x3002 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3002_09[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.ana_in),
		.callback = pdo_default_callback,
    }, 
    //0x3002 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3002_0A[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.ana_value),
		.callback = pdo_default_callback,
    },
    //0x3002 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3002_0B[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.chip_temp),
		.callback = pdo_default_callback,
    },
    //0x3002 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3002_0C[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.mos_temp),
		.callback = pdo_default_callback,
    },
	//0x3002 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3002_0D[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.mos_temp_in),
		.callback = pdo_default_callback,
    },
	//0x3002 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3002_0E[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.pre_in),
		.callback = pdo_default_callback,
    },
	//0x3002 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3002_0F[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.pre_val),
		.callback = pdo_default_callback,
    },
};


const inter_object_desc_t SDO_3003[] =
{
    //0x3003 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3003[0],
		.value     = 0x0E,
		.attr.default_value = 0x0E, 
		.callback = pdo_default_callback,
    }, 
    //0x3003 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3003_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.pos_in),
		.callback = pdo_default_callback,
    }, 
    //0x3003 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3003_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.elec_pos),
		.callback = pdo_default_callback,
    }, 
    //0x3003 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3003_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.dif_spd),
		.callback = pdo_default_callback,
    }, 
    //0x3003 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3003_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.mot_spd),
		.callback = pdo_default_callback,
    },
    //0x3003 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER64,
        .bitlength = 64,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3003_05[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.acc_enc_fb),
		.callback = pdo_default_callback,
    },
    //0x3003 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3003_06[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.pos2),
		.callback = pdo_default_callback,
    },
    //0x3003 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER64,
        .bitlength = 64,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3003_07[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.acc_enc_fb2),
		.callback = pdo_default_callback,
    },
    //0x3003 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3003_08[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.pos2_com),
		.callback = pdo_default_callback,
    },
    //0x3003 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3003_09[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.pos2_org),
		.callback = pdo_default_callback,
    },
	//0x3003 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3003_0A[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.pos3_com),
		.callback = pdo_default_callback,
    },
    //0x3003 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3003_0B[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.pos3_org),
		.callback = pdo_default_callback,
    },
	//0x3003 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3003_0C[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.pos3),
		.callback = pdo_default_callback,
    },
	//0x3003 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER64,
        .bitlength = 64,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3003_0D[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.acc_enc_fb3),
		.callback = pdo_default_callback,
    },
	//0x3003 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3003_0E[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.pos2_mul),
		.callback = pdo_default_callback,
    },
};

const inter_object_desc_t SDO_3004[] =
{
    //0x3004 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3004[0],
		.value     = 0x04,
		.attr.default_value = 0x03, 
		.callback = pdo_default_callback,
    }, 
    //0x3004 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3004_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.alarm_flag.all),
		.callback = pdo_default_callback,
    }, 
    //0x3004 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3004_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.alarm),
		.callback = pdo_default_callback,
    }, 
    //0x3004 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3004_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.erro_code),
		.callback = pdo_default_callback,
    }, 
    //0x3004 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3004_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.enc_stat),
		.callback = pdo_default_callback,
    }, 
};

const inter_object_desc_t SDO_3005[] =
{
    //0x3005 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3005[0],
		.value     = 0x03,
		.attr.default_value = 0x03, 
		.callback = pdo_default_callback,
    }, 
    //0x3005 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3005_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.pwr.soft_start_flag),
		.callback = pdo_default_callback,
    }, 
    //0x3005 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3005_02[0],
        .attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.pwr.ex_brake_disc_flag),
		.attr.ulim      = 0x00000001,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
    //0x3005 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3005_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.pwr.brake_hold_flag),
		.attr.ulim      = 0x00000001,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = pdo_default_callback,
    },
};

const inter_object_desc_t SDO_3006[] =
{
    //0x3006 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3006[0],
		.value     = 0x01,
		.attr.default_value = 0x01, 
		.callback = pdo_default_callback,
    }, 
    //0x3006 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3006_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.db.db_on_flag),
		.callback = pdo_default_callback,
    },

};

const inter_object_desc_t SDO_3007[] =
{
    //0x3007 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3007[0],
		.value     = 0x04,
		.attr.default_value = 0x04, 
		.callback = pdo_default_callback,
    }, 
    //0x3007 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3007_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.lpf.id_in),
		.callback = pdo_default_callback,
    }, 
    //0x3007 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3007_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.lpf.iq_in),
		.callback = pdo_default_callback,
    }, 
    //0x3007 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3007_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.lpf.id_out),
		.callback = pdo_default_callback,
    }, 
    //0x3007 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3007_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.lpf.iq_out),
		.callback = pdo_default_callback,
    },

};

const inter_object_desc_t SDO_3008[] =
{
    //0x3008 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3008[0],
		.value     = 0x0a,
		.attr.default_value = 0x0a, 
		.callback = pdo_default_callback,
    }, 
    //0x3008 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3008_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.id_fed),
		.callback = pdo_default_callback,
    }, 
    //0x3008 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3008_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.iq_fed),
		.callback = pdo_default_callback,
    }, 
    //0x3008 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3008_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ud),
		.callback = pdo_default_callback,
    }, 
    //0x3008 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3008_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.uq),
		.callback = pdo_default_callback,
    },
    //0x3008 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3008_05[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.cobs.id_in),
		.callback = pdo_default_callback,
    },
    //0x3008 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3008_06[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.cobs.idobs_fre),
		.callback = pdo_default_callback,
    },
    //0x3008 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3008_07[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.cobs.id_out),
		.callback = pdo_default_callback,
    },
    //0x3008 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3008_08[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.cobs.iq_in),
		.callback = pdo_default_callback,
    },
    //0x3008 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3008_09[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.cobs.iqobs_fre),
		.callback = pdo_default_callback,
    },
    //0x3008 0a
    {   
        .subindex  = 0x0a,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3008_0A[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.cobs.iq_out),
		.callback = pdo_default_callback,
    },
};


const inter_object_desc_t SDO_3009[] =
{
    //0x3009 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3009[0],
		.value     = 0x06,
		.attr.default_value = 0x06, 
		.callback = pdo_default_callback,
    }, 
    //0x3009 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3009_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.svpwm.sec_num),
		.callback = pdo_default_callback,
    },
    //0x3009 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3009_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.svpwm.ta),
		.callback = pdo_default_callback,
    }, 
    //0x3009 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3009_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.svpwm.tb),
		.callback = pdo_default_callback,
    }, 
	//0x3009 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3009_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.svpwm.tc),
		.callback = pdo_default_callback,
    }, 
	//0x3009 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3009_05[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.svpwm.v_alpha),
		.callback = pdo_default_callback,
    },

	//0x3009 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3009_06[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.svpwm.v_beta),
		.callback = pdo_default_callback,
    },

};

const inter_object_desc_t SDO_300B[] =
{
    //0x300B 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300B[0],
		.value     = 0x03,
		.attr.default_value = 0x03, 
		.callback = pdo_default_callback,
    }, 
    //0x300B 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300B_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.dtcp.dcu),
		.callback = pdo_default_callback,
    }, 
    //0x300B 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300B_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.dtcp.dcv),
		.callback = pdo_default_callback,
    }, 
    //0x300B 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300B_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.dtcp.dcw),
		.callback = pdo_default_callback,
    }, 


};

const inter_object_desc_t SDO_300C[] =
{
    //0x300C 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300C[0],
		.value     = 0x09,
		.attr.default_value = 0x09, 
		.callback = pdo_default_callback,
    }, 
    //0x300C 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300C_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.ud.s[1]),
		.callback = pdo_default_callback,
    }, 
    //0x300C 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300C_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.uq.s[1]),
		.callback = pdo_default_callback,
    }, 
    //0x300C 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300C_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.v_root),
		.callback = pdo_default_callback,
    }, 
    //0x300C 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300C_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.verr),
		.callback = pdo_default_callback,
    }, 
    //0x300C 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300C_05[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.kpout),
		.callback = pdo_default_callback,
    }, 
    //0x300C 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300C_06[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.kiout.l),
		.callback = pdo_default_callback,
    }, 
    //0x300C 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300C_07[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.idc),
		.callback = pdo_default_callback,
    }, 
    //0x300C 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300C_08[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.iqr_max_out),
		.callback = pdo_default_callback,
    },
    //0x300C 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300C_09[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.fwk.v_max),
		.callback = pdo_default_callback,
    }, 
};

const inter_object_desc_t SDO_300D[] =
{
    //0x300D 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300D[0],
		.value     = 0x04,
		.attr.default_value = 0x04, 
		.callback = pdo_default_callback,
    }, 
    //0x300D 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300D_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.ramp_out),
		.callback = pdo_default_callback,
    }, 
    //0x300D 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300D_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.var[0].in),
		.callback = pdo_default_callback,
    }, 
    //0x300D 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300D_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.var[0].out),
		.callback = pdo_default_callback,
    }, 
    //0x300D 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300D_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.var[1].out),
		.callback = pdo_default_callback,
    },

};


const inter_object_desc_t SDO_300E[] =
{
    //0x300E 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300E[0],
		.value     = 0x09,
		.attr.default_value = 0x09, 
		.callback = pdo_default_callback,
    }, 
    //0x300E 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300E_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.spd_fb),
		.callback = pdo_default_callback,
    },
    //0x300E 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300E_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.spd_ref),
		.callback = pdo_default_callback,
    }, 
    //0x300E 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300E_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.spd_err),
		.callback = pdo_default_callback,
    }, 
    //0x300E 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300E_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.sw_flag),
		.callback = pdo_default_callback,
    }, 
	//0x300E 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300E_05[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.ki_on),
		.callback = pdo_default_callback,
    }, 
	//0x300E 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300E_06[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.lim_on),
		.callback = pdo_default_callback,
    },
	//0x300E 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300E_07[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.tqr),
		.callback = pdo_default_callback,
    },
	//0x300E 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300E_08[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.kv_act),
		.callback = pdo_default_callback,
    },
	//0x300E 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300E_09[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.ki_act),
		.callback = pdo_default_callback,
    },
};


const inter_object_desc_t SDO_300F[] =
{
    //0x300F 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300F[0],
		.value     = 0x07,
		.attr.default_value = 0x07, 
		.callback = pdo_default_callback,
    }, 
    //0x300F 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300F_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.var[0].in),
		.callback = pdo_default_callback,
    }, 
    //0x300F 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300F_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.var[0].out),
		.callback = pdo_default_callback,
    }, 
    //0x300F 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300F_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.var[1].out),
		.callback = pdo_default_callback,
    }, 
    //0x300F 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300F_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.var[2].out),
		.callback = pdo_default_callback,
    },
    //0x300F 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300F_05[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.var[3].out),
		.callback = pdo_default_callback,
    }, 
    //0x300F 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300F_06[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.var[4].out),
		.callback = pdo_default_callback,
    }, 
    //0x300F 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_300F_07[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.var[5].out),
		.callback = pdo_default_callback,
    },
};

const inter_object_desc_t SDO_3010[] =
{
    //0x3010 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3010[0],
		.value     = 0x06,
		.attr.default_value = 0x06, 
		.callback = pdo_default_callback,
    }, 
    //0x3010 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3010_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.maf_var.maf_in),
		.callback = pdo_default_callback,
    },
    //0x3010 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3010_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.maf_var.maf_out),
		.callback = pdo_default_callback,
    }, 
    //0x3010 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3010_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.iir_var[0].in),
		.callback = pdo_default_callback,
    }, 
	//0x3010 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3010_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.iir_var[0].out),
		.callback = pdo_default_callback,
    }, 
	//0x3010 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3010_05[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.iir_var[1].out),
		.callback = pdo_default_callback,
    },
	//0x3010 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3010_06[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.iir_var[2].out),
		.callback = pdo_default_callback,
    },

};

const inter_object_desc_t SDO_3011[] =
{
    //0x3011 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3011[0],
		.value     = 0x0F,
		.attr.default_value = 0x0F, 
		.callback = pdo_default_callback,
    }, 
    //0x3011 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER64,
        .bitlength = 64,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3011_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.perro),
		.callback = pdo_default_callback,
    },
    //0x3011 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER64,
        .bitlength = 64,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3011_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.pos_ref_acc),
		.callback = pdo_default_callback,
    }, 
    //0x3011 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER64,
        .bitlength = 64,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3011_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.pos_fb_acc),
		.callback = pdo_default_callback,
    }, 
	//0x3011 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3011_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.pos_ref),
		.callback = pdo_default_callback,
    }, 
	//0x3011 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3011_05[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.pos_fb),
		.callback = pdo_default_callback,
    },
	//0x3011 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3011_06[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.spdr),
		.callback = pdo_default_callback,
    },
	//0x3011 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3011_07[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.spd_diff),
		.callback = pdo_default_callback,
    },
	//0x3011 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3011_08[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.kp_act),
		.callback = pdo_default_callback,
    },
	//0x3011 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3011_09[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.kp_lst),
		.callback = pdo_default_callback,
    },
	//0x3011 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3011_0A[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.kp_out),
		.callback = pdo_default_callback,
    },
	//0x3011 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3011_0B[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.kd_out),
		.callback = pdo_default_callback,
    },
	//0x3011 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3011_0C[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.kp_cnt),
		.callback = pdo_default_callback,
    },
	//0x3011 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3011_0D[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.kp_sw_flag),
		.callback = pdo_default_callback,
    },
	//0x3011 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3011_0E[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.kp_sw_ex),
		.callback = pdo_default_callback,
    },
	//0x3011 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3011_0F[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.spd_pu),
		.callback = pdo_default_callback,
    },
};




const inter_object_desc_t SDO_3012[] =
{
    //0x3012 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3012[0],
		.value     = 0x02,
		.attr.default_value = 0x02, 
		.callback = pdo_default_callback,
    }, 
    //0x3012 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3012_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.spdff),
		.callback = pdo_default_callback,
    },
    //0x3012 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3012_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.trqff),
		.callback = pdo_default_callback,
    }, 

};

const inter_object_desc_t SDO_3013[] =
{
    //0x3013 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3013[0],
		.value     = 0x0C,
		.attr.default_value = 0x0C, 
		.callback = pdo_default_callback,
    }, 
    //0x3013 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3013_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.pcmda),
		.callback = pdo_default_callback,
    },
    //0x3013 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3013_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.pcmdb),
		.callback = pdo_default_callback,
    }, 
    //0x3013 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3013_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.vcmda),
		.callback = pdo_default_callback,
    }, 
	//0x3013 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3013_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.vcmdb),
		.callback = pdo_default_callback,
    }, 
	//0x3013 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3013_05[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.plsin),
		.callback = pdo_default_callback,
    },
	//0x3013 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3013_06[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.plsout),
		.callback = pdo_default_callback,
    },
    //0x3013 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3013_07[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.perra.per32s),
		.callback = pdo_default_callback,
    },
    //0x3013 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3013_08[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.perra.per32a),
		.callback = pdo_default_callback,
    }, 
    //0x3013 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3013_09[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.perra.per32sx),
		.callback = pdo_default_callback,
    }, 
	//0x3013 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3013_0A[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.perra.per32ax),
		.callback = pdo_default_callback,
    }, 
	//0x3013 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3013_0B[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.perra.per32mx),
		.callback = pdo_default_callback,
    },
	//0x3013 0C
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3013_0C[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.perrb),
		.callback = pdo_default_callback,
    },
};

const inter_object_desc_t SDO_3014[] =
{
    //0x3014 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3014[0],
		.value     = 0x0C,
		.attr.default_value = 0x0C, 
		.callback = pdo_default_callback,
    }, 
    //0x3014 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3014_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.pcmda),
		.callback = pdo_default_callback,
    },
    //0x3014 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3014_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.pcmdb),
		.callback = pdo_default_callback,
    }, 
    //0x3014 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3014_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.vcmda),
		.callback = pdo_default_callback,
    }, 
	//0x3014 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3014_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.vcmdb),
		.callback = pdo_default_callback,
    }, 
	//0x3014 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3014_05[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.plsin),
		.callback = pdo_default_callback,
    },
	//0x3014 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3014_06[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.plsout),
		.callback = pdo_default_callback,
    },
    //0x3014 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3014_07[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.perra.per32s),
		.callback = pdo_default_callback,
    },
    //0x3014 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3014_08[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.perra.per32a),
		.callback = pdo_default_callback,
    }, 
    //0x3014 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3014_09[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.perra.per32sx),
		.callback = pdo_default_callback,
    }, 
	//0x3014 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3014_0A[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.perra.per32ax),
		.callback = pdo_default_callback,
    }, 
	//0x3014 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3014_0B[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.perra.per32mx),
		.callback = pdo_default_callback,
    },
	//0x3014 0C
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3014_0C[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.perrb),
		.callback = pdo_default_callback,
    },
};

const inter_object_desc_t SDO_3015[] =
{
    //0x3015 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3015[0],
		.value     = 0x03,
		.attr.default_value = 0x03, 
		.callback = pdo_default_callback,
    }, 
    //0x3015 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3015_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_task[0].pos_ref_acc),
		.callback = pdo_default_callback,
    },
    //0x3015 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3015_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_task[0].vel_ff_traj),
		.callback = pdo_default_callback,
    }, 
    //0x3015 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3015_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_task[0].trq_ff_traj),
		.callback = pdo_default_callback,
    }, 

};


const inter_object_desc_t SDO_3016[] =
{
    //0x3016 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3016[0],
		.value     = 0x05,
		.attr.default_value = 0x05, 
		.callback = pdo_default_callback,
    }, 
    //0x3016 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3016_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].jrat.mvfb),
		.callback = pdo_default_callback,
    },
    //0x3016 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3016_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].jrat.mtrf),
		.callback = pdo_default_callback,
    }, 
    //0x3016 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3016_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].jrat.jrate),
		.callback = pdo_default_callback,
    }, 
    //0x3016 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3016_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].jrat.sum1),
		.callback = pdo_default_callback,
    }, 
	//0x3016 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3016_05[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].jrat.msum1),
		.callback = pdo_default_callback,
    }, 

};

const inter_object_desc_t SDO_3017[] =
{
    //0x3017 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3017[0],
		.value     = 0x0B,
		.attr.default_value = 0x0B, 
		.callback = pdo_default_callback,
    }, 
    //0x3017 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3017_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.pre_ref),
		.callback = pdo_default_callback,
    },
    //0x3017 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3017_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.pre_fd),
		.callback = pdo_default_callback,
    }, 
    //0x3017 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3017_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.pre_err),
		.callback = pdo_default_callback,
    }, 
    //0x3017 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3017_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.kp_out.l[1]),
		.callback = pdo_default_callback,
    }, 
	//0x3017 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3017_05[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.ki_out.l[1]),
		.callback = pdo_default_callback,
    }, 
    //0x3017 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3017_06[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.kd_out.l[1]),
		.callback = pdo_default_callback,
    },
    //0x3017 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3017_07[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.pre_ctrl_out),
		.callback = pdo_default_callback,
    }, 
    //0x3017 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3017_08[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.cmd_lpf_out),
		.callback = pdo_default_callback,
    }, 
    //0x3017 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3017_09[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.cmd_rmp_out),
		.callback = pdo_default_callback,
    }, 
	//0x3017 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3017_0A[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.ki_llim),
		.callback = pdo_default_callback,
    }, 
	//0x3017 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3017_0B[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.ki_ulim),
		.callback = pdo_default_callback,
    },
	//0x3017 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3017_0C[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pre.vel_out_lpf),
		.callback = pdo_default_callback,
    },   
};


const inter_object_desc_t SDO_3018[] =
{
    //0x3018 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3018[0],
		.value     = 0x02,
		.attr.default_value = 0x02, 
		.callback = pdo_default_callback,
    }, 
    //0x3018 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3018_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.flux_adj_flag),
		.callback = pdo_default_callback,
    },
    //0x3018 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3018_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.flux_adj_start),
		.callback = pdo_default_callback,
    },
};

const inter_object_desc_t SDO_3019[] =
{
    //0x3019 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3019[0],
		.value     = 0x04,
		.attr.default_value = 0x02, 
		.callback = pdo_default_callback,
    }, 
    //0x3019 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3019_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.var.plim_flag),
		.callback = pdo_default_callback,
    },
    //0x3019 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3019_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.var.nlim_flag),
		.callback = pdo_default_callback,
    },
    //0x3019 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3019_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.var.io_max),
		.callback = pdo_default_callback,
    },
    //0x3019 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3019_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].io.var.io_output),
		.callback = pdo_default_callback,
    },
};

const inter_object_desc_t SDO_301A[] =
{
    //0x301A 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_301A[0],
		.value     = 0x04,
		.attr.default_value = 0x02, 
		.callback = pdo_default_callback,
    }, 
    //0x301A 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_301A_01[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.dob.spd_obs),
		.callback = pdo_default_callback,
    },
    //0x301A 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_301A_02[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.dob.dis_trq),
		.callback = pdo_default_callback,
    },
    //0x301A 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_301A_03[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.dob.dtrq_lpf),
		.callback = pdo_default_callback,
    },
    //0x301A 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_301A_04[0],
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.dob.dis_trq),
		.callback = pdo_default_callback,
    },
};

const inter_object_list_t object_list[] = 
{
	{0x1000,OTYPE_RECORD,(sizeof(SDO_1000) / sizeof(inter_object_desc_t) -1),&sdo_name_1000[0],&SDO_1000[0]},
    {0x1018,OTYPE_RECORD,(sizeof(SDO_1018) / sizeof(inter_object_desc_t) -1),&sdo_name_1018[0],&SDO_1018[0]},
    {0x1600,OTYPE_RECORD,(sizeof(SDO_1600) / sizeof(inter_object_desc_t) -1),&sdo_name_1600[0],&SDO_1600[0]}, 
	{0x1800,OTYPE_RECORD,(sizeof(SDO_1800) / sizeof(inter_object_desc_t) -1),&sdo_name_1800[0],&SDO_1800[0]},
	{0x1A00,OTYPE_RECORD,(sizeof(SDO_1A00) / sizeof(inter_object_desc_t) -1),&sdo_name_1A00[0],&SDO_1A00[0]}, 

	{0x1700,OTYPE_RECORD,(sizeof(SDO_1700) / sizeof(inter_object_desc_t) -1),&sdo_name_1600[0],&SDO_1700[0]}, 
	{0x1900,OTYPE_RECORD,(sizeof(SDO_1900) / sizeof(inter_object_desc_t) -1),&sdo_name_1800[0],&SDO_1900[0]},
	{0x1B00,OTYPE_RECORD,(sizeof(SDO_1B00) / sizeof(inter_object_desc_t) -1),&sdo_name_1A00[0],&SDO_1B00[0]}, 

	{0x1C10,OTYPE_ARRAY, (sizeof(SDO_1C10) / sizeof(inter_object_desc_t) -1),&sdo_name_1C10[0],&SDO_1C10[0]}, 
	{0x1C11,OTYPE_ARRAY, (sizeof(SDO_1C11) / sizeof(inter_object_desc_t) -1),&sdo_name_1C11[0],&SDO_1C11[0]}, 
	{0x1C12,OTYPE_ARRAY, (sizeof(SDO_1C12) / sizeof(inter_object_desc_t) -1),&sdo_name_1C12[0],&SDO_1C12[0]}, 
    {0x1C13,OTYPE_ARRAY, (sizeof(SDO_1C13) / sizeof(inter_object_desc_t) -1),&sdo_name_1C13[0],&SDO_1C13[0]}, 

    {0x2000,OTYPE_RECORD,(sizeof(SDO_2000) / sizeof(inter_object_desc_t) -1),&sdo_name_2000[0],&SDO_2000[0]}, 
	{0x2001,OTYPE_RECORD,(sizeof(SDO_2001) / sizeof(inter_object_desc_t) -1),&sdo_name_2001[0],&SDO_2001[0]},
	{0x2002,OTYPE_RECORD,(sizeof(SDO_2002) / sizeof(inter_object_desc_t) -1),&sdo_name_2002[0],&SDO_2002[0]},
	{0x2003,OTYPE_RECORD,(sizeof(SDO_2003) / sizeof(inter_object_desc_t) -1),&sdo_name_2003[0],&SDO_2003[0]},
	{0x2004,OTYPE_RECORD,(sizeof(SDO_2004) / sizeof(inter_object_desc_t) -1),&sdo_name_2004[0],&SDO_2004[0]},
	{0x2005,OTYPE_RECORD,(sizeof(SDO_2005) / sizeof(inter_object_desc_t) -1),&sdo_name_2005[0],&SDO_2005[0]},
	{0x2006,OTYPE_RECORD,(sizeof(SDO_2006) / sizeof(inter_object_desc_t) -1),&sdo_name_2006[0],&SDO_2006[0]},
	{0x2007,OTYPE_RECORD,(sizeof(SDO_2007) / sizeof(inter_object_desc_t) -1),&sdo_name_2007[0],&SDO_2007[0]},
	{0x2008,OTYPE_RECORD,(sizeof(SDO_2008) / sizeof(inter_object_desc_t) -1),&sdo_name_2008[0],&SDO_2008[0]},
	{0x2009,OTYPE_RECORD,(sizeof(SDO_2009) / sizeof(inter_object_desc_t) -1),&sdo_name_2009[0],&SDO_2009[0]},
	{0x200A,OTYPE_RECORD,(sizeof(SDO_200A) / sizeof(inter_object_desc_t) -1),&sdo_name_200A[0],&SDO_200A[0]},
	{0x200B,OTYPE_RECORD,(sizeof(SDO_200B) / sizeof(inter_object_desc_t) -1),&sdo_name_200B[0],&SDO_200B[0]},
	{0x200C,OTYPE_RECORD,(sizeof(SDO_200C) / sizeof(inter_object_desc_t) -1),&sdo_name_200C[0],&SDO_200C[0]},
	{0x200D,OTYPE_RECORD,(sizeof(SDO_200D) / sizeof(inter_object_desc_t) -1),&sdo_name_200D[0],&SDO_200D[0]},
	{0x200E,OTYPE_RECORD,(sizeof(SDO_200E) / sizeof(inter_object_desc_t) -1),&sdo_name_200E[0],&SDO_200E[0]},
	{0x200F,OTYPE_RECORD,(sizeof(SDO_200F) / sizeof(inter_object_desc_t) -1),&sdo_name_200F[0],&SDO_200F[0]},
	{0x2010,OTYPE_RECORD,(sizeof(SDO_2010) / sizeof(inter_object_desc_t) -1),&sdo_name_2010[0],&SDO_2010[0]},
	{0x2012,OTYPE_RECORD,(sizeof(SDO_2012) / sizeof(inter_object_desc_t) -1),&sdo_name_2012[0],&SDO_2012[0]},
	{0x2013,OTYPE_RECORD,(sizeof(SDO_2013) / sizeof(inter_object_desc_t) -1),&sdo_name_2013[0],&SDO_2013[0]},
	{0x2014,OTYPE_RECORD,(sizeof(SDO_2014) / sizeof(inter_object_desc_t) -1),&sdo_name_2014[0],&SDO_2014[0]},
	{0x2015,OTYPE_RECORD,(sizeof(SDO_2015) / sizeof(inter_object_desc_t) -1),&sdo_name_2015[0],&SDO_2015[0]},
	{0x2016,OTYPE_RECORD,(sizeof(SDO_2016) / sizeof(inter_object_desc_t) -1),&sdo_name_2016[0],&SDO_2016[0]},
	{0x2017,OTYPE_RECORD,(sizeof(SDO_2017) / sizeof(inter_object_desc_t) -1),&sdo_name_2017[0],&SDO_2017[0]},
	{0x2018,OTYPE_RECORD,(sizeof(SDO_2018) / sizeof(inter_object_desc_t) -1),&sdo_name_2018[0],&SDO_2018[0]},
	{0x2019,OTYPE_RECORD,(sizeof(SDO_2019) / sizeof(inter_object_desc_t) -1),&sdo_name_2019[0],&SDO_2019[0]},
	{0x201A,OTYPE_RECORD,(sizeof(SDO_201A) / sizeof(inter_object_desc_t) -1),&sdo_name_201A[0],&SDO_201A[0]},
	{0x201B,OTYPE_RECORD,(sizeof(SDO_201B) / sizeof(inter_object_desc_t) -1),&sdo_name_201B[0],&SDO_201B[0]},
	{0x201C,OTYPE_RECORD,(sizeof(SDO_201C) / sizeof(inter_object_desc_t) -1),&sdo_name_201C[0],&SDO_201C[0]},
	{0x201D,OTYPE_RECORD,(sizeof(SDO_201D) / sizeof(inter_object_desc_t) -1),&sdo_name_201D[0],&SDO_201D[0]},
    {0x201E,OTYPE_RECORD,(sizeof(SDO_201E) / sizeof(inter_object_desc_t) -1),&sdo_name_201E[0],&SDO_201E[0]},
	{0x201F,OTYPE_RECORD,(sizeof(SDO_201F) / sizeof(inter_object_desc_t) -1),&sdo_name_201F[0],&SDO_201F[0]},
    {0x2020,OTYPE_RECORD,(sizeof(SDO_2020) / sizeof(inter_object_desc_t) -1),&sdo_name_2020[0],&SDO_2020[0]},
    {0x2021,OTYPE_RECORD,(sizeof(SDO_2021) / sizeof(inter_object_desc_t) -1),&sdo_name_2021[0],&SDO_2021[0]},
    {0x2022,OTYPE_RECORD,(sizeof(SDO_2022) / sizeof(inter_object_desc_t) -1),&sdo_name_2022[0],&SDO_2022[0]},
    {0x2023,OTYPE_RECORD,(sizeof(SDO_2023) / sizeof(inter_object_desc_t) -1),&sdo_name_2023[0],&SDO_2023[0]},


	{0x3000,OTYPE_RECORD,(sizeof(SDO_3000) / sizeof(inter_object_desc_t) -1),&sdo_name_3000[0],&SDO_3000[0]},
	{0x3001,OTYPE_RECORD,(sizeof(SDO_3001) / sizeof(inter_object_desc_t) -1),&sdo_name_3001[0],&SDO_3001[0]},
	{0x3002,OTYPE_RECORD,(sizeof(SDO_3002) / sizeof(inter_object_desc_t) -1),&sdo_name_3002[0],&SDO_3002[0]},
	{0x3003,OTYPE_RECORD,(sizeof(SDO_3003) / sizeof(inter_object_desc_t) -1),&sdo_name_3003[0],&SDO_3003[0]},
	{0x3004,OTYPE_RECORD,(sizeof(SDO_3004) / sizeof(inter_object_desc_t) -1),&sdo_name_3004[0],&SDO_3004[0]},
	{0x3005,OTYPE_RECORD,(sizeof(SDO_3005) / sizeof(inter_object_desc_t) -1),&sdo_name_3005[0],&SDO_3005[0]},
	{0x3006,OTYPE_RECORD,(sizeof(SDO_3006) / sizeof(inter_object_desc_t) -1),&sdo_name_3006[0],&SDO_3006[0]},
	{0x3007,OTYPE_RECORD,(sizeof(SDO_3007) / sizeof(inter_object_desc_t) -1),&sdo_name_3006[0],&SDO_3007[0]},
	{0x3008,OTYPE_RECORD,(sizeof(SDO_3008) / sizeof(inter_object_desc_t) -1),&sdo_name_3008[0],&SDO_3008[0]},
	{0x3009,OTYPE_RECORD,(sizeof(SDO_3009) / sizeof(inter_object_desc_t) -1),&sdo_name_3009[0],&SDO_3009[0]},
    {0x300B,OTYPE_RECORD,(sizeof(SDO_300B) / sizeof(inter_object_desc_t) -1),&sdo_name_300B[0],&SDO_300B[0]},
    {0x300C,OTYPE_RECORD,(sizeof(SDO_300C) / sizeof(inter_object_desc_t) -1),&sdo_name_300C[0],&SDO_300C[0]},
	{0x300D,OTYPE_RECORD,(sizeof(SDO_300D) / sizeof(inter_object_desc_t) -1),&sdo_name_300D[0],&SDO_300D[0]},
	{0x300E,OTYPE_RECORD,(sizeof(SDO_300E) / sizeof(inter_object_desc_t) -1),&sdo_name_300E[0],&SDO_300E[0]},
	{0x300F,OTYPE_RECORD,(sizeof(SDO_300F) / sizeof(inter_object_desc_t) -1),&sdo_name_300F[0],&SDO_300F[0]},
	{0x3010,OTYPE_RECORD,(sizeof(SDO_3010) / sizeof(inter_object_desc_t) -1),&sdo_name_3010[0],&SDO_3010[0]},
	{0x3011,OTYPE_RECORD,(sizeof(SDO_3011) / sizeof(inter_object_desc_t) -1),&sdo_name_3011[0],&SDO_3011[0]},
	{0x3012,OTYPE_RECORD,(sizeof(SDO_3012) / sizeof(inter_object_desc_t) -1),&sdo_name_3012[0],&SDO_3012[0]},
	{0x3013,OTYPE_RECORD,(sizeof(SDO_3013) / sizeof(inter_object_desc_t) -1),&sdo_name_3013[0],&SDO_3013[0]},
	{0x3014,OTYPE_RECORD,(sizeof(SDO_3014) / sizeof(inter_object_desc_t) -1),&sdo_name_3014[0],&SDO_3014[0]},
	{0x3015,OTYPE_RECORD,(sizeof(SDO_3015) / sizeof(inter_object_desc_t) -1),&sdo_name_3015[0],&SDO_3015[0]},
	{0x3016,OTYPE_RECORD,(sizeof(SDO_3016) / sizeof(inter_object_desc_t) -1),&sdo_name_3016[0],&SDO_3016[0]},
    {0x3017,OTYPE_RECORD,(sizeof(SDO_3017) / sizeof(inter_object_desc_t) -1),&sdo_name_3017[0],&SDO_3017[0]},
    {0x3018,OTYPE_RECORD,(sizeof(SDO_3018) / sizeof(inter_object_desc_t) -1),&sdo_name_3018[0],&SDO_3018[0]},
    {0x3019,OTYPE_RECORD,(sizeof(SDO_3019) / sizeof(inter_object_desc_t) -1),&sdo_name_3019[0],&SDO_3019[0]},
    {0x301A,OTYPE_RECORD,(sizeof(SDO_301A) / sizeof(inter_object_desc_t) -1),&sdo_name_301A[0],&SDO_301A[0]},
};



const inter_object_table_t gobject_table = 
{
    .list = (inter_object_list_t*)&object_list,
    .maxnode = sizeof(object_list) / sizeof(inter_object_list_t),
};






