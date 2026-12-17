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

static const char sdo_name_2062[]       = "Pos_Param";
static const char sdo_name_2062_01[]    = "Pos_Fb";

static const char sdo_name_2303[]       = "Gantry";
static const char sdo_name_2303_01[]    = "Gantry_align";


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
static const char sdo_name_3103_10[]    ="stop pre limit";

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
static const char sdo_name_2024_09[] = "Original encoder1 cumulative feedback";
static const char sdo_name_2024_0A[] = "Original encoder2 cumulative feedback";


/* Object name strings */
static const char sdo_name_2062_02[] = "control mode";
static const char sdo_name_2062_03[] = "integral";
static const char sdo_name_2062_04[] = "differential";
static const char sdo_name_2062_05[] = "differential low pass filter";
static const char sdo_name_2062_06[] = "second gain switch";
static const char sdo_name_2062_07[] = "second position loop gain";
static const char sdo_name_2062_08[] = "switch smooth time";
static const char sdo_name_2062_09[] = "switch speed upper limit";
static const char sdo_name_2062_0A[] = "switch speed lower limit";
static const char sdo_name_2062_0B[] = "speed feedforward enable";
static const char sdo_name_2062_0C[] = "reserved";
static const char sdo_name_2062_0D[] = "speed feedforward value";
static const char sdo_name_2062_0E[] = "speed feedforward filter enable";
static const char sdo_name_2062_0F[] = "speed feedforward filter time constant";
static const char sdo_name_2062_10[] = "acceleration feedforward enable";
static const char sdo_name_2062_11[] = "acceleration feedforward value";
static const char sdo_name_2062_12[] = "acceleration feedforward filter enable";
static const char sdo_name_2062_13[] = "acceleration feedforward filter time constant";
static const char sdo_name_2062_14[] = "jerk feedforward enable";
static const char sdo_name_2062_15[] = "jerk feedforward value";
static const char sdo_name_2062_16[] = "FIR filter switch";
static const char sdo_name_2062_17[] = "smooth time";
static const char sdo_name_2062_18[] = "IIR filter switch";

/* 0x2212: count for two FPGA position-compare modules.
 * 0x2213/0x2214: 64 original (unsorted) signed positions each. */
static const char sdo_name_2212[] = "Position compare point counts";
static const char sdo_name_2213[] = "Compare 1 raw positions";
static const char sdo_name_2214[] = "Compare 2 raw positions";
static const char sdo_name_pos_cmp_max_sub[] = "Max subindex";

static const char sdo_name_2210[]    = "limit function";
static const char sdo_name_2210_01[] = "IO switch torque limit function";
static const char sdo_name_2210_0A[]    = "Temperature bias";


static const char sdo_name_2042[]    = "driver data";
static const char sdo_name_2042_01[] = "motor temperature";

