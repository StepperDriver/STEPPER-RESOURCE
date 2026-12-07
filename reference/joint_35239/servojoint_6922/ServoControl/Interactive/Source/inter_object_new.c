#include "inter_objtable.h"
#include "inter_obj_opfunc.h"
#include "inter_slave.h"
#include "app_servo_driver.h"

extern inter_slave_t      ginter_slave;
extern app_servo_driver_t gservo_driver;


static const char sdo_name_1800[]		= "TPDO_PARAM";
static const char sdo_name_1800_01[]    = "STATUS";
static const char sdo_name_1800_02[]    = "INTERVAL";
static const char sdo_name_1800_03[]    = "PERIOD";

static const char sdo_name_1A00[]		= "TPDO";
static const char sdo_name_1A00_00[]    = "Num_entries";

static const char sdo_name_1C13[]       = "PDO_Assignment";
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


static const char sdo_name_2002[]		= "ENC_PARAM";
static const char sdo_name_2002_01[]    = "Enc_type";
static const char sdo_name_2002_02[]    = "Enc_mask";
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

static const char sdo_name_2003[]		= "ALM_PARAM";
static const char sdo_name_2003_01[]    = "Alm_mask";
static const char sdo_name_2003_02[]    = "Tf_ol";
static const char sdo_name_2003_03[]    = "Tf_oc";
static const char sdo_name_2003_04[]    = "Kf_oc";
static const char sdo_name_2003_05[]    = "Kf_ol";
static const char sdo_name_2003_06[]    = "Kg_oc";
static const char sdo_name_2003_07[]    = "Kg_ol";
static const char sdo_name_2003_08[]    = "K_pu_to_real";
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

static const char sdo_name_2006[]		= "CUR_PARAM";
static const char sdo_name_2006_01[]    = "Cur_lpf_mask";
static const char sdo_name_2006_02[]    = "Cur_lpf_tfd";
static const char sdo_name_2006_03[]    = "Cur_lpf_tfq";
static const char sdo_name_2006_04[]    = "Cur_lpf_kfd";
static const char sdo_name_2006_05[]    = "Cur_lpf_kfq";
static const char sdo_name_2006_06[]    = "Cur_ctrl_dc";
static const char sdo_name_2006_07[]    = "Cur_ctrl_fac";
static const char sdo_name_2006_08[]    = "Cur_ctrl_tid";
static const char sdo_name_2006_09[]    = "Cur_ctrl_tiq";
static const char sdo_name_2006_0A[]    = "Cur_ctrl_bwd";
static const char sdo_name_2006_0B[]    = "Cur_ctrl_bwq";
static const char sdo_name_2006_0C[]    = "Cur_ctrl_kpd";
static const char sdo_name_2006_0D[]    = "Cur_ctrl_kpq";
static const char sdo_name_2006_0E[]    = "Cur_ctrl_kid";
static const char sdo_name_2006_0F[]    = "Cur_ctrl_kiq";
static const char sdo_name_2006_10[]    = "Cur_ctrl_ukid";
static const char sdo_name_2006_11[]    = "Cur_ctrl_lkid";
static const char sdo_name_2006_12[]    = "Cur_ctrl_ukiq";
static const char sdo_name_2006_13[]    = "Cur_ctrl_lkiq";
static const char sdo_name_2006_14[]    = "Cur_ctrl_ukpd";
static const char sdo_name_2006_15[]    = "Cur_ctrl_lkpd";
static const char sdo_name_2006_16[]    = "Cur_ctrl_ukpq";
static const char sdo_name_2006_17[]    = "Cur_ctrl_lkpq";
static const char sdo_name_2006_18[]    = "Cur_tran_fac";
static const char sdo_name_2006_19[]    = "Cur_pwm_ulim";
static const char sdo_name_2006_1A[]    = "Cur_pwm_ulim";
static const char sdo_name_2006_1B[]    = "Cur_dcp_Tf";
static const char sdo_name_2006_1C[]    = "Cur_dcp_mask";
static const char sdo_name_2006_1D[]    = "Cur_dz_isw";
static const char sdo_name_2006_1E[]    = "Cur_dz_isp";
static const char sdo_name_2006_1F[]    = "Cur_dz_odlvl";
static const char sdo_name_2006_20[]    = "Cur_dz_slope";
static const char sdo_name_2006_21[]    = "Cur_dz_comp";
static const char sdo_name_2006_22[]    = "Cur_dz_ulim";
static const char sdo_name_2006_23[]    = "Cur_dz_llim";

static const char sdo_name_2007[]		= "CUR_OBJ_PARAM";
static const char sdo_name_2007_01[]    = "Cur_obj_mask";

