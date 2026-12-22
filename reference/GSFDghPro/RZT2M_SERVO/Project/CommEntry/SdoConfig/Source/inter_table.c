#include "inter_table.h"
#include "inter_opfunction.h"
#include	"SevObjMang.h"
#include	"SevTaskSched.h"

static const char sdo_name_1C12[]       = "C_TPDO_Assignment";
static const char sdo_name_1C12_00[]	= "Max_SubIndex";
static const char sdo_name_1C12_01[]	= "PDO_MAPPING";

static const char sdo_name_1600[]		= "RPDO0";
static const char sdo_name_1601[]		= "RPDO1";
static const char sdo_name_1602[]		= "RPDO2";
static const char sdo_name_1603[]		= "RPDO3";
static const char sdo_name_1600_00[]    = "Num_entries";

static const char sdo_name_1A00[]		= "TPDO0";
static const char sdo_name_1A01[]		= "TPDO1";
static const char sdo_name_1A02[]		= "TPDO2";
static const char sdo_name_1A03[]		= "TPDO3";
static const char sdo_name_1A00_00[]    = "Num_entries";

static const char sdo_name_1C13[]       = "C_RPDO_Assignment";
static const char sdo_name_1C13_00[]	= "Max_SubIndex";
static const char sdo_name_1C13_01[]	= "PDO_MAPPING";

static const char sdo_name_5000[]       = "SERVO_HARDWARE";
static const char sdo_name_5000_01[]    = "SERVO_StationId";
static const char sdo_name_5000_02[]    = "SERVO_StationMode";
static const char sdo_name_5000_03[]    = "BlackBox_Restart";
static const char sdo_name_5000_04[]    = "BlackBox_Status";


static const char sdo_subindex_00_name[] = "NUM_OF_SUB";

static const char sdo_name_2000[]       = "Mot_Param";
static const char sdo_name_2000_01[]    = "Mot_Irat";
static const char sdo_name_2000_02[]    = "Mot_Imax";
static const char sdo_name_2000_03[]    = "Mot_Sct";
static const char sdo_name_2000_04[]    = "Mot_Nos";
static const char sdo_name_2000_05[]    = "Mot_Sat";
static const char sdo_name_2000_06[]    = "Mot_Jm";
static const char sdo_name_2000_07[]    = "Mot_Jat";
static const char sdo_name_2000_08[]    = "Mot_Ppn";
static const char sdo_name_2000_09[]    = "Mot_Pds";
static const char sdo_name_2000_0A[]    = "Mot_Rm";
static const char sdo_name_2000_0B[]    = "Mot_Ldm";
static const char sdo_name_2000_0C[]    = "Mot_Lqm";
static const char sdo_name_2000_0D[]    = "Mot_Kt";


static const char sdo_name_2020[]    = "encoder param";
static const char sdo_name_2020_01[] = "enc1 single offset";
static const char sdo_name_2020_02[] = "enc1 multi offset";
static const char sdo_name_2020_03[] = "enc2 single offset";
static const char sdo_name_2020_04[] = "enc2 multi offset";
static const char sdo_name_2020_05[] = "phase search force";
static const char sdo_name_2020_06[] = "phase search mode";
static const char sdo_name_2020_07[] = "phase search phase";
static const char sdo_name_2020_08[] = "phase search time";
static const char sdo_name_2020_09[] = "phase search done";
static const char sdo_name_2020_0A[] = "lock phase switch";
static const char sdo_name_2020_0B[] = "power phase switch";


static const char sdo_name_2040[]    = "driver param";
static const char sdo_name_2040_01[] = "Overvoltage protection point";
static const char sdo_name_2040_02[] = "Under-voltage protection point";
static const char sdo_name_2040_03[] = "Brake activation voltage";
static const char sdo_name_2040_04[] = "Brake off voltage";
static const char sdo_name_2040_05[] = "Dynamic brake waiting time";
static const char sdo_name_2040_06[] = "Dynamic brake holding time";
static const char sdo_name_2040_07[] = "Dynamic brake delay time";
static const char sdo_name_2040_08[] = "braking feature enabled";
static const char sdo_name_2040_09[] = "braking threshold current enabled";
static const char sdo_name_2040_0A[] = "externel brake waiting time";
static const char sdo_name_2040_0B[] = "externel brake holding time";
static const char sdo_name_2040_0C[] = "externel brake lag time";
static const char sdo_name_2040_0D[] = "externel brake delay time";
static const char sdo_name_2040_0E[] = "dynamic braking enabled";
static const char sdo_name_2040_0F[] = "dynamic braking enabled when warning";
static const char sdo_name_2040_10[] = "rated output current";
static const char sdo_name_2040_11[] = "max output current";


static const char sdo_name_2050[]       = "Current_Param";
static const char sdo_name_2050_01[]    = "Cur_Lpf_Sw";
static const char sdo_name_2050_02[]    = "Cur_Lpf_Ti";
static const char sdo_name_2050_03[]    = "Cur_Fbw";
static const char sdo_name_2050_04[]    = "Cur_Ti";
static const char sdo_name_2050_05[]    = "Cur_Fw_Sw";
static const char sdo_name_2050_06[]    = "Cur_Fw_Kp";
static const char sdo_name_2050_07[]    = "Cur_Fw_Ti";
static const char sdo_name_2050_08[]    = "Cur_Fw_Ulim";
static const char sdo_name_2050_09[]    = "Cur_Fw_llim";
static const char sdo_name_2050_0A[]    = "Cur_Cmd_Dir";
static const char sdo_name_2050_0B[]    = "Cur_Err_Lim";
static const char sdo_name_2050_0C[]    = "Cur_Err_Lim_Tim";
static const char sdo_name_2050_0D[]    = "Cur_Iner";
static const char sdo_name_2050_0E[]    = "Reserved";
static const char sdo_name_2050_0F[]    = "Reserved";
static const char sdo_name_2050_10[]    = "D_Comp_Cmd";
static const char sdo_name_2050_11[]    = "D_Comp_Ramp";
static const char sdo_name_2050_12[]    = "D_Comp_Sw1";
static const char sdo_name_2050_13[]    = "D_Comp_Sw2";
static const char sdo_name_2050_14[]    = "D_Comp_ST";

static const char sdo_name_2060[]       = "Vel_Param";
static const char sdo_name_2060_01[]    = "Vel_Fb";
static const char sdo_name_2060_02[]    = "Vel_Ti";
static const char sdo_name_2060_03[]    = "Enc_ffc";
static const char sdo_name_2060_04[]    = "Vel_sec_Fb_en";
static const char sdo_name_2060_05[]    = "Vel_sec_Fb";
static const char sdo_name_2060_06[]    = "Vel_sec_Ti";
static const char sdo_name_2060_07[]    = "Switch smooth time";
static const char sdo_name_2060_08[]    = "Maximum switching speed";
static const char sdo_name_2060_09[]    = "Minimum switching speed";
static const char sdo_name_2060_0A[]    = "Vel_direction";
static const char sdo_name_2060_0B[]    = "Vel_err_limit";
static const char sdo_name_2060_0C[]    = "Vel_err_wintime";


static const char sdo_name_2061[]       = "SPD_FLT_CFG";
static const char sdo_name_2061_01[]    = "SPD_OUT_F1_SEL";
static const char sdo_name_2061_02[]    = "stg1_lpf1_cutoff";
static const char sdo_name_2061_03[]    = "stg1_lpf2_cutoff";
static const char sdo_name_2061_04[]    = "stg1_lpf2_damping";
static const char sdo_name_2061_05[]    = "stg1_notch_center_hz";
static const char sdo_name_2061_06[]    = "stg1_notch_bw";
static const char sdo_name_2061_07[]    = "stg1_notch_dep";
static const char sdo_name_2061_08[]    = "stg1_enotch_center_hz";
static const char sdo_name_2061_09[]    = "stg1_enotch_bw";
static const char sdo_name_2061_0A[]    = "stg1_enotch_dep";
static const char sdo_name_2061_0B[]    = "SPD_OUT_F2_SEL";
static const char sdo_name_2061_0C[]    = "stg2_lpf1_cutoff";
static const char sdo_name_2061_0D[]    = "stg2_lpf2_cutoff";
static const char sdo_name_2061_0E[]    = "stg2_lpf2_damping";
static const char sdo_name_2061_0F[]    = "stg2_notch_center_hz";
static const char sdo_name_2061_10[]    = "stg2_notch_bw";
static const char sdo_name_2061_11[]    = "stg2_notch_dep";
static const char sdo_name_2061_12[]    = "stg2_enotch_center_hz";
static const char sdo_name_2061_13[]    = "stg2_enotch_bw";
static const char sdo_name_2061_14[]    = "stg2_enotch_dep";
static const char sdo_name_2061_15[]    = "SPD_OUT_F3_SEL";
static const char sdo_name_2061_16[]    = "stg3_lpf1_cutoff";
static const char sdo_name_2061_17[]    = "stg3_lpf2_cutoff";
static const char sdo_name_2061_18[]    = "stg3_lpf2_damping";
static const char sdo_name_2061_19[]    = "stg3_notch_center_hz";
static const char sdo_name_2061_1A[]    = "stg3_notch_bw";
static const char sdo_name_2061_1B[]    = "stg3_notch_dep";
static const char sdo_name_2061_1C[]    = "stg3_enotch_center_hz";
static const char sdo_name_2061_1D[]    = "stg3_enotch_bw";
static const char sdo_name_2061_1E[]    = "stg3_enotch_dep";
static const char sdo_name_2061_1F[]    = "SPD_OUT_F4_SEL";
static const char sdo_name_2061_20[]    = "stg4_lpf1_cutoff";
static const char sdo_name_2061_21[]    = "stg4_lpf2_cutoff";
static const char sdo_name_2061_22[]    = "stg4_lpf2_damping";
static const char sdo_name_2061_23[]    = "stg4_notch_center_hz";
static const char sdo_name_2061_24[]    = "stg4_notch_bw";
static const char sdo_name_2061_25[]    = "stg4_notch_dep";
static const char sdo_name_2061_26[]    = "stg4_enotch_center_hz";
static const char sdo_name_2061_27[]    = "stg4_enotch_bw";
static const char sdo_name_2061_28[]    = "stg4_enotch_dep";
static const char sdo_name_2061_29[]    = "SPD_OUT_F5_SEL";
static const char sdo_name_2061_2A[]    = "stg5_lpf1_cutoff";
static const char sdo_name_2061_2B[]    = "stg5_lpf2_cutoff";
static const char sdo_name_2061_2C[]    = "stg5_lpf2_damping";
static const char sdo_name_2061_2D[]    = "stg5_notch_center_hz";
static const char sdo_name_2061_2E[]    = "stg5_notch_bw";
static const char sdo_name_2061_2F[]    = "stg5_notch_dep";
static const char sdo_name_2061_30[]    = "stg5_enotch_center_hz";
static const char sdo_name_2061_31[]    = "stg5_enotch_bw";
static const char sdo_name_2061_32[]    = "stg5_enotch_dep";
static const char sdo_name_2061_33[]    = "SPD_OUT_F6_SEL";
static const char sdo_name_2061_34[]    = "stg6_lpf1_cutoff";
static const char sdo_name_2061_35[]    = "stg6_lpf2_cutoff";
static const char sdo_name_2061_36[]    = "stg6_lpf2_damping";
static const char sdo_name_2061_37[]    = "stg6_notch_center_hz";
static const char sdo_name_2061_38[]    = "stg6_notch_bw";
static const char sdo_name_2061_39[]    = "stg6_notch_dep";
static const char sdo_name_2061_3A[]    = "stg6_enotch_center_hz";
static const char sdo_name_2061_3B[]    = "stg6_enotch_bw";
static const char sdo_name_2061_3C[]    = "stg6_enotch_dep";
//

static const char sdo_name_2062[]       = "Pos_Param";
static const char sdo_name_2062_01[]    = "Pos_fb";
static const char sdo_name_2062_02[]    = "Pos_ctrl";
static const char sdo_name_2062_03[]    = "Pos_int";
static const char sdo_name_2062_04[]    = "Pos_dif";
static const char sdo_name_2062_05[]    = "Pos_dif_lpf";
static const char sdo_name_2062_06[]    = "Pos_2s_switch";
static const char sdo_name_2062_07[]    = "Pos_2s_ppg";
static const char sdo_name_2062_08[]    = "Pos_sst";
static const char sdo_name_2062_09[]    = "Pos_vu";
static const char sdo_name_2062_0A[]    = "Pos_vl";
static const char sdo_name_2062_0B[]    = "Pos_vf_enable";
static const char sdo_name_2062_0C[]    = "Pos_vf";
static const char sdo_name_2062_0D[]    = "Pos_vff_enable";
static const char sdo_name_2062_0E[]    = "Pos_vfft";
static const char sdo_name_2062_0F[]    = "Pos_af_enable";
static const char sdo_name_2062_10[]    = "Pos_af";
static const char sdo_name_2062_11[]    = "Pos_aff_enable";
static const char sdo_name_2062_12[]    = "Pos_afft";
static const char sdo_name_2062_13[]    = "Pos_aaf_enable";
static const char sdo_name_2062_14[]    = "Pos_aaf";
static const char sdo_name_2062_15[]    = "Pos_fir";
static const char sdo_name_2062_16[]    = "Pos_st";
static const char sdo_name_2062_17[]    = "Pos_iir_enable";
static const char sdo_name_2062_18[]    = "Pos_iir_select";
static const char sdo_name_2062_19[]    = "Pos_1s_lpf_cf";
static const char sdo_name_2062_1A[]    = "Pos_2s_lpf_cf";
static const char sdo_name_2062_1B[]    = "Pos_2s_lpf_dc";
static const char sdo_name_2062_1C[]    = "Pos_bsf_cf";
static const char sdo_name_2062_1D[]    = "Pos_bsf_fw";
static const char sdo_name_2062_1E[]    = "Pos_bsf_fd";
static const char sdo_name_2062_1F[]    = "Pos_ebsf_cf";
static const char sdo_name_2062_20[]    = "Pos_ebsf_fw";
static const char sdo_name_2062_21[]    = "Pos_ebsf_fd";
static const char sdo_name_2062_22[]    = "Pos_ncs";


static const char sdo_name_2064[]       = "digital_io";
static const char sdo_name_2064_01[]    = "enabled";
static const char sdo_name_2064_02[]    = "Emergency stop";
static const char sdo_name_2064_03[]    = "Clear alarm";
static const char sdo_name_2064_04[]    = "Mode switch";

static const char sdo_name_2100[]       = "pressure loop";
static const char sdo_name_2100_01[]    = "closed_loop proportion";
static const char sdo_name_2100_02[]    = "closed_loop integral";
static const char sdo_name_2100_03[]    = "closed_loop differential";
static const char sdo_name_2100_04[]    = "differential filtering";
static const char sdo_name_2100_05[]    = "pressure output limit";
static const char sdo_name_2100_06[]    = "pressure feedback filtering";
static const char sdo_name_2100_07[]    = "follows error limit";
static const char sdo_name_2100_08[]    = "order direction";
static const char sdo_name_2100_09[]    = "oblique wave time EN ";
static const char sdo_name_2100_0A[]    = "oblique wave time";
static const char sdo_name_2100_0B[]    = "po filtering EN";
static const char sdo_name_2100_0C[]    = "po filtering";

