#include "drv_timer.h"
#include "hal_timer.h"
#include "misc_config.h"

static drv_timer_data_t drv_data[] = 
{
	{
		.timer_base		= HPM_GPTMR0,
		.timer_irqn     = IRQn_GPTMR0,
		.irq_priority   = MISC_TIMER_IRQ_PRIORITY,
		.clock_name     = clock_gptmr0,
		.timer_channel	= 0,
		.period			= 1000,			//1ms

	},
	//{
	//	.timer_base		= HPM_GPTMR1,
	//	.timer_irqn     = IRQn_GPTMR1,
	//	.irq_priority   = MISC_ALARM_IRQ_PRIORITY,
	//	.clock_name     = clock_gptmr1,
	//	.timer_channel	= 0,
	//	.period			= 0xFFFFFFFF,			//max

	//},
};

static hal_timer_t timer_dev[MISC_ARRAY_NUM(drv_data)];

static char *dev_name[MISC_ARRAY_NUM(drv_data)] = 
{
	DEV_NAME_TIMER_1MS,
	//DEV_NAME_TIMER_ALARM,
};


static int16_t _start(hal_timer_t * const me);
static int16_t _stop(hal_timer_t * const me);
static int16_t _reset(hal_timer_t * const me);
static int16_t _set_period(hal_timer_t * const me,uint32_t m_us);
static int16_t _get_cnt(hal_timer_t * const me ,uint32_t *value);
static int16_t _set_cnt(hal_timer_t * const me ,uint32_t value);

static int16_t _check_status(hal_timer_t * const me);
static int16_t _clear_status(hal_timer_t * const me);

static hal_timer_ops_t _ops = 
{
	.start		= _start,
	.stop		= _stop,
	.reset		= _reset,
	.set_period = _set_period,
	.get_cnt    = _get_cnt,
	.set_cnt    = _set_cnt,

    .check_status = _check_status,
    .clear_status = _clear_status,

};






int16_t drv_timer_init(void)
{
    uint32_t gptmr_freq;
    gptmr_channel_config_t config;

	for(int16_t i = 0; i < (int16_t)MISC_ARRAY_NUM(drv_data);i++)
	{

	    gptmr_channel_get_default_config(drv_data[i].timer_base, &config);

	    gptmr_freq = clock_get_frequency(drv_data[i].clock_name);
	    config.reload = gptmr_freq / 1000000 * drv_data[i].period;

	    gptmr_channel_config(drv_data[i].timer_base, drv_data[i].timer_channel, &config, false);

	    gptmr_enable_irq(drv_data[i].timer_base, GPTMR_CH_RLD_IRQ_MASK(drv_data[i].timer_channel));
	    intc_m_enable_irq_with_priority(drv_data[i].timer_irqn, drv_data[i].irq_priority);

		//register
		hal_timer_register(&timer_dev[i],dev_name[i],&_ops,&drv_data[i]);
	
	}

	return SERVO_OK;

}


static int16_t _start(hal_timer_t * const me)
{
	drv_timer_data_t *m_drv = (drv_timer_data_t *)me->base.driver_data;

	gptmr_start_counter(m_drv->timer_base, m_drv->timer_channel);

	return SERVO_OK;
}

static int16_t _stop(hal_timer_t * const me)
{
	drv_timer_data_t *m_drv = (drv_timer_data_t *)me->base.driver_data;

	gptmr_stop_counter(m_drv->timer_base, m_drv->timer_channel);

	return SERVO_OK;

}

static int16_t _reset(hal_timer_t * const me)
{
	drv_timer_data_t *m_drv = (drv_timer_data_t *)me->base.driver_data;

	gptmr_channel_reset_count(m_drv->timer_base, m_drv->timer_channel);

	return SERVO_OK;

}


static int16_t _set_period(hal_timer_t * const me,uint32_t m_us)
{	
	uint32_t gptmr_freq;
	gptmr_channel_config_t config;
	drv_timer_data_t *m_drv = (drv_timer_data_t *)me->base.driver_data;

	//stop the timer
	_stop(me);

	m_drv->period = m_us;
	gptmr_channel_get_default_config(m_drv->timer_base, &config);

	gptmr_freq = clock_get_frequency(m_drv->clock_name);
	config.reload = gptmr_freq / 1000000 * m_drv->period;
	gptmr_channel_config(m_drv->timer_base, m_drv->timer_channel, &config, false);


	return SERVO_OK;
}

static int16_t _get_cnt(hal_timer_t * const me ,uint32_t *value)
{

	drv_timer_data_t *m_drv = (drv_timer_data_t *)me->base.driver_data;

	*value = m_drv->timer_base->CHANNEL[m_drv->timer_channel].CNT;

	return SERVO_OK;
}


static int16_t _set_cnt(hal_timer_t * const me ,uint32_t value)
{
    uint32_t capture = 0;
	drv_timer_data_t *m_drv = (drv_timer_data_t *)me->base.driver_data;

    capture = m_drv->timer_base->CHANNEL[m_drv->timer_channel].CNT;				
    gptmr_channel_config_update_reload(m_drv->timer_base,\
										m_drv->timer_channel,\
											(capture+ value));
	
	return SERVO_OK;
}


static int16_t _check_status(hal_timer_t * const me)
{

    drv_timer_data_t *m_drv = (drv_timer_data_t *)me->base.driver_data;

    if(gptmr_check_status(m_drv->timer_base, GPTMR_CH_RLD_STAT_MASK(m_drv->timer_channel)))
    {

        return SERVO_OK;
    }

    return SERVO_NG;
}


static int16_t _clear_status(hal_timer_t * const me)
{

    drv_timer_data_t *m_drv = (drv_timer_data_t *)me->base.driver_data;


    gptmr_clear_status(m_drv->timer_base, GPTMR_CH_RLD_STAT_MASK(m_drv->timer_channel));

    return  SERVO_OK;
}