static const char sdo_name_2008[]		= "VEL_FIL_PARAM";
static const char sdo_name_2008_01[]    = "Mask";
static const char sdo_name_2008_02[]    = "Ts";
static const char sdo_name_2008_03[]    = "Ramp_time";
static const char sdo_name_2008_04[]    = "Ramp_delta";
static const char sdo_name_2008_05[]    = "Fil0_sel";
static const char sdo_name_2008_06[]    = "Fil0_sel_lpf1";
static const char sdo_name_2008_07[]    = "Fil0_sel_lpf2";
static const char sdo_name_2008_08[]    = "Fil0_sel_nf";
static const char sdo_name_2008_09[]    = "Fil0_fn1";
static const char sdo_name_2008_0A[]    = "Fil0_fn2";
static const char sdo_name_2008_0B[]    = "Fil0_qx2";
static const char sdo_name_2008_0C[]    = "Fil0_fn_nch";
static const char sdo_name_2008_0D[]    = "Fil0_qx_nch";
static const char sdo_name_2008_0E[]    = "Fil0_gm_nch";
static const char sdo_name_2008_0F[]    = "Fil1_sel";
static const char sdo_name_2008_10[]    = "Fil1_sel_lpf1";
static const char sdo_name_2008_11[]    = "Fil1_sel_lpf2";
static const char sdo_name_2008_12[]    = "Fil1_sel_nf";
static const char sdo_name_2008_13[]    = "Fil1_fn1";
static const char sdo_name_2008_14[]    = "Fil1_fn2";
static const char sdo_name_2008_15[]    = "Fil1_qx2";
static const char sdo_name_2008_16[]    = "Fil1_fn_nch";
static const char sdo_name_2008_17[]    = "Fil1_qx_nch";
static const char sdo_name_2008_18[]    = "Fil1_gm_nch";


static const char sdo_name_2009[]		= "VEL_SW_PARAM";
static const char sdo_name_2009_01[]    = "Mode_sel";
static const char sdo_name_2009_02[]    = "Trq_level";
static const char sdo_name_2009_03[]    = "Spd_level";
static const char sdo_name_2009_04[]    = "Acc_level";
static const char sdo_name_2009_05[]    = "Pos_level";


static const char sdo_name_200A[]		= "VEL_CTRL_PARAM";
static const char sdo_name_200A_01[]    = "Ts";
static const char sdo_name_200A_02[]    = "Ki_keep";
static const char sdo_name_200A_03[]    = "Kfil_integral";
static const char sdo_name_200A_04[]    = "Fbw";
static const char sdo_name_200A_05[]    = "Ti";
static const char sdo_name_200A_06[]    = "Kv";
static const char sdo_name_200A_07[]    = "Ki";
static const char sdo_name_200A_08[]    = "Kv_ulim";
static const char sdo_name_200A_09[]    = "Kv_llim";
static const char sdo_name_200A_0A[]    = "Ki_ulim";
static const char sdo_name_200A_0B[]    = "Ki_llim";

static const char sdo_name_200B[]		= "VEL_FIL_PARAM";
static const char sdo_name_200B_01[]    = "Ts";
static const char sdo_name_200B_02[]    = "Fil0_sel";
static const char sdo_name_200B_03[]    = "Fil0_sel_lpf1";
static const char sdo_name_200B_04[]    = "Fil0_sel_lpf2";
static const char sdo_name_200B_05[]    = "Fil0_sel_nf";
static const char sdo_name_200B_06[]    = "Fil0_fn1";
static const char sdo_name_200B_07[]    = "Fil0_fn2";
static const char sdo_name_200B_08[]    = "Fil0_qx2";
static const char sdo_name_200B_09[]    = "Fil0_fn_nch";
static const char sdo_name_200B_0A[]    = "Fil0_qx_nch";
static const char sdo_name_200B_0B[]    = "Fil0_gm_nch";
static const char sdo_name_200B_0C[]    = "Fil1_sel";
static const char sdo_name_200B_0D[]    = "Fil1_sel_lpf1";
static const char sdo_name_200B_0E[]    = "Fil1_sel_lpf2";
static const char sdo_name_200B_0F[]    = "Fil1_sel_nf";
static const char sdo_name_200B_10[]    = "Fil1_fn1";
static const char sdo_name_200B_11[]    = "Fil1_fn2";
static const char sdo_name_200B_12[]    = "Fil1_qx2";
static const char sdo_name_200B_13[]    = "Fil1_fn_nch";
static const char sdo_name_200B_14[]    = "Fil1_qx_nch";
static const char sdo_name_200B_15[]    = "Fil1_gm_nch";
static const char sdo_name_200B_16[]    = "Fil2_sel";
static const char sdo_name_200B_17[]    = "Fil2_sel_lpf1";
static const char sdo_name_200B_18[]    = "Fil2_sel_lpf2";
static const char sdo_name_200B_19[]    = "Fil2_sel_nf";
static const char sdo_name_200B_1A[]    = "Fil2_fn1";
static const char sdo_name_200B_1B[]    = "Fil2_fn2";
static const char sdo_name_200B_1C[]    = "Fil2_qx2";
static const char sdo_name_200B_1D[]    = "Fil2_fn_nch";
static const char sdo_name_200B_1E[]    = "Fil2_qx_nch";
static const char sdo_name_200B_1F[]    = "Fil2_gm_nch";
static const char sdo_name_200B_20[]    = "Fil3_sel";
static const char sdo_name_200B_21[]    = "Fil3_sel_lpf1";
static const char sdo_name_200B_22[]    = "Fil3_sel_lpf2";
static const char sdo_name_200B_23[]    = "Fil3_sel_nf";
static const char sdo_name_200B_24[]    = "Fil3_fn1";
static const char sdo_name_200B_25[]    = "Fil3_fn2";
static const char sdo_name_200B_26[]    = "Fil3_qx2";
static const char sdo_name_200B_27[]    = "Fil3_fn_nch";
static const char sdo_name_200B_28[]    = "Fil3_qx_nch";
static const char sdo_name_200B_29[]    = "Fil3_gm_nch";
static const char sdo_name_200B_2A[]    = "Fil4_sel";
static const char sdo_name_200B_2B[]    = "Fil4_sel_lpf1";
static const char sdo_name_200B_2C[]    = "Fil4_sel_lpf2";
static const char sdo_name_200B_2D[]    = "Fil4_sel_nf";
static const char sdo_name_200B_2E[]    = "Fil4_fn1";
static const char sdo_name_200B_2F[]    = "Fil4_fn2";
static const char sdo_name_200B_30[]    = "Fil4_qx2";
static const char sdo_name_200B_31[]    = "Fil4_fn_nch";
static const char sdo_name_200B_32[]    = "Fil4_qx_nch";
static const char sdo_name_200B_33[]    = "Fil4_gm_nch";
static const char sdo_name_200B_34[]    = "Fil5_sel";
static const char sdo_name_200B_35[]    = "Fil5_sel_lpf1";
static const char sdo_name_200B_36[]    = "Fil5_sel_lpf2";
static const char sdo_name_200B_37[]    = "Fil5_sel_nf";
static const char sdo_name_200B_38[]    = "Fil5_fn1";
static const char sdo_name_200B_39[]    = "Fil5_fn2";
static const char sdo_name_200B_3A[]    = "Fil5_qx2";
static const char sdo_name_200B_3B[]    = "Fil5_fn_nch";
static const char sdo_name_200B_3C[]    = "Fil5_qx_nch";
static const char sdo_name_200B_3D[]    = "Fil5_gm_nch";

