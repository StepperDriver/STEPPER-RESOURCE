#include "drv_pin.h"
#include "hal_pin.h"
#include "misc_export.h"
#include "misc_config.h"
#include "hpm_gpio_drv.h"

static int16_t _read(hal_pin_t * const me,bool*status);
static int16_t _write(hal_pin_t * const me,bool status);

static drv_pin_data_t pin_driver_data[] = 
{
	//led
	{HPM_GPIO0,IOC_PAD_PB10,HAL_GPIO_MODE_OUTPUT,GPIO_DO_GPIOB,10,1},

};

static hal_pin_ops_t _ops = 
{
	
	.read  = _read,
	.write = _write,

};

static hal_pin_t pin_dev[MISC_ARRAY_NUM(pin_driver_data)];

static const char* pin_dev_name[MISC_ARRAY_NUM(pin_driver_data)] = 
{
	//LED
	DEV_NAME_PIN_LED0,


};


int16_t drv_pin_init(void)
{
	uint32_t pad_ctl;
	for (uint16_t i = 0; i < MISC_ARRAY_NUM(pin_driver_data); i++) 
	{
		//set pin as gpio
		HPM_IOC->PAD[pin_driver_data[i].ioc_index].FUNC_CTL = IOC_PAD_FUNC_CTL_ALT_SELECT_SET(0);

		if(pin_driver_data[i].mode == HAL_GPIO_MODE_OUTPUT || pin_driver_data[i].mode == HAL_GPIO_MODE_OUTPUT_OD)
		{
			//set pin attributes
			if(pin_driver_data[i].mode == HAL_GPIO_MODE_OUTPUT_OD)
			{
				pad_ctl = IOC_PAD_PAD_CTL_OD_SET(1) | IOC_PAD_PAD_CTL_PE_SET(0);
			}
			else 
			{
				pad_ctl = IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(1);		
			}

			HPM_IOC->PAD[pin_driver_data[i].ioc_index].PAD_CTL = pad_ctl;

			//gpio set as output
			gpio_set_pin_output(pin_driver_data[i].base, pin_driver_data[i].gpio_index,pin_driver_data[i].pin);
			gpio_write_pin(pin_driver_data[i].base, pin_driver_data[i].gpio_index,pin_driver_data[i].pin,pin_driver_data[i].default_level);
		}
		else
		{
			//TODO:add interrupt mode set
			if(pin_driver_data[i].mode == HAL_GPIO_MODE_INPUT_DOWN)
			{
				pad_ctl = IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(0) | IOC_PAD_PAD_CTL_HYS_SET(0);
			}
			else if (pin_driver_data[i].mode == HAL_GPIO_MODE_INPUT_UP)
			{
				pad_ctl = IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(1) | IOC_PAD_PAD_CTL_HYS_SET(0);
			}
			else 
			{
				pad_ctl = IOC_PAD_PAD_CTL_PE_SET(0) | IOC_PAD_PAD_CTL_HYS_SET(0);
			}

			HPM_IOC->PAD[pin_driver_data[i].ioc_index].PAD_CTL = pad_ctl;

			gpio_set_pin_input(pin_driver_data[i].base, pin_driver_data[i].gpio_index,pin_driver_data[i].pin);

		}

		hal_pin_register(&pin_dev[i], pin_dev_name[i],&_ops, &pin_driver_data[i]);

	}

	return SERVO_OK;
}
MISC_INIT_DEVICE_EXPORT(drv_pin_init);




static int16_t _read(hal_pin_t * const me,bool*status)
{
	//get pin device driver date
	drv_pin_data_t *m_drv =(drv_pin_data_t *)me->base.driver_data;
	
	//get pin status
	if(m_drv->mode == HAL_GPIO_MODE_OUTPUT || m_drv->mode == HAL_GPIO_MODE_OUTPUT_OD)
	{
		*status = gpio_get_pin_output_status(m_drv->base, m_drv->gpio_index,m_drv->pin);

	}
	else
	{
		*status = (~gpio_read_pin(m_drv->base, m_drv->gpio_index,m_drv->pin)) & 0x01;
	}

	return SERVO_OK;

}


static int16_t _write(hal_pin_t * const me,bool status)
{
	//get pin device driver date
	drv_pin_data_t *m_drv =(drv_pin_data_t *)me->base.driver_data;

	if(m_drv->mode == HAL_GPIO_MODE_OUTPUT || m_drv->mode == HAL_GPIO_MODE_OUTPUT_OD)
	{
		gpio_write_pin(m_drv->base, m_drv->gpio_index,m_drv->pin,status);	

		return SERVO_OK;
	}

	return  SERVO_NG;
}