static const char sdo_name_2190[]    = "vel loop sts";
static const char sdo_name_2190_01[] = "vel sts flag";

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
        .name      = &sdo_subindex_00_name[0],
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
        .attr.fram_addr = 0x0000,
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
        .attr.fram_addr = 0x0000,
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
        .attr.fram_addr = 0x0000,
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
        .attr.fram_addr = 0x0000,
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
        .attr.fram_addr = 0x0000,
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
        .attr.fram_addr = 0x0000,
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
        .attr.fram_addr = 0x0000,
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
        .attr.fram_addr = 0x0000,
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
        .attr.fram_addr = 0x0000,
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
        .attr.fram_addr = 0x0000,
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
        .attr.fram_addr = 0x0000,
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
        .attr.ulim      = 4,
        .attr.llim      = 0,
        .attr.default_value = 4,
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
        .attr.fram_addr = 0x0000,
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
        .attr.fram_addr = 0x0000,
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
        .attr.fram_addr = 0x0000,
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
        .attr.fram_addr = 0x0000,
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
        .attr.fram_addr = 0x0000,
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
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&gSevDrv.sev_obj[0].pos.seq.prm.cfg_opt2.all),     /* TODO: 替换为上电寻相开关实际变量地址 */
        .attr.ulim      = 1,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2020_0B_callback,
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
        .attr.default_value = 0x14,                          //the sdo sub object number
        .callback  = sdo_default_callback,
    },
    //0x2050 01
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2050_01[0],
        .callback  = sdo_default_callback,
    },
    //0x2050 02
    {   
        .subindex  = 0x02,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2050_02[0],
        .callback  = sdo_default_callback,
    },
    //0x2050 03
    {   
        .subindex  = 0x03,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2050_03[0],
        .callback  = sdo_default_callback,
    },
    //0x2050 04
    {   
        .subindex  = 0x04,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2050_04[0],
        .callback  = sdo_default_callback,
    },
    //0x2050 05
    {   
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2050_05[0],
        .callback  = sdo_default_callback,
    },
    //0x2050 06
    {   
        .subindex  = 0x06,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2050_06[0],
        .callback  = sdo_default_callback,
    },
    //0x2050 07
    {   
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2050_07[0],
        .callback  = sdo_default_callback,
    },
     //0x2050 08
    {   
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2050_08[0],
        .callback  = sdo_default_callback,
    },
     //0x2050 09
    {   
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2050_09[0],
        .callback  = sdo_default_callback,
    },
    //0x2050 0A
    {   
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2050_0A[0],
        .callback  = sdo_default_callback,
    },
    //0x2050 0B
    {   
        .subindex  = 0x0B,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2050_0B[0],
        .callback  = sdo_default_callback,
    },
    //0x2050 0C
    {   
        .subindex  = 0x0C,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2050_0C[0],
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
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->pos.seq.prm.idr_heat_comp)),
        .attr.ulim      = 0x3E8,
        .attr.llim      = 0x0000,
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
        .attr.fram_addr = 0x0000,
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
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2050_14[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = 0x00,
        .attr.ulim      = 0x01,
        .attr.llim      = 0x0000,
        .attr.default_value = 0x00,                          
        .callback  = (object_operation_callback_t)sdo_2050_14_callback,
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
        .attr.default_value = 0x2,                          //the sdo sub object number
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
        .attr.fram_addr = 0x0000,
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
        .name      = &sdo_name_2060_01[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->vel.ctl.prm.ti_fst_5)),
        .attr.ulim      = 32767,
        .attr.llim      = 1,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_2060_02_callback,
    },
};