static const char sdo_name_2210[]       = "Limit features";
static const char sdo_name_2210_01[]    = "IO switch torque limit function";
static const char sdo_name_2210_02[]     = "";
static const char sdo_name_2210_03[]    = "";
static const char sdo_name_2210_0A[]    = "Temperature bias";
static const char sdo_name_2210_0B[]    = "Soft_lim_flag";
static const char sdo_name_2210_0C[]    = "Soft_lim_pos";
static const char sdo_name_2210_0E[]    = "Soft_lim_neg";


static const char sdo_name_2304[]       = "DOB_PRM_MASK_FLAG";
static const char sdo_name_2304_01[]    = "DOB_PRM_MASK_FLAG.EN";

static const char sdo_name_2303[]       = "Gantry";
static const char sdo_name_2303_01[]    = "Gantry_align";

static const char sdo_name_2305[]       = "BlackBox";
//0x2305 分区: 01-04 控制类(WO), 05-08 运行变量(RO), 09-0A 能力, 0B-0C 容量(u32), 0D 配置指纹(RO)
static const char sdo_name_2305_01[]    = "BlackBox_Restart";
static const char sdo_name_2305_02[]    = "BlackBox_Arm";
static const char sdo_name_2305_03[]    = "BlackBox_Pause";
static const char sdo_name_2305_04[]    = "BlackBox_Resume";
static const char sdo_name_2305_05[]    = "BlackBox_Status";
static const char sdo_name_2305_06[]    = "BlackBox_Mode";
static const char sdo_name_2305_07[]    = "BlackBox_WriteIndex";
static const char sdo_name_2305_08[]    = "BlackBox_GroupCount";
static const char sdo_name_2305_09[]    = "BlackBox_MaxType";
static const char sdo_name_2305_0A[]    = "BlackBox_StorageType";
static const char sdo_name_2305_0B[]    = "BlackBox_BufMaxSize";
static const char sdo_name_2305_0C[]    = "BlackBox_FlashDataSize";
static const char sdo_name_2305_0D[]    = "BlackBox_Fingerprint";
static const char sdo_name_2305_0E[]    = "BlackBox_WriteLimitMax";


static const char sdo_name_2306[]       = "Sweep_Ctrl";
static const char sdo_name_2306_01[]    = "Sweep_Req";
static const char sdo_name_2306_02[]    = "Sweep_Sts";
static const char sdo_name_2306_03[]    = "Work_Mode";
static const char sdo_name_2306_04[]    = "Kg_Exci";
static const char sdo_name_2306_05[]    = "Sin_Hz_Start";
static const char sdo_name_2306_06[]    = "Sin_Hz_Step";
static const char sdo_name_2306_07[]    = "Mov_Finish_Tim";
static const char sdo_name_2306_08[]    = "Curr_Bias";
static const char sdo_name_2306_09[]    = "Exci_State";

static const char sdo_name_2070[]       = "Device_Info";
static const char sdo_name_2070_01[]    = "Dev_Type";

static const char sdo_name_2071[]       = "Version_Info";
static const char sdo_name_2071_01[]    = "Servo_Ver_Main";
static const char sdo_name_2071_02[]    = "Servo_Ver_Mini";
static const char sdo_name_2071_03[]    = "Servo_Ver_Tiny";
static const char sdo_name_2071_04[]    = "Proto_Ver_Main";
static const char sdo_name_2071_05[]    = "Proto_Ver_Mini";
static const char sdo_name_2071_06[]    = "Proto_Ver_Tiny";
static const char sdo_name_2071_07[]    = "HW_Ver";

static const char sdo_name_2073[]       = "Flash_Burn_Def";
static const char sdo_name_2073_01[]    = "HWVer_Check";
static const char sdo_name_2073_02[]    = "Burn_Permit";
static const char sdo_name_2073_03[]    = "Int_Switch";

static const char sdo_name_3100[]       = "Control_Status";
static const char sdo_name_3100_01[]    = "FP_STATUS";
static const char sdo_name_3100_02[]    = "FP_MODE_SWITCH";
static const char sdo_name_3100_03[]    = "FP_TRIGGER";
static const char sdo_name_3100_04[]    = "FP_RETRA";
static const char sdo_name_3100_05[]    = "STOP_FLAG";
static const char sdo_name_3100_06[]    = "PRESS_FLAG";
static const char sdo_name_3100_07[]    = "OPEN_CLOSE_SW";
static const char sdo_name_3100_08[]    = "pre_ulim_mask";
static const char sdo_name_3100_09[]    = "act_touch_time";
static const char sdo_name_3100_0A[]    = "hold_time";
static const char sdo_name_3100_0B[]    = "r_flag";

static const char sdo_name_3101[]    = "OPEN_FP_CTRL";
static const char sdo_name_3101_01[] = "MAX_PULSE";
static const char sdo_name_3101_02[] = "VEL_SW_PULSE";
static const char sdo_name_3101_03[] = "FF_PULSE";              //快进位置
static const char sdo_name_3101_04[] = "RT_PULSE";              //回退位置
static const char sdo_name_3101_05[] = "PROF_MAX_SPD";          //最大速度
static const char sdo_name_3101_06[] = "VEL_CMD_FST";           //一段速度
static const char sdo_name_3101_07[] = "VEL_CMD_SEC";           //二段速度
static const char sdo_name_3101_08[] = "VEL_CMD_STP";           //停止速度
static const char sdo_name_3101_09[] = "PROF_ACC";
static const char sdo_name_3101_0A[] = "PROF_DEC";
static const char sdo_name_3101_0B[] = "SETTING_TIM";           //到位时间
static const char sdo_name_3101_0C[] = "HOLDING_TIM1";           //力矩保持时间1
static const char sdo_name_3101_0D[] = "HOLDING_TIM2";           //力矩保持时间2
static const char sdo_name_3101_0E[] = "STOP_JDG_TIM";         //判断停止时间
static const char sdo_name_3101_0F[] = "TRA_ULIM";
static const char sdo_name_3101_10[] = "TRA_LLIM";
static const char sdo_name_3101_11[] = "STOP_IQR";


static const char sdo_name_3102[]    = "OPEN_FP_COM";
static const char sdo_name_3102_01[] = "PRE_CMD";               //开环打补偿表目标压力
static const char sdo_name_3102_02[] = "PRE_OFST";              //目标压力偏置
static const char sdo_name_3102_03[] = "PRE_FB";              //目标压力反馈


static const char sdo_name_3103[]       = "CLOSE_FP_CTRL";             //闭环力控参数
static const char sdo_name_3103_01[]    = "MAX_PRESS";                 //闭环力控最大压力
static const char sdo_name_3103_02[]    = "Kpn";                        //1V多少毫克
static const char sdo_name_3103_03[]    = "TARGET_PRESS";             //目标压力
static const char sdo_name_3103_04[]    = "REACH_ERRO";                 //目标压力
static const char sdo_name_3103_05[]    = "Kcoff";                 //补偿系数
static const char sdo_name_3103_06[]    = "pres_offset";                 //压力偏置
static const char sdo_name_3103_07[]    = "Kpp";                 //KP系数
static const char sdo_name_3103_08[]    = "Kii";                 //Ki系数
static const char sdo_name_3103_09[]    = "press_feedback";                 //压力反馈
static const char sdo_name_3103_0A[]    = "p_err_l";                 //跟随误差限制
static const char sdo_name_3103_0B[]    = "p_time";                 //跟随窗口时间
static const char sdo_name_3103_0C[]    = "p_stop_l";                 //停止压力阈值
static const char sdo_name_3103_0D[]    = "ana_offset";                 //停止压力阈值
static const char sdo_name_3103_0E[]    = "ana_limit";                 //停止压力阈值
static const char sdo_name_3103_0F[]    = "pre_time";                 //压力到位窗口时间


static const char sdo_name_3104[]    = "AUTODEC";
static const char sdo_name_3104_01[] = "AUTO_toggle";               //自动标高控制字
static const char sdo_name_3104_02[] = "AUTO_done";              //自动标高完成标志
static const char sdo_name_3104_03[] = "AUTO_pos";              //自动标高快进位置间隔
static const char sdo_name_3104_04[] = "AUTO_vel";              //自动标高速度切换位置间隔

static const char sdo_name_2400[]    = "ec presscraft";
static const char sdo_name_2400_01[] = "craft ctl word";               //
static const char sdo_name_2400_02[] = "craft sts word";              //

static const char sdo_name_603F_00[] = "error code";
static const char sdo_name_6040_00[] = "control word";
static const char sdo_name_6041_00[] = "status word";
static const char sdo_name_605A_00[] = "quick stop option code";
static const char sdo_name_605B_00[] = "shutdown option code";
static const char sdo_name_605C_00[] = "disable operation option code";
static const char sdo_name_605D_00[] = "halt option code";
static const char sdo_name_605E_00[] = "fault reaction option code";
static const char sdo_name_6060_00[] = "modes of operation";
static const char sdo_name_6061_00[] = "modes of operation display";
static const char sdo_name_6062_00[] = "position demand value";
static const char sdo_name_6063_00[] = "position actual internal value";
static const char sdo_name_6064_00[] = "position actual value";
static const char sdo_name_6065_00[] = "following error window";
static const char sdo_name_6066_00[] = "following error timeout";
static const char sdo_name_6067_00[] = "position window";
static const char sdo_name_6068_00[] = "position window time";
static const char sdo_name_606C_00[] = "velocity actual value";
static const char sdo_name_606D_00[] = "velocity window";
static const char sdo_name_606E_00[] = "velocity window time";
static const char sdo_name_606F_00[] = "velocity threshold";
static const char sdo_name_6070_00[] = "velocity threshold time";
static const char sdo_name_6071_00[] = "target torque";
static const char sdo_name_6072_00[] = "max torque";
static const char sdo_name_6073_00[] = "max current";
static const char sdo_name_6075_00[] = "motor rated current";
static const char sdo_name_6077_00[] = "torque actual value";
static const char sdo_name_607A_00[] = "target position";
static const char sdo_name_607C_00[] = "home offset";
static const char sdo_name_607D[] = "software position limit";
static const char sdo_name_607D_00[] = "software position limit";
static const char sdo_name_607D_01[] = "min position limit";
static const char sdo_name_607D_02[] = "max position limit";
static const char sdo_name_607F_00[] = "max profile velocity";
static const char sdo_name_6080_00[] = "max motor speed";
static const char sdo_name_6085_00[] = "quick stop deceleration";
static const char sdo_name_6091[] = "gear ratio";
static const char sdo_name_6091_00[] = "gear ratio";
static const char sdo_name_6091_01[] = "motor revolutions";
static const char sdo_name_6091_02[] = "shaft revolutions";
static const char sdo_name_6093[] = "position factor";
static const char sdo_name_6093_00[] = "position factor";
static const char sdo_name_6093_01[] = "numerator";
static const char sdo_name_6093_02[] = "divisor";
static const char sdo_name_6094[] = "velocity encoder factor";
static const char sdo_name_6094_00[] = "velocity encoder factor";
static const char sdo_name_6094_01[] = "numerator";
static const char sdo_name_6094_02[] = "divisor";
static const char sdo_name_6098_00[] = "homing method";
static const char sdo_name_609A_00[] = "homing acceleration";
static const char sdo_name_60B0_00[] = "position offset";
static const char sdo_name_60B1_00[] = "velocity offset";
static const char sdo_name_60B2_00[] = "torque offset";
static const char sdo_name_60B8_00[] = "touch probe function";
static const char sdo_name_60B9_00[] = "touch probe status";
static const char sdo_name_60BA_00[] = "touch probe 1 positive edge position value";
static const char sdo_name_60BB_00[] = "touch probe 1 negative edge position value";
static const char sdo_name_60BC_00[] = "touch probe 2 positive edge position value";
static const char sdo_name_60BD_00[] = "touch probe 2 negative edge position value";
static const char sdo_name_60C2[] = "interpolation time period";
static const char sdo_name_60C2_00[] = "interpolation time period";
static const char sdo_name_60C2_01[] = "interpolation time period value";
static const char sdo_name_60C2_02[] = "interpolation time index";
static const char sdo_name_60E0_00[] = "positive torque limit value";
static const char sdo_name_60E1_00[] = "negative torque limit value";
static const char sdo_name_60F4_00[] = "following error actual value";
static const char sdo_name_60FD_00[] = "digital inputs";
static const char sdo_name_60FE[] = "digital outputs";
static const char sdo_name_60FE_00[] = "digital outputs";
static const char sdo_name_60FE_01[] = "physical outputs";
static const char sdo_name_60FE_02[] = "bit mask";
static const char sdo_name_60FF_00[] = "target velocity";



static const char sdo_name_6081_00[] = "Vel";              //速度
static const char sdo_name_6083_00[] = "Dec";              //减速度
static const char sdo_name_6084_00[] = "Acc";              //加速度


static const char sdo_name_6099_00[]="home vel";
static const char sdo_name_6099_01[]    = "first home vel";
static const char sdo_name_6099_02[]    = "second home vel";


static const char sdo_name_5500[] = "IPC_Mapping_Cfg";


static const char sdo_name_2024[]    = "encoder data";
static const char sdo_name_2024_00[] = "encoder data";
static const char sdo_name_2024_01[] = "single feedback";
static const char sdo_name_2024_02[] = "multi feedback";
static const char sdo_name_2024_03[] = "enc1 single feedback";
static const char sdo_name_2024_04[] = "enc1 multi feedback";

static const char sdo_name_2024_05[] = "clear enc1 alarm";
static const char sdo_name_2024_06[] = "clear enc2 alarm";
static const char sdo_name_2024_07[] = "clear enc1 multi";
static const char sdo_name_2024_08[] = "clear enc2 multi";
static const char sdo_name_2024_0B[] = "enc2 virtual feedback select";

static const char sdo_name_2110[]    = "control mode";
static const char sdo_name_2110_01[] = "user mode";



static const char sdo_name_2403[]    = "open loop force compensation parameter";
static const char sdo_name_2403_01[] = "open loop force compensation count";
static const char sdo_name_2403_02[] = "open loop force compensation position clear";
static const char sdo_name_2403_03[] = "open loop force compensation record current";

static const char sdo_name_2403_04[] = "open loop force compensation interval";
static const char sdo_name_2403_05[] = "open loop force compensation Coordinate offset";

static const char sdo_name_2404[]      = "force compensation table parameter";
static const char sdo_name_2404_data[] = "force compensation data";

static const char sdo_name_2405[]       = "close loop force parameter";
static const char sdo_name_2405_01[]    = "Target Pressure Offset Enable";
static const char sdo_name_2405_02[]    = "Pressure Compensation Direction";
static const char sdo_name_2405_03[]    = "Pressure Rise Detection Source";
static const char sdo_name_2405_04[]    = "Observed Pressure";
static const char sdo_name_2405_05[]    = "Applied Pressure Compensation";
static const char sdo_name_2405_06[]    = "Position-to-Pressure Conversion Factor";
static const char sdo_name_2405_07[]    = "Pressure Observer Offset";

static const char sdo_name_2406[]    = "closed loop force compensation function";
static const char sdo_name_2406_01[] = "target compensation force";
static const char sdo_name_2406_02[] = "feedback force";
static const char sdo_name_2406_03[] = "Compensation Enable Switch";

