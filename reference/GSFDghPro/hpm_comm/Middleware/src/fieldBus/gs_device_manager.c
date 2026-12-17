#include "gs_device_manager.h"
#include  "shm_io.h"
#include "fpga_probe_reg_if.h"
#include "fieldbus_cfg.h"
#include "ethercat_user.h"
#include "app_modbus_slaves.h"
#include "cia402_port.h"
#include "fpga_poscmp_reg_if.h"

#define DEVICE_AXIS_SUM                 1

gs_device_t g_devices={.dev_probe[0]=
{
  .axis=0,
  .Reg =
        {
            .Trig_1_Config_A[0]       = pFPGA_TRIG_1_CONFIG_A_REG,
            .Trig_1_Config_B[0]       = pFPGA_TRIG_1_CONFIG_B_REG,

            
            .Trig_1_Config_A[1]       = pFPGA_TRIG_2_CONFIG_A_REG,
            .Trig_1_Config_B[1]       = pFPGA_TRIG_2_CONFIG_B_REG,


            .Trig_1_Config_A[2]       = pFPGA_TRIG_3_CONFIG_A_REG,
            .Trig_1_Config_B[2]       = pFPGA_TRIG_3_CONFIG_B_REG,


            .Trig_1_Config_A[3]       = pFPGA_TRIG_4_CONFIG_A_REG,
            .Trig_1_Config_B[3]       = pFPGA_TRIG_4_CONFIG_B_REG,


            .Trig_1_Config_A[4]       = pFPGA_TRIG_5_CONFIG_A_REG,
            .Trig_1_Config_B[4]       = pFPGA_TRIG_5_CONFIG_B_REG,


            .Trig_1_Config_A[5]       = pFPGA_TRIG_6_CONFIG_A_REG,
            .Trig_1_Config_B[5]       = pFPGA_TRIG_6_CONFIG_B_REG,


            .Trig_1_Config_A[6]       = pFPGA_TRIG_7_CONFIG_A_REG,
            .Trig_1_Config_B[6]       = pFPGA_TRIG_7_CONFIG_B_REG,

            .Trig_1_Config_A[7]       = pFPGA_TRIG_8_CONFIG_A_REG,
            .Trig_1_Config_B[7]       = pFPGA_TRIG_8_CONFIG_B_REG,

            .Trig_1_Offset[0]         = (uint32_t *)pFPGA_TRIG_1_OFFSET_REG,
            .Trig_1_Offset[1]         = (uint32_t *)pFPGA_TRIG_2_OFFSET_REG,
            .Trig_1_Offset[2]         = (uint32_t *)pFPGA_TRIG_3_OFFSET_REG,
            .Trig_1_Offset[3]         = (uint32_t *)pFPGA_TRIG_4_OFFSET_REG,
            .Trig_1_Offset[4]         = (uint32_t *)pFPGA_TRIG_5_OFFSET_REG,
            .Trig_1_Offset[5]         = (uint32_t *)pFPGA_TRIG_6_OFFSET_REG,
            .Trig_1_Offset[6]         = (uint32_t *)pFPGA_TRIG_7_OFFSET_REG,
            .Trig_1_Offset[7]         = (uint32_t *)pFPGA_TRIG_8_OFFSET_REG,

            .Trig_1_Record_Count[0]   = (uint16_t *)pFPGA_TRIG_1_RECORD_COUNT_REG,
            .Trig_1_Record_Count[1]   = (uint16_t *)pFPGA_TRIG_2_RECORD_COUNT_REG,
            .Trig_1_Record_Count[2]   = (uint16_t *)pFPGA_TRIG_3_RECORD_COUNT_REG,
            .Trig_1_Record_Count[3]   = (uint16_t *)pFPGA_TRIG_4_RECORD_COUNT_REG,
            .Trig_1_Record_Count[4]   = (uint16_t *)pFPGA_TRIG_5_RECORD_COUNT_REG,
            .Trig_1_Record_Count[5]   = (uint16_t *)pFPGA_TRIG_6_RECORD_COUNT_REG,
            .Trig_1_Record_Count[6]   = (uint16_t *)pFPGA_TRIG_7_RECORD_COUNT_REG,
            .Trig_1_Record_Count[7]   = (uint16_t *)pFPGA_TRIG_8_RECORD_COUNT_REG,

            .Trig_1_Capture_Result[0] = (int32_t *)pFPGA_TRIG_1_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[1] = (uint16_t *)pFPGA_TRIG_2_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[2] = (uint16_t *)pFPGA_TRIG_3_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[3] = (uint16_t *)pFPGA_TRIG_4_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[4] = (uint16_t *)pFPGA_TRIG_5_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[5] = (uint16_t *)pFPGA_TRIG_6_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[6] = (uint16_t *)pFPGA_TRIG_7_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[7] = (uint16_t *)pFPGA_TRIG_8_CAPTURE_RESULT_REG,

            .Trig_Status_Config    = (Trig_Status_Config_t *)pFPGA_TRIG_STATUS_REG,

            .Trig_Pos_offset[0]    =(uint16_t *)pFPGA_TRIG_CONFIG_AXIS1_POS1_OFFSER_REG,
            .Trig_Pos_offset[1]    =(uint16_t *)pFPGA_TRIG_CONFIG_AXIS1_POS2_OFFSER_REG,
            
        },

},



.dev_probe[1]={
.axis=1,
   .Reg =
        {
            .Trig_1_Config_A[0]       = pFPGA_TRIG_1_CONFIG_A_REG,
            .Trig_1_Config_B[0]       = pFPGA_TRIG_1_CONFIG_B_REG,

            
            .Trig_1_Config_A[1]       = pFPGA_TRIG_2_CONFIG_A_REG,
            .Trig_1_Config_B[1]       = pFPGA_TRIG_2_CONFIG_B_REG,


            .Trig_1_Config_A[2]       = pFPGA_TRIG_3_CONFIG_A_REG,
            .Trig_1_Config_B[2]       = pFPGA_TRIG_3_CONFIG_B_REG,


            .Trig_1_Config_A[3]       = pFPGA_TRIG_4_CONFIG_A_REG,
            .Trig_1_Config_B[3]       = pFPGA_TRIG_4_CONFIG_B_REG,


            .Trig_1_Config_A[4]       = pFPGA_TRIG_5_CONFIG_A_REG,
            .Trig_1_Config_B[4]       = pFPGA_TRIG_5_CONFIG_B_REG,


            .Trig_1_Config_A[5]       = pFPGA_TRIG_6_CONFIG_A_REG,
            .Trig_1_Config_B[5]       = pFPGA_TRIG_6_CONFIG_B_REG,


            .Trig_1_Config_A[6]       = pFPGA_TRIG_7_CONFIG_A_REG,
            .Trig_1_Config_B[6]       = pFPGA_TRIG_7_CONFIG_B_REG,

            .Trig_1_Config_A[7]       = pFPGA_TRIG_8_CONFIG_A_REG,
            .Trig_1_Config_B[7]       = pFPGA_TRIG_8_CONFIG_B_REG,

            .Trig_1_Offset[0]         = (uint32_t *)pFPGA_TRIG_1_OFFSET_REG,
            .Trig_1_Offset[1]         = (uint32_t *)pFPGA_TRIG_2_OFFSET_REG,
            .Trig_1_Offset[2]         = (uint32_t *)pFPGA_TRIG_3_OFFSET_REG,
            .Trig_1_Offset[3]         = (uint32_t *)pFPGA_TRIG_4_OFFSET_REG,
            .Trig_1_Offset[4]         = (uint32_t *)pFPGA_TRIG_5_OFFSET_REG,
            .Trig_1_Offset[5]         = (uint32_t *)pFPGA_TRIG_6_OFFSET_REG,
            .Trig_1_Offset[6]         = (uint32_t *)pFPGA_TRIG_7_OFFSET_REG,
            .Trig_1_Offset[7]         = (uint32_t *)pFPGA_TRIG_8_OFFSET_REG,

            .Trig_1_Record_Count[0]   = (uint16_t *)pFPGA_TRIG_1_RECORD_COUNT_REG,
            .Trig_1_Record_Count[1]   = (uint16_t *)pFPGA_TRIG_2_RECORD_COUNT_REG,
            .Trig_1_Record_Count[2]   = (uint16_t *)pFPGA_TRIG_3_RECORD_COUNT_REG,
            .Trig_1_Record_Count[3]   = (uint16_t *)pFPGA_TRIG_4_RECORD_COUNT_REG,
            .Trig_1_Record_Count[4]   = (uint16_t *)pFPGA_TRIG_5_RECORD_COUNT_REG,
            .Trig_1_Record_Count[5]   = (uint16_t *)pFPGA_TRIG_6_RECORD_COUNT_REG,
            .Trig_1_Record_Count[6]   = (uint16_t *)pFPGA_TRIG_7_RECORD_COUNT_REG,
            .Trig_1_Record_Count[7]   = (uint16_t *)pFPGA_TRIG_8_RECORD_COUNT_REG,

            .Trig_1_Capture_Result[0] = (int32_t *)pFPGA_TRIG_1_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[1] = (int32_t *)pFPGA_TRIG_2_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[2] = (int32_t *)pFPGA_TRIG_3_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[3] = (int32_t *)pFPGA_TRIG_4_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[4] = (int32_t *)pFPGA_TRIG_5_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[5] = (int32_t *)pFPGA_TRIG_6_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[6] = (int32_t *)pFPGA_TRIG_7_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[7] = (int32_t *)pFPGA_TRIG_8_CAPTURE_RESULT_REG,

            .Trig_Status_Config    = (Trig_Status_Config_t *)pFPGA_TRIG_STATUS_REG,

            .Trig_Pos_offset[0]    =(uint16_t *)pFPGA_TRIG_CONFIG_AXIS2_POS1_OFFSER_REG,
            .Trig_Pos_offset[1]    =(uint16_t *)pFPGA_TRIG_CONFIG_AXIS2_POS2_OFFSER_REG,
        },

},


    .dev_poscmp[0]={
      .axis=0,
      .Reg=
      {
        /* Two compare outputs on axis 0; do not confuse channel 2 with axis 1. */
        /* 32-bit start/init values use adjacent low/high 16-bit registers. */
        .Cmp_Ctrl[0]            = (volatile PosCmp_Ctrl_t *)pFPGA_POSCMP_1_CTRL_REG,
        .Cmp_Ctrl[1]            = (volatile PosCmp_Ctrl_t *)pFPGA_POSCMP_2_CTRL_REG,

        .Cmp_Ctrl_Ext[0]        = pFPGA_POSCMP_1_CTRL_EXT_REG,
        .Cmp_Ctrl_Ext[1]        = pFPGA_POSCMP_2_CTRL_EXT_REG,

        .Cmp_Pulse_Ctrl[0]      = (volatile PosCmp_PulseCtrl_t *)pFPGA_POSCMP_1_PULSE_CTRL_REG,
        .Cmp_Pulse_Ctrl[1]      = (volatile PosCmp_PulseCtrl_t *)pFPGA_POSCMP_2_PULSE_CTRL_REG,

        .Cmp_Pos_Num[0]         = pFPGA_POSCMP_1_POS_NUM_REG,
        .Cmp_Pos_Num[1]         = pFPGA_POSCMP_2_POS_NUM_REG,

        .Cmp_Pos_Start[0]       = pFPGA_POSCMP_1_POS_START_L_REG,
        .Cmp_Pos_Start[1]       = pFPGA_POSCMP_2_POS_START_L_REG,

        .Cmp_Ram_Addr[0]        = pFPGA_POSCMP_1_RAM_ADDR_REG,
        .Cmp_Ram_Addr[1]        = pFPGA_POSCMP_2_RAM_ADDR_REG,

        .Cmp_Ram_Data[0]        = pFPGA_POSCMP_1_RAM_DATA_REG,
        .Cmp_Ram_Data[1]        = pFPGA_POSCMP_2_RAM_DATA_REG,

        .Cmp_Pos_Init[0]        = pFPGA_POSCMP_1_POS_INIT_L_REG,
        .Cmp_Pos_Init[1]        = pFPGA_POSCMP_2_POS_INIT_L_REG,

        .Trig_Pos_offset[0]    =(uint16_t *)pFPGA_TRIG_CONFIG_AXIS1_POS1_OFFSER_REG,
        .Trig_Pos_offset[1]    =(uint16_t *)pFPGA_TRIG_CONFIG_AXIS1_POS2_OFFSER_REG,

      },
    },

};