const inter_object_desc_t SDO_2062[] = 
{
    //0x2062 00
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
        .attr.default_value = 0x1,                          //the sdo sub object number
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
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj[0].pos.ctl.prm.fn_fst_6)),
        .attr.ulim      = 32000,
        .attr.llim      = 0,
        .attr.default_value = 0x00,                          //state
        .callback  = (object_operation_callback_t)sdo_2062_01_callback,
    },
    {
    .subindex  = 0x02,
    .datatype  = DTYPE_UNSIGNED16,
    .bitlength = 16,
    .flag      = ATYPE_RW,
    .name      = &sdo_name_2062_02[0],
    .attr.attr.all = 0x00,
    .attr.ram_addr = (uint32_t)(&gSevDrv.sev_obj[0].pos.ctl.prm.cfg_opt.all),
    .attr.ulim = 1,
    .attr.llim = 0,
    .attr.default_value = 0,
    .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x03,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_03[0],
        .attr.attr.all = 0x00,
        .attr.ram_addr = (uint32_t)(&gSevDrv.sev_obj[0].pos.ctl.prm.kpi),
        .attr.ulim = 32767,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x04,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_04[0],
        .attr.attr.all = 0x00,
        .attr.ram_addr = (uint32_t)(&gSevDrv.sev_obj[0].pos.ctl.prm.kpd),
        .attr.ulim = 65535,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x05,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_05[0],
        .attr.attr.all = 0x00,
        .attr.ram_addr = (uint32_t)(0x0000),
        .attr.ulim = 128,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x06,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_06[0],
        .attr.attr.all = 0x00,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 1,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x07,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_07[0],
        .attr.attr.all = 0x00,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 32767,
        .attr.llim = 1,
        .attr.default_value = 1,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x08,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_08[0],
        .attr.attr.all = 0x00,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 8191,
        .attr.llim = 1,
        .attr.default_value = 1,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_09[0],
        .attr.attr.all = 0x00,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 2147483647,
        .attr.llim = -214748364,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_0A[0],
        .attr.attr.all = 0x00,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 2147483647,
        .attr.llim = -214748364,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x0B,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_0B[0],
        .attr.attr.all = 0x00,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 1,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    /* 0x0C is not shown in the provided table. Keep a reserved placeholder so
     * the SDO_2062 array remains contiguous. The callback returns
     * PARAM_PARV_SUBINDEX_NOT_EXIST for this subindex.
     */
    {
        .subindex  = 0x0C,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2062_0C[0],
        .attr.attr.all = 0x00,
        .attr.ram_addr = (uint32_t)0,
        .attr.ulim = 0,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x0D,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_0D[0],
        .attr.attr.all = 0x00,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 8192,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x0E,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_0E[0],
        .attr.attr.all = 0x0,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 1,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x0F,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_0F[0],
        .attr.attr.all = 0x00,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 21474836,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x10,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_10[0],
        .attr.attr.all = 0x0,
        .attr.ram_addr = ((uint32_t)0x0),
        .attr.ulim = 1,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x11,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_11[0],
        .attr.attr.all = 0x0,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 8192,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x12,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_12[0],
        .attr.attr.all = 0x0,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 1,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x13,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_13[0],
        .attr.attr.all = 0x0,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 21474836,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x14,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_14[0],
        .attr.attr.all = 0x0,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 1,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x15,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_15[0],
        .attr.attr.all = 0x0,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 21474836,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x16,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_16[0],
        .attr.attr.all = 0x0,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 1,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x17,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_17[0],
        .attr.attr.all = 0x0,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 1023,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
    {
        .subindex  = 0x18,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2062_18[0],
        .attr.attr.all = 0x0,
        .attr.ram_addr = (uint32_t)(0x0),
        .attr.ulim = 1,
        .attr.llim = 0,
        .attr.default_value = 0,
        .callback = (object_operation_callback_t)sdo_default_callback,
    },
};

const inter_object_desc_t SDO_2303[] = 
{
    //0x2303 00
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
        .attr.default_value = 0x1,                          //the sdo sub object number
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
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_CFG_OPT_ALL,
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
        .callback  = (object_operation_callback_t)sdo_3102_01_callback,
    },
     //0x3102 02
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
        .callback  = (object_operation_callback_t)sdo_3102_02_callback,
    },
     //0x3102 03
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
        .callback  = (object_operation_callback_t)sdo_3102_03_callback,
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
        .attr.default_value = 0x10,                          //the sdo sub object number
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
        .attr.fram_addr = SEV_OBJ_PRFT_PRM_PRE_MAX,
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
        .attr.fram_addr = SEV_OBJ_CUR_ADC_PRM_KPRE,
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
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_PRES_CMD,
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
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_PRE_REACH_LIM,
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
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_K_G_TO_TQR,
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
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_PRES_CMD_OFST,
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
        .attr.fram_addr = SEV_OBJ_PREC_PRM_KPP,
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
        .attr.fram_addr = SEV_OBJ_CUR_PRO_PRM_PRE_ERR_LIM,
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
        .attr.fram_addr = SEV_OBJ_CUR_PRO_PRM_PRE_ERR_WIN_TIM,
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
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_PRE_RISE_LIM,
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
     //0x3103 10  2042
    {   
        .subindex  = 0x10,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_3103_10[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_EBAP_FPC_PRM_PRE_RISE_LIM,
        .attr.ram_addr  = (uint32_t)(&(gSevDrv.sev_obj->ebap.fpc.prm.pre_rise_lim)),
        .attr.ulim      = 2147483647,
        .attr.llim      = 0,
        .attr.default_value = 0,                          
        .callback  = (object_operation_callback_t)sdo_3103_10_callback,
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
        .attr.default_value = 0x0D,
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
        .callback  = (object_operation_callback_t)sdo_60FD_00_callback,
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
        .attr.fram_addr = SEV_OBJ_MFJ_PRM_HOME_POS_OFFSET,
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
        .attr.ulim      = 10,
        .attr.llim      = 0,
        .attr.default_value = 10,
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
    /* 0x09 */
    {
        .subindex  = 0x09,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2024_09[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(0u),     
        .attr.ulim      = 0x7FFFFFFF,
        .attr.llim      = 0x80000000,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2024_09_callback,
    },
    /* 0x0A */
    {
        .subindex  = 0x0A,
        .datatype  = DTYPE_INTEGER32,
        .bitlength = 32,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_2024_0A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = 0x0000,
        .attr.ram_addr  = (uint32_t)(0u),     
        .attr.ulim      = 0x7FFFFFFF,
        .attr.llim      = 0x80000000,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_2024_0A_callback,
    },
};


/* The positions are stored in gs_axis_ctl_t, not in inter_object_desc_t.value. */
const inter_object_desc_t SDO_2212[] =
{
    { .subindex = 0x00, .datatype = DTYPE_UNSIGNED8, .bitlength = 8,
      .flag = ATYPE_RO, .name = sdo_name_pos_cmp_max_sub, .value = 2U,
      .callback = sdo_2212_callback },
    { .subindex = 0x01, .datatype = DTYPE_UNSIGNED16, .bitlength = 16,
      .flag = ATYPE_RW, .name = sdo_name_2212,
      .attr.fram_addr = PRM_CMP1_POS_NUM,
      .attr.ulim.i32Val = 64, .attr.llim.i32Val = 0,
      .callback = sdo_2212_callback },
    { .subindex = 0x02, .datatype = DTYPE_UNSIGNED16, .bitlength = 16,
      .flag = ATYPE_RW, .name = sdo_name_2212,
      .attr.fram_addr = PRM_CMP2_POS_NUM,
      .attr.ulim.i32Val = 64, .attr.llim.i32Val = 0,
      .callback = sdo_2212_callback },
};

const inter_object_desc_t SDO_2213[] =
{
    { .subindex = 0x00, .datatype = DTYPE_UNSIGNED8, .bitlength = 8,
      .flag = ATYPE_RO, .name = sdo_name_pos_cmp_max_sub, .value = 64U,
      .callback = sdo_2213_callback },
    { .subindex = 0x01, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 0U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x02, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 2U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x03, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 4U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x04, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 6U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x05, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 8U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x06, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 10U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x07, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 12U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x08, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 14U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x09, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 16U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x0A, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 18U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x0B, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 20U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x0C, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 22U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x0D, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 24U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x0E, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 26U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x0F, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 28U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x10, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 30U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x11, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 32U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x12, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 34U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x13, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 36U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x14, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 38U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x15, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 40U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x16, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 42U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x17, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 44U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x18, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 46U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x19, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 48U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x1A, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 50U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x1B, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 52U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x1C, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 54U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x1D, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 56U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x1E, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 58U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x1F, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 60U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x20, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 62U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x21, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 64U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x22, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 66U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x23, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 68U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x24, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 70U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x25, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 72U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x26, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 74U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x27, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 76U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x28, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 78U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x29, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 80U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x2A, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 82U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x2B, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 84U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x2C, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 86U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x2D, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 88U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x2E, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 90U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x2F, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 92U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x30, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 94U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x31, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 96U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x32, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 98U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x33, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 100U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x34, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 102U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x35, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 104U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x36, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 106U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x37, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 108U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x38, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 110U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x39, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 112U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x3A, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 114U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x3B, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 116U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x3C, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 118U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x3D, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 120U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x3E, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 122U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x3F, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 124U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
    { .subindex = 0x40, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2213,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 126U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2213_callback },
};

const inter_object_desc_t SDO_2214[] =
{
    { .subindex = 0x00, .datatype = DTYPE_UNSIGNED8, .bitlength = 8,
      .flag = ATYPE_RO, .name = sdo_name_pos_cmp_max_sub, .value = 64U,
      .callback = sdo_2214_callback },
    { .subindex = 0x01, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 128U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x02, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 130U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x03, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 132U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x04, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 134U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x05, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 136U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x06, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 138U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x07, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 140U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x08, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 142U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x09, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 144U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x0A, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 146U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x0B, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 148U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x0C, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 150U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x0D, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 152U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x0E, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 154U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x0F, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 156U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x10, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 158U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x11, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 160U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x12, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 162U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x13, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 164U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x14, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 166U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x15, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 168U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x16, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 170U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x17, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 172U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x18, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 174U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x19, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 176U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x1A, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 178U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x1B, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 180U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x1C, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 182U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x1D, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 184U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x1E, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 186U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x1F, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 188U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x20, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 190U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x21, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 192U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x22, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 194U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x23, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 196U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x24, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 198U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x25, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 200U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x26, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 202U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x27, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 204U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x28, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 206U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x29, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 208U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x2A, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 210U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x2B, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 212U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x2C, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 214U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x2D, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 216U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x2E, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 218U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x2F, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 220U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x30, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 222U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x31, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 224U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x32, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 226U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x33, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 228U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x34, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 230U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x35, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 232U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x36, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 234U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x37, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 236U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x38, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 238U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x39, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 240U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x3A, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 242U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x3B, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 244U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x3C, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 246U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x3D, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 248U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x3E, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 250U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x3F, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 252U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
    { .subindex = 0x40, .datatype = DTYPE_INTEGER32, .bitlength = 32,
      .flag = ATYPE_RW, .name = sdo_name_2214,
      .attr.fram_addr = (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255 - 254U),
      .attr.ulim.i32Val = 2147483647, .attr.llim.i32Val = (-2147483647 - 1),
      .callback = sdo_2214_callback },
};

const inter_object_desc_t SDO_2210[] =
{
    /* SubIndex 0x00: 当前已登记的有效子索引数量 */
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2210[0],
        .value     = 1U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      = (uint32_t)0U,
        .attr.ulim          = 1U,
        .attr.llim          = 0U,
        .attr.default_value = 1U,

        .callback  = (object_operation_callback_t)sdo_default_callback,
    },

    /* SubIndex 0x01: IO切换扭矩限制功能 */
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
        .name      = &sdo_name_2210[0],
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
        .name      = &sdo_name_2210[0],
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
        .name      = &sdo_name_2210_0A[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = SEV_OBJ_CUR_ADC_PRM_T_MOT_OFST,
        .attr.ram_addr  = (uint32_t)&(gSevDrv.sev_obj->cur.adc.prm.t_mot_ofst),
        .attr.ulim      = 32767,
        .attr.llim      = -32767,
        .callback  = sdo_2210_0A_callback,
    }

};

const inter_object_desc_t SDO_2042[] =
{
    /* SubIndex 0x00: 当前已登记的有效子索引数量 */
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2042[0],
        .value     = 1U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      = (uint32_t)0U,
        .attr.ulim          = 1U,
        .attr.llim          = 0U,
        .attr.default_value = 1U,

        .callback  = (object_operation_callback_t)sdo_default_callback,
    },

    /* SubIndex 0x01: 电机温度 */
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_INTEGER16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2042_01[0],
        .value     = 0U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      =
            (uint32_t)(&gSevDrv.sev_obj[0].cur.adc.t_mot),
        .attr.ulim          = 32767,
        .attr.llim          = -32768,
        .attr.default_value = 0U,

        .callback  = (object_operation_callback_t)sdo_default_callback,
    },
};

const inter_object_desc_t SDO_606D[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_606D_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = ETH_PRM_RESERVE_FOR_DEVP_ONE,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 65535,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_606D_callback,
    },
};