#define SDO_2404_ENTRY(_sub, _idx)                                      \
    {                                                                   \
        .subindex  = (_sub),                                            \
        .datatype  = DTYPE_INTEGER32,                                   \
        .bitlength = 32,                                                \
        .flag      = ATYPE_RW,                                          \
        .name      = &sdo_name_2404_data[0],                            \
        .value     = 0U,                                                \
                                                                        \
        .attr.attr.all      = 0x00,                                     \
        .attr.ram_addr      = (uint32_t)(&gSevDrv.sev_obj[0].ebap.fpc.prm.ftc_tbl[_idx]),  \
        .attr.ulim          = (int32_t)32767,         \
        .attr.llim          = (int32_t)-32768,         \
        .attr.default_value = 0U,                                       \
                                                                        \
        .callback  = (object_operation_callback_t)sdo_default_callback,    \
    }

const inter_object_desc_t SDO_1600[] =
{
    //0x1600 00
    { 0x00,DTYPE_UNSIGNED8, 8,  ATYPE_RW,&sdo_name_1600_00[0],0x00, 0, 0, {0},sdo_1A000_default_callback},
	//0x1600 01
	{ 0x01,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1600 02
	{ 0x02,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1600 03
	{ 0x03,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1600 04
	{ 0x04,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1600 05
	{ 0x05,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1600 06
	{ 0x06,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1600 07
	{ 0x07,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1600 08
	{ 0x08,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1600 09
	{ 0x09,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1600 0A
	{ 0x0A,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1600[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},

};

const inter_object_desc_t SDO_1601[] =
{
    //0x1601 00
    { 0x00,DTYPE_UNSIGNED8, 8,  ATYPE_RW,&sdo_name_1600_00[0],0x00, 0, 0, {0},sdo_1A000_default_callback},
	//0x1601 01
	{ 0x01,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1601[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1601 02
	{ 0x02,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1601[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1601 03
	{ 0x03,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1601[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1601 04
	{ 0x04,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1601[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1601 05
	{ 0x05,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1601[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1601 06
	{ 0x06,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1601[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1601 07
	{ 0x07,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1601[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1601 08
	{ 0x08,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1601[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1601 09
	{ 0x09,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1601[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1601 0A
	{ 0x0A,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1601[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},

};

const inter_object_desc_t SDO_1602[] =
{
    //0x1602 00
    { 0x00,DTYPE_UNSIGNED8, 8,  ATYPE_RW,&sdo_name_1600_00[0],0x00, 0, 0, {0},sdo_1A000_default_callback},
	//0x1602 01
	{ 0x01,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1602[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1602 02
	{ 0x02,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1602[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1602 03
	{ 0x03,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1602[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1602 04
	{ 0x04,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1602[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1602 05
	{ 0x05,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1602[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1602 06
	{ 0x06,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1602[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1602 07
	{ 0x07,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1602[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1602 08
	{ 0x08,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1602[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1602 09
	{ 0x09,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1602[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1602 0A
	{ 0x0A,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1602[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},

};

const inter_object_desc_t SDO_1603[] =
{
    //0x1603 00
    { 0x00,DTYPE_UNSIGNED8, 8,  ATYPE_RW,&sdo_name_1600_00[0],0x00, 0, 0, {0},sdo_1A000_default_callback},
	//0x1603 01
	{ 0x01,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1603[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1603 02
	{ 0x02,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1603[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1603 03
	{ 0x03,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1603[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1603 04
	{ 0x04,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1603[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1603 05
	{ 0x05,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1603[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1603 06
	{ 0x06,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1603[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1603 07
	{ 0x07,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1603[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1603 08
	{ 0x08,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1603[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1603 09
	{ 0x09,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1603[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1603 0A
	{ 0x0A,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1603[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},

};

const inter_object_desc_t SDO_1A00[] =
{
    //0x1A00 00
    { 0x00,DTYPE_UNSIGNED8, 8,  ATYPE_RW,&sdo_name_1A00_00[0],0x00, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A00 01
	{ 0x01,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A00 02
	{ 0x02,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A00 03
	{ 0x03,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A00 04
	{ 0x04,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A00 05
	{ 0x05,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A00 06
	{ 0x06,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A00 07
	{ 0x07,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A00 08
	{ 0x08,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A00 09
	{ 0x09,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A00 0A
	{ 0x0A,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A00[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},

};

const inter_object_desc_t SDO_1A01[] =
{
    //0x1A01 00
    { 0x00,DTYPE_UNSIGNED8, 8,  ATYPE_RW,&sdo_name_1A00_00[0],0x00, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A01 01
	{ 0x01,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A01[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A01 02
	{ 0x02,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A01[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A01 03
	{ 0x03,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A01[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A01 04
	{ 0x04,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A01[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A01 05
	{ 0x05,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A01[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A01 06
	{ 0x06,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A01[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A01 07
	{ 0x07,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A01[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A01 08
	{ 0x08,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A01[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A01 09
	{ 0x09,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A01[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A01 0A
	{ 0x0A,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A01[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},

};

const inter_object_desc_t SDO_1A02[] =
{
    //0x1A02 00
    { 0x00,DTYPE_UNSIGNED8, 8,  ATYPE_RW,&sdo_name_1A00_00[0],0x00, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A02 01
	{ 0x01,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A02[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A02 02
	{ 0x02,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A02[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A02 03
	{ 0x03,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A02[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A02 04
	{ 0x04,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A02[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A02 05
	{ 0x05,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A02[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A02 06
	{ 0x06,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A02[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A02 07
	{ 0x07,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A02[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A02 08
	{ 0x08,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A02[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A02 09
	{ 0x09,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A02[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A02 0A
	{ 0x0A,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A02[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},

};

const inter_object_desc_t SDO_1A03[] =
{
    //0x1A03 00
    { 0x00,DTYPE_UNSIGNED8, 8,  ATYPE_RW,&sdo_name_1A00_00[0],0x00, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A03 01
	{ 0x01,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A03[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A03 02
	{ 0x02,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A03[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A03 03
	{ 0x03,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A03[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A03 04
	{ 0x04,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A03[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A03 05
	{ 0x05,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A03[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A03 06
	{ 0x06,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A03[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A03 07
	{ 0x07,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A03[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A03 08
	{ 0x08,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A03[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A03 09
	{ 0x09,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A03[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},
	//0x1A03 0A
	{ 0x0A,DTYPE_UNSIGNED32,32, ATYPE_RW,&sdo_name_1A03[0],0x00000000, 0, 0, {0},sdo_1A000_default_callback},

};

//core communication RPDO entry
const inter_object_desc_t SDO_1C12[] =
{
    //0x1C12 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_1C12_00[0],
		.value     = 0x01,
    },
    //0x1C12 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C12_01[0],
		.value     = 0x1600,
    },
    //0x1C12 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C12_01[0],
		.value     = 0x1601,
    },
    //0x1C12 03
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C12_01[0],
		.value     = 0x1602,
    },
    //0x1C12 04
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C12_01[0],
		.value     = 0x1603,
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
        .flag      = ATYPE_RW,
        .name      = &sdo_name_1C13_00[0],
		.value     = 0x01,
    },
    //0x1C13 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C13_01[0],
		.value     = 0x1A00,
    },
    //0x1C13 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C13_01[0],
		.value     = 0x1A01,
    },
    //0x1C13 03
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C13_01[0],
		.value     = 0x1A02,
    },
    //0x1C13 04
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_1C13_01[0],
		.value     = 0x1A03,
    },
};

const inter_object_desc_t SDO_2000[] =
{
    //0x2000 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2000[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0xD,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2000 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_MOT_IRAT_1,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj[0].cur.mot.Irat_1)),
        .attr.ulim      = 327670,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2000_01_callback,
    },
    //0x2000 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj[0].cur.mot.Imax_1)),
        .attr.ulim      = 327670,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2000_01_callback,
    },
    //0x2000 03
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_MOT_SCT_1,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj[0].cur.mot.Sct_1)),
        .attr.ulim      = 327670,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2000 04
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_04[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_MOT_NOS_1,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj[0].cur.mot.Nos_1)),
        .attr.ulim      = 327670,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2000 05
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_05[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_MOT_SRAT_1,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj[0].cur.mot.Srat_1)),
        .attr.ulim      = 327670,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
     //0x2000 06
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_06[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_MOT_JM_1,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj[0].cur.mot.Jm_1)),
        .attr.ulim      = 0x70000000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
     //0x2000 07
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_07[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_MOT_JRAT_1,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj[0].cur.mot.Jrat_1)),
        .attr.ulim      = 32767,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
     //0x2000 08
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_08[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_MOT_PPN_1,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj[0].cur.mot.PPN_1)),
        .attr.ulim      = 32767,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
     //0x2000 09
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_09[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)0,
        .attr.ulim      = 32767,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
     //0x2000 0A
    {
        .subindex  = 0x0A,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_0A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_MOT_RM_1,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.mot.Rm_1)),
        .attr.ulim      = 65000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
     //0x2000 0B
    {
        .subindex  = 0x0B,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_0B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_MOT_RM_1,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.mot.Ldm_1)),
        .attr.ulim      = 65000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
     //0x2000 0C
    {
        .subindex  = 0x0C,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_0C[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_MOT_LQM_1,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.mot.Lqm_1)),
        .attr.ulim      = 65000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
     //0x2000 0D
    {
        .subindex  = 0x0D,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2000_0D[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_MOT_PHIM_1,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.mot.PHIm_1)),
        .attr.ulim      = 32767,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
};

const inter_object_desc_t SDO_2020[] =
{
    /* 0x00 子索引个数 */
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2020[0],
        .attr.attr.all  = 0x00,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0x0B,
        .attr.llim      = 0,
        .attr.default_value = 0x0B,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },

    /* 0x01 编码器1 单圈 */
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2020_01[0],
        .attr.attr.all  = 0x00,
        .attr.ram_addr  = (uint32_t)(0u),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2020_01_callback,
    },

    /* 0x02 编码器1 多圈 */
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2020_02[0],
        .attr.attr.all  = 0x00,
        .attr.ram_addr  = (uint32_t)(0u),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2020_02_callback,
    },

    /* 0x03 编码器2 单圈 */
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2020_03[0],
        .attr.attr.all  = 0x00,
        .attr.ram_addr  = (uint32_t)(0u),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2020_03_callback,
    },

    /* 0x04 编码器2 多圈 */
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2020_04[0],
        .attr.attr.all  = 0x00,
        .attr.ram_addr  = (uint32_t)(0u),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2020_04_callback,
    },
        /* 0x05 寻相力度: uint16_t, 1~350, rw, A, 0.1%, 2175h */
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2020_05[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_APIO_PRM_MIPA_CURR_CMD,
        .attr.ram_addr  = (uint32_t)(&gSevDrv.sev_obj[0].pos.apio.prm.mipa_curr_cmd),     /* TODO: 替换为寻相力度实际变量地址 */
        .attr.ulim      = 350,
        .attr.llim      = 1,
        .attr.default_value = 1,
        .callback  = (object_operation_callback_t)sdo_2020_05_callback,
    },

    /* 0x06 寻相方式: int16_t, 0~32767, rw, A, 218Dh */
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2020_06[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_MFJ_PRM_POS_ADJ_MOD,
        .attr.ram_addr  = (uint32_t)(&gSevDrv.sev_obj[0].mfj.prm.pos_adj_mod),     /* TODO: 替换为寻相方式实际变量地址 */
        .attr.ulim      = 32767,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2020_06_callback,
    },

    /* 0x07 寻相相位: int32_t, -2147483647~2147483647, rw, C, 202Bh */
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2020_07[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_RSV_PRM_POS_OFST_3,
        .attr.ram_addr  = (uint32_t)(&gSevDrv.sev_obj[0].cur.rsv.prm.pos_ofst_3),     /* TODO: 替换为寻相相位实际变量地址 */
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2020_07_callback,
    },

    /* 0x08 寻相时间: int32_t, -2147483647~2147483647, rw, A, 电流环时间, 2428h */
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2020_08[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_MFJ_PRM_POS_ADJ_TIMS_EX,
        .attr.ram_addr  = (uint32_t)(&gSevDrv.sev_obj[0].mfj.prm.pos_adj_tims_ex),     /* TODO: 替换为寻相时间实际变量地址 */
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2020_08_callback,
    },

    /* 0x09 寻相完成标志: uint16_t, 0~1, r, A, 3135h */
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2020_09[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&gSevDrv.sev_obj[0].mfj.pos_adj_flag),     /* TODO: 替换为寻相完成标志实际变量地址 */
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2020_09_callback,
    },

    /* 0x0A 上锁绕组寻相开关: uint16_t, 0~1, rw, O/C, 2174h */
    {
        .subindex  = 0x0A,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2020_0A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_APIO_PRM_USR_OPTION,
        .attr.ram_addr  = (uint32_t)(&gSevDrv.sev_obj[0].pos.apio.prm.usr_option),     /* TODO: 替换为上锁绕组寻相开关实际变量地址 */
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2020_0A_callback,
    },

    /* 0x0B 上电寻相开关: uint16_t, 0~1, rw, O/C, 22E6.bit.POMPF */
    {
        .subindex  = 0x0B,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2020_0B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_CFG_OPT2_ALL,
        .attr.ram_addr  = (uint32_t)(&gSevDrv.sev_obj[0].pos.seq.prm.cfg_opt2.all),     /* TODO: 替换为上电寻相开关实际变量地址 */
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2020_0B_callback,
    },

};

const inter_object_desc_t SDO_2040[] =
{
    //0x2040 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2040[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x0F,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2040 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2040_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PRO_PRM_VDC_ULIM_2,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pro.prm.vdc_ulim_2)),
        .attr.ulim      = 10000,
        .attr.llim      = 0,                         //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2040 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2040_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PRO_PRM_VDC_LLIM_2,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pro.prm.vdc_llim_2)),
        .attr.ulim      = 10000,
        .attr.llim      = 0,                         //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2040 03
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2040_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PRO_PRM_BK_ULIM_2,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pro.prm.bk_ulim_2)),
        .attr.ulim      = 10000,
        .attr.llim      = 1,                         //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2040 04
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2040_04[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PRO_PRM_BK_ULIM_2,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pro.prm.bk_llim_2)),
        .attr.ulim      = 10000,
        .attr.llim      = 0,                         //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2040 05
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2040_05[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PWR_PRM_DYN_BRAK_WAIT_TIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pwr.prm.dyn_brak_wait_tim)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,                         //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2040 06
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2040_06[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PWR_PRM_DYN_BRAK_WAIT_TIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pwr.prm.dyn_brak_hold_tim)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,                         //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2040 07
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2040_07[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PWR_PRM_DYN_BRAKE_LAG_TIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pwr.prm.dyn_brake_lag_tim)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,                         //the sdo sub object number
        .callback  = sdo_default_callback,
    },
     //0x2040 08
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2040_08[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PWR_PRM_MASK_FLAG_ALL,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pwr.prm.mask_flag.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,                         //the sdo sub object number
        .callback  = sdo_default_callback,
    },
     //0x2040 09
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2040_09[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PWR_PRM_DB_CURR_LIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pwr.prm.db_curr_lim)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,                         //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2040 0A
    {
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2040_0A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PWR_PRM_DB_CURR_LIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pwr.prm.out_brak_wait_tim)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,                         //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2040 0B
    {
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2040_0B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_HOLD_TIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pwr.prm.out_brake_hold_tim)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,                         //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2040 0C
    {
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2040_0C[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_LAG_TIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pwr.prm.out_brake_lag_tim)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,                         //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2040 0D
    {
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2040_0D[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_LPF_PRM_TFD,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pwr.prm.out_brak_delay_tim)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,                         //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2040 0E
    {
        .subindex  = 0x0E,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2040_0E[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PWR_PRM_SOFT_OFF_THD_2,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pwr.prm.mask_flag.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,                         //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2040 0F
    {
        .subindex  = 0x0F,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2040_0F[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PWR_PRM_SOFT_OFF_THD_2,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pwr.prm.mask_flag.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,                         //the sdo sub object number
        .callback  = sdo_default_callback,
    },
};

const inter_object_desc_t SDO_2050[] =
{
    //0x2050 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x15,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2050 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_LPF_PRM_MASK_FLAG_ALL,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.lpf.prm.mask_flag.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2050 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_LPF_PRM_TFQ,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.lpf.prm.tfq)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2050 03
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_CTL_PRM_FNQ_4,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.ctl.prm.Tiq_4)),
        .attr.ulim      = 32767,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2050 04
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_04[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_CTL_PRM_TIQ_4,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.ctl.prm.fnq_4)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2050 05
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_05[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PRM_MASK_FLAG_ALL,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.prm.mask_flag.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2050 06
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_06[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_FWK_PRM_KP,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.fwk.prm.kp)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2050 07
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_07[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_FWK_PRM_KI,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.fwk.prm.ki)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
     //0x2050 08
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_08[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_IQR_ABS_LIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.fwk.prm.fwo_ulim)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
     //0x2050 09
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_09[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_IQR_LIM_DELAY_TIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.fwk.prm.fwo_llim)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2050 0A
    {
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_0A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_CCMD_DIR,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->pos.seq.prm.ccmd_dir)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2050 0B
    {
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_0B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_IQR_ABS_LIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->pos.seq.prm.iqr_abs_lim)),
        .attr.ulim      = 3000,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2050 0C
    {
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_0C[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_IQR_LIM_DELAY_TIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->pos.seq.prm.iqr_lim_delay_tim)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2050 0D
    {
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2050_0D[0],
        .callback  = sdo_default_callback,
    },
    //0x2050 0E
    {
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2050_0E[0],
        .callback  = sdo_default_callback,
    },
    //0x2050 0F
    {
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2050_0F[0],
        .callback  = sdo_default_callback,
    },
    //0x2050 10
    {
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_10[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_IDR_HEAT_COMP,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->pos.seq.prm.idr_heat_comp)),
        .attr.ulim      = 1000,
        .attr.llim      = -1000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2050_10_callback,
    },
    //0x2050 11
    {
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_11[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_IDR_RMP_DETA,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->pos.seq.prm.idr_rmp_deta)),
        .attr.ulim      = 0x3E8,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2050_10_callback,
    },
    //0x2050 12
    {
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_12[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x00,
        .attr.ulim      = 0x01,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2050_12_callback,
    },
    //0x2050 13
    {
        .subindex  = 0x13,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_13[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x00,
        .attr.ulim      = 0x01,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2050_13_callback,
    },
    //0x2050 14
    {
        .subindex  = 0x14,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_14[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x00,
        .attr.ulim      = 0x01,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2050_14_callback,
    },
    //0x2050 15
    {
        .subindex  = 0x15,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2050_10[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_IDR_HEAT_COMP,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->pos.seq.prm.idr_heat_comp)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,
        .callback  = (object_operation_callback_t)sdo_2050_15_callback,
    },
};
const inter_object_desc_t SDO_2060[] =
{
    //0x2060 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x0C,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2060 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2060_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_CTL_PRM_FN_FST_5,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->vel.ctl.prm.fn_fst_5)),
        .attr.ulim      = 30000,
        .attr.llim      = 0,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_2060_01_callback,
    },
        //0x2060 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2060_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_CTL_PRM_TI_FST_5,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->vel.ctl.prm.ti_fst_5)),
        .attr.ulim      = 32767,
        .attr.llim      = 1,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_2060_02_callback,
    },
    //0x2060 03
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2060_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_RSV_PRM_KLPF_SPD_FB,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj[0].cur.rsv.prm.klpf_spd_fb)),//
        .attr.ulim      = 16777216,
        .attr.llim      = 1,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2060 04
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2060_04[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_CTL_PRM_KVI_SW_EN,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj[0].vel.ctl.prm.kvi_sw_en)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2060 05
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2060_05[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_CTL_PRM_FN_SEC_5,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->vel.ctl.prm.fn_sec_5)),//
        .attr.ulim      = 32767,
        .attr.llim      = 1,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2060 06
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2060_06[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_CTL_PRM_TI_SEC_5,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->vel.ctl.prm.ti_sec_5)),
        .attr.ulim      = 32767,
        .attr.llim      = 1,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2060 07
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2060_07[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_CTL_PRM_KVI_SW_TIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->vel.ctl.prm.kvi_sw_tim)),//
        .attr.ulim      = 8191,
        .attr.llim      = 1,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2060 08
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2060_08[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_CTL_PRM_KVI_SW_SPD_ULIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->vel.ctl.prm.kvi_sw_spd_ulim)),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2060 09
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2060_09[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_CTL_PRM_KVI_SW_SPD_LLIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->vel.ctl.prm.kvi_sw_spd_llim)),//
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2060 0A
    {
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2060_0A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_VELR_DIR,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->pos.seq.prm.velr_dir)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2060 0B
    {
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2060_0B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PRO_PRM_SPD_ERR_LIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pro.prm.spd_err_lim)),//
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2060 0C
    {
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2060_0C[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_PRO_PRM_SPD_ERR_WIN_TIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pro.prm.spd_err_win_tim)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
};

const inter_object_desc_t SDO_2061[] =
{
    //0x2061 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2061[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x3C,
        .callback  = sdo_default_callback,
    },
    //0x2061 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_0_FIT_SEL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].fit_sel)),
        .attr.ulim      = 4,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN1,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].fn1)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 03
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN2,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].fn2)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 04
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_04[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_0_QX2,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].qx2)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 05
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_05[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].fn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 06
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_06[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_0_QX_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].qx_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 07
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_07[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_0_KN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].kn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 08
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_08[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].fn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 09
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_09[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_0_QX_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].qx_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 0A
    {
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_0A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_0_KN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].kn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 0B
    {
        .subindex  = 0x0B,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_0B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_1_FIT_SEL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].fit_sel)),
        .attr.ulim      = 4,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 0C
    {
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_0C[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_1_FN1,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].fn1)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 0D
    {
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_0D[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_1_FN2,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].fn2)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 0E
    {
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_0E[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_1_QX2,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].qx2)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 0F
    {
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_0F[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_1_FN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].fn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 10
    {
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_10[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_1_QX_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].qx_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 11
    {
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_11[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_1_KN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].kn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 12
    {
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_12[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_1_FN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].fn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 13
    {
        .subindex  = 0x13,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_13[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_1_QX_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].qx_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 14
    {
        .subindex  = 0x14,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_14[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_1_KN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].kn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 15
    {
        .subindex  = 0x15,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_15[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_2_FIT_SEL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].fit_sel)),
        .attr.ulim      = 4,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 16
    {
        .subindex  = 0x16,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_16[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_2_FN1,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].fn1)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 17
    {
        .subindex  = 0x17,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_17[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_2_FN2,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].fn2)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 18
    {
        .subindex  = 0x18,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_18[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_2_QX2,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].qx2)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 19
    {
        .subindex  = 0x19,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_19[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_2_FN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].fn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 1A
    {
        .subindex  = 0x1A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_1A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_2_QX_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].qx_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 1B
    {
        .subindex  = 0x1B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_1B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_2_KN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].kn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 1C
    {
        .subindex  = 0x1C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_1C[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_2_FN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].fn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 1D
    {
        .subindex  = 0x1D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_1D[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_2_QX_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].qx_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 1E
    {
        .subindex  = 0x1E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_1E[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_2_KN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].kn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 1F
    {
        .subindex  = 0x1F,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_1F[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_3_FIT_SEL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].fit_sel)),
        .attr.ulim      = 4,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 20
    {
        .subindex  = 0x20,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_20[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_3_FN1,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].fn1)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 21
    {
        .subindex  = 0x21,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_21[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_3_FN2,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].fn2)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 22
    {
        .subindex  = 0x22,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_22[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_3_QX2,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].qx2)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 23
    {
        .subindex  = 0x23,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_23[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_3_FN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].fn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 24
    {
        .subindex  = 0x24,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_24[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_3_QX_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].qx_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 25
    {
        .subindex  = 0x25,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_25[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_3_KN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].kn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 26
    {
        .subindex  = 0x26,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_26[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_3_FN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].fn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 27
    {
        .subindex  = 0x27,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_27[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_3_QX_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].qx_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 28
    {
        .subindex  = 0x28,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_28[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_3_KN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].kn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 29
    {
        .subindex  = 0x29,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_29[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_4_FIT_SEL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].fit_sel)),
        .attr.ulim      = 4,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 2A
    {
        .subindex  = 0x2A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_2A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_4_FN1,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].fn1)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 2B
    {
        .subindex  = 0x2B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_2B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_4_FN2,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].fn2)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 2C
    {
        .subindex  = 0x2C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_2C[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_4_QX2,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].qx2)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 2D
    {
        .subindex  = 0x2D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_2D[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_4_FN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].fn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 2E
    {
        .subindex  = 0x2E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_2E[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_4_QX_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].qx_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 2F
    {
        .subindex  = 0x2F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_2F[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_4_KN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].kn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 30
    {
        .subindex  = 0x30,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_30[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_4_FN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].fn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 31
    {
        .subindex  = 0x31,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_31[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_4_QX_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].qx_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 32
    {
        .subindex  = 0x32,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_32[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_4_KN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].kn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 33
    {
        .subindex  = 0x33,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_33[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_5_FIT_SEL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].fit_sel)),
        .attr.ulim      = 4,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 34
    {
        .subindex  = 0x34,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_34[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_5_FN1,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].fn1)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 35
    {
        .subindex  = 0x35,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_35[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_5_FN2,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].fn2)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 36
    {
        .subindex  = 0x36,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_36[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_5_QX2,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].qx2)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 37
    {
        .subindex  = 0x37,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_37[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_5_FN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].fn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 38
    {
        .subindex  = 0x38,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_38[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_5_QX_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].qx_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 39
    {
        .subindex  = 0x39,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_39[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_5_KN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].kn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 3A
    {
        .subindex  = 0x3A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_3A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_5_FN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].fn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 3B
    {
        .subindex  = 0x3B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_3B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_5_QX_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].qx_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
    //0x2061 3C
    {
        .subindex  = 0x3C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2061_3C[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_TRF_PRM_PRMF_5_KN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].kn_nch)),
        .attr.ulim      = 30000,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2061_callback,
    },
};

//


const inter_object_desc_t SDO_2062[] =
{
    //0x2062 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2062[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x22,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2062 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_CTL_PRM_FN_FST_6,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj[0].pos.ctl.prm.fn_fst_6)),
        .attr.ulim      = 32000,
        .attr.llim      = 0,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_2062_01_callback,
    },
    //0x2062 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_CTL_PRM_CFG_OPT_ALL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.cfg_opt.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 03
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_CTL_PRM_KPI,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.kpi)),
        .attr.ulim      = 128,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 04
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_04[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_CTL_PRM_KPD,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.kpd)),
        .attr.ulim      = 65535,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 05
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_05[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_CTL_PRM_KLPF_DPERR,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.klpf_dperr)),
        .attr.ulim      = 128,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 06
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_06[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FIT_PRM_PRMF_0_FIT_SEL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].fit_sel)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 07
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_07[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_CTL_PRM_FN_SEC_6,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.fn_sec_6)),
        .attr.ulim      = 32767,
        .attr.llim      = 1,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 08
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_08[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_CTL_PRM_KP_SW_TIM,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.kp_sw_tim)),
        .attr.ulim      = 8192,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 09
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_09[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_CTL_PRM_KP_SW_SPD_ULIM,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.kp_sw_spd_ulim)),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 0A
    {
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_0A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_CTL_PRM_KP_SW_SPD_LLIM,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.kp_sw_spd_llim)),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 0B
    {
        .subindex  = 0x0B,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_0B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FFD_PRM_MASK_FLAG_ALL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.mask_flag.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 0C
    {
        .subindex  = 0x0C,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_0C[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FFD_PRM_KGV_6,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.kgv_6)),
        .attr.ulim      = 8192,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 0D
    {
        .subindex  = 0x0D,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_0D[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FFD_PRM_MASK_FLAG_ALL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.mask_flag.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 0E
    {
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_0E[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FFD_PRM_TFV,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.tfv)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 0F
    {
        .subindex  = 0x0F,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_0F[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FFD_PRM_MASK_FLAG_ALL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.mask_flag.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 10
    {
        .subindex  = 0x10,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_10[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FFD_PRM_KGA_6,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.kga_6)),
        .attr.ulim      = 8192,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 11
    {
        .subindex  = 0x11,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_11[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FFD_PRM_MASK_FLAG_ALL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.mask_flag.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 12
    {
        .subindex  = 0x12,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_12[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FFD_PRM_TFA,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.tfa)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 13
    {
        .subindex  = 0x13,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_13[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FFD_PRM_MASK_FLAG_ALL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.mask_flag.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 14
    {
        .subindex  = 0x14,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_14[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FFD_PRM_KDTQ_TO_JERK,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.kdtq_to_jerk)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 15
    {
        .subindex  = 0x15,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_15[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FIT_PRM_MASK_FLAG_ALL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.mask_flag.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 16
    {
        .subindex  = 0x16,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_16[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FIT_PRM_MAF_NUM,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.maf_num)),
        .attr.ulim      = 1023,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 17
    {
        .subindex  = 0x17,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_17[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FIT_PRM_MASK_FLAG_ALL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.mask_flag.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 18
    {
        .subindex  = 0x18,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_18[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FIT_PRM_PRMF_0_FIT_SEL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].fit_sel)),
        .attr.ulim      = 4,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 19
    {
        .subindex  = 0x19,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_19[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FIT_PRM_PRMF_0_FN1,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].fn1)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 1A
    {
        .subindex  = 0x1A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_1A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FIT_PRM_PRMF_0_FN2,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].fn2)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 1B
    {
        .subindex  = 0x1B,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_1B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FIT_PRM_PRMF_0_QX2,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].qx2)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 1C
    {
        .subindex  = 0x1C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_1C[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FIT_PRM_PRMF_0_QX2,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].fn_nch)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 1D
    {
        .subindex  = 0x1D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_1D[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FIT_PRM_PRMF_0_QX_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].qx_nch)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 1E
    {
        .subindex  = 0x1E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_1E[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FIT_PRM_PRMF_0_KN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].kn_nch)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 1F
    {
        .subindex  = 0x1F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_1F[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FIT_PRM_PRMF_0_QX2,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].fn_nch)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 20
    {
        .subindex  = 0x20,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_20[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FIT_PRM_PRMF_0_QX_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].qx_nch)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 21
    {
        .subindex  = 0x21,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_21[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_FIT_PRM_PRMF_0_KN_NCH,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].kn_nch)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x2062 22
    {
        .subindex  = 0x22,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_22[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_MASK_FLAG_ALL,
        .attr.ram_addr  = (Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.mask_flag.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
};

const inter_object_desc_t SDO_2064[] =
{
    //0x2064 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2064[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x4,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2064 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2064_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_APIO_PRM_START_IOI_MASK,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->pos.apio.prm.start_ioi_mask)),
        .attr.ulim      = 65535,
        .attr.llim      = 0,
        .callback  = sdo_default_callback,
    },
    //0x2064 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2064_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_APIO_PRM_STOP_IOI_MASK,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->pos.apio.prm.stop_ioi_mask)),
        .attr.ulim      = 65535,
        .attr.llim      = 0,
        .callback  = sdo_default_callback,
    },
    //0x2064 03
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2064_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_APIO_PRM_CLEAR_IOI_MASK,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->pos.apio.prm.clear_ioi_mask)),
        .attr.ulim      = 65535,
        .attr.llim      = 0,
        .callback  = sdo_default_callback,
    },
    //0x2064 04
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2064_04[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_APIO_PRM_MODE_SW_IOI_MASK,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->pos.apio.prm.mode_sw_ioi_mask)),
        .attr.ulim      = 65535,
        .attr.llim      = 0,
        .callback  = sdo_default_callback,
    },
};

const inter_object_desc_t SDO_2100[] =
{
    //0x2100 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2100[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x0C,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2100 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2100_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_PREC_PRM_KPP,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->prec.prm.kpp)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .callback  = sdo_default_callback,
    },
    //0x2100 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2100_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_PREC_PRM_KIP,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->prec.prm.kip)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .callback  = sdo_default_callback,
    },
    //0x2100 03
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2100_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_PREC_PRM_KDP,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->prec.prm.kdp)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .callback  = sdo_default_callback,
    },
    //0x2100 04
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2100_04[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_PREC_PRM_KLPF_DPO,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->prec.prm.klpf_dpo)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .callback  = sdo_default_callback,
    },
    //0x2100 05
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2100_05[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_PREC_PRM_ABS_LIM_RAT,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->prec.prm.abs_lim_rat)),
        .attr.ulim      = 65535,
        .attr.llim      = 0,
        .callback  = sdo_2100_callback,
    },
    //0x2100 06
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2100_06[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_ADC_PRM_KLPF_PRE_FB,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.adc.prm.klpf_pre_fb)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,
        .callback  = sdo_default_callback,
    },
    //0x2100 07
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2100_07[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_PRFT_PRM_PRE_ERR_LIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->prft.prm.pre_err_lim)),
        .attr.ulim      = 16777216,
        .attr.llim      = 0,
        .callback  = sdo_default_callback,
    },
    //0x2100 08
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2100_08[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_PREC_PRM_MASK_FLAG_ALL,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->prec.prm.mask_flag.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .callback  = sdo_default_callback,
    },
    //0x2100 09
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2100_09[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_PREC_PRM_MASK_FLAG_ALL,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->prec.prm.mask_flag.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .callback  = sdo_default_callback,
    },
    //0x2100 0A
    {
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2100_0A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_PREC_PRM_TF_RMP,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->prec.prm.tf_rmp)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .callback  = sdo_2100_callback,
    },
    //0x2100 0B
    {
        .subindex  = 0x0B,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2100_0B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_PREC_PRM_MASK_FLAG_ALL,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->prec.prm.mask_flag.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .callback  = sdo_default_callback,
    },
    //0x2100 0C
    {
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2100_0C[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_PREC_PRM_TF_RMP,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->prec.prm.tf_rmp)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .callback  = sdo_default_callback,
    },
};

const inter_object_desc_t SDO_2210[] =
{
    /* SubIndex 0x00:   ǰ ѵǼǵ   Ч           */
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2210[0],
        .value     = 0x0FU,

        .attr.attr.all      = 0x00,
		.attr.fram_addr = 0x0000,
        .attr.ram_addr      = (uint32_t)0U,
        .attr.ulim          = 255U,
        .attr.llim          = 0U,
        .attr.default_value = 0x0F,

        .callback  = (object_operation_callback_t)sdo_default_callback,
    },

    /* SubIndex 0x01: IO л Ť     ƹ    */
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2210_01[0],
        .value     = 0U,
        .attr.attr.all      = 0x00,
        .attr.fram_addr =  SEV_OBJ_POS_APIO_PRM_TQR_ABS_RAT_LIM_SEC,
        .attr.ram_addr      =(uint32_t)(&gSevDrv.sev_obj[0].pos.apio.prm.tqr_abs_rat_lim_sec),
        .attr.ulim          = 10000U,
        .attr.llim          = 0U,
        .attr.default_value = 0U,
        .callback  = (object_operation_callback_t)sdo_2210_01_callback,
    },
    //0x2210 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2210_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 32767,
        .attr.llim      = -32768,
        .attr.default_value = 0x00,                          //state
        .callback  = sdo_default_callback,
    },
     /* SubIndex 0x03: */
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2210_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 10000,
        .attr.llim      = 0,
        .callback  = sdo_default_callback,
    },
    /* SubIndex 0x04: */
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 10000,
        .attr.llim      = -10000,
        .callback  = sdo_default_callback,
    },


    /* SubIndex 0x05: */
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 10000,
        .attr.llim      = -10000,
        .callback  = sdo_default_callback,
    },


    /* SubIndex 0x06: */
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 10000,
        .attr.llim      = -10000,
        .callback  = sdo_default_callback,
    },


    /* SubIndex 0x07: */
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 10000,
        .attr.llim      = -10000,
        .callback  = sdo_default_callback,
    },

    /* SubIndex 0x08: */
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 10000,
        .attr.llim      = -10000,
        .callback  = sdo_default_callback,
    },


    /* SubIndex 0x09: */
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .callback  = sdo_default_callback,
    },

    /* SubIndex 0x0A: */
    {
        .subindex  = 0x0A,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2210_0A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_ADC_PRM_T_MOT_OFST,
        .attr.ram_addr  = (uint32_t)(&gSevDrv.sev_obj->cur.adc.prm.t_mot_ofst),
        .attr.ulim      = 32767,
        .attr.llim      = -32768,
        .callback  = sdo_2210_0A_callback,
    },
	    /* SubIndex 0x0B: */
    {
        .subindex  = 0x0B,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2210_0B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_MASK_FLAG_ALL,
        .attr.ram_addr  = (uint32_t)(&gSevDrv.sev_obj->pos.seq.prm.mask_flag.all),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .callback  = NULL,
    },
    /* SubIndex 0x0C: */
    {
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2210_0C[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_SOFT_POS_LIM_POS,
        .attr.ram_addr  = (uint32_t)&(gSevDrv.sev_obj->pos.seq.prm.soft_pos_lim_pos),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .callback  = sdo_2210_0C_callback,
    },
	/* SubIndex 0x0D: */
    {
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2210_0C[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_SOFT_POS_LIM_POS,
        .attr.ram_addr  = (uint32_t)&(gSevDrv.sev_obj->pos.seq.prm.soft_pos_lim_pos),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .callback  = NULL,
    },
    /* SubIndex 0x0E: */
    {
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2210_0E[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_SOFT_POS_LIM_NEG,
        .attr.ram_addr  = (uint32_t)&(gSevDrv.sev_obj->pos.seq.prm.soft_pos_lim_neg),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .callback  = sdo_2210_0E_callback,
    },
	/* SubIndex 0x0F: */
    {
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2210_0E[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_SOFT_POS_LIM_NEG,
        .attr.ram_addr  = (uint32_t)&(gSevDrv.sev_obj->pos.seq.prm.soft_pos_lim_neg),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .callback  = NULL,
    },
};

const inter_object_desc_t SDO_2303[] =
{
    /* SubIndex 0x00: */
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x0A,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2303 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2303_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.rsv.acc_enc_fb)),
        .attr.ulim      = 32767,
        .attr.llim      = -32768,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_2303_01_callback,
    },
    //0x2303 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2210_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 32767,
        .attr.llim      = -32768,
        .attr.default_value = 0x00,                          //state
        .callback  = sdo_default_callback,
    },
     /* SubIndex 0x03: */
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2210_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 10000,
        .attr.llim      = 0,
        .callback  = sdo_default_callback,
    },
    /* SubIndex 0x04: */
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .callback  = sdo_default_callback,
    },


    /* SubIndex 0x05: */
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .callback  = sdo_default_callback,
    },


    /* SubIndex 0x06: */
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .callback  = sdo_default_callback,
    },


    /* SubIndex 0x07: */
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .callback  = sdo_default_callback,
    },

    /* SubIndex 0x08: */
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .callback  = sdo_default_callback,
    },


    /* SubIndex 0x09: */
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .callback  = sdo_default_callback,
    },

    /* SubIndex 0x0A: */
    {
        .subindex  = 0x0A,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x32767,
        .attr.llim      = -0x32767,
        .callback  = sdo_2210_0A_callback,
    }
};

const inter_object_desc_t SDO_2304[] =
{
    //0x2304 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2304[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x1,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2304 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2304_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_DOB_PRM_MASK_FLAG_ALL,
        .attr.ram_addr  = (uint32_t)&(gSevDrv.sev_obj->dob.prm.mask_flag.all),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_2304_01_callback,
    },
};

const inter_object_desc_t SDO_2305[] =
{
    //0x2305 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2305[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x0E,
        .callback  = sdo_default_callback,
    },
    //0x2305 01 Restart (WO)
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_WO,
        .name      = &sdo_name_2305_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFF,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2305_callback,
    },
    //0x2305 02 Arm (WO)
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_WO,
        .name      = &sdo_name_2305_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFF,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2305_callback,
    },
    //0x2305 03 Pause (WO)
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_WO,
        .name      = &sdo_name_2305_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFF,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2305_callback,
    },
    //0x2305 04 Resume (WO)
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_WO,
        .name      = &sdo_name_2305_04[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFF,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2305_callback,
    },
    //0x2305 05 Status (RO)
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2305_05[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFF,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2305_callback,
    },
    //0x2305 06 Mode (RO)
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2305_06[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFF,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2305_callback,
    },
    //0x2305 07 WriteIndex (RO)
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2305_07[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFF,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2305_callback,
    },
    //0x2305 08 GroupCount (RO)
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2305_08[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFF,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2305_callback,
    },
    //0x2305 09 MaxType (RO) - 固件支持的 INFO Type 上限(=WAVE_RECORD_MAX_INFO_TYPE)。
    //上位机能力探测: 读到 N 则 Type1..N 可下发; 老固件无 0x2305(读失败)按 MaxType=1 处理。
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2305_09[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFF,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2305_callback,
    },
    //0x2305 0A StorageType (RO) - 黑匣子数据存储介质类型(=WAVE_RECORD_STORAGE_TYPE)。
    //0=未知, 1=NOR Flash(擦写有寿命, WriteLimit 上限有保护意义), 2=FRAM/NVRAM(无磨损, 上限可选)。
    //上位机读此值提示用户是否设置 wl 上限。
    {
        .subindex  = 0x0A,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2305_0A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFF,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2305_callback,
    },
    //0x2305 0B BufMaxSize (RO, bytes)
    {
        .subindex  = 0x0B,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2305_0B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFFFFFF,
        .attr.llim      = 0x00000000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2305_callback,
    },
    //0x2305 0C FlashDataSize (RO, bytes)
    {
        .subindex  = 0x0C,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2305_0C[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFFFFFF,
        .attr.llim      = 0x00000000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2305_callback,
    },
    //0x2305 0D Fingerprint (RO) - 当前已装载配置的指纹(INFO Head.Fingerprint)。
    //上位机写完配置 + Restart 后读回比对: 相等 = 新配置已被固件解析装载;
    //不等 = Restart 未执行(旧指纹)或装载的是别的配置。
    {
        .subindex  = 0x0D,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2305_0D[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFF,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2305_callback,
    },
    {
        .subindex  = 0x0E,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2305_0E[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFF,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_2305_callback,
    },
};

const inter_object_desc_t SDO_2306[] =
{
    //0x2306 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2306[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x9,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2306 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2306_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->swp.swp_req)),
        .attr.ulim      = 4,
        .attr.llim      = 0,
        .attr.default_value = 0x00,                          //0/none or cancel,1/start sweep,2/finish sweep
        .callback  = sdo_default_callback,
    },
    //0x2306 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2306_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->swp.swp_sts)),
        .attr.ulim      = 32767,
        .attr.llim      = -32768,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2306 03  0x2101 (vel.idf.prm.work_mode)(扫频信号类型)
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2306_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->vel.idf.prm.work_mode)),
        .attr.ulim      = 32767,
        .attr.llim      = -32768,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2306 04  0x2102 (vel.idf.prm.kg_exci)(信号幅值)
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2306_04[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->vel.idf.prm.kg_exci)),
        .attr.ulim      = 32767,
        .attr.llim      = -32768,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2306 05  0x228A (vel.idf.prm.sin_hz_start)
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2306_05[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->vel.idf.prm.sin_hz_start)),
        .attr.ulim      = 32767,
        .attr.llim      = -32768,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2306 06  0x228B (vel.idf.prm.sin_hz_step)
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2306_06[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->vel.idf.prm.sin_hz_step)),
        .attr.ulim      = 32767,
        .attr.llim      = -32768,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2306 07  0x2106 (vel.idf.prm.mov_finish_tim)
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2306_07[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->vel.idf.prm.mov_finish_tim)),
        .attr.ulim      = (uint32_t)2147483647,
        .attr.llim      = ((int32_t)-2147483648),
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2306 08  0x21B8 (dob.prm.iqr_gra)
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2306_08[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->swp.swp_curr_bias)),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
    //0x2306 09  0x325B (vel.idf.exci_state)(扫频状态)
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2306_09[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->vel.idf.exci_state)),
        .attr.ulim      = 32767,
        .attr.llim      = -32768,
        .attr.default_value = 0x00,
        .callback  = sdo_default_callback,
    },
};

const inter_object_desc_t SDO_3100[] =
{
    //0x3100 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x0B,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x3100 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3100_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj[0].ebap.fpc.work_mode)),
        .attr.ulim      = 0x0000,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_3100_01_callback,
    },
    //0x3100 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3100_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.ext_mode)),
        .attr.ulim      = 0x0001,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_3100_02_callback,
    },
    //0x3100 03
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3100_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->pos.seq.ctl_word.all)),
        .attr.ulim      = 0x0002,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_3100_03_callback,
    },
    //0x3100 04
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3100_04[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.usr_retra_flag)),
        .attr.ulim      = 0x0000,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_3100_04_callback,
    },
    //0x3100 05
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3100_05[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.stop_flag)),
        .attr.ulim      = 0x0000,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x3100 06
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3100_06[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.pre_reach_flag)),
        .attr.ulim      = 0x0000,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x3100 07
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3100_07[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.cfg_opt.all)),
        .attr.ulim      = 0x0000,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_3100_07_callback,
    },
     //0x3100 08
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3100_08[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pro.prm.alm_mask_flag.all)),
        .attr.ulim      = 0x0001,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_3100_08_callback,
    },
    //0x3100 09
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3100_09[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.hold_pre_pos)),
        .attr.ulim      = 0x0000,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_3100_09_callback,
    },
    //0x3100 0A
    {
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3100_0A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.force_hold_cnt2)),
        .attr.ulim      = 0x0000,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
     //0x3100 0B
    {
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3100_0B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.pml_flag)),
        .attr.ulim      = 0x0001,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_3100_0B_callback,
    },
};


const inter_object_desc_t SDO_3101[] =
{
    //0x3101 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x11,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x3101 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_POS_MV_LIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.pos_mv_lim)),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 2000,
        .callback  = (object_operation_callback_t)sdo_3101_01_callback,
    },
     //0x3101 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_VCMD_SW_POS_THD,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.vcmd_sw_pos_thd)),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 1200,
        .callback  = (object_operation_callback_t)sdo_3101_02_callback,
    },
    //0x3101 03
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_FFWD_POS_CMD,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.ffwd_pos_cmd)),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 1200,
        .callback  = (object_operation_callback_t)sdo_3101_03_callback,
    },
    //0x3101 04
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_04[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_RETRA_POS_CMD,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.retra_pos_cmd)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 1200,
        .callback  = (object_operation_callback_t)sdo_3101_04_callback,
    },

    //0x3101 05
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_05[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_PROF_MAX_SPD,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.prof_max_spd)),
        .attr.ulim      = 0x1000000,
        .attr.llim      = 1,
        .attr.default_value = 0x800000,
        .callback  = (object_operation_callback_t)sdo_3101_05_callback,
    },

    //0x3101 06
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_06[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_PROF_VEL_CMD_FST,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.prof_vel_cmd_fst)),
        .attr.ulim      = 0x1000000,
        .attr.llim      = 0,
        .attr.default_value = 1,
        .callback  = (object_operation_callback_t)sdo_3101_05_callback,
    },
    //0x3101 07
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_07[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_PROF_VEL_CMD_SEC,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.prof_vel_cmd_sec)),
        .attr.ulim      = 0x1000000,
        .attr.llim      = 0,
        .attr.default_value = 1,
        .callback  = (object_operation_callback_t)sdo_3101_05_callback,
    },
    //0x3101 08
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_08[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_FORCE_STOP_VEL_ULIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.force_stop_vel_ulim)),
        .attr.ulim      = 0x1000000,
        .attr.llim      = 1,
        .attr.default_value = 1,
        .callback  = (object_operation_callback_t)sdo_3101_05_callback,
    },

    //0x3101 09
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_09[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_PROF_ACC,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.prof_acc)),
        .attr.ulim      = 0x70000000,
        .attr.llim      = 1,
        .attr.default_value = 4800,
        .callback  = (object_operation_callback_t)sdo_3101_09_callback,
    },
    //0x3101 0a
    {
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_0A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_PROF_DEC,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.prof_dec)),
        .attr.ulim      = 0x70000000,
        .attr.llim      = 1,
        .attr.default_value = 4800,
        .callback  = (object_operation_callback_t)sdo_3101_09_callback,
    },

    //0x3101 0B
    {
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_0B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_PRM_POS_SETTING_TIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.prm.pos_setting_tim)),
        .attr.ulim      = 0x7fff,
        .attr.llim      = 0,
        .attr.default_value = 1,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x3101 0C
    {
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_0C[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_FORCE_HOLD_TIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.force_hold_tim)),
        .attr.ulim      = 0x7fff,
        .attr.llim      = 0,
        .attr.default_value = 1,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x3101 0D
    {
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_0D[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_FORCE_HOLD_TIM2,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.force_hold_tim2)),
        .attr.ulim      = 0x7fffffff,
        .attr.llim      = 0,
        .attr.default_value = 1,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    //0x3101 0E
    {
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_0E[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_STOP_JDG_TIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.stop_jdg_tim)),
        .attr.ulim      = 0x7fff,
        .attr.llim      = 1,
        .attr.default_value = 10,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
     //0x3101 0F
    {
        .subindex  = 0x0f,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_0F[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_TQR_ULIM_RAT,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.tqr_ulim_rat)),
        .attr.ulim      = 10000,
        .attr.llim      = 1,
        .attr.default_value = 1,
        .callback  = (object_operation_callback_t)sdo_3101_0F_callback,
    },
     //0x3101 10
    {
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_10[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_TQR_LLIM_RAT,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.tqr_llim_rat)),
        .attr.ulim      = 10000,
        .attr.llim      = 1,
        .attr.default_value = 1,
        .callback  = (object_operation_callback_t)sdo_3101_0F_callback,
    },
     //0x3101 11
    {
        .subindex  = 0x11,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3101_11[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_FORCE_STOP_IQR_LIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.force_stop_iqr_lim)),
        .attr.ulim      = 10000,
        .attr.llim      = 1,
        .attr.default_value = 1,
        .callback  = (object_operation_callback_t)sdo_3101_11_callback,
    },




};

const inter_object_desc_t SDO_3102[] =
{

    //0x3102 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x3,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
     //0x3102 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3102_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_PRE_G_CMD,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.pre_g_cmd)),
        .attr.ulim      = 32767000,
        .attr.llim      = -32768000,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3101_12_callback,
    },
     //0x3100 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3102_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_PRE_G_CMD,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->dob.prm.iqr_gra)),
        .attr.ulim      = 32767000,
        .attr.llim      = -32768000,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3101_13_callback,
    },
     //0x3100 03
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3102_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = 0,
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3101_14_callback,
    },

};

const inter_object_desc_t SDO_3103[] =
{

    //0x3103 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x0F,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x3103 01  22BD
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3103_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->prft.prm.pre_max)),
        .attr.ulim      = 655350000,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3103_01_callback,
    },
    //0x3103 02  201D
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3103_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.adc.prm.kpre)),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3103_02_callback,
    },
    //0x3103 03  23da
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3103_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.pres_cmd)),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3103_03_callback,
    },
    //0x3103 04  23e3
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3103_04[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.pre_reach_lim)),
        .attr.ulim      = 10000,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3103_04_callback,
    },
    //0x3103 05  23DB
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3103_05[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.k_g_to_tqr)),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3103_05_callback,
    },
    //0x3103 06  2425
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3103_06[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.pres_cmd_ofst)),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3103_06_callback,
    },
    //0x3103 07  22B8
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3103_07[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->prec.prm.kpp)),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3103_07_callback,
    },
    //0x3103 08  22B9
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3103_08[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_PREC_PRM_KIP,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->prec.prm.kip)),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3103_08_callback,
    },
     //0x3103 09  302A
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3103_09[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.adc.pre_in)),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3103_09_callback,
    },
      //0x3103 0A  23E1
    {
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3103_0A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pro.prm.pre_err_lim)),
        .attr.ulim      = 10000,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3103_0A_callback,
    },
      //0x3103 0B 23E0
    {
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3103_0B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pro.prm.pre_err_win_tim)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3103_0B_callback,
    },
    //0x3103 0C  242A
    {
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3103_0C[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.pre_rise_lim)),
        .attr.ulim      = 10000,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3103_0A_callback,
    },
    //0x3103 0D  201E
    {
        .subindex  = 0x0D,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3103_0D[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.adc.prm.pre_ofst)),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3103_0D_callback,
    },
     //0x3103 0E  201E
    {
        .subindex  = 0x0E,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3103_0E[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->cur.pro.prm.pre_ulim)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3103_0E_callback,
    },
     //0x3103 0F  246E
    {
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3103_0F[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.pre_reach_win_tim)),
        .attr.ulim      = 32767,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3103_0F_callback,
    },
};


