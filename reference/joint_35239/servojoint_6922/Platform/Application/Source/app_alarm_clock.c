#include "app_alarm_clock.h"
#include "hal_timer.h"
#include "misc_assert.h"

MISC_DEFINE_THIS_MODULE("APP_ALARM")

#define min_val(a,b) ((a<b)?a:b)

static uint32_t _get_elapsed_time(app_alarm_clock_t *me);
static void     _set_timer(app_alarm_clock_t *me , uint32_t value);

//static app_alarm_ops_t _ops = 
//{
//	.get_elapsed_time = _get_elapsed_time,
//	.set_timer        = _set_timer,

//};


/** delete a alarm
 *
 * @param[in] m_alarm = pointer of alarm clock
 */
int16_t app_alarm_clock_init(app_alarm_clock_t *m_alarm)
{
	MISC_ASSERT(m_alarm != NULL);

	m_alarm->p_timer = hal_device_find(DEV_NAME_TIMER_ALARM);

	if(m_alarm->p_timer == NULL)
	{
		return SERVO_OK;
	}

	m_alarm->total_sleep_time = TIMEVAL_MAX;
	m_alarm->last_time_set    = 0;
	//m_alarm->ops              = &_ops;
	m_alarm->last_row   = -1;

	for (uint16_t i = 0; i < MAX_ALARM_ENTRY; i++) 
	{
		m_alarm->entry[i].state    = TIMER_FREE;
		m_alarm->entry[i].callback = NULL;
		m_alarm->entry[i].ptr      = NULL;
		m_alarm->entry[i].val      = 0;
		m_alarm->entry[i].inerval  = 0;
	}
	
	//start the timer
	hal_timer_start(m_alarm->p_timer);
	
	return SERVO_OK;
}



/** set a alarm clock
 *
 * @param[in] m_alarm = pointer of alarm clock
 * @param[in] m_ptr   = pointer of callback
 * @param[in] callback   = callback function
 * @param[in] value   = Timing time (tick)
 * @param[in] period   = Cycle time (tick)
 */
int16_t app_set_alarm(app_alarm_clock_t *m_alarm,void *m_ptr,app_alarm_clock_task_t callback,\
						uint32_t value,uint32_t period)
{
	int16_t row_number;
	app_alarm_entry_t *p_entry;

	/* in order to decide new timer setting we have to run over all timer rows */
	for (row_number = 0,p_entry = m_alarm->entry;\
		 (row_number <=m_alarm->last_row + 1) && (row_number < MAX_ALARM_ENTRY);\
		 row_number++,p_entry++) 
	{
		if(callback && p_entry->state == TIMER_FREE)
		{
			uint32_t real_time_value;
			uint32_t elapsed_time;

			if(row_number == (m_alarm->last_row + 1))
			{
				m_alarm->last_row++;
			}

			elapsed_time = _get_elapsed_time(m_alarm);//m_alarm->ops->get_elapsed_time(m_alarm);

			/* set next wakeup alarm if new entry is sooner than others, or if it is alone */
			real_time_value = value;
			real_time_value = min_val(real_time_value, TIMEVAL_MAX);

			if((m_alarm->total_sleep_time > elapsed_time) && \
				((m_alarm->total_sleep_time - elapsed_time) > real_time_value))
			{
				m_alarm->total_sleep_time = elapsed_time + real_time_value;
				//m_alarm->ops->set_timer(m_alarm,real_time_value);
				_set_timer(m_alarm, real_time_value);
			}

			p_entry->callback = callback;
			p_entry->ptr      = m_ptr;
			p_entry->val      = elapsed_time + value;
			p_entry->inerval  = period;
			p_entry->state    = TIMER_ARMED;

			return row_number;

		}
	
	}
	
	return SERVO_NG;
}



/** delete a alarm
 *
 * @param[in] m_alarm = pointer of alarm clock
 * @param[in] row   = which alarm
 */
int16_t app_del_alarm(app_alarm_clock_t *m_alarm,int16_t row)
{
	if(row > -1 && row < MAX_ALARM_ENTRY)
	{
		if(row == m_alarm->last_row)
		{
			m_alarm->last_row--;
		}

		m_alarm->entry[row].state = TIMER_FREE;

	}

	return SERVO_OK;

}



/** alarm dispatch
 *
 * @param[in] m_alarm = pointer of alarm clock
 */
int16_t app_alarm_dispatch(app_alarm_clock_t *m_alarm)
{
	if(!m_alarm)
		return SERVO_NG;


	int16_t i;
	//next wakeup time
	uint32_t next_wakeup = TIMEVAL_MAX;
	uint32_t overrun = _get_elapsed_time(m_alarm);//m_alarm->ops->get_elapsed_time(m_alarm);

	uint32_t real_total_sleep_time = m_alarm->total_sleep_time + overrun;

	app_alarm_entry_t *p_entry;
	
	//get next wakeup time
	for (i = 0 , p_entry = m_alarm->entry; i <= m_alarm->last_row; i++ , p_entry++) 
	{
		if(p_entry->state & TIMER_ARMED)/* if row is active */
		{
			if(p_entry->val <= real_total_sleep_time)/* to be trigged */
			{
				if (!p_entry->inerval) /* if simply outdated */
				{
					p_entry->state = TIMER_TRIG;/* ask for trig */
				}
				else /* or period have expired */
				{
					/* set val as interval, with 32 bit overrun correction, */
					/* modulo for 64 bit not available on all platforms     */
					p_entry->val = p_entry->inerval - (overrun % p_entry->inerval);
					p_entry->state = TIMER_TRIG_PERIOD;
					if(p_entry->val < next_wakeup)
					{
						next_wakeup = p_entry->val;
					}
				}
			}
			else
			{
				/* Each armed timer value in decremented. */
				p_entry->val -= real_total_sleep_time;
				/* Check if this new timer value is the soonest */
				if(p_entry->val < next_wakeup)
					next_wakeup = p_entry->val;
			}
		}	
	}
	
	/* Remember how much time we should sleep. */
	m_alarm->total_sleep_time = next_wakeup;
	
	/* Set timer to soonest occurence */
	//m_alarm->ops->set_timer(m_alarm,next_wakeup);
	_set_timer(m_alarm, next_wakeup);
	
	/* Then trig them or not. */
	for (i = 0 , p_entry = m_alarm->entry; i <= m_alarm->last_row; i++ , p_entry++) 
	{
		if(p_entry->state & TIMER_TRIG)
		{
			p_entry->state &= ~TIMER_TRIG;/* reset trig state (will be free if not periodic) */

			if(p_entry->callback)
				p_entry->callback(p_entry->ptr);/* trig ! */
		}
	}


	return SERVO_OK;
}




//private function

static uint32_t _get_elapsed_time(app_alarm_clock_t *me)
{
	uint32_t capture;
	hal_timer_get_cnt(me->p_timer, &capture);

	capture = (capture > me->last_time_set) ?\
			  (capture - me->last_time_set) :\
			  (capture + TIMEVAL_MAX - me->last_time_set);

	return capture;

}

static void _set_timer(app_alarm_clock_t *me , uint32_t value)
{

	//uint32_t capture;

	//hal_timer_get_cnt(me->p_timer, &capture);

	hal_timer_set_cnt(me->p_timer,value);

	return;

}