static const char sdo_name_200D[]		= "POS_OBJ_PARAM";
static const char sdo_name_200D_01[]    = "Pos_obj_mask";

static const char sdo_name_200E[]		= "POS_FIL_PARAM";
static const char sdo_name_200E_01[]    = "Pos_fil_mask";
static const char sdo_name_200E_02[]    = "Pos_fil_ts";
static const char sdo_name_200E_03[]    = "Pos_smooth_time";
static const char sdo_name_200E_04[]    = "Pos_smooth_lim";
static const char sdo_name_200E_05[]    = "Pos_smooth_num";
static const char sdo_name_200E_06[]    = "Fil0_sel";
static const char sdo_name_200E_07[]    = "Fil0_sel_lpf1";
static const char sdo_name_200E_08[]    = "Fil0_sel_lpf2";
static const char sdo_name_200E_09[]    = "Fil0_sel_nf";
static const char sdo_name_200E_0A[]    = "Fil0_fn1";
static const char sdo_name_200E_0B[]    = "Fil0_fn2";
static const char sdo_name_200E_0C[]    = "Fil0_qx2";
static const char sdo_name_200E_0D[]    = "Fil0_fn_nch";
static const char sdo_name_200E_0E[]    = "Fil0_qx_nch";
static const char sdo_name_200E_0F[]    = "Fil0_gm_nch";
static const char sdo_name_200E_10[]    = "Fil1_sel";
static const char sdo_name_200E_11[]    = "Fil1_sel_lpf1";
static const char sdo_name_200E_12[]    = "Fil1_sel_lpf2";
static const char sdo_name_200E_13[]    = "Fil1_sel_nf";
static const char sdo_name_200E_14[]    = "Fil1_fn1";
static const char sdo_name_200E_15[]    = "Fil1_fn2";
static const char sdo_name_200E_16[]    = "Fil1_qx2";
static const char sdo_name_200E_17[]    = "Fil1_fn_nch";
static const char sdo_name_200E_18[]    = "Fil1_qx_nch";
static const char sdo_name_200E_19[]    = "Fil1_gm_nch";
static const char sdo_name_200E_1A[]    = "Fil2_sel";
static const char sdo_name_200E_1B[]    = "Fil2_sel_lpf1";
static const char sdo_name_200E_1C[]    = "Fil2_sel_lpf2";
static const char sdo_name_200E_1D[]    = "Fil2_sel_nf";
static const char sdo_name_200E_1E[]    = "Fil2_fn1";
static const char sdo_name_200E_1F[]    = "Fil2_fn2";
static const char sdo_name_200E_20[]    = "Fil2_qx2";
static const char sdo_name_200E_21[]    = "Fil2_fn_nch";
static const char sdo_name_200E_22[]    = "Fil2_qx_nch";
static const char sdo_name_200E_23[]    = "Fil2_gm_nch";

static const char sdo_name_200F[]		= "POS_CTRL_PARAM";
static const char sdo_name_200F_01[]    = "Ts";
static const char sdo_name_200F_02[]    = "Fbw";
static const char sdo_name_200F_03[]    = "Kp";
static const char sdo_name_200F_04[]    = "Po_ulim";
static const char sdo_name_200F_05[]    = "Po_llim";

static const char sdo_name_2010[]		= "POS_FFD_PARAM";
static const char sdo_name_2010_01[]    = "Mask";
static const char sdo_name_2010_02[]    = "Ts";
static const char sdo_name_2010_03[]    = "Ffgv";
static const char sdo_name_2010_04[]    = "Ffga";
static const char sdo_name_2010_05[]    = "Kv";
static const char sdo_name_2010_06[]    = "Ka";
static const char sdo_name_2010_07[]    = "Un_sel";
static const char sdo_name_2010_08[]    = "Tfv";
static const char sdo_name_2010_09[]    = "Tfa";
static const char sdo_name_2010_0A[]    = "Kfv";
static const char sdo_name_2010_0B[]    = "Kfa";