const inter_object_desc_t SDO_2400[] =
{

    //0x3105 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x02,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2400 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2400_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = 0,
        .attr.ulim      = 65535,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2400_01_callback,
    },
    //0x2400 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2400_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = 0,
        .attr.ulim      = 65535,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2400_02_callback,
    },
};

const inter_object_desc_t SDO_3104[] =
{

    //0x3104 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_subindex_00_name[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x4,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
     //0x3104 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3104_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = 0,
        .attr.ulim      = 32767,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3104_01_callback,
    },
     //0x3104 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3104_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = 0,
        .attr.ulim      = 0,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3104_02_callback,
    },
     //0x3104 03
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3104_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = 0,
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3104_03_callback,
    },
     //0x3104 04
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_3104_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = 0,
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_3104_04_callback,
    },
};

//core communication TPDO entry
const inter_object_desc_t SDO_5000[] =
{
    //0x5000 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_5000[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x10000,
        .attr.llim      = -0x10000,
        .attr.default_value = 0x04,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x5000 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_5000_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = PRM_STATION_STATION_ID,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFF,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_5000_01_callback,
    },
    //0x5000 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_5000_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFF,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_5000_02_callback,
    },
    //0x5000 03
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_WO,
        .name      = &sdo_name_5000_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFF,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_5000_03_callback,
    },
    //0x5000 04
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_5000_04[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0xFFFF,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,
        .callback  = (object_operation_callback_t)sdo_5000_04_callback,
    },
};