gs_device_t * gs_device_root(void)
{
  return &g_devices;
}

hmi_instance_t * gs_device_hmi(void)
{
  return &g_devices.hmi_instance;
}

fieldbus_instance_t * gs_device_fieldbus(void)
{
  return &g_devices.fieldbus_instance;
}

/*-----------------------------------------------------------------------------
 * 总线选型的唯一位置
 *
 * 除了本函数和 fieldbus_cfg.h 里的 FIELDBUS_SEL 宏，
 * 整个工程不应该再有任何地方知道当前跑的是哪种总线。
 *---------------------------------------------------------------------------*/
void gs_device_manager_bind(void)
{
  hmi_runtime_bind(gs_device_hmi());

  fieldbus_instance_t *fb = gs_device_fieldbus();

#if   (FIELDBUS_SEL == FIELDBUS_SEL_ECAT)
  fb->type   = FIELDBUS_TYPE_ECAT;
  fb->p_impl = &g_ecat_instance;
  fb->p_ctl  = &g_ecat_instance.ctl.comm_ctl;
  fb->p_api  = &g_ecat_fieldbus_api;

#elif (FIELDBUS_SEL == FIELDBUS_SEL_CANOPEN)
  fb->type   = FIELDBUS_TYPE_CANOPEN;
  fb->p_impl = &g_co_instance;
  fb->p_ctl  = &g_co_instance.ctl.comm_ctl;
  fb->p_api  = &g_canopen_fieldbus_api;

#else
#error "FIELDBUS_SEL not supported"
#endif

  fieldbus_bind(fb);
}