static const char sdo_name_2011[]		= "POS_EGEAR_IN_PARAM";
static const char sdo_name_2011_01[]    = "Anu_sel";
static const char sdo_name_2011_02[]    = "Anu_0";
static const char sdo_name_2011_03[]    = "Anu_1";
static const char sdo_name_2011_04[]    = "Aun_2";
static const char sdo_name_2011_05[]    = "A";
static const char sdo_name_2011_06[]    = "B";
static const char sdo_name_2011_07[]    = "K1";
static const char sdo_name_2011_08[]    = "K2";
static const char sdo_name_2011_09[]    = "g1";
static const char sdo_name_2011_0A[]    = "g2";

static const char sdo_name_2012[]		= "POS_EGEAR_EX_PARAM";

static const char sdo_name_2013[]		= "POS_TRAJ_PARAM";
static const char sdo_name_2013_01[]    = "Unit";
static const char sdo_name_2013_02[]    = "Mode";

static const char sdo_name_2014[]		= "FLUX_ADJ_PARAM";
static const char sdo_name_2014_01[]    = "Mask";
static const char sdo_name_2014_02[]    = "Mode";
static const char sdo_name_2014_03[]    = "Times";

static const char sdo_name_2015[]		= "JRATE_PARAM";

static const char sdo_name_2016[]		= "USER_PARAM";
static const char sdo_name_2016_01[]    = "User_mode";
static const char sdo_name_2016_02[]    = "Cmd_src";
static const char sdo_name_2016_03[]    = "Pos_update";
static const char sdo_name_2016_04[]    = "Pos_target";
static const char sdo_name_2016_05[]    = "Vel_stop";
static const char sdo_name_2016_06[]    = "Vel_max";
static const char sdo_name_2016_07[]    = "Acc_ref";
static const char sdo_name_2016_08[]    = "Dec_ref";
static const char sdo_name_2016_09[]    = "Spd_acc";
static const char sdo_name_2016_0A[]    = "Spd_dec";
static const char sdo_name_2016_0B[]    = "Kvcmd_to_pu";
static const char sdo_name_2016_0C[]    = "Kpu_to_vcmd";
static const char sdo_name_2016_0D[]    = "Spd_shlx";
static const char sdo_name_2016_0E[]    = "Trq_slope";
static const char sdo_name_2016_0F[]    = "Kicmd_to_pu";
static const char sdo_name_2016_10[]    = "Kpu_to_icmd";
static const char sdo_name_2016_11[]    = "Trq_shlx";
static const char sdo_name_2016_12[]    = "Trq_dec_qs";
static const char sdo_name_2016_13[]    = "Spd_dec_qs";
static const char sdo_name_2016_14[]    = "Spd_stop_lim";


static const char sdo_name_2017[]		= "TASK_PARAM";
static const char sdo_name_2017_01[]    = "MASK";
static const char sdo_name_2017_02[]    = "Vol_mode";
static const char sdo_name_2017_03[]    = "Spd_stop_lim";
static const char sdo_name_2017_04[]    = "Ccld_spd_ulim";
static const char sdo_name_2017_05[]    = "Ccld_spd_llim";


static const char sdo_name_3000[]		= "FSM_PARAM";
static const char sdo_name_3000_01[]    = "Control_word";
static const char sdo_name_3000_02[]    = "Status_word";
static const char sdo_name_3000_03[]    = "Cmd_app_id";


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



//motor parameter group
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
		.attr.ram_addr  = (uint32_t)&ginter_slave.tpdo_status,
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
		.attr.ram_addr  = (uint32_t)&ginter_slave.tpdo_interval,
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
		.attr.ram_addr  = (uint32_t)&ginter_slave.tpdo_period,
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x000A, 
		.callback = sdo_default_callback,
    }, 

};
const inter_object_desc_t SDO_1A00[] =
{
    //0x1A00 00
    { 0x00,DTYPE_UNSIGNED8, 8,  ATYPE_RW,&sdo_name_1A00_00[0],0x0a},
	//0x1A00 01
	{ 0x01,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x18000110},
	//0x1A00 02
	{ 0x02,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x18000210},
	//0x1A00 03
	{ 0x03,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x18000310},
	//0x1A00 04
	{ 0x04,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x18000110},
	//0x1A00 05
	{ 0x05,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x18000210},
	//0x1A00 06
	{ 0x06,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x18000310},
	//0x1A00 07
	{ 0x07,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x18000110},
	//0x1A00 08
	{ 0x08,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x18000210},
	//0x1A00 09
	{ 0x09,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x18000310},
	////0x1A00 0A
	{ 0x0A,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00_00[0],0x18000110},

};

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
    },
    //0x1C13 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C13_01[0],
		.value     = 0x1A00,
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
		.value     = 0x0F,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot),//start ram
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0F, 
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Jrat),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.mot.Fm),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	
};

    
//adc measure parameter group
const inter_object_desc_t SDO_2001[] = 
{
    //0x2000 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2001[0],
		.value     = 0x0C,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0C, 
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.adc.param.vdc_ofst),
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
		.value     = 0x0C,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0C, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2002 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.type),
		.attr.ulim      = 0x0002,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2002 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_BITARR32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.maskflag.all),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.acc_num),
		.attr.ulim      = 4,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.kpos_to_ephi),
		.attr.ulim      = 32768,
		.attr.llim      = 1,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2002 0B
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2002_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.rsv.param.kspd),
		.attr.ulim      = 32768,
		.attr.llim      = 1,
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
		.value     = 0x12,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x12, 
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.mask_flag),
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.kg_ol),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2003_07_callback,
    },
    //0x2003 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2003_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.k_pu_to_real),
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.os_ulim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.os_llim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.alm.param.self_check_time),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
};