const inter_object_desc_t SDO_2070[] =
{
    /* 0x2070:00 max sub-index */
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2070[0],
        .value     = 0U,
        .attr.attr.all      = 0x00,
        .attr.fram_addr     = 0x0000,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = 0xFFFF,
        .attr.llim          = 0x0000,
        .attr.default_value = 0x01,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    /* 0x2070:01 device type, hbin device check code high 16 bits */
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2070_01[0],
        .value     = 0U,
        .attr.attr.all      = 0x00,
        .attr.fram_addr     = 0x0000,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = 0xFFFF,
        .attr.llim          = 0x0000,
        .attr.default_value = 0U,
        .callback  = (object_operation_callback_t)sdo_2070_callback,
    },
};

const inter_object_desc_t SDO_2071[] =
{
    /* 0x2071:00 max sub-index */
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2071[0],
        .value     = 0U,
        .attr.attr.all      = 0x00,
        .attr.fram_addr     = 0x0000,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = 0xFFFF,
        .attr.llim          = 0x0000,
        .attr.default_value = 0x07,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    /* 0x2071:01 servo core software main version */
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2071_01[0],
        .value     = 0U,
        .attr.attr.all      = 0x00,
        .attr.fram_addr     = 0x0000,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = 0xFFFF,
        .attr.llim          = 0x0000,
        .attr.default_value = 0U,
        .callback  = (object_operation_callback_t)sdo_2071_callback,
    },
    /* 0x2071:02 servo core software mini version */
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2071_02[0],
        .value     = 0U,
        .attr.attr.all      = 0x00,
        .attr.fram_addr     = 0x0000,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = 0xFFFF,
        .attr.llim          = 0x0000,
        .attr.default_value = 0U,
        .callback  = (object_operation_callback_t)sdo_2071_callback,
    },
    /* 0x2071:03 servo core software tiny version */
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2071_03[0],
        .value     = 0U,
        .attr.attr.all      = 0x00,
        .attr.fram_addr     = 0x0000,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = 0xFFFF,
        .attr.llim          = 0x0000,
        .attr.default_value = 0U,
        .callback  = (object_operation_callback_t)sdo_2071_callback,
    },
    /* 0x2071:04 protocol core software main version */
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2071_04[0],
        .value     = 0U,
        .attr.attr.all      = 0x00,
        .attr.fram_addr     = 0x0000,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = 0xFFFF,
        .attr.llim          = 0x0000,
        .attr.default_value = 0U,
        .callback  = (object_operation_callback_t)sdo_2071_callback,
    },
    /* 0x2071:05 protocol core software mini version */
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2071_05[0],
        .value     = 0U,
        .attr.attr.all      = 0x00,
        .attr.fram_addr     = 0x0000,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = 0xFFFF,
        .attr.llim          = 0x0000,
        .attr.default_value = 0U,
        .callback  = (object_operation_callback_t)sdo_2071_callback,
    },
    /* 0x2071:06 protocol core software tiny version */
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2071_06[0],
        .value     = 0U,
        .attr.attr.all      = 0x00,
        .attr.fram_addr     = 0x0000,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = 0xFFFF,
        .attr.llim          = 0x0000,
        .attr.default_value = 0U,
        .callback  = (object_operation_callback_t)sdo_2071_callback,
    },
    /* 0x2071:07 local hardware version */
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2071_07[0],
        .value     = 0U,
        .attr.attr.all      = 0x00,
        .attr.fram_addr     = 0x0000,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = 0xFFFF,
        .attr.llim          = 0x0000,
        .attr.default_value = 0U,
        .callback  = (object_operation_callback_t)sdo_2071_callback,
    },
};

