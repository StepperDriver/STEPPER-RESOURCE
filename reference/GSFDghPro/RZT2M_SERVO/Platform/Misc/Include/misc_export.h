/*****************************************************************
File:        misc_export.h
Summary:     Peripheral initializer function invisible call
Autor:       zhang.dechong
Date:        2023
Amendment record:
*****************************************************************/
#ifndef __EXPORT_H
#define __EXPORT_H

#include "misc_basic.h"
#include "misc_config.h"

#ifdef __cplusplus
extern "C" {
#endif

#if  (MISC_CFG_AUTO_INIT == 1)

typedef int16_t(*misc_init_func_t)(void);


#define MISC_INIT_EXPORT(_func,_level)\
        volatile misc_used const misc_init_func_t _auto_##_func \
        misc_section(".misc_auto_export."_level) = _func


/* public function ---------------------------------------------------------- */
				
/**
  * @brief  start flag.
  * @param  _func       The initialization function.
  * @retval None.
  */
#define MISC_INIT_START_EXPORT(_func)				MISC_INIT_EXPORT(_func, "0")
              
/**
  * @brief  board wroks
  * @param  _func       The initialization function.
  * @retval None.
  */
#define MISC_INIT_SYSTEM_EXPORT(_func)				MISC_INIT_EXPORT(_func, "1")
                      
              
/**
  * @brief  Initialization function driver.
  * @param  _func       The initialization function.
  * @retval None.
  */
#define MISC_INIT_DRIVER_EXPORT(_func)				MISC_INIT_EXPORT(_func, "2")

/**
  * @brief  Initialization function device layer.
  * @param  _func       The initialization function.
  * @retval None.
  */
#define MISC_INIT_DEVICE_EXPORT(_func)				MISC_INIT_EXPORT(_func, "3")

/**
  * @brief  Initialization function app layer.
  * @param  _func       The initialization function.
  * @retval None.
  */
#define MISC_INIT_APP_EXPORT(_func)					MISC_INIT_EXPORT(_func, "4")


/**
  * @brief  Initialization function in device layer.
  * @param  _func       The initialization function.
  * @retval None.
  */	
#define MISC_INIT_MODULE_EXPORT(_func)				MISC_INIT_EXPORT(_func, "5")

/**
  * @brief  end flag.
  * @param  _func       The initialization function.
  * @retval None.
  */
#define MISC_INIT_END_EXPORT(_func)					MISC_INIT_EXPORT(_func, "6")


#else


#define MISC_INIT_START_EXPORT(_func)
#define MISC_INIT_BOARD_EXPORT(_func)
#define MISC_INIT_DRIVER_EXPORT(_func)
#define MISC_INIT_DEVICE_EXPORT(_func)
#define MISC_INIT_MODULE_EXPORT(_func)
#define MISC_INIT_END_EXPORT(_func)


#endif


int16_t misc_auto_init(void);


#ifdef __cplusplus
}
#endif


#endif
