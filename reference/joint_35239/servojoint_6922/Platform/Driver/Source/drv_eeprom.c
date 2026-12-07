#include "drv_eeprom.h"
#include "hal_eeprom.h"
#include "misc_config.h"
#include "misc_basic.h"
#include "hpm_i2c_drv.h"



static drv_eeprom_data_t _i2c_drv_data[] = 
{
	{
        .slave_addr = EEPROM0_ADDR,
        .i2c_base   = HPM_I2C2,
        .i2c_clock  = 0,
        .i2c_clock_name = clock_i2c2,
	},
};

static int16_t _write(hal_eeprom_t *me,uint8_t*addr,uint8_t addr_byte,uint8_t*p_data,uint32_t length);
static int16_t _read(hal_eeprom_t *me,uint8_t*addr,uint8_t addr_byte,uint8_t*p_data,uint32_t length);
static uint64_t _get_time(hal_eeprom_t *const me);
static hal_eeprom_ops_t _ops = 
{
	.write = _write,
    .read  = _read,
        
	.get_time = _get_time,

};

static hal_eeprom_t _eeprom_dev[MISC_ARRAY_NUM(_i2c_drv_data)];
static hal_eeprom_desc_t _eeprom_desc[MISC_ARRAY_NUM(_i2c_drv_data)] = 
{
	{
        .addr       = EEPROM0_ADDR,
		.capacity   = 0x800,
		.page_bytes = 16,
		.page_delay = 50,	//20ms
	},
};

static const char* _eeprom_name[MISC_ARRAY_NUM(_i2c_drv_data)] =
{ 
	DEV_NAME_EEPROM,

};

#define FREQ_1MHz (1000000UL)
uint64_t i2c_ticks_per_ms;

int16_t drv_eeprom_init(void)
{
    i2c_config_t config;

	//init the pin
    HPM_IOC->PAD[IOC_PAD_PD03].FUNC_CTL = IOC_PD03_FUNC_CTL_I2C2_SDA | IOC_PAD_FUNC_CTL_LOOP_BACK_MASK;
    HPM_IOC->PAD[IOC_PAD_PD02].FUNC_CTL = IOC_PD02_FUNC_CTL_I2C2_SCL | IOC_PAD_FUNC_CTL_LOOP_BACK_MASK;
    HPM_IOC->PAD[IOC_PAD_PD03].PAD_CTL = IOC_PAD_PAD_CTL_OD_SET(1) | IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(1);
    HPM_IOC->PAD[IOC_PAD_PD02].PAD_CTL = IOC_PAD_PAD_CTL_OD_SET(1) | IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(1);
    HPM_IOC->PAD[IOC_PAD_PD03].PAD_CTL = IOC_PAD_PAD_CTL_OD_MASK;
    HPM_IOC->PAD[IOC_PAD_PD02].PAD_CTL = IOC_PAD_PAD_CTL_OD_MASK;

	//for get time
	i2c_ticks_per_ms = (uint64_t)1000*(hpm_core_clock + FREQ_1MHz - 1U) / FREQ_1MHz;

	//iic
	for (uint16_t i = 0; i < MISC_ARRAY_NUM(_i2c_drv_data); i++) 
	{
        
        //get clock
        clock_add_to_group(_i2c_drv_data[i].i2c_clock_name, 0);
        _i2c_drv_data[i].i2c_clock = clock_get_frequency(_i2c_drv_data[i].i2c_clock_name);

        //Iic bus clear
        i2c_get_line_scl_status(_i2c_drv_data[i].i2c_base);
        i2c_get_line_sda_status(_i2c_drv_data[i].i2c_base);
        i2c_gen_reset_signal(_i2c_drv_data[i].i2c_base, 9);

        //init master
        config.i2c_mode = i2c_mode_normal;
        config.is_10bit_addressing = false;
        i2c_init_master(_i2c_drv_data[i].i2c_base, _i2c_drv_data[i].i2c_clock, &config);

		hal_eeprom_register(&_eeprom_dev[i],_eeprom_name[i],&_eeprom_desc[i],&_ops,&_i2c_drv_data[i]);
		
	}

	return SERVO_OK;
}



static int16_t _write(hal_eeprom_t *me,uint8_t*addr,uint8_t addr_byte,uint8_t*p_data,uint32_t length)
{
    drv_eeprom_data_t *m_drv = (drv_eeprom_data_t*)me->base.driver_data;


    i2c_master_address_write(m_drv->i2c_base, m_drv->slave_addr,addr,addr_byte, p_data, length);

    return SERVO_OK;
}



static int16_t _read(hal_eeprom_t *me,uint8_t*addr,uint8_t addr_byte,uint8_t*p_data,uint32_t length)
{
    drv_eeprom_data_t *m_drv = (drv_eeprom_data_t*)me->base.driver_data;
    uint32_t addr_cov = 0;

    for(uint8_t i = 0;i < addr_byte;i++)
    {
        addr_cov |= (addr[i] << (i*8));
    }
    
    for(uint32_t i = 0; i < length;i++)
    {
        i2c_master_address_read(m_drv->i2c_base, m_drv->slave_addr,(uint8_t*)&addr_cov,addr_byte,p_data, 1);
        p_data++;
        addr_cov++;
    }


    return SERVO_OK;
}



static uint64_t _get_time(hal_eeprom_t *const me)
{
	(void)me;
	uint64_t time;

	time = hpm_csr_get_core_cycle()/i2c_ticks_per_ms;

	return time;
}