const inter_object_desc_t SDO_2073[] =
{
    /* 0x2073:00 max sub-index */
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2073[0],
        .value     = 0U,
        .attr.attr.all      = 0x00,
        .attr.fram_addr     = 0x0000,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = 0xFFFF,
        .attr.llim          = 0x0000,
        .attr.default_value = 0x03,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    /* 0x2073:01 hardware version check(WO): image hwVer, >= local hwVer to unlock */
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_WO,
        .name      = &sdo_name_2073_01[0],
        .value     = 0U,
        .attr.attr.all      = 0x00,
        .attr.fram_addr     = 0x0000,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = 0xFFFF,
        .attr.llim          = 0x0000,
        .attr.default_value = 0U,
        .callback  = (object_operation_callback_t)sdo_2073_01_callback,
    },
    /* 0x2073:02 burn permit status(RO): 1 = unlocked this burn session */
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2073_02[0],
        .value     = 0U,
        .attr.attr.all      = 0x00,
        .attr.fram_addr     = 0x0000,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = 0xFFFF,
        .attr.llim          = 0x0000,
        .attr.default_value = 0U,
        .callback  = (object_operation_callback_t)sdo_2073_02_callback,
    },
    /* 0x2073:03 interrupt switch(WO): 0 = disable, nonzero = enable */
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_WO,
        .name      = &sdo_name_2073_03[0],
        .value     = 0U,
        .attr.attr.all      = 0x00,
        .attr.fram_addr     = 0x0000,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = 0xFFFF,
        .attr.llim          = 0x0000,
        .attr.default_value = 0U,
        .callback  = (object_operation_callback_t)sdo_2073_03_callback,
    },
};

const inter_object_desc_t SDO_6098[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_INTEGER8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_6098_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 127,
        .attr.llim      = -128,
        .attr.default_value = 1,
        .callback  = (object_operation_callback_t)sdo_6098_00_callback,
    },
};


const inter_object_desc_t SDO_609A[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_609A_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_VEL_VRF_PRM_TF_RMP,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_609A_00_callback,
    },
};


const inter_object_desc_t SDO_60B0[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_60B0_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
};


const inter_object_desc_t SDO_60B1[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_60B1_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
};


const inter_object_desc_t SDO_60B2[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_60B2_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 32767,
        .attr.llim      = -32768,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
};


const inter_object_desc_t SDO_60B8[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_60B8_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 65535,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_60B8_00_callback,
    },
};


const inter_object_desc_t SDO_60B9[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_60B9_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 65535,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_60B9_00_callback,
    },
};


const inter_object_desc_t SDO_60BA[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_60BA_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_60BA_00_callback,
    },
};


const inter_object_desc_t SDO_60BB[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_60BB_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_60BB_00_callback,
    },
};


const inter_object_desc_t SDO_60BC[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_60BC_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_60BC_00_callback,
    },
};