//pwr manage parameter group
const inter_object_desc_t SDO_2004[] = 
{
    //0x2003 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2004[0],
		.value     = 0x07,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x07, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2004 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_BITARR16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2004_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.pwr.param.mask_flag),
		.attr.ulim      = 0x7fff,
		.attr.llim      = 0x8000,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.pwr.param.kf_vbus),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.pwr.param.brake_disc_delay),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },

};

//dynamic brake parameter group
const inter_object_desc_t SDO_2005[] = 
{
    //0x2003 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2005[0],
		.value     = 0x0B,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0B, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2005 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_BITARR16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2005_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.db.param.db_mode),
		.attr.ulim      = 0x7fff,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2005 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_BITARR16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2005_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.db.param.co_ulim),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.db.param.co_llim),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.value     = 0x23,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x23, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2006 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.lpf.param.maskflag),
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.lpf.param.kfq),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2006 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.delay_cop),
		.attr.ulim      = 0xff,
		.attr.llim      = 0x00,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2006 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.factor),
		.attr.ulim      = 0x7fffffff,
		.attr.llim      = 0x1,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2006 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.Ti_d),
		.attr.ulim      = 0x7fffffff,
		.attr.llim      = 0x1,
		.attr.default_value = 0x0000, 
		.callback = sdo_2006_08_callback,
    },
    //0x2006 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.Ti_q),
		.attr.ulim      = 0x7fffffff,
		.attr.llim      = 0x1,
		.attr.default_value = 0x0000, 
		.callback = sdo_2006_09_callback,
    },
    //0x2006 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.fbw_d),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2006_0A_callback,
    }, 
    //0x2006 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.fbw_q),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2006_0B_callback,
    }, 
    //0x2006 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.kp_d),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2006 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.kp_q),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2006 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.ki_d),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2006 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.ki_q),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    }, 
    //0x2006 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.ulim_ki_d),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2006 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.llim_ki_d),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2006 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.ulim_ki_q),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2006 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.llim_ki_q),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2006 14
    {   
        .subindex  = 0x14,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_14[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.ulim_do),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2006 15
    {   
        .subindex  = 0x15,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_15[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.llim_do),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2006 16
    {   
        .subindex  = 0x16,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_16[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.ulim_qo),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2006 17
    {   
        .subindex  = 0x17,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2006_17[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.ctrl.param.llim_qo),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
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
		.value     = 0x01,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x01, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2007 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2007_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].cur.param.maskflag),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },

};

