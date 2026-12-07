/**************************************************************************************************
File:        hal_device.h
Summary:     Peripheral abstraction layer base class definition
Autor:       zhang.dechong
Date:        2023/3/27
Amendment record:

    If we have too many peripherals, we can define a hash in "gt_define.h" file 
    so that we can use a hash table.
    It’s important to note that there are some issues with the “pal_hash.h” file.
    the list_node_t I define a static array with fixed length because i don't want to use 
    malloc(); in my code.Also I can define a list_node_t structure when registering a Peripheral.

	this project dont include hal_hash
        
**************************************************************************************************/
#ifndef __HAL_DEVICE_H
#define __HAL_DEVICE_H

#include "misc_basic.h"

#ifdef __cplusplus
extern "C" {
#endif 



/* public define ------------------------------------------------------------ */
enum hal_device_type
{
    HAL_DEVICE_NULL     =   0U,

    HAL_DEVICE_PIN      =   1U,
    HAL_DEVICE_PWM      =   2U,
    HAL_DEVICE_ADC      =   3U,
    HAL_DEVICE_DAC      =   4U,
    HAL_DEVICE_UART     =   5U,
    HAL_DEVICE_USB      =   6U,
    HAL_DEVICE_SPI      =   7U,
    HAL_DEVICE_I2C      =   8U,
    HAL_DEVICE_CAN      =   9U,
    HAL_DEVICE_TIMER	=   10U,
    HAL_DEVICE_RTC      =   11U,
    HAL_DEVICE_SYS      =   12U,
	HAL_DEVICE_ENC      =   13U,
	HAL_DEVICE_SF       =   14U,	//serial flash
	HAL_DEVICE_FRAM     =	15U,	//fram
	HAL_DEVICE_PREDRV   =   16U,    //pre-driver chip
	HAL_DEVICE_BRAKE    =   17U,
	HAL_DEVICE_CORECOM  =   18U,
	HAL_DEVICE_CTEMP    =   19U,
    HAL_DEVICE_PULOUT   =   20U,
    HAL_DEVICE_PULIN    =   21U,
    HAL_DEVICE_EEPROM   =   22U,

    HAL_DEVICE_NORMAL_MAX,
};

/* public typedef ----------------------------------------------------------- */
typedef struct hal_device_attr
{
    const char *name;           //the name of device
    uint8_t type;               //the type

} hal_device_attr_t;


typedef struct hal_device
{

    struct hal_device *next;

    hal_device_attr_t attr;

    void *driver_data;

}hal_device_t;



//for driver layer
int16_t hal_device_register(hal_device_t * const me , const hal_device_attr_t *attr,void *driver_data);


//for user layer
hal_device_t * hal_device_find(const char *name);





#ifdef __cplusplus
}
#endif // DEBUG

#endif // !__HAL_DEVICE_H