const inter_object_desc_t SDO_60BD[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_60BD_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_60BD_00_callback,
    },
};


const inter_object_desc_t SDO_60C2[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_60C2[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 2,
        .attr.llim      = 0,
        .attr.default_value = 2,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_60C2_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 255,
        .attr.llim      = 0,
        .attr.default_value = 1,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER8,
        .bitlength = 8,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_60C2_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 127,
        .attr.llim      = -128,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
};


const inter_object_desc_t SDO_60E0[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_60E0_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 32767,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_60E0_00_callback,
    },
};


const inter_object_desc_t SDO_60E1[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_60E1_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 32767,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_60E1_00_callback,
    },
};

const inter_object_desc_t SDO_6073[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_6073_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 32767,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_6073_00_callback,
    },
};


const inter_object_desc_t SDO_607F[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_607F_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_607F_00_callback,
    },
};


const inter_object_desc_t SDO_60F4[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_60F4_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
};


const inter_object_desc_t SDO_60FD[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_60FD_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 4294967295,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
};


const inter_object_desc_t SDO_60FE[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_60FE[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 2,
        .attr.llim      = 0,
        .attr.default_value = 2,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_60FE_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 4294967295,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_60FE_01_callback,
    },
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_60FE_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 4294967295,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_60FE_02_callback,
    },
};


const inter_object_desc_t SDO_60FF[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_60FF_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
};
const inter_object_desc_t SDO_6081[] =
{
    //0x6081 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_6081_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_MKR_PRM_MAXSPD,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_6081_00_callback,
    },
};

const inter_object_desc_t SDO_6083[] =
{
    //0x6083 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_6083_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0x7FFFFFFF,
        .attr.llim      = 0X80000000,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_6083_00_callback,
    },
};

const inter_object_desc_t SDO_6084[] =
{
    //0x6084 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_6084_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0x7FFFFFFF,
        .attr.llim      = 0X80000000,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_6084_00_callback,
    },
};

//core communication TPDO entry
const inter_object_desc_t SDO_6099[] =
{
    //0x6099 00
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_6099_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x0000,
        .attr.ulim      = 0x0002,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x02,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x6099 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_6099_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_MFJ_PRM_HOME_SW_SCH_VEL_CMD,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0x7FFFFFFF,
        .attr.llim      = 0x80000000,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_6099_01_callback,
    },
    //0x6099 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_6099_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_MFJ_PRM_HOME_INDEX_SCH_VEL_CMD,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 0x7FFFFFFF,
        .attr.llim      = 0x80000000,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_6099_02_callback,
    }
};

const inter_object_desc_t SDO_607C[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_607C_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 2147483647,
        .attr.llim      = -2147483647,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_607C_00_callback,
    },
};

const inter_object_desc_t SDO_6080[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_6080_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 4294967295,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_6080_00_callback,
    },
};

const inter_object_desc_t SDO_5500[] =
{

    { 0x00, DTYPE_UNSIGNED8,  8,  ATYPE_RO, &sdo_name_5500[0], 3, 0, 0, {0}, sdo_default_callback},

    { 0x01, DTYPE_UNSIGNED32, 32, ATYPE_RW, &sdo_name_5500[0], 0, 0, 0, {0}, sdo_5500_mapping_callback},

    { 0x02, DTYPE_UNSIGNED32, 32, ATYPE_RW, &sdo_name_5500[0], 0, 0, 0, {0}, sdo_5500_mapping_callback},

    { 0x03, DTYPE_UNSIGNED32, 32,  ATYPE_RW, &sdo_name_5500[0], 0, 0, 0, {0}, sdo_5500_mapping_callback},
};


const inter_object_desc_t SDO_2024[] =
{
    /* 0x00 子索引个数 */
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2024_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(0u),
        .attr.ulim      = 0x0B,
        .attr.llim      = 0,
        .attr.default_value = 0x0B,
        .callback  = (object_operation_callback_t)sdo_default_callback,
    },

    /* 0x01 单圈反馈: uint32_t, ro */
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2024_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        /*
         * TODO: 将 ram_addr 绑定到实际“单圈反馈”变量地址后即可直接读实时值。
         * 当前工程包未包含该反馈变量/寄存器定义，先按对象字典属性占位。
         */
        .attr.ram_addr  = (uint32_t)(0u),
        .attr.ulim      = 0xFFFFFFFF,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2024_01_callback,
    },

    /* 0x02 多圈反馈: uint32_t, ro */
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2024_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        /*
         * TODO: 将 ram_addr 绑定到实际“多圈反馈”变量地址后即可直接读实时值。
         * 当前工程包未包含该反馈变量/寄存器定义，先按对象字典属性占位。
         */
        .attr.ram_addr  = (uint32_t)(0u),
        .attr.ulim      = 0xFFFFFFFF,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2024_02_callback,
    },
    /* 0x03 第一路单圈: uint32_t, ro */
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2024_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(0u),   /* TODO: 替换为第一路单圈实际变量地址 */
        .attr.ulim      = 0xFFFFFFFF,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2024_03_callback,
    },

    /* 0x04 第一路多圈: uint32_t, ro */
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2024_04[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(0u),   /* TODO: 替换为第一路多圈实际变量地址 */
        .attr.ulim      = 0xFFFFFFFF,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2024_04_callback,
    },
        /* 0x05 清第一路编码器报警: uint16_t, rw */
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2024_05[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(0u),     /* TODO: 替换为清第一路编码器报警实际变量地址 */
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2024_05_callback,
    },

    /* 0x06 清第二路编码器报警: uint16_t, rw */
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2024_06[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(0u),     /* TODO: 替换为清第二路编码器报警实际变量地址 */
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2024_06_callback,
    },

    /* 0x07 清第一路编码器多圈: uint16_t, rw */
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2024_07[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(0u),     /* TODO: 替换为清第一路编码器多圈实际变量地址 */
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2024_07_callback,
    },

    /* 0x08 清第二路编码器多圈: uint16_t, rw */
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2024_08[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(0u),     /* TODO: 替换为清第二路编码器多圈实际变量地址 */
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2024_08_callback,
    },

    /* 0x09/0x0A reserved for enc1/enc2 raw cumulative feedback (techdocs) */
    /* 0x0B 第二路编码器反馈选择: uint16_t, rw */
    {
        .subindex  = 0x0B,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2024_0B[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(0u),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2024_0B_callback,
    },

};

const inter_object_desc_t SDO_2110[] =
{
    /* SubIndex 0x00: 当前已登记的有效子索引数量 */
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2110[0],
        .value     = 1U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      = (uint32_t)0U,
        .attr.ulim          = 1U,
        .attr.llim          = 0U,
        .attr.default_value = 1U,

        .callback  = (object_operation_callback_t)sdo_default_callback,
    },

    /* SubIndex 0x01: 用户模式 */
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2110_01[0],
        .value     = 0U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = (uint32_t)32767,
        .attr.llim          = (uint32_t)((int32_t)-32768),
        .attr.default_value = 0U,

        .callback  = (object_operation_callback_t)sdo_2110_01_callback,
    },
};



const inter_object_desc_t SDO_2403[] =
{
    /* SubIndex 0x00: 有效子索引数量 */
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2403[0],
        .value     = 5U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      = (uint32_t)0U,
        .attr.ulim          = 5U,
        .attr.llim          = 0U,
        .attr.default_value = 5U,

        .callback  = (object_operation_callback_t)sdo_default_callback,
    },

    /* 0x2403:01 开环力控补偿个数 */
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2403_01[0],
        .value     = 0U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      = (uint32_t)(&gSevDrv.sev_obj[0].ebap.fpc.prm.ftc_tbl_num),
        .attr.ulim          = (uint32_t)128,
        .attr.llim          = (uint32_t)0,
        .attr.default_value = 0U,

        .callback  = (object_operation_callback_t)sdo_default_callback,
    },

    /* 0x2403:02 开环力控补偿位置清零 */
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2403_02[0],
        .value     = 0U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = (uint32_t)2147483647,
        .attr.llim          = ((int32_t)-2147483648),
        .attr.default_value = 0U,

        .callback  = (object_operation_callback_t)sdo_2403_02_callback,
    },

    /* 0x2403:03 开环力控补偿记录电流 */
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2403_03[0],
        .value     = 0U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      = (uint32_t)(&gSevDrv.sev_obj[0].cur.ctl.iq_ref),
        .attr.ulim          = (uint32_t)32767,
        .attr.llim          = ((int32_t)-32768),
        .attr.default_value = 0U,

        .callback  = (object_operation_callback_t)sdo_default_callback,
    },

    /* 0x2403:04 开环力控补偿位置间隔 */
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2403_04[0],
        .value     = 0U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = (uint32_t)2147483647,
        .attr.llim          = ((int32_t)-2147483648),
        .attr.default_value = 0U,

        .callback  = (object_operation_callback_t)sdo_default_callback,
    },

    /* 0x2403:05 开环力控补偿坐标偏置 */
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2403_05[0],
        .value     = 0U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      = (uint32_t)(0),
        .attr.ulim          = (uint32_t)2147483647,
        .attr.llim          = ((int32_t)-2147483648),
        .attr.default_value = 0U,

        .callback  = (object_operation_callback_t)sdo_2403_05_callback,
    },

};

const inter_object_desc_t SDO_2404[] =
{
    /* SubIndex 0x00: 当前有效子索引数量 */
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2404[0],
        .value     = 128U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      = (uint32_t)0U,
        .attr.ulim          = 128U,
        .attr.llim          = 0U,
        .attr.default_value = 128U,

        .callback  = (object_operation_callback_t)sdo_default_callback,
    },

    SDO_2404_ENTRY(0x01, 0),
    SDO_2404_ENTRY(0x02, 1),
    SDO_2404_ENTRY(0x03, 2),
    SDO_2404_ENTRY(0x04, 3),
    SDO_2404_ENTRY(0x05, 4),
    SDO_2404_ENTRY(0x06, 5),
    SDO_2404_ENTRY(0x07, 6),
    SDO_2404_ENTRY(0x08, 7),
    SDO_2404_ENTRY(0x09, 8),
    SDO_2404_ENTRY(0x0A, 9),
    SDO_2404_ENTRY(0x0B, 10),
    SDO_2404_ENTRY(0x0C, 11),
    SDO_2404_ENTRY(0x0D, 12),
    SDO_2404_ENTRY(0x0E, 13),
    SDO_2404_ENTRY(0x0F, 14),
    SDO_2404_ENTRY(0x10, 15),
    SDO_2404_ENTRY(0x11, 16),
    SDO_2404_ENTRY(0x12, 17),
    SDO_2404_ENTRY(0x13, 18),
    SDO_2404_ENTRY(0x14, 19),
    SDO_2404_ENTRY(0x15, 20),
    SDO_2404_ENTRY(0x16, 21),
    SDO_2404_ENTRY(0x17, 22),
    SDO_2404_ENTRY(0x18, 23),
    SDO_2404_ENTRY(0x19, 24),
    SDO_2404_ENTRY(0x1A, 25),
    SDO_2404_ENTRY(0x1B, 26),
    SDO_2404_ENTRY(0x1C, 27),
    SDO_2404_ENTRY(0x1D, 28),
    SDO_2404_ENTRY(0x1E, 29),
    SDO_2404_ENTRY(0x1F, 30),
    SDO_2404_ENTRY(0x20, 31),
    SDO_2404_ENTRY(0x21, 32),
    SDO_2404_ENTRY(0x22, 33),
    SDO_2404_ENTRY(0x23, 34),
    SDO_2404_ENTRY(0x24, 35),
    SDO_2404_ENTRY(0x25, 36),
    SDO_2404_ENTRY(0x26, 37),
    SDO_2404_ENTRY(0x27, 38),
    SDO_2404_ENTRY(0x28, 39),
    SDO_2404_ENTRY(0x29, 40),
    SDO_2404_ENTRY(0x2A, 41),
    SDO_2404_ENTRY(0x2B, 42),
    SDO_2404_ENTRY(0x2C, 43),
    SDO_2404_ENTRY(0x2D, 44),
    SDO_2404_ENTRY(0x2E, 45),
    SDO_2404_ENTRY(0x2F, 46),
    SDO_2404_ENTRY(0x30, 47),
    SDO_2404_ENTRY(0x31, 48),
    SDO_2404_ENTRY(0x32, 49),
    SDO_2404_ENTRY(0x33, 50),
    SDO_2404_ENTRY(0x34, 51),
    SDO_2404_ENTRY(0x35, 52),
    SDO_2404_ENTRY(0x36, 53),
    SDO_2404_ENTRY(0x37, 54),
    SDO_2404_ENTRY(0x38, 55),
    SDO_2404_ENTRY(0x39, 56),
    SDO_2404_ENTRY(0x3A, 57),
    SDO_2404_ENTRY(0x3B, 58),
    SDO_2404_ENTRY(0x3C, 59),
    SDO_2404_ENTRY(0x3D, 60),
    SDO_2404_ENTRY(0x3E, 61),
    SDO_2404_ENTRY(0x3F, 62),
    SDO_2404_ENTRY(0x40, 63),
    SDO_2404_ENTRY(0x41, 64),
    SDO_2404_ENTRY(0x42, 65),
    SDO_2404_ENTRY(0x43, 66),
    SDO_2404_ENTRY(0x44, 67),
    SDO_2404_ENTRY(0x45, 68),
    SDO_2404_ENTRY(0x46, 69),
    SDO_2404_ENTRY(0x47, 70),
    SDO_2404_ENTRY(0x48, 71),
    SDO_2404_ENTRY(0x49, 72),
    SDO_2404_ENTRY(0x4A, 73),
    SDO_2404_ENTRY(0x4B, 74),
    SDO_2404_ENTRY(0x4C, 75),
    SDO_2404_ENTRY(0x4D, 76),
    SDO_2404_ENTRY(0x4E, 77),
    SDO_2404_ENTRY(0x4F, 78),
    SDO_2404_ENTRY(0x50, 79),
    SDO_2404_ENTRY(0x51, 80),
    SDO_2404_ENTRY(0x52, 81),
    SDO_2404_ENTRY(0x53, 82),
    SDO_2404_ENTRY(0x54, 83),
    SDO_2404_ENTRY(0x55, 84),
    SDO_2404_ENTRY(0x56, 85),
    SDO_2404_ENTRY(0x57, 86),
    SDO_2404_ENTRY(0x58, 87),
    SDO_2404_ENTRY(0x59, 88),
    SDO_2404_ENTRY(0x5A, 89),
    SDO_2404_ENTRY(0x5B, 90),
    SDO_2404_ENTRY(0x5C, 91),
    SDO_2404_ENTRY(0x5D, 92),
    SDO_2404_ENTRY(0x5E, 93),
    SDO_2404_ENTRY(0x5F, 94),
    SDO_2404_ENTRY(0x60, 95),
    SDO_2404_ENTRY(0x61, 96),
    SDO_2404_ENTRY(0x62, 97),
    SDO_2404_ENTRY(0x63, 98),
    SDO_2404_ENTRY(0x64, 99),
    SDO_2404_ENTRY(0x65, 100),
    SDO_2404_ENTRY(0x66, 101),
    SDO_2404_ENTRY(0x67, 102),
    SDO_2404_ENTRY(0x68, 103),
    SDO_2404_ENTRY(0x69, 104),
    SDO_2404_ENTRY(0x6A, 105),
    SDO_2404_ENTRY(0x6B, 106),
    SDO_2404_ENTRY(0x6C, 107),
    SDO_2404_ENTRY(0x6D, 108),
    SDO_2404_ENTRY(0x6E, 109),
    SDO_2404_ENTRY(0x6F, 110),
    SDO_2404_ENTRY(0x70, 111),
    SDO_2404_ENTRY(0x71, 112),
    SDO_2404_ENTRY(0x72, 113),
    SDO_2404_ENTRY(0x73, 114),
    SDO_2404_ENTRY(0x74, 115),
    SDO_2404_ENTRY(0x75, 116),
    SDO_2404_ENTRY(0x76, 117),
    SDO_2404_ENTRY(0x77, 118),
    SDO_2404_ENTRY(0x78, 119),
    SDO_2404_ENTRY(0x79, 120),
    SDO_2404_ENTRY(0x7A, 121),
    SDO_2404_ENTRY(0x7B, 122),
    SDO_2404_ENTRY(0x7C, 123),
    SDO_2404_ENTRY(0x7D, 124),
    SDO_2404_ENTRY(0x7E, 125),
    SDO_2404_ENTRY(0x7F, 126),
    SDO_2404_ENTRY(0x80, 127),
};