const inter_object_desc_t SDO_2008[] =
{
    //0x2008 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2008[0],
		.value     = 0x18,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x18, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2008 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_BITARR8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.maskflag),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2008 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.TS),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2008 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.ramp_tf),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_03_callback,
    },
    //0x2008 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.ramp_delta),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2008 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_05_callback,
    },
    //0x2008 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_05_callback,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_05_callback,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_05_callback,
    },
    //0x2008 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_05_callback,
    },
    //0x2008 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_05_callback,
    },
    //0x2008 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_05_callback,
    },
    //0x2008 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_05_callback,
    },
    //0x2008 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_05_callback,
    },
    //0x2008 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[0].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_05_callback,
    },
    //0x2008 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_0F_callback,
    },
    //0x2008 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_0F_callback,
    },
    //0x2008 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_0F_callback,
    },
    //0x2008 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_0F_callback,
    },
    //0x2008 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_0F_callback,
    },
    //0x2008 14
    {   
        .subindex  = 0x14,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_14[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_0F_callback,
    },
    //0x2008 15
    {   
        .subindex  = 0x15,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_15[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_0F_callback,
    },
    //0x2008 16
    {   
        .subindex  = 0x16,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_16[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_0F_callback,
    },
    //0x2008 17
    {   
        .subindex  = 0x17,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_17[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_0F_callback,
    },
    //0x2008 18
    {   
        .subindex  = 0x18,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2008_18[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.vfil.param.fil_prm[1].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2008_0F_callback,
    },
};


const inter_object_desc_t SDO_2009[] =
{
    //0x2008 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2009[0],
		.value     = 0x05,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x05, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2009 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2009_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.sw.param.mode_sel),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2009 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2009_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.sw.param.trq_level),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2009_02_callback,
    },
    //0x2009 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2009_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.sw.param.spd_level),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2009_02_callback,
    },
    //0x2009 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2009_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.sw.param.acc_level),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2009_02_callback,
    },
    //0x2009 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2009_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.sw.param.pos_level),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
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
        .name      = &sdo_name_2009[0],
		.value     = 0x0B,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0B, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x200A 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200A_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.TS),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200A 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200A_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.ki_keep),
		.attr.ulim      = 0x01,
		.attr.llim      = 0x00,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200A 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200A_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.kfil_integral),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200A 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200A_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.fbw),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2009_04_callback,
    },
    //0x200A 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200A_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.ti),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2009_04_callback,
    },
    //0x200A 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200A_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.kv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x200A 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200A_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.ki),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x200A 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200A_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.ulim_kv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x200A 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200A_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.llim_kv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x200A 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200A_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.ulim_ki),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x200A 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200A_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.ctrl.param.llim_ki),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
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
        .name      = &sdo_name_2008[0],
		.value     = 0x3D,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x3D, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x200B 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.TS),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200B 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_02_callback,
    },
    //0x200B 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_02_callback,
    },
    //0x200B 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_02_callback,
    },
    //0x200B 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_02_callback,
    },
    //0x200B 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_02_callback,
    },
    //0x200B 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_02_callback,
    },
    //0x200B 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_02_callback,
    },
    //0x200B 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_02_callback,
    },
    //0x200B 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_02_callback,
    },
    //0x200B 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[0].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_02_callback,
    },
    //0x200B 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_0C_callback,
    },
    //0x200B 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_0C_callback,
    },
    //0x200B 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_0C_callback,
    },
    //0x200B 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_0C_callback,
    },
    //0x200B 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_0C_callback,
    },
    //0x200B 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_0C_callback,
    },
    //0x200B 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_0C_callback,
    },
    //0x200B 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_0C_callback,
    },
    //0x200B 14
    {   
        .subindex  = 0x14,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_14[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_0C_callback,
    },
    //0x200B 15
    {   
        .subindex  = 0x15,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_15[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[1].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_0C_callback,
    },
    //0x200B 16
    {   
        .subindex  = 0x16,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_16[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_16_callback,
    },
    //0x200B 17
    {   
        .subindex  = 0x17,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_17[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_16_callback,
    },
    //0x200B 18
    {   
        .subindex  = 0x18,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_18[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_16_callback,
    },
    //0x200B 19
    {   
        .subindex  = 0x19,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_19[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_16_callback,
    },
    //0x200B 1A
    {   
        .subindex  = 0x1A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_1A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_16_callback,
    },
    //0x200B 1B
    {   
        .subindex  = 0x1B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_1B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_16_callback,
    },
    //0x200B 1C
    {   
        .subindex  = 0x1C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_1C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_16_callback,
    },
    //0x200B 1D
    {   
        .subindex  = 0x1D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_1D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_16_callback,
    },
    //0x200B 1E
    {   
        .subindex  = 0x1E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_1E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_16_callback,
    },
    //0x200B 1F
    {   
        .subindex  = 0x1F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_1F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[2].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_16_callback,
    },
    //0x200B 20
    {   
        .subindex  = 0x20,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_20[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_20_callback,
    },
    //0x200B 21
    {   
        .subindex  = 0x21,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_21[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_20_callback,
    },
    //0x200B 22
    {   
        .subindex  = 0x22,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_22[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_20_callback,
    },
    //0x200B 23
    {   
        .subindex  = 0x23,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_23[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_20_callback,
    },
    //0x200B 24
    {   
        .subindex  = 0x24,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_24[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_20_callback,
    },
    //0x200B 25
    {   
        .subindex  = 0x25,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_25[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_20_callback,
    },
    //0x200B 26
    {   
        .subindex  = 0x26,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_26[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_20_callback,
    },
    //0x200B 27
    {   
        .subindex  = 0x27,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_27[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_20_callback,
    },
    //0x200B 28
    {   
        .subindex  = 0x28,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_28[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_20_callback,
    },
    //0x200B 29
    {   
        .subindex  = 0x29,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_29[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[3].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_20_callback,
    },
    //0x200B 2A
    {   
        .subindex  = 0x2A,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_2A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_2A_callback,
    },
    //0x200B 2B
    {   
        .subindex  = 0x2B,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_2B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_2A_callback,
    },
    //0x200B 2C
    {   
        .subindex  = 0x2C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_2C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_2A_callback,
    },
    //0x200B 2D
    {   
        .subindex  = 0x2D,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_2D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_2A_callback,
    },
    //0x200B 2E
    {   
        .subindex  = 0x2E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_2E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_2A_callback,
    },
    //0x200B 2F
    {   
        .subindex  = 0x2F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_2F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_2A_callback,
    },
    //0x200B 30
    {   
        .subindex  = 0x30,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_30[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_2A_callback,
    },
    //0x200B 31
    {   
        .subindex  = 0x31,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_31[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_2A_callback,
    },
    //0x200B 32
    {   
        .subindex  = 0x32,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_32[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_2A_callback,
    },
    //0x200B 33
    {   
        .subindex  = 0x33,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_33[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[4].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_2A_callback,
    },
    //0x200B 34
    {   
        .subindex  = 0x34,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_34[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_34_callback,
    },
    //0x200B 35
    {   
        .subindex  = 0x35,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_35[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_34_callback,
    },
    //0x200B 36
    {   
        .subindex  = 0x36,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_36[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_34_callback,
    },
    //0x200B 37
    {   
        .subindex  = 0x37,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_37[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_34_callback,
    },
    //0x200B 38
    {   
        .subindex  = 0x38,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_38[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_34_callback,
    },
    //0x200B 39
    {   
        .subindex  = 0x39,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_39[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_34_callback,
    },
    //0x200B 3A
    {   
        .subindex  = 0x3A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_3A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_34_callback,
    },
    //0x200B 3B
    {   
        .subindex  = 0x3B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_3B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_34_callback,
    },
    //0x200B 3C
    {   
        .subindex  = 0x3C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_3C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_34_callback,
    },
    //0x200B 3D
    {   
        .subindex  = 0x3D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200B_3D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].vel.tfil.param.fil_prm[5].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200B_34_callback,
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
		.value     = 0x01,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x01, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x200D 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200D_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.mask),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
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
		.value     = 0x23,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x23, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x200E 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.mask),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.TS),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.smooth_time),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_03_callback,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.smooth_ulim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.maf_num),
		.attr.ulim      = SERVO_PCMD_MAF_NUM,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200E 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_06_callback,
    },
    //0x200E 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_06_callback,
    },
    //0x200e 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_06_callback,
    },
    //0x200E 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_06_callback,
    },
    //0x200E 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_06_callback,
    },
    //0x200E 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_06_callback,
    },
    //0x200E 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_06_callback,
    },
    //0x200E 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_06_callback,
    },
    //0x200E 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_06_callback,
    },
    //0x200E 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[0].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_06_callback,
    },
    //0x200E 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_10_callback,
    },
    //0x200E 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_10_callback,
    },
    //0x200E 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_10_callback,
    },
    //0x200E 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_10_callback,
    },
    //0x200E 14
    {   
        .subindex  = 0x14,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_14[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_10_callback,
    },
    //0x200E 15
    {   
        .subindex  = 0x15,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_15[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_10_callback,
    },
    //0x200E 16
    {   
        .subindex  = 0x16,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_16[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_10_callback,
    },
    //0x200E 17
    {   
        .subindex  = 0x17,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_17[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_10_callback,
    },
    //0x200E 18
    {   
        .subindex  = 0x18,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_18[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_10_callback,
    },
    //0x200E 19
    {   
        .subindex  = 0x19,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_19[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[1].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_10_callback,
    },
    //0x200E 1A
    {   
        .subindex  = 0x1A,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_1A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].fil_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_1A_callback,
    },
    //0x200E 1B
    {   
        .subindex  = 0x1B,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_1B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].sel_lpf1),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_1A_callback,
    },
    //0x200E 1C
    {   
        .subindex  = 0x1C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_1C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].sel_lpf2),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_1A_callback,
    },
    //0x200E 1D
    {   
        .subindex  = 0x1D,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_1D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].sel_nf),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_1A_callback,
    },
    //0x200E 1E
    {   
        .subindex  = 0x1E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_1E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].fn1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_1A_callback,
    },
    //0x200E 1F
    {   
        .subindex  = 0x1F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_1F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].fn2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_1A_callback,
    },
    //0x200E 20
    {   
        .subindex  = 0x20,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_20[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].qx2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_1A_callback,
    },
    //0x200E 21
    {   
        .subindex  = 0x21,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_21[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].fn_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_1A_callback,
    },
    //0x200E 22
    {   
        .subindex  = 0x22,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_22[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].qx_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_1A_callback,
    },
    //0x200E 23
    {   
        .subindex  = 0x23,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200E_23[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.filter.param.iir_prm[2].gm_nch),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200E_1A_callback,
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
		.value     = 0x05,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x05, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x200F 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.TS),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x200F 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_200F_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.fbw),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_200F_02_callback,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.kp),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.po_ulim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ctrl.param.po_llim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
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
        .name      = &sdo_name_2010[0],
		.value     = 0x0B,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0B, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2010 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.mask),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2010 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.ts),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.ffgv),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_03_callback,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.ffga),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_04_callback,
    },
	//0x2010 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.kv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.ka),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2010 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2010_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.un_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = -0x8000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_07_callback,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.tfv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_07_callback,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.tfa),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2010_07_callback,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.kfv),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.ffd.param.kfa),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
};

