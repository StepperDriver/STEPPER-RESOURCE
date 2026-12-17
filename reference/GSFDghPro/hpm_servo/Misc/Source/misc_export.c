#include "misc_export.h"
//#include "misc_log.h"

#if (MISC_CFG_AUTO_INIT == 1)


static int16_t init_start(void)
{

  //MISC_LOG_DEBUG("auto init start function\r\n");
  return SERVO_OK;

}
MISC_INIT_START_EXPORT(init_start);


static int16_t init_end(void)
{

  //MISC_LOG_DEBUG("auto init end function\r\n");
  return SERVO_OK;

}
MISC_INIT_END_EXPORT(init_end);


/**
 * @brief This function is auto initialized.
 *
 * @return SERVO_OK on success, otherwise an error code.
 */
int16_t misc_auto_init(void)
{

  volatile const misc_init_func_t *fn = NULL;
  int16_t rtn = SERVO_OK;

  for(fn = &_auto_init_start;fn <= &_auto_init_end;fn++)
  {
    rtn = (*fn)();
  }
  
  return rtn;

}


#endif