const inter_object_desc_t SDO_2405[] =
{
    /* SubIndex 0x00: 有效子索引数量 */
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2405[0],
        .value     = 7U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      = (uint32_t)0U,
        .attr.ulim          = 255U,
        .attr.llim          = 0U,
        .attr.default_value = 7U,

        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
 //0x2405 01
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2405_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_POS_SEQ_PRM_CFG_OPT3_ALL,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->pos.seq.prm.cfg_opt3.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .callback  = (object_operation_callback_t)sdo_2405_01_callback,
    },
    //0x2405 02
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2405_02[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_CFG_OPT2_ALL,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.cfg_opt2.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .callback  = (object_operation_callback_t)sdo_2405_02_callback,
    },

    //0x2405 03
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2405_03[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_CFG_OPT2_ALL,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.cfg_opt2.all)),
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .callback  = (object_operation_callback_t)sdo_2405_03_callback,
    },
    //0x2405 04
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2405_04[0],
        .attr.attr.all  = 0x00,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.pre_obs)),
        .attr.ulim      = (int32_t)16777216,
        .attr.llim      = (int32_t)-16777216,
        .callback  = (object_operation_callback_t)sdo_2405_04_callback,
    },
    //0x2405 05
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2405_05[0],
        .attr.attr.all  = 0x00,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.pre_obs_cmp)),
        .attr.ulim      = (int32_t)16777216,
        .attr.llim      = (int32_t)-16777216,
        .callback  = (object_operation_callback_t)sdo_2405_05_callback,
    },
    //0x2405 06
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2405_06[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_K_POS_TO_PRE,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.k_pos_to_pre)),
        .attr.ulim      = 2560000,
        .attr.llim      = 0,
        .callback  = (object_operation_callback_t)sdo_2405_06_callback,
    },
    //0x2405 07
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2405_07[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_PRE_OBS_OFST,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.pre_obs_ofst)),
        .attr.ulim      = (int32_t)16777216,
        .attr.llim      = (int32_t)-16777216,
        .callback  = (object_operation_callback_t)sdo_2405_07_callback,
    },
};

const inter_object_desc_t SDO_2406[] =
{
    /* SubIndex 0x00: */
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2406[0],
        .value     = 3U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      = (uint32_t)0U,
        .attr.ulim          = 3U,
        .attr.llim          = 0U,
        .attr.default_value = 3U,

        .callback  = (object_operation_callback_t)sdo_default_callback,
    },

    /* 0x2406:01 */
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2406_01[0],
        .value     = 0U,

        .attr.attr.all      = 0x00,
        .attr.fram_addr     = SEV_OBJ_POS_SEQ_PRM_PRE_CMD_SET,
        .attr.ram_addr      = (uint32_t)(&(gSevDrv.sev_obj->pos.seq.prm.pre_cmd_set)),
        .attr.ulim          = (int32_t)10000,
        .attr.llim          = (int32_t)-10000,
        .attr.default_value = 0U,

        .callback  = (object_operation_callback_t)sdo_2406_01_callback,
    },

    /* 0x2406:02 */
    {
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2406_02[0],
        .value     = 0U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      = (uint32_t)(&(gSevDrv.sev_obj->prec.pre_fb)),
        .attr.ulim          = (int32_t)10000,
        .attr.llim          = (int32_t)-10000,
        .attr.default_value = 0U,

        .callback  = (object_operation_callback_t)sdo_2406_02_callback,
    },

    /* 0x2406:03 */
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2406_03[0],
        .value     = 0U,

        .attr.attr.all      = 0x00,
        .attr.fram_addr     = SEV_OBJ_POS_SEQ_PRM_CFG_OPT3_ALL,
        .attr.ram_addr      = (uint32_t)(&gSevDrv.sev_obj->pos.seq.prm.cfg_opt3.all),
        .attr.ulim          = (int32_t)1,
        .attr.llim          = (int32_t)0,
        .attr.default_value = 0U,

        .callback  = (object_operation_callback_t)sdo_2406_03_callback,
    },
};

const inter_object_list_t object_list[] =
{
  	{0x1600,OTYPE_RECORD,(sizeof(SDO_1600) / sizeof(inter_object_desc_t) -1),&sdo_name_1600[0],&SDO_1600[0]},
    {0x1601,OTYPE_RECORD,(sizeof(SDO_1601) / sizeof(inter_object_desc_t) -1),&sdo_name_1601[0],&SDO_1601[0]},
    {0x1602,OTYPE_RECORD,(sizeof(SDO_1602) / sizeof(inter_object_desc_t) -1),&sdo_name_1602[0],&SDO_1602[0]},
    {0x1603,OTYPE_RECORD,(sizeof(SDO_1603) / sizeof(inter_object_desc_t) -1),&sdo_name_1603[0],&SDO_1603[0]},

	{0x1A00,OTYPE_RECORD,(sizeof(SDO_1A00) / sizeof(inter_object_desc_t) -1),&sdo_name_1A00[0],&SDO_1A00[0]},
    {0x1A01,OTYPE_RECORD,(sizeof(SDO_1A01) / sizeof(inter_object_desc_t) -1),&sdo_name_1A01[0],&SDO_1A01[0]},
    {0x1A02,OTYPE_RECORD,(sizeof(SDO_1A02) / sizeof(inter_object_desc_t) -1),&sdo_name_1A02[0],&SDO_1A02[0]},
    {0x1A03,OTYPE_RECORD,(sizeof(SDO_1A03) / sizeof(inter_object_desc_t) -1),&sdo_name_1A03[0],&SDO_1A03[0]},

    {0x1C12,OTYPE_ARRAY, (sizeof(SDO_1C12) / sizeof(inter_object_desc_t) -1),&sdo_name_1C12[0],&SDO_1C12[0]},
    {0x1C13,OTYPE_ARRAY, (sizeof(SDO_1C13) / sizeof(inter_object_desc_t) -1),&sdo_name_1C13[0],&SDO_1C13[0]},

    {0x2000,OTYPE_RECORD,(sizeof(SDO_2000) / sizeof(inter_object_desc_t) -1),&sdo_name_2000[0],&SDO_2000[0]},
    {0x2020,OTYPE_RECORD,(sizeof(SDO_2020) / sizeof(inter_object_desc_t) -1),&sdo_name_2020[0],&SDO_2020[0]},
    {0x2040,OTYPE_RECORD,(sizeof(SDO_2040) / sizeof(inter_object_desc_t) -1),&sdo_name_2040[0],&SDO_2040[0]},
    {0x2050,OTYPE_RECORD,(sizeof(SDO_2050) / sizeof(inter_object_desc_t) -1),&sdo_name_2050[0],&SDO_2050[0]},
    {0x2060,OTYPE_RECORD,(sizeof(SDO_2060) / sizeof(inter_object_desc_t) -1),&sdo_name_2060[0],&SDO_2060[0]},
    {0x2061,OTYPE_RECORD,(sizeof(SDO_2061) / sizeof(inter_object_desc_t) -1),&sdo_name_2061[0],&SDO_2061[0]},
    {0x2062,OTYPE_RECORD,(sizeof(SDO_2062) / sizeof(inter_object_desc_t) -1),&sdo_name_2062[0],&SDO_2062[0]},
    {0x2064,OTYPE_RECORD,(sizeof(SDO_2064) / sizeof(inter_object_desc_t) -1),&sdo_name_2064[0],&SDO_2064[0]},
    {0x2070,OTYPE_RECORD,(sizeof(SDO_2070) / sizeof(inter_object_desc_t) -1),&sdo_name_2070[0],&SDO_2070[0]},
    {0x2071,OTYPE_RECORD,(sizeof(SDO_2071) / sizeof(inter_object_desc_t) -1),&sdo_name_2071[0],&SDO_2071[0]},
    {0x2100,OTYPE_RECORD,(sizeof(SDO_2100) / sizeof(inter_object_desc_t) -1),&sdo_name_2100[0],&SDO_2100[0]},
    {0x2210,OTYPE_RECORD,(sizeof(SDO_2210) / sizeof(inter_object_desc_t) -1),&sdo_name_2210[0],&SDO_2210[0]},

    {0x2303,OTYPE_ARRAY, (sizeof(SDO_2303) / sizeof(inter_object_desc_t) -1),&sdo_name_2303[0],&SDO_2303[0]},
    {0x2304,OTYPE_ARRAY, (sizeof(SDO_2304) / sizeof(inter_object_desc_t) -1),&sdo_name_2304[0],&SDO_2304[0]},
	{0x2305,OTYPE_ARRAY, (sizeof(SDO_2305) / sizeof(inter_object_desc_t) -1),&sdo_name_2305[0],&SDO_2305[0]},
    {0x2306,OTYPE_RECORD,(sizeof(SDO_2306) / sizeof(inter_object_desc_t) -1),&sdo_name_2306[0],&SDO_2306[0]},
    {0x3100,OTYPE_RECORD,(sizeof(SDO_3100) / sizeof(inter_object_desc_t) -1),&sdo_name_3100[0],&SDO_3100[0]},
    {0x3101,OTYPE_RECORD,(sizeof(SDO_3101) / sizeof(inter_object_desc_t) -1),&sdo_name_3101[0],&SDO_3101[0]},
    {0x3102,OTYPE_RECORD,(sizeof(SDO_3102) / sizeof(inter_object_desc_t) -1),&sdo_name_3102[0],&SDO_3102[0]},
    {0x3103,OTYPE_RECORD,(sizeof(SDO_3103) / sizeof(inter_object_desc_t) -1),&sdo_name_3103[0],&SDO_3103[0]},

    {0x2400,OTYPE_RECORD,(sizeof(SDO_2400) / sizeof(inter_object_desc_t) -1),&sdo_name_2400[0],&SDO_2400[0]},

    {0x5000,OTYPE_ARRAY, (sizeof(SDO_5000) / sizeof(inter_object_desc_t) -1),&sdo_name_5000[0],&SDO_5000[0]},
    {0x2073,OTYPE_ARRAY, (sizeof(SDO_2073) / sizeof(inter_object_desc_t) -1),&sdo_name_2073[0],&SDO_2073[0]},
    {0x6081,OTYPE_VAR, (sizeof(SDO_6081) / sizeof(inter_object_desc_t) -1),&sdo_name_6081_00[0],&SDO_6081[0]},
    {0x6083,OTYPE_VAR, (sizeof(SDO_6083) / sizeof(inter_object_desc_t) -1),&sdo_name_6083_00[0],&SDO_6083[0]},
    {0x6084,OTYPE_VAR, (sizeof(SDO_6084) / sizeof(inter_object_desc_t) -1),&sdo_name_6084_00[0],&SDO_6084[0]},
    {0x6099,OTYPE_ARRAY, (sizeof(SDO_6099) / sizeof(inter_object_desc_t) -1),&sdo_name_6099_00[0],&SDO_6099[0]},
    {0x6098,OTYPE_VAR, (sizeof(SDO_6098) / sizeof(inter_object_desc_t) -1),&sdo_name_6098_00[0],&SDO_6098[0]},
    {0x609A,OTYPE_VAR, (sizeof(SDO_609A) / sizeof(inter_object_desc_t) -1),&sdo_name_609A_00[0],&SDO_609A[0]},
    {0x607C,OTYPE_VAR, (sizeof(SDO_607C) / sizeof(inter_object_desc_t) -1),&sdo_name_607C_00[0],&SDO_607C[0]},
    {0x6080,OTYPE_VAR, (sizeof(SDO_6080) / sizeof(inter_object_desc_t) -1),&sdo_name_6080_00[0],&SDO_6080[0]},
    {0x2020,OTYPE_RECORD,(sizeof(SDO_2020) / sizeof(inter_object_desc_t) -1),&sdo_name_2020[0],&SDO_2020[0]},

    {0x5500,OTYPE_RECORD,(sizeof(SDO_5500) / sizeof(inter_object_desc_t) -1),&sdo_name_5500[0],&SDO_5500[0]},
    {0x60E0,OTYPE_VAR,(sizeof(SDO_60E0) / sizeof(inter_object_desc_t) -1),&sdo_name_60E0_00[0],&SDO_60E0[0]},
    {0x60E1,OTYPE_VAR,(sizeof(SDO_60E1) / sizeof(inter_object_desc_t) -1),&sdo_name_60E1_00[0],&SDO_60E1[0]},
    {0x6073,OTYPE_VAR,(sizeof(SDO_6073) / sizeof(inter_object_desc_t) -1),&sdo_name_6073_00[0],&SDO_6073[0]},
    {0x60FE,OTYPE_ARRAY,(sizeof(SDO_60FE) / sizeof(inter_object_desc_t) -1),&sdo_name_60FE_00[0],&SDO_60FE[0]},
    {0x2024,OTYPE_RECORD,(sizeof(SDO_2024) / sizeof(inter_object_desc_t) -1),&sdo_name_2024_00[0],&SDO_2024[0]},
    {0x2110,OTYPE_RECORD,(sizeof(SDO_2110) / sizeof(inter_object_desc_t) -1),&sdo_name_2110[0],&SDO_2110[0]},
    {0x2404,OTYPE_ARRAY,(sizeof(SDO_2404) / sizeof(inter_object_desc_t) -1),&sdo_name_2404[0],&SDO_2404[0]},
    {0x2403,OTYPE_RECORD,(sizeof(SDO_2403) / sizeof(inter_object_desc_t) -1),&sdo_name_2403[0],&SDO_2403[0]},
    {0x2405,OTYPE_RECORD,(sizeof(SDO_2405) / sizeof(inter_object_desc_t) -1),&sdo_name_2405[0],&SDO_2405[0]},
	{0x2406,OTYPE_RECORD,(sizeof(SDO_2406) / sizeof(inter_object_desc_t) -1),&sdo_name_2406[0],&SDO_2406[0]}, 
};



const inter_object_table_t gobject_table =
{
    .list = (inter_object_list_t*)&object_list,
    .maxnode = sizeof(object_list) / sizeof(inter_object_list_t),
};






