#include "drv_pin.h"
#include "hal_pin.h"
#include "misc_export.h"
#include "misc_config.h"
#include "hpm_gpio_drv.h"

static int16_t _read(hal_pin_t * const me,bool*status);
static int16_t _write(hal_pin_t * const me,bool status);
static int16_t _toggle(hal_pin_t * const me);
static int16_t _di_config(hal_pin_t * const me,di_mode_t m_mode);

static drv_pin_data_t pin_driver_data[] = 
{
	//led
    {HPM_GPIO0,IOC_PAD_PF20,HAL_GPIO_MODE_OUTPUT,GPIO_DO_GPIOF,20,1},
    {HPM_GPIO0,IOC_PAD_PB11,HAL_GPIO_MODE_OUTPUT,GPIO_DO_GPIOB,11,1},
	{HPM_GPIO0,IOC_PAD_PB28,HAL_GPIO_MODE_OUTPUT,GPIO_DO_GPIOB,28 ,1},

	//DO
	{HPM_GPIO0,IOC_PAD_PF14,HAL_GPIO_MODE_OUTPUT,GPIO_DO_GPIOF,14 ,0},
	{HPM_GPIO0,IOC_PAD_PD31,HAL_GPIO_MODE_OUTPUT,GPIO_DO_GPIOD,31 ,0},
	//{HPM_GPIO0,IOC_PAD_PF08,HAL_GPIO_MODE_OUTPUT,GPIO_DO_GPIOF,8 ,0},
	//{HPM_GPIO0,IOC_PAD_PF09,HAL_GPIO_MODE_OUTPUT,GPIO_DO_GPIOF,9 ,0},

	//DI
	{HPM_GPIO0,IOC_PAD_PD15,HAL_GPIO_MODE_INPUT_DOWN,GPIO_DO_GPIOD,15 ,0},
	{HPM_GPIO0,IOC_PAD_PD14,HAL_GPIO_MODE_INPUT_DOWN,GPIO_DO_GPIOD,14 ,0},

    //STO
	{HPM_GPIO0,IOC_PAD_PE03,HAL_GPIO_MODE_OUTPUT,GPIO_DO_GPIOE,3 ,0},
	//{HPM_GPIO0,IOC_PAD_PF20,HAL_GPIO_MODE_OUTPUT,GPIO_DO_GPIOF,20 ,0},
    
    //OC
	{HPM_GPIO0,IOC_PAD_PE01,HAL_GPIO_MODE_INPUT_DOWN,GPIO_DO_GPIOE,1 ,0},
};

static hal_pin_ops_t _ops = 
{
	
	.read  = _read,
	.write = _write,
    .toggle = _toggle,
    .di_config = _di_config,

};

static hal_pin_t pin_dev[MISC_ARRAY_NUM(pin_driver_data)];

static const char* pin_dev_name[MISC_ARRAY_NUM(pin_driver_data)] = 
{
	//LED
	DEV_NAME_PIN_LED0,
	DEV_NAME_PIN_LED1,
    DEV_NAME_PIN_LED2,


	//DO
	DEV_NAME_PIN_DO0,
	DEV_NAME_PIN_DO1,
    //DEV_NAME_PIN_DO2,
    //DEV_NAME_PIN_DO3,

	//DI
	DEV_NAME_PIN_DI0,
	DEV_NAME_PIN_DI1,
	//DEV_NAME_PIN_DI2,
	//DEV_NAME_PIN_DI3,

    DEV_NAME_PIN_STO,

    DEV_NAME_PIN_DI4

};


int16_t drv_pin_init(void)
{
	uint32_t pad_ctl;
	//FIXME: set pb8 as trgm p08
	HPM_IOC->PAD[IOC_PAD_PB08].FUNC_CTL = IOC_PB08_FUNC_CTL_TRGM_P_08;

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
		//FIXME:~ ~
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


static int16_t _toggle(hal_pin_t * const me)
{
	//get pin device driver date
	drv_pin_data_t *m_drv =(drv_pin_data_t *)me->base.driver_data;

	if(m_drv->mode == HAL_GPIO_MODE_OUTPUT || m_drv->mode == HAL_GPIO_MODE_OUTPUT_OD)
	{
        gpio_toggle_pin(m_drv->base, m_drv->gpio_index,m_drv->pin);
		return SERVO_OK;
	}

	return  SERVO_NG;
}



static int16_t _di_config(hal_pin_t * const me,di_mode_t m_mode)
{
    switch (m_mode) 
    {
        case HAL_DI_MODE_DI:
            //TODO:sto_enable set as 1 
        break;
        case HAL_DI_MODE_STO:
            //TODO:sto_enable set as 0
        break;  
        case HAL_DI_MODE_PD:
            //TODO:sto_enable set as 1 
        break;
        default:
        
        break;    
    }

    return SERVO_OK;
}