void gs_device_manager_init(gs_device_t *dev)
{
  uint16_t	u16Val=0,cur_enc_out_channel=0;
  //待主核初始化完成
  for(int16_t i=0;i<SHM_AXIS_MAX;i++)
  {
    do
    {
      shm_read_u16(i,SHM_F_MAIN_CORE_INIT,&u16Val);
    }while(u16Val==0);
  }
  
  shm_read_u16(0,SHM_F_MODBUS_INV_DATA,&u16Val);
  dev->dev_modbus[0].modbusByteRev=u16Val;
  
  
  //g_devices.mutex[mutex_type_SDO]=xSemaphoreCreateMutex();
  
  
  for(int16_t i=0;i<DEVICE_AXIS_NUM;i++)
  {
    shm_read_u16(i,SHM_F_ENC_SEL_CFG,&cur_enc_out_channel);
    Probe_Handle_Init(&g_devices.dev_probe[i], i,cur_enc_out_channel);
    PosCmp_Handle_Init(&g_devices.dev_poscmp[i],i,cur_enc_out_channel);

    cia402_port_hm_set_home_n35_flag(i,0);
  }
  uint16_t stationId,dipVal;

  shm_read_u16(0,SHM_F_SF_MODBUS_STATION,&stationId);
  if(stationId==0)
  {
    shm_read_u16(0,SHM_F_DIP_SWITCH,&dipVal);
    dipVal=dipVal&0x00FF;
    if(dipVal==0xF0)
    {
      dipVal=0;
    }
    else 
    {
      stationId=dipVal;
    }
  }

  //uint16_t comm_type =  *pFPGA_FIELDBUS_TYPY;

  //if(comm_type == 1)
  {
    app_modbus_tcp_set_slave_id(stationId);
  }

  app_modbus_rtu_set_slave_id(stationId);
}


