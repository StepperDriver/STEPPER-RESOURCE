#include "ethercat_user.h"
#include "cia402_adapter.h"
#include "userPortRtos.h"
#include "rtos_resource_ids.h"
#include "cia402_mode_integration.h"
#include "shm_io.h"

static const ecat_api_t g_ecat_api =
{
    .init = ec_cia402_apl_init,
};

static void cia402_pds_task();

ecat_instance_t g_ecat_instance={.p_api=&g_ecat_api};




/*============================================================================*/
/* S T A T I C  V A R I A B L E S                                             */
/*============================================================================*/
static task_table_t cia402_task_table[] = {
//CREATE_TASK	{s32task_id,                    {pv_parameter,          pv_task_address,                        t_initial_priority,             t_stack_size,           taskhandle,     taskname}};
                {FIELD_TASK_ID_PDS, {0,                     (void *)cia402_pds_task,        configMAX_PRIORITIES -4,        0x400,                  NULL,          "CIA402_PDS_TASK"}},
                {-1,                {0,                     (void *)NULL,                           0,                              0,                      NULL,          "FIELDBUS_TBL_END"}}
};


void cia402_pds_task()
{
  while(1)
  {
  EcatSevMachine();
  
  ph_rtos_sleepms(2);
  }
  
  ph_rtos_terminate_task(FIELD_TASK_ID_PDS,cia402_task_table);
}


int16_t ec_cia402_apl_init(pecat_instance_t p_ctrl)
{
  uint32_t u32_status = DRIVER_SUCCESS;
  u_ecat_ext_info ecat_ext={0};
   for(int16_t i=0;i<ECAT_AXIS_NUM;i++)
  {
    ecat_hsm_get_instance(i);
    
    Cia402PdsInit(i);
    
    shm_read_u16(i,SHM_F_SDO_FLASH,&ecat_ext.all);

    p_ctrl->ctl.comm_ctl.all_save_flash_flag=ecat_ext.bit.save_flash;
  }
  
  /** Activate Serial task */
    u32_status = (uint32_t) ph_rtos_create_task (FIELD_TASK_ID_PDS,cia402_task_table);
    if (DRIVER_SUCCESS != u32_status)
    {
        return -1;
    }
    
    
    return DRIVER_SUCCESS;
}

/* simple static pool */
ecat_pds_t *ecat_hsm_get_instance(uint16_t axis)
{
  
  uint16_t idx = axis;

  if(idx >= (uint16_t)CIA402_PDS_MAX_INSTANCES)
    idx = 0u;

  if(g_ecat_instance.cia402_hsm[axis].ecat_pds.s_inited== 0u)
  {
    Cia402PdsHsm_ctor(&g_ecat_instance.cia402_hsm[axis].ecat_pds);
    Cia402PdsHsm_init(&g_ecat_instance.cia402_hsm[axis].ecat_pds);
    g_ecat_instance.cia402_hsm[axis].ecat_pds.s_inited=1;
  }

  return &g_ecat_instance.cia402_hsm[axis].ecat_pds;
}



int16_t EcatSevMachine()
{
  for(int16_t i=0;i<ECAT_AXIS_NUM;i++)
  {
      ecat_cia402_main_loop_full(i);
  }
  
  return DRIVER_SUCCESS;
}