const inter_object_desc_t SDO_2011[] =
{
    //0x2011 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2011[0],
		.value     = 0x0A,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0A, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2011 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.anu_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2011_AL_callback,
    },
    //0x2011 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.anu[0]),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2011_AL_callback,
    },
    //0x2011 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.anu[1]),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2011_AL_callback,
    },
    //0x2011 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.anu[2]),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2011_AL_callback,
    },
    //0x2011 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.A),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2011_AL_callback,
    },
    //0x2011 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.B),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2011_AL_callback,
    },
    //0x2011 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.k1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2011 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.k2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2011 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.g1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2011 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_in.param.g2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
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
		.value     = 0x0A,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0A, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2012 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.anu_sel),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_2012_AL_callback,
    },
    //0x2012 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.anu[0]),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2012_AL_callback,
    },
    //0x2012 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.anu[1]),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2012_AL_callback,
    },
    //0x2012 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.anu[2]),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2012_AL_callback,
    },
    //0x2012 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.A),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2012_AL_callback,
    },
    //0x2012 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.B),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_2012_AL_callback,
    },
    //0x2012 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.k1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2012 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.k2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2012 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.g1),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2012 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2011_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.egear_ex.param.g2),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x0001,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },

};

const inter_object_desc_t SDO_2013[] =
{
    //0x2013 00
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2013[0],
		.value     = 0x02,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x02, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2013 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.traj.param.unit),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2013 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2013_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].pos.traj.param.mode),
		.attr.ulim      = 0x0001,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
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
		.value     = 0x03,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x03, 
		.callback = sdo_default_callback,
		
		
    }, 
    //0x2014 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.mask),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.mode),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2014 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2014_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].fpj.param.times),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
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
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x00, 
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
		.value     = 0x14,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x14, 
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.user_mode_tmp),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.cmd_src),
		.attr.ulim      = 0x7FFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.pos_update),
		.attr.ulim      = 0x0001,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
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
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.pos_stop_ref),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.vel_stop_ref),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_06[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.vmax_ref),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_07[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.acc_ref),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_08[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.dec_ref),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_09[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.spd_acc),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_0A[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.spd_dec),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_0B[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.kvcmd_to_pu),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_0C[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.kpu_to_vcmd),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 0D
    {   
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_0D[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.v_slope.shlx),
		.attr.ulim      = 0x0000001D,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 0E
    {   
        .subindex  = 0x0E,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_0E[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.trq_slope),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 0F
    {   
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_0F[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.kicmd_to_pu),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 10
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_10[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.kpu_to_icmd),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2016 11
    {   
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_11[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.i_slope.shlx),
		.attr.ulim      = 0x0000001D,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2016 12
    {   
        .subindex  = 0x12,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_12[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.trq_slope_qs),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2016 13
    {   
        .subindex  = 0x13,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_13[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.spd_dec_qs),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
	//0x2016 14
    {   
        .subindex  = 0x14,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2016_14[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_object[0].seq.param.stop_spd_lim),
		.attr.ulim      = 0x01000000,
		.attr.llim      = 0x00000000,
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
		.value     = 0x05,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x05, 
		.callback = sdo_default_callback,
	
    }, 
    //0x2017 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2017_01[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_task[0].param.maskflag),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2017 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2017_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_task[0].param.vol_mode),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2017 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2017_03[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_task[0].param.spd_stop_lim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x00000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2017 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2017_04[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_task[0].param.ccld_spd_ulim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x2017 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2017_05[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_task[0].param.ccld_spd_llim),
		.attr.ulim      = 0x7FFFFFFF,
		.attr.llim      = 0x80000000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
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
		.value     = 0x03,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = 0x0000,
		.attr.ulim      = 0x0000,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x03, 
		.callback = sdo_default_callback,
	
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
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].control_word_temp),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
    },
    //0x3000 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3000_02[0],
		.value     = 0x00,
		.attr.attr.all  = 0x00,
		.attr.fram_addr = 0x0000,
		.attr.ram_addr  = ((uint32_t)&gservo_driver.servo_state[0].status_word),
		.attr.ulim      = 0xFFFF,
		.attr.llim      = 0x0000,
		.attr.default_value = 0x0000, 
		.callback = sdo_default_callback,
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
		.callback = sdo_default_callback,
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
		.attr.default_value = 0x0F, 
		.callback = sdo_default_callback,
	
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
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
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

};

const inter_object_list_t object_list[] = 
{

	{0x1800,OTYPE_RECORD,(sizeof(SDO_1800) / sizeof(inter_object_desc_t) -1),&sdo_name_1800[0],&SDO_1800[0]},
	{0x1A00,OTYPE_RECORD,(sizeof(SDO_1A00) / sizeof(inter_object_desc_t) -1),&sdo_name_1A00[0],&SDO_1A00[0]}, 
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
	{0x200D,OTYPE_RECORD,(sizeof(SDO_200D) / sizeof(inter_object_desc_t) -1),&sdo_name_200D[0],&SDO_200D[0]},
	{0x200E,OTYPE_RECORD,(sizeof(SDO_200E) / sizeof(inter_object_desc_t) -1),&sdo_name_200E[0],&SDO_200E[0]},
	{0x200F,OTYPE_RECORD,(sizeof(SDO_200F) / sizeof(inter_object_desc_t) -1),&sdo_name_200F[0],&SDO_200F[0]},
	{0x2010,OTYPE_RECORD,(sizeof(SDO_2010) / sizeof(inter_object_desc_t) -1),&sdo_name_2010[0],&SDO_2010[0]},
	{0x2011,OTYPE_RECORD,(sizeof(SDO_2011) / sizeof(inter_object_desc_t) -1),&sdo_name_2011[0],&SDO_2011[0]},
	{0x2012,OTYPE_RECORD,(sizeof(SDO_2012) / sizeof(inter_object_desc_t) -1),&sdo_name_2012[0],&SDO_2012[0]},
	{0x2013,OTYPE_RECORD,(sizeof(SDO_2013) / sizeof(inter_object_desc_t) -1),&sdo_name_2013[0],&SDO_2013[0]},
	{0x2014,OTYPE_RECORD,(sizeof(SDO_2014) / sizeof(inter_object_desc_t) -1),&sdo_name_2014[0],&SDO_2014[0]},
	{0x2015,OTYPE_RECORD,(sizeof(SDO_2015) / sizeof(inter_object_desc_t) -1),&sdo_name_2015[0],&SDO_2015[0]},
	{0x2016,OTYPE_RECORD,(sizeof(SDO_2016) / sizeof(inter_object_desc_t) -1),&sdo_name_2016[0],&SDO_2016[0]},
	{0x2017,OTYPE_RECORD,(sizeof(SDO_2017) / sizeof(inter_object_desc_t) -1),&sdo_name_2017[0],&SDO_2017[0]},

	{0x3000,OTYPE_RECORD,(sizeof(SDO_3000) / sizeof(inter_object_desc_t) -1),&sdo_name_3000[0],&SDO_3000[0]},
	{0x3001,OTYPE_RECORD,(sizeof(SDO_3001) / sizeof(inter_object_desc_t) -1),&sdo_name_3001[0],&SDO_3001[0]},


};



const inter_object_table_t gobject_table = 
{
    .list = (inter_object_list_t*)&object_list,
    .maxnode = sizeof(object_list) / sizeof(inter_object_list_t),
};