const inter_object_desc_t SDO_606E[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_606E_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = ETH_PRM_RESERVE_FOR_DEVP_TWO,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 65535,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_606E_callback,
    },
};


const inter_object_desc_t SDO_606F[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_606F_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = ETH_PRM_RESERVE_FOR_DEVP_THREE,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 65535,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_606F_callback,
    },
};


const inter_object_desc_t SDO_6070[] =
{
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdo_name_6070_00[0],
        .attr.attr.all  = 0x00,
        .attr.fram_addr = ETH_PRM_RESERVE_FOR_DEVP_FOUR,
        .attr.ram_addr  = (uint32_t)(0),
        .attr.ulim      = 65535,
        .attr.llim      = 0,
        .attr.default_value = 0,
        .callback  = (object_operation_callback_t)sdo_6070_callback,
    },
};

const inter_object_desc_t SDO_2190[] =
{
    /* SubIndex 0x00: 当前已登记的有效子索引数量 */
    {
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2190[0],
        .value     = 1U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      = (uint32_t)0U,
        .attr.ulim          = 2U,
        .attr.llim          = 0U,
        .attr.default_value = 1U,

        .callback  = (object_operation_callback_t)sdo_default_callback,
    },

    /* SubIndex 0x01: 速度状态 */
    {
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RO,
        .name      = &sdo_name_2190_01[0],
        .value     = 0U,

        .attr.attr.all      = 0x00,
        .attr.ram_addr      =(uint32_t)(0x00),
        .attr.ulim          = 65535,
        .attr.llim          = 0,
        .attr.default_value = 0U,

        .callback  = (object_operation_callback_t)sdo_2190_01_callback,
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

    //{0x2000,OTYPE_ARRAY, (sizeof(SDO_2000) / sizeof(inter_object_desc_t) -1),&sdo_name_2000[0],&SDO_2000[0]},
    {0x2050,OTYPE_ARRAY, (sizeof(SDO_2050) / sizeof(inter_object_desc_t) -1),&sdo_name_2050[0],&SDO_2050[0]},
    {0x2060,OTYPE_ARRAY, (sizeof(SDO_2060) / sizeof(inter_object_desc_t) -1),&sdo_name_2060[0],&SDO_2060[0]},
    {0x2062,OTYPE_ARRAY, (sizeof(SDO_2062) / sizeof(inter_object_desc_t) -1),&sdo_name_2062[0],&SDO_2062[0]},
    {0x2303,OTYPE_ARRAY, (sizeof(SDO_2303) / sizeof(inter_object_desc_t) -1),&sdo_name_2303[0],&SDO_2303[0]},
    {0x2305,OTYPE_ARRAY, (sizeof(SDO_2305) / sizeof(inter_object_desc_t) -1),&sdo_name_2305[0],&SDO_2305[0]},
    {0x3100,OTYPE_RECORD,(sizeof(SDO_3100) / sizeof(inter_object_desc_t) -1),&sdo_name_3100[0],&SDO_3100[0]},
    {0x3101,OTYPE_RECORD,(sizeof(SDO_3101) / sizeof(inter_object_desc_t) -1),&sdo_name_3101[0],&SDO_3101[0]},
    {0x3102,OTYPE_RECORD,(sizeof(SDO_3102) / sizeof(inter_object_desc_t) -1),&sdo_name_3102[0],&SDO_3102[0]},
    {0x3103,OTYPE_RECORD,(sizeof(SDO_3103) / sizeof(inter_object_desc_t) -1),&sdo_name_3103[0],&SDO_3103[0]},

    {0x2400,OTYPE_RECORD,(sizeof(SDO_2400) / sizeof(inter_object_desc_t) -1),&sdo_name_2400[0],&SDO_2400[0]},

    {0x5000,OTYPE_ARRAY, (sizeof(SDO_5000) / sizeof(inter_object_desc_t) -1),&sdo_name_5000[0],&SDO_5000[0]},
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
    {0x60FD,OTYPE_VAR,(sizeof(SDO_60FD) / sizeof(inter_object_desc_t) -1),&sdo_name_60FD_00[0],&SDO_60FD[0]},
    {0x607F,OTYPE_VAR, (sizeof(SDO_607F) / sizeof(inter_object_desc_t) -1),&sdo_name_607F_00[0],&SDO_607F[0]},
    {0x2210,OTYPE_RECORD,(sizeof(SDO_2210) / sizeof(inter_object_desc_t) -1),&sdo_name_2210[0],&SDO_2210[0]},
    {0x2212,OTYPE_ARRAY, (sizeof(SDO_2212) / sizeof(inter_object_desc_t) - 1),sdo_name_2212,SDO_2212},
    {0x2213,OTYPE_ARRAY, (sizeof(SDO_2213) / sizeof(inter_object_desc_t) - 1),sdo_name_2213,SDO_2213},
    {0x2214,OTYPE_ARRAY, (sizeof(SDO_2214) / sizeof(inter_object_desc_t) - 1),sdo_name_2214,SDO_2214}, 
    {0x2042,OTYPE_RECORD,(sizeof(SDO_2042) / sizeof(inter_object_desc_t) -1),&sdo_name_2042[0],&SDO_2042[0]}, 


    {0x2410,OTYPE_RECORD,(sizeof(SDO_3100) / sizeof(inter_object_desc_t) -1),&sdo_name_3100[0],&SDO_3100[0]},
    {0x2411,OTYPE_RECORD,(sizeof(SDO_3101) / sizeof(inter_object_desc_t) -1),&sdo_name_3101[0],&SDO_3101[0]},
    {0x2412,OTYPE_RECORD,(sizeof(SDO_3102) / sizeof(inter_object_desc_t) -1),&sdo_name_3102[0],&SDO_3102[0]},
    {0x2413,OTYPE_RECORD,(sizeof(SDO_3103) / sizeof(inter_object_desc_t) -1),&sdo_name_3103[0],&SDO_3103[0]},

    {0x606D,OTYPE_VAR, (sizeof(SDO_606D) / sizeof(inter_object_desc_t) -1),&sdo_name_606D_00[0],&SDO_606D[0]},
    {0x606E,OTYPE_VAR, (sizeof(SDO_606E) / sizeof(inter_object_desc_t) -1),&sdo_name_606E_00[0],&SDO_606E[0]},
    {0x606F,OTYPE_VAR, (sizeof(SDO_606F) / sizeof(inter_object_desc_t) -1),&sdo_name_606F_00[0],&SDO_606F[0]},
    {0x6070,OTYPE_VAR, (sizeof(SDO_6070) / sizeof(inter_object_desc_t) -1),&sdo_name_6070_00[0],&SDO_6070[0]},
};



const inter_object_table_t gobject_table = 
{
    .list = (inter_object_list_t*)&object_list,
    .maxnode = sizeof(object_list) / sizeof(inter_object_list_t),
};






