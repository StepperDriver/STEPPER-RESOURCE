/*****************************************************************
File:        hal_pin.h
Summary:     pin peripheral abstraction layer
Autor:       zhang.dechong
Date:        2023
Amendment record:
*****************************************************************/
#ifndef __HAL_PIN_H
#define __HAL_PIN_H

#include "hal_device.h"

#ifdef __cplusplus
extern "C" {
#endif
  

/**
 * @brief GPIO level.
 */
#define HAL_GPIO_LOW_LEVEL               (0)                         /* Low level */
#define HAL_GPIO_HIGH_LEVEL              (1)                         /* High level */


/**
 * @brief GPIO mode.
 */
#define HAL_GPIO_MODE_NONE               (0)                         /* No mode */
#define HAL_GPIO_MODE_OUTPUT             (1)                         /* Output push-pull mode */
#define HAL_GPIO_MODE_OUTPUT_OD          (2)                         /* Output open-drain mode */
#define HAL_GPIO_MODE_INPUT              (3)                         /* Input mode */
#define HAL_GPIO_MODE_INPUT_DOWN         (4)                         /* Input pull-down mode */
#define HAL_GPIO_MODE_INPUT_UP           (5)                         /* Input pull-up mode */


/**
 * @brief GPIO mode-interrupt.
 */
#define HAL_GPIO_MODE_IRQ_RISING         (6)                         /* Interrupt rising edge */
#define HAL_GPIO_MODE_IRQ_FALLING        (7)                         /* Interrupt falling edge */
#define HAL_GPIO_MODE_IRQ_EDGE           (8)                         /* Interrupt edge */
#define HAL_GPIO_MODE_IRQ_LOW            (9)                         /* Interrupt low level */
#define HAL_GPIO_MODE_IRQ_HIGH           (10)                        /* Interrupt high level */


/**
 * @brief LED level.
 */
#define HAL_LED_ON_LEVEL				HAL_GPIO_LOW_LEVEL			 /* led on level */
#define HAL_LED_OFF_LEVEL				HAL_GPIO_HIGH_LEVEL			 /* led off level*/


#define HAL_STO_ENABLE_LEVEL            HAL_GPIO_LOW_LEVEL
#define HAL_STO_DISABLE_LEVEL           HAL_GPIO_HIGH_LEVEL

#define HAL_STO_VAILD_LEVEL             (0)
  
typedef enum di_mode
{
    HAL_DI_MODE_DI  = 0,    //digital io
	HAL_DI_MODE_STO = 1,    //sto
	HAL_DI_MODE_PD  = 2,    //Directional pulse

	HAL_DI_MODE_RSVD  = 0x8000,

}di_mode_t;


typedef struct hal_pin
{
    hal_device_t base;
    
    const struct hal_pin_ops *ops;
  
}hal_pin_t;
  
typedef struct hal_pin_ops
{

    int16_t(*read)(hal_pin_t * const me,bool*status);
	int16_t(*write)(hal_pin_t * const me,bool status);
    int16_t(*toggle)(hal_pin_t * const me);

    int16_t (*check_interrupt)(hal_pin_t * const me);
    int16_t (*clear_interrupt)(hal_pin_t * const me);

    int16_t (*di_config)(hal_pin_t * const me,di_mode_t m_mode);
}hal_pin_ops_t;


int16_t hal_pin_register(hal_pin_t * const me, const char *name,
                        const hal_pin_ops_t *ops, void *driver_data);

int16_t hal_pin_read(hal_device_t *m_device,bool *status);
int16_t hal_pin_write(hal_device_t *m_device,bool  status);
int16_t hal_pin_toggle(hal_device_t *m_device);

int16_t hal_pin_check_interrupt(hal_device_t *m_device);
int16_t hal_pin_clear_interrupt(hal_device_t *m_device);

int16_t hal_di_config(hal_device_t *m_device,di_mode_t m_mode);

#ifdef __cplusplus
}
#endif

#endif
