#include "fieldbus_com.h"
#include "ethercat_user.h"
#include "ph_res.h"

void fieldbus_init(fieldbus_instance_t *p_instance)
{
  //ecat 部分
  p_instance->p_api = (fieldbus_api_t *)g_ecat_instance.p_api;
  p_instance->p_api->init(p_instance->ctl);
}
