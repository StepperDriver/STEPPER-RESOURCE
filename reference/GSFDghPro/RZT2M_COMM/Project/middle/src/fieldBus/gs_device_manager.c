#include "gs_device_manager.h"
#include  "shm_io.h"
#include "fpga_probe_reg_if.h"

#define DEVICE_AXIS_SUM                 1

gs_device_t g_devices={.dev_probe[0]=
{
.axis=0,
  .Reg =
        {
            .Trig_1_Config_A[0]       = (Trig_Config_A_t volatile *)pFPGA_TRIG_1_CONFIG_A_REG,
            .Trig_1_Config_B[0]       = (Trig_Config_B_t volatile *)pFPGA_TRIG_1_CONFIG_B_REG,

            
            .Trig_1_Config_A[1]       = (Trig_Config_A_t volatile *)pFPGA_TRIG_2_CONFIG_A_REG,
            .Trig_1_Config_B[1]       = (Trig_Config_B_t volatile *)pFPGA_TRIG_2_CONFIG_B_REG,


            .Trig_1_Config_A[2]       = (Trig_Config_A_t volatile *)pFPGA_TRIG_3_CONFIG_A_REG,
            .Trig_1_Config_B[2]       = (Trig_Config_B_t volatile *)pFPGA_TRIG_3_CONFIG_B_REG,


            .Trig_1_Config_A[3]       = (Trig_Config_A_t volatile *)pFPGA_TRIG_4_CONFIG_A_REG,
            .Trig_1_Config_B[3]       = (Trig_Config_B_t volatile *)pFPGA_TRIG_4_CONFIG_B_REG,


            .Trig_1_Config_A[4]       = (Trig_Config_A_t volatile *)pFPGA_TRIG_5_CONFIG_A_REG,
            .Trig_1_Config_B[4]       = (Trig_Config_B_t volatile *)pFPGA_TRIG_5_CONFIG_B_REG,


            .Trig_1_Config_A[5]       =(Trig_Config_A_t volatile *) pFPGA_TRIG_6_CONFIG_A_REG,
            .Trig_1_Config_B[5]       = (Trig_Config_B_t volatile *)pFPGA_TRIG_6_CONFIG_B_REG,


            .Trig_1_Config_A[6]       = (Trig_Config_A_t volatile *)pFPGA_TRIG_7_CONFIG_A_REG,
            .Trig_1_Config_B[6]       = (Trig_Config_B_t volatile *)pFPGA_TRIG_7_CONFIG_B_REG,

            .Trig_1_Config_A[7]       = (Trig_Config_A_t volatile *)pFPGA_TRIG_8_CONFIG_A_REG,
            .Trig_1_Config_B[7]       = (Trig_Config_B_t volatile *)pFPGA_TRIG_8_CONFIG_B_REG,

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

            .Trig_1_Capture_Result[0] = (uint16_t *)pFPGA_TRIG_1_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[1] = (uint16_t *)pFPGA_TRIG_2_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[2] = (uint16_t *)pFPGA_TRIG_3_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[3] = (uint16_t *)pFPGA_TRIG_4_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[4] = (uint16_t *)pFPGA_TRIG_5_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[5] = (uint16_t *)pFPGA_TRIG_6_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[6] = (uint16_t *)pFPGA_TRIG_7_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[7] = (uint16_t *)pFPGA_TRIG_8_CAPTURE_RESULT_REG,

            .Trig_Status_Config    = (Trig_Status_Config_t *)pFPGA_TRIG_STATUS_REG,
        },

},



.dev_probe[1]={
.axis=1,
   .Reg =
        {
            .Trig_1_Config_A       = (Trig_Config_A_t      *)pFPGA_TRIG_1_CONFIG_A_REG,
            .Trig_1_Config_B       = (Trig_Config_B_t      *)pFPGA_TRIG_1_CONFIG_B_REG,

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

            .Trig_1_Capture_Result[0] = (uint16_t *)pFPGA_TRIG_1_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[1] = (uint16_t *)pFPGA_TRIG_2_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[2] = (uint16_t *)pFPGA_TRIG_3_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[3] = (uint16_t *)pFPGA_TRIG_4_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[4] = (uint16_t *)pFPGA_TRIG_5_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[5] = (uint16_t *)pFPGA_TRIG_6_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[6] = (uint16_t *)pFPGA_TRIG_7_CAPTURE_RESULT_REG,
            .Trig_1_Capture_Result[7] = (uint16_t *)pFPGA_TRIG_8_CAPTURE_RESULT_REG,

            .Trig_Status_Config    = (Trig_Status_Config_t *)pFPGA_TRIG_STATUS_REG,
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

void gs_device_manager_bind(void)
{
  hmi_runtime_bind(gs_device_hmi());
  g_devices.fieldbus_instance.ctl = &g_ecat_instance;
}


void gs_device_manager_init(gs_device_t *dev)
{
  uint16_t	u16Val=0;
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
  
  g_devices.mutex[mutex_type_SDO]=xSemaphoreCreateMutex();
  
  for(int16_t i=0;i<DEVICE_AXIS_NUM;i++)
  {
    Probe_Handle_Init(&g_devices.dev_probe[i], i);
  }
}


