#include "wave_record_flash.h"
#include "VirFloatMath.h"
#include "TuningCmd.h"
#include "SevObjDictTbl.h"
#include "misc_config.h"
#include "hal_interface.h"
#include "app_virtual_memory.h"
#include "misc_crc_cal.h"
#include "BackGroundTask.h"
#include "spiFramOpt.h"

#include "hal_data.h"

wave_record_flash_t gRecFlash;

#define WAVE_RECORD_INFO_VADDR      (0x10000000)
#define WAVE_RECORD_WAVE_VADDR      (0x10100000)
#define WAVE_RECORD_VERIFY_BLOCK    (256)
__attribute__((section(".noncache_buffer"))) __attribute__((__used__)) uint16_t sSysprm_buf[(WAVE_RECORD_SYS_PARAM_MAX_NUM * 2)];
__attribute__((section(".noncache_buffer"))) __attribute__((__used__)) uint8_t sInfo_buf[RECORD_INFO_SIZE];


static void _fram_state_save(wave_record_flash_t *m_rec);

//idle state
#define IDLE_STATE_NAME "wave_record_idle"
static  misc_fsm_event_t idle_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
    wave_record_flash_t *m_rec = (wave_record_flash_t *)param;

	if(m_event == MISC_FSM_EVENT_ENTER)
	{

		return MISC_FSM_EVENT_NULL;
	}
    else if (m_event == SERVO_EVENT_1)//idle to scence
    {

        m_fsm->func.transfer(m_fsm,&m_rec->scence_state,param);

        return MISC_FSM_EVENT_NULL;
    }
	else if (m_event == MISC_FSM_EVENT_EXIT)
	{

		return MISC_FSM_EVENT_NULL;
	}
	else
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t idle_state_task(misc_fsm_state_t *m_state , void *param)
{
//    wave_record_flash_t *m_rec = (wave_record_flash_t *)param;

    //TODO:something
//    flash_region_head_t head_test;
//    app_virtual_memory_read(WAVE_RECORD_WAVE_VADDR,(uint8_t*)&head_test,sizeof(flash_region_head_t));
//    app_virtual_memory_read(WAVE_RECORD_WAVE_VADDR,(uint8_t*)&head_test,sizeof(flash_region_head_t));
//    app_virtual_memory_read(WAVE_RECORD_WAVE_VADDR,(uint8_t*)sSysprm_buf,40);
//    app_virtual_memory_read(WAVE_RECORD_WAVE_VADDR,(uint8_t*)sSysprm_buf,40);
//    app_virtual_memory_read(WAVE_RECORD_WAVE_VADDR + sizeof(flash_region_head_t) ,(uint8_t*)&sSysprm_buf,80);

//    if(gWaveRecord.flag.bit.FINISH == FALSE)
//    {
//        m_rec->write_flag = SERVO_FALSE;
//    }


	return SERVO_OK;
}

//scence state
#define SCENCE_STATE_NAME "wave_record_scence"
static  misc_fsm_event_t scence_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
    wave_record_flash_t *m_rec = (wave_record_flash_t *)param;

	if(m_event == MISC_FSM_EVENT_ENTER)
	{
        m_rec->scence_flag = SERVO_FALSE;
        //save frame
        m_rec->scence_cnt  = 0;

        //统一用 wave_fixed_sysparam_t 实例填固定头, 再按 uint16 字拷进 sysbuf(避免对 packed
        //uint64 字段非对齐直写)。拷贝字数按 Type 统一走 WAVE_SCENE_FIXED_WORDS():
        //Type=1 只拷前 7 字(sec..stop_num), Type>=2 拷整个结构体。
        {
            wave_fixed_sysparam_t head;
            uint16_t i;
            uint16_t copy_words;
            head.seconds    = (uint16_t)gWaveRecord.fin_seconds;
            head.minutes    = (uint16_t)gWaveRecord.fin_minutes;
            head.hours_lo   = (uint16_t)( gWaveRecord.fin_hours        & 0xFFFFu);
            head.hours_hi   = (uint16_t)((gWaveRecord.fin_hours >> 16) & 0xFFFFu);
            head.fingerprint = m_rec->Fingerprint;
            head.trig_num   = gWaveRecord.trig_num;
            head.stop_num   = gWaveRecord.stop_num;
            head.total_frames = gWaveRecord.frame_total;
            head.group_id   = (uint16_t)m_rec->group_count;
            head.sys_time    = gWaveRecord.fin_sys_time;
            head.reserved[0] = 0;  head.reserved[1] = 0;
            head.reserved[2] = 0;  head.reserved[3] = 0;
            copy_words = (uint16_t)WAVE_SCENE_FIXED_WORDS(m_rec->info_type);
            for (i = 0; i < copy_words; i++)
            {
                m_rec->sysbuf_pointer[m_rec->scence_cnt++] = ((uint16_t *)&head)[i];
            }
        }


		return MISC_FSM_EVENT_NULL;
	}
    else if (m_event == SERVO_EVENT_2)
    {

        m_fsm->func.transfer(m_fsm,&m_rec->verify_state,param);
        return MISC_FSM_EVENT_NULL;
    }
	else if (m_event == MISC_FSM_EVENT_EXIT)
	{

		return MISC_FSM_EVENT_NULL;
	}
	else
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t scence_state_task(misc_fsm_state_t *m_state , void *param)
{
    //get pointer
    wave_record_flash_t *m_rec = (wave_record_flash_t *)param;

    if(m_rec->scence_flag == SERVO_FALSE)
    {
        //set system param
        uint32_t  baseAddr = (uint32_t)(&gSevDrv);
        uint16_t  utmp  = 0;
        uint32_t  lutmp = 0;
        uint64_t  uutmp = 0;
        for(uint16_t i =0;i < m_rec->param.num;i++)
        {
            switch (m_rec->param.inf[i].bytes)
            {
                case	2:
                {
                    utmp = *((uint16_t *)((uint32_t)(baseAddr)+(uint32_t)(m_rec->param.inf[i].ofst)));

                    if((m_rec->param.add_info[i].addr == 0xFFFF) && (m_rec->param.inf[i].ofst == 0xFFFF))//dont exist
                    {
                        utmp = 0;
                    }
                    else if (m_rec->param.inf[i].ofst == 0xFFFF)//only in fram
                    {

                        SclFramInit_Read16(m_rec->param.add_info[i].axis,m_rec->param.add_info[i].addr,&utmp);
                    }
                    else
                    {
                        ;
                    }

                    m_rec->sysbuf_pointer[m_rec->scence_cnt++]    =   utmp;

                    break;
                }
                case	4:
                {
                    //low at start , high at end
                    lutmp = (*((uint32_t *)((uint32_t)(baseAddr)+(uint32_t)(m_rec->param.inf[i].ofst))));

                    if((m_rec->param.add_info[i].addr == 0xFFFF) && (m_rec->param.inf[i].ofst == 0xFFFF))
                    {
                        utmp = 0;
                    }
                    else if (m_rec->param.inf[i].ofst == 0xFFFF)
                    {

                        SclFramInit_Read32(m_rec->param.add_info[i].axis,m_rec->param.add_info[i].addr,&lutmp);
                    }
                    else
                    {
                        ;
                    }

                    m_rec->sysbuf_pointer[m_rec->scence_cnt++] = (lutmp & 0x0000ffff);
                    m_rec->sysbuf_pointer[m_rec->scence_cnt++] = ((lutmp >> 16) & 0x0000ffff);
                    break;
                }
                case	8:
                {
                    //low at start , high at end
                    uutmp = ((*((uint64_t *)((uint32_t)(baseAddr)+(uint32_t)(m_rec->param.inf[i].ofst)))));

                    if((m_rec->param.add_info[i].addr == 0xFFFF) && (m_rec->param.inf[i].ofst == 0xFFFF))
                    {
                        utmp = 0;
                    }
                    else if (m_rec->param.inf[i].ofst == 0xFFFF)
                    {

                        SclFramInit_Read64(m_rec->param.add_info[i].axis,m_rec->param.add_info[i].addr,&uutmp);
                    }
                    else
                    {
                        ;
                    }

                    m_rec->sysbuf_pointer[m_rec->scence_cnt++] = (uutmp & 0x0000ffff);
                    m_rec->sysbuf_pointer[m_rec->scence_cnt++] = ((uutmp >> 16) & 0x0000ffff);
                    m_rec->sysbuf_pointer[m_rec->scence_cnt++] = ((uutmp >> 32) & 0x0000ffff);
                    m_rec->sysbuf_pointer[m_rec->scence_cnt++] = ((uutmp >> 48) & 0x0000ffff);
                    break;
                }
                default:
                {
                    m_rec->sysbuf_pointer[m_rec->scence_cnt++] = *((uint16_t *)((uint32_t)(baseAddr)+(uint32_t)(m_rec->param.inf[i].ofst)));
                    break;
                }
            }
        }

        //set flag
        m_rec->scence_flag = SERVO_TRUE;

    }

	return SERVO_OK;
}

//verify state
#define VERIFY_STATE_NAME "wave_record_verify"
static  misc_fsm_event_t verify_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
    wave_record_flash_t *m_rec = (wave_record_flash_t *)param;

	if(m_event == MISC_FSM_EVENT_ENTER)
	{

        m_rec->verify_flag = SERVO_FALSE;
        m_rec->verify_sys  = SERVO_FALSE;
        m_rec->verify_wave = SERVO_FALSE;
        m_rec->verify_wave_cnt = 0;

        //init head
        m_rec->wave_head.len = m_rec->scence_cnt * 2 + gWaveRecord.prm.wave_buff_lth * 2;    //bytes
        m_rec->wave_head.data_check = 0xFFFF;
        m_rec->wave_head.head_check = 0xFFFF;

        m_rec->verify_wave_num = gWaveRecord.prm.wave_buff_lth * 2 / WAVE_RECORD_VERIFY_BLOCK;
        m_rec->verify_wave_rem = gWaveRecord.prm.wave_buff_lth * 2 % WAVE_RECORD_VERIFY_BLOCK;

		return MISC_FSM_EVENT_NULL;
	}
    else if (m_event == SERVO_EVENT_3)
    {

        m_fsm->func.transfer(m_fsm,&m_rec->erase_state,param);
        return MISC_FSM_EVENT_NULL;
    }
	else if (m_event == MISC_FSM_EVENT_EXIT)
	{
        m_rec->wave_head.data_check = m_rec->verify_crc;
        crc16_insert_code((uint8_t*)&m_rec->wave_head,(sizeof(flash_region_head_t)- sizeof(m_rec->wave_head.head_check)),STORAGE_TYPE_LITTLE_ENDIAN);

		return MISC_FSM_EVENT_NULL;
	}

	else
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t verify_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
    wave_record_flash_t *m_rec = (wave_record_flash_t *)param;

    if(m_rec->verify_flag == SERVO_FALSE)
    {

        if(m_rec->verify_sys == SERVO_FALSE)
        {
            m_rec->verify_crc = crc16_lookup_tbl((uint8_t*)m_rec->sysbuf_pointer,(m_rec->scence_cnt * 2));

            m_rec->verify_sys = SERVO_TRUE;
        }

        if((m_rec->verify_wave == SERVO_FALSE) && (m_rec->verify_sys == SERVO_TRUE))
        {
            //TODO:crc
            if(m_rec->verify_wave_cnt == m_rec->verify_wave_num &&\
              m_rec->verify_wave_rem == 0)
            {
                m_rec->verify_wave = SERVO_TRUE;
            }
            else
            {
                uint16_t data_len;
                uint8_t *data_buf;
                if(m_rec->verify_wave_cnt < m_rec->verify_wave_num)
                {
                    data_len = WAVE_RECORD_VERIFY_BLOCK;
                    m_rec->verify_wave_cnt++;
                    data_buf = (uint8_t*)(gWaveRecord.record_buf + (m_rec->verify_wave_cnt - 1) * WAVE_RECORD_VERIFY_BLOCK / 2);
                }
                else
                {
                    data_len = m_rec->verify_wave_rem;
                    m_rec->verify_wave_rem = 0;
                    data_buf = (uint8_t*)(gWaveRecord.record_buf + m_rec->verify_wave_cnt * WAVE_RECORD_VERIFY_BLOCK / 2);
                }


                m_rec->verify_crc = crc16_lookup_tbl_continue(m_rec->verify_crc,(uint8_t*)data_buf,data_len);

            }
        }

        if(m_rec->verify_wave == SERVO_TRUE &&\
            m_rec->verify_sys == SERVO_TRUE)
        {
            m_rec->verify_flag = SERVO_TRUE;
        }

    }

	return SERVO_OK;
}


//erase state
#define ERASE_STATE_NAME "wave_record_erase"
static  misc_fsm_event_t erase_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
    wave_record_flash_t *m_rec = (wave_record_flash_t *)param;

	if(m_event == MISC_FSM_EVENT_ENTER)
	{
        //prepare the erase paramters
        hal_sflash_get_erase_block(gdev_group.p_flash,&m_rec->erase_block);
        m_rec->erase_flag = SERVO_FALSE;
        m_rec->erase_cnt  = 0;                 //每组重入必须清零(否则第2组起 erase_cnt=erase_num -> 擦错块/不擦当前槽)
        m_rec->erase_num  = m_rec->wave_head.len / m_rec->erase_block + 1;
        app_virtual_get_actual_address(WAVE_RECORD_WAVE_VADDR,&m_rec->erase_addr,&m_rec->erase_len);
        if(m_rec->erase_len < m_rec->wave_head.len)
        {
            m_rec->erase_num  = m_rec->erase_len / m_rec->erase_block;
        }

        // 多组录制: 偏移到当前槽
        m_rec->erase_addr += (uint32_t)m_rec->write_index * m_rec->slot_size;

		return MISC_FSM_EVENT_NULL;
	}
    else if (m_event == SERVO_EVENT_4)
    {

        m_fsm->func.transfer(m_fsm,&m_rec->write_state,param);
        return MISC_FSM_EVENT_NULL;
    }
	else if (m_event == MISC_FSM_EVENT_EXIT)
	{

		return MISC_FSM_EVENT_NULL;
	}

	else
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t erase_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
    wave_record_flash_t *m_rec = (wave_record_flash_t *)param;

    if(m_rec->erase_flag != SERVO_TRUE)
    {
        uint32_t erase_addr = m_rec->erase_addr + m_rec->erase_cnt * m_rec->erase_block;
        if(hal_sflash_erase_sector_nonblock(gdev_group.p_flash,erase_addr) == SERVO_OK)
        {
            m_rec->erase_cnt++;
        }

        if(m_rec->erase_cnt >= m_rec->erase_num)
        {
            //wait erase finish
            hal_sflash_wait_busy(gdev_group.p_flash);
            m_rec->erase_flag = SERVO_TRUE;
        }

    }

	return SERVO_OK;
}

//write state
#define WRITE_STATE_NAME "wave_record_write"
static  misc_fsm_event_t write_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
    wave_record_flash_t *m_rec = (wave_record_flash_t *)param;

	if(m_event == MISC_FSM_EVENT_ENTER)
	{

        m_rec->write_flag = SERVO_FALSE;
        m_rec->write_head_flag = SERVO_FALSE;
        m_rec->write_info_flag = SERVO_FALSE;
        m_rec->write_wave_flag = SERVO_FALSE;
        m_rec->write_cnt = 0;                  //每组重入必须清零(否则第2组起 write_cnt=write_num -> 波形一个字节都不写)

        m_rec->write_addr = WAVE_RECORD_WAVE_VADDR + (uint32_t)m_rec->write_index * m_rec->slot_size;

        m_rec->write_num = gWaveRecord.prm.wave_buff_lth * 2 / WAVE_RECORD_VERIFY_BLOCK;
        m_rec->write_rem = gWaveRecord.prm.wave_buff_lth * 2 % WAVE_RECORD_VERIFY_BLOCK;

		return MISC_FSM_EVENT_NULL;
	}
    else if (m_event == SERVO_EVENT_5)
    {

        m_fsm->func.transfer(m_fsm,&m_rec->idle_state,param);
        return MISC_FSM_EVENT_NULL;
    }
	else if (m_event == MISC_FSM_EVENT_EXIT)
	{
        // === 多组录制: 更新写入索引 ===
        m_rec->write_index++;
        m_rec->group_count++;

        if (m_rec->write_index >= m_rec->max_groups)
        {
            if (m_rec->overwrite_en)
            {
                m_rec->write_index = 0;
            }
            else
            {
                m_rec->write_index = m_rec->max_groups - 1;
                m_rec->write_stopped = 1;
            }
        }

        // 写入次数上限(Flash 磨损保护): 累计 group_count 到限(0=不限)即冻结, 与写满同一通道;
        // 须在 _fram_state_save 之前置位, 冻结态随 FRAM 持久(跨重启仍停), Restart/换配置清零重计。
        if ((m_rec->write_limit != 0U) && (m_rec->group_count >= m_rec->write_limit))
        {
            m_rec->write_stopped = 1;
        }

        // 写回FRAM
        _fram_state_save(m_rec);

        // 连续模式(auto_rearm=1): re-arm 采下一组并放行(write_flag=FALSE, FINISH 已被 re-arm 清零);
        // 单发模式(=0): 不 re-arm, 闭门(write_flag=TRUE)——否则 FINISH 仍为 TRUE 而 write_flag=FALSE,
        //   idle->scence 会立即把同一份捕获再写进下一槽, 直到写满。单发靠外部 arm() 重新开门并 re-arm。
        m_rec->data_ready = 1;                  // 一组落盘完成, 供上位机/单发轮询感知"有新数据"
        if (m_rec->auto_rearm)
        {
            KpiRearmWaveRecord(&gWaveRecord);
            m_rec->write_flag = SERVO_FALSE;    //连续: 开门, 等下一次 FINISH
        }
        else
        {
            m_rec->write_flag = SERVO_TRUE;     //单发: 闭门, 等 arm()
        }

		return MISC_FSM_EVENT_NULL;
	}

	else
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t write_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
    int16_t rtn = SERVO_OK;
    wave_record_flash_t *m_rec = (wave_record_flash_t *)param;

    if(m_rec->write_flag == SERVO_FALSE)
    {
        if(m_rec->write_head_flag == SERVO_FALSE)
        {
            rtn = app_virtual_memory_write(m_rec->write_addr,(uint8_t*)&m_rec->wave_head,sizeof(flash_region_head_t));

            if(rtn == SERVO_OK)
            {
                m_rec->write_addr += sizeof(flash_region_head_t);
                m_rec->write_head_flag = SERVO_TRUE;
            }
            return SERVO_OK;
        }

        if((m_rec->write_info_flag == SERVO_FALSE) && (m_rec->write_head_flag == SERVO_TRUE))
        {
            app_virtual_memory_write(m_rec->write_addr,(uint8_t*)m_rec->sysbuf_pointer,(m_rec->scence_cnt * 2));

            m_rec->write_addr += (m_rec->scence_cnt * 2);
            m_rec->write_info_flag = SERVO_TRUE;

            return SERVO_OK;
        }

        if((m_rec->write_wave_flag == SERVO_FALSE) && (m_rec->write_info_flag == SERVO_TRUE))
        {

            if(m_rec->write_cnt == m_rec->write_num &&\
              m_rec->write_rem == 0)
            {
                m_rec->write_wave_flag = SERVO_TRUE;
            }
            else
            {

                uint16_t data_len;
                uint8_t *data_buf;
                if(m_rec->write_cnt < m_rec->write_num)
                {
                    data_len = WAVE_RECORD_VERIFY_BLOCK;
                    m_rec->write_cnt++;
                    data_buf = (uint8_t*)(gWaveRecord.record_buf + (m_rec->write_cnt - 1) * WAVE_RECORD_VERIFY_BLOCK / 2);
                }
                else
                {
                    data_len = m_rec->write_rem;
                    m_rec->write_rem = 0;
                    data_buf = (uint8_t*)(gWaveRecord.record_buf + m_rec->write_cnt * WAVE_RECORD_VERIFY_BLOCK / 2);
                }

                app_virtual_memory_write(m_rec->write_addr,(uint8_t*)data_buf,data_len);
                m_rec->write_addr += data_len;
            }
        }

        if(m_rec->write_info_flag == SERVO_TRUE &&\
            m_rec->write_wave_flag == SERVO_TRUE)
        {
            m_rec->write_flag = SERVO_TRUE;
        }
    }


	return SERVO_OK;
}


/**
 * @brief 写回FRAM多组录制状态(双副本: 按 group_count 奇偶交替写, 断电半写靠另一副本恢复)
 *        每副本 layout(14字节): [0]magic [2]version [4]write_index [6]fingerprint
 *                              [8]group_count [10]write_stopped [12]crc16(覆盖0~11)
 *        副本A@offset0, 副本B@offset14。group_count 天然递增(每次保存+1)=序号, 大者为新。
 *        连续两次保存必落不同副本 -> 一次断电最多坏一份, 另一份完整。CRC 最后写=提交点。
 */
static void _fram_state_save(wave_record_flash_t *m_rec)
{
    uint16_t buf[6];
    uint16_t crc;
    uint32_t base;

    buf[0] = WAVE_RECORD_FRAM_MAGIC;
    buf[1] = WAVE_RECORD_FRAM_VERSION;
    buf[2] = m_rec->write_index;
    buf[3] = m_rec->fram_last_fingerprint;
    buf[4] = (uint16_t)m_rec->group_count;
    buf[5] = (uint16_t)m_rec->write_stopped;

    // 按 group_count 奇偶交替写入副本A(偶)/副本B(奇)
    base = WAVE_RECORD_FRAM_STATE_ADDR + (uint32_t)(m_rec->group_count & 1U) * WAVE_RECORD_FRAM_COPY_SIZE;

    SclFramOpt_Write16(base + 0,  &buf[0]);
    SclFramOpt_Write16(base + 2,  &buf[1]);
    SclFramOpt_Write16(base + 4,  &buf[2]);
    SclFramOpt_Write16(base + 6,  &buf[3]);
    SclFramOpt_Write16(base + 8,  &buf[4]);
    SclFramOpt_Write16(base + 10, &buf[5]);

    // 整块 CRC 最后写 = 提交点
    crc = crc16_lookup_tbl((uint8_t*)buf, 12);
    SclFramOpt_Write16(base + 12, &crc);
}

/**
 * @brief 从FRAM恢复多组录制状态(双副本: 取合法且 group_count 更大者)
 *        两副本均不可用(空/旧版/双断电)或配置变更(指纹不符) -> 归零。
 *        已知折衷: "写到一半断电"时存活副本比真实滞后一次保存, write_index 可能指向刚写完
 *        的那槽 -> 下次触发会覆盖它。换来 O(1) 恢复(不扫 Flash)。
 */
static void _fram_state_restore(wave_record_flash_t *m_rec)
{
    uint16_t a[6], b[6];
    uint16_t crc_a, crc_b, calc_a, calc_b;
    uint16_t *p = NULL;
    uint8_t  a_ok, b_ok;

    // 副本A @ offset 0
    SclFramOpt_Read16(WAVE_RECORD_FRAM_STATE_ADDR + 0,  &a[0]);
    SclFramOpt_Read16(WAVE_RECORD_FRAM_STATE_ADDR + 2,  &a[1]);
    SclFramOpt_Read16(WAVE_RECORD_FRAM_STATE_ADDR + 4,  &a[2]);
    SclFramOpt_Read16(WAVE_RECORD_FRAM_STATE_ADDR + 6,  &a[3]);
    SclFramOpt_Read16(WAVE_RECORD_FRAM_STATE_ADDR + 8,  &a[4]);
    SclFramOpt_Read16(WAVE_RECORD_FRAM_STATE_ADDR + 10, &a[5]);
    SclFramOpt_Read16(WAVE_RECORD_FRAM_STATE_ADDR + 12, &crc_a);

    // 副本B @ offset 14
    SclFramOpt_Read16(WAVE_RECORD_FRAM_STATE_ADDR + WAVE_RECORD_FRAM_COPY_SIZE + 0,  &b[0]);
    SclFramOpt_Read16(WAVE_RECORD_FRAM_STATE_ADDR + WAVE_RECORD_FRAM_COPY_SIZE + 2,  &b[1]);
    SclFramOpt_Read16(WAVE_RECORD_FRAM_STATE_ADDR + WAVE_RECORD_FRAM_COPY_SIZE + 4,  &b[2]);
    SclFramOpt_Read16(WAVE_RECORD_FRAM_STATE_ADDR + WAVE_RECORD_FRAM_COPY_SIZE + 6,  &b[3]);
    SclFramOpt_Read16(WAVE_RECORD_FRAM_STATE_ADDR + WAVE_RECORD_FRAM_COPY_SIZE + 8,  &b[4]);
    SclFramOpt_Read16(WAVE_RECORD_FRAM_STATE_ADDR + WAVE_RECORD_FRAM_COPY_SIZE + 10, &b[5]);
    SclFramOpt_Read16(WAVE_RECORD_FRAM_STATE_ADDR + WAVE_RECORD_FRAM_COPY_SIZE + 12, &crc_b);

    calc_a = crc16_lookup_tbl((uint8_t*)a, 12);
    calc_b = crc16_lookup_tbl((uint8_t*)b, 12);

    a_ok = (uint8_t)((a[0] == WAVE_RECORD_FRAM_MAGIC) && (a[1] == WAVE_RECORD_FRAM_VERSION) &&
                     (a[3] == m_rec->Fingerprint) && (crc_a == calc_a));
    b_ok = (uint8_t)((b[0] == WAVE_RECORD_FRAM_MAGIC) && (b[1] == WAVE_RECORD_FRAM_VERSION) &&
                     (b[3] == m_rec->Fingerprint) && (crc_b == calc_b));

    if (a_ok && b_ok)
    {
        p = (a[4] >= b[4]) ? &a[0] : &b[0];         // 都合法, 取 group_count 大者(连续保存差1, 无回绕歧义)
    }
    else if (a_ok)
    {
        p = &a[0];
    }
    else if (b_ok)
    {
        p = &b[0];
    }

    if (p != NULL)
    {
        m_rec->write_index   = p[2];
        m_rec->group_count   = p[4];
        m_rec->write_stopped = (uint8_t)p[5];

        // 游标越界保护: 只夹回合法范围, 不动 group_count/write_stopped
        if (m_rec->write_index >= m_rec->max_groups)
        {
            m_rec->write_index = (m_rec->max_groups > 0) ? (m_rec->max_groups - 1) : 0;
        }
    }
    else
    {
        // 两副本均不可用(空/旧版/双断电/配置变更) -> 归零
        m_rec->write_index   = 0;
        m_rec->group_count   = 0;
        m_rec->write_stopped = 0;
    }

    m_rec->fram_last_fingerprint = m_rec->Fingerprint;
    _fram_state_save(m_rec);
}

static int16_t _wave_info_init(wave_record_flash_t *m_rec)
{
    int16_t i = 0,j = 0;
    int16_t rtn = SERVO_OK;
    uint16_t 	m_obwd,axis,ultmp;
    uint32_t head_offset = 0,wave_offset = 0;
    int16_t   visit_region,inx_tmp;
    uint32_t  sev_chd_ofst, sev_task_ofst, sev_obj_ofst,adr_ofst,fram_addr;
    uint32_t  delta_chd_ofst, delta_task_ofst, delta_obj_ofst;
    uint32_t bytes_sum = 0;
    uint32_t frame_num = 0;

    //WaveRecordInfoHead_t InfoHead;
    WaveRecordInfo_t    *p_info;
    wave_flash_info_t   *p_wave_info;
    uint8_t *data_buff = sInfo_buf;       // 缓冲不入栈


    //init systerm param
    m_rec->param.num = 0;
    m_rec->param.sum = 0;
    for (i = 0; i < WAVE_RECORD_SYS_PARAM_MAX_NUM; i++)
    {
        m_rec->param.inf[i].base             =   0;
        m_rec->param.inf[i].bytes            =   0;
        m_rec->param.inf[i].ofst             =   0;
    }

    //init waverecord struct variables and param
    KpiInitWaveRecordModule(&gWaveRecord);

    //get the head of config param
    flash_region_head_t v_head;
    rtn = app_virtual_memory_get_head(WAVE_RECORD_INFO_VADDR,&v_head);

    if(rtn != SERVO_OK)
    {
        goto _exit;
    }

    if(v_head.len > RECORD_INFO_SIZE)
    {
        rtn = SERVO_NG;
        goto _exit;
    }

    app_virtual_memory_read((WAVE_RECORD_INFO_VADDR + sizeof(flash_region_head_t)),data_buff,v_head.len);
    if(v_head.data_check != crc16_lookup_tbl(data_buff,v_head.len))
    {
        rtn = SERVO_NG;
        goto _exit;
    }

    //set pointer of config
    p_info = (WaveRecordInfo_t    *)data_buff;

    //store head fingerprint
    m_rec->Fingerprint = p_info->Head.Fingerprint;

    //Type 严格判别(合法范围与上报 MaxType 同源, 统一由 WAVE_RECORD_MAX_INFO_TYPE 定义):
    //1=7字scene(无 total_frames/group_id), 2=20字scene(含 total_frames/group_id/sys_time), 无 Type0, 其它=不支持
    if ((p_info->Head.Type < 1U) || (p_info->Head.Type > WAVE_RECORD_MAX_INFO_TYPE))
    {
        rtn = SERVO_NG;
        goto _exit;
    }
    m_rec->info_type = (uint8_t)p_info->Head.Type;

    m_rec->param.num = (p_info->SysP.bit.NUM > WAVE_RECORD_SYS_PARAM_MAX_NUM) ?(WAVE_RECORD_SYS_PARAM_MAX_NUM) :p_info->SysP.bit.NUM;

    //get object pointer shift
    sev_chd_ofst            =   (((uint32_t)(&(gSevDrv.sev_chd[1]))) & 0xffffffff) - ((uint32_t)(&gSevDrv) & 0xffffffff);
    sev_task_ofst           =   (((uint32_t)(&(gSevDrv.sev_task[1]))) & 0xffffffff) - ((uint32_t)(&gSevDrv) & 0xffffffff);
    sev_obj_ofst            =   (((uint32_t)(&(gSevDrv.sev_obj[1]))) & 0xffffffff) - ((uint32_t)(&gSevDrv) & 0xffffffff);

    delta_chd_ofst          =   sev_chd_ofst;
    delta_task_ofst         =   (((uint32_t)(&(gSevDrv.sev_task[1]))) & 0xffffffff) - ((uint32_t)(&gSevDrv.sev_task[0]) & 0xffffffff);
    delta_obj_ofst          =   (((uint32_t)(&(gSevDrv.sev_obj[1]))) & 0xffffffff) - ((uint32_t)(&gSevDrv.sev_obj[0]) & 0xffffffff);

    m_rec->param.sum = 0;

    //get systerm paramters
    head_offset = sizeof(WaveRecordInfo_t);
    wave_offset = sizeof(wave_flash_info_t);
    for(i = 0;i < m_rec->param.num;i++)
    {
        j = head_offset + i * wave_offset;
        p_wave_info = (wave_flash_info_t   *)&data_buff[j];
        m_obwd	    = p_wave_info->ofst;
        axis        = p_wave_info->axis;

        if ((m_obwd < SEV_OBJ_WORD_OFST_LLIM) || (m_obwd > SEV_OBJ_WORD_OFST_ULIM ) || (axis >= SERVO_AXIS_NUM))
        {
            rtn = SERVO_NG;
            goto _exit;
        }

    	visit_region                    =   (m_obwd  -   SEV_OBJ_WORD_OFST_LLIM) >> 11;
//---------------------------------------------------------------------------------------------------------
// ram variable visit
        if (visit_region == 0)
        {
            inx_tmp                 =   m_obwd  -   SEV_PRM_BEGIN_OBWD_OFST;
            inx_tmp                 =   IQSatLimit(inx_tmp, (SEV_PMT_OBJ_DICT_MAX-1), 0);

            adr_ofst                =   gSevPmtRamAdrMapTbl[inx_tmp];
            fram_addr               =   gSevPmtFlashAdrMapTbl[inx_tmp];
        }
        else if (visit_region == 1)
        {
            inx_tmp                 =   m_obwd  -   SYS_PRM_BEGIN_OBWD_OFST;
            inx_tmp                 =   IQSatLimit(inx_tmp, (SYS_PMT_OBJ_DICT_MAX-1), 0);

            adr_ofst                =   gSysPmtRamAdrMapTbl[inx_tmp];
            fram_addr               =   gSysPmtFlashAdrMapTbl[inx_tmp];
        }
        else if (visit_region == 2)
        {
            inx_tmp                 =   m_obwd  -   SEV_VAR_BEGIN_OBWD_OFST;
            inx_tmp                 =   IQSatLimit(inx_tmp, (SEV_VAR_OBJ_DICT_MAX-1), 0);

            adr_ofst                =   gSevVarRamAdrMapTbl[inx_tmp];
            fram_addr               =   0xFFFF;
        }
        else
        {
            adr_ofst                =   0xFFFF;
            fram_addr               =   0xFFFF;
        }

//---------------------------------------------------------------------------------------------------------
        if (axis > 0)
        {
            if (adr_ofst < sev_chd_ofst)
            {
                adr_ofst            =   adr_ofst + axis * delta_chd_ofst;
            }
            else if (adr_ofst < sev_task_ofst)
            {
                adr_ofst            =   adr_ofst + axis * delta_task_ofst;
            }
            else if(adr_ofst < delta_obj_ofst)
            {
                adr_ofst            =   adr_ofst + axis * delta_obj_ofst;
            }
            else
            {
                ;
            }
        }

        p_wave_info->ofst		         =	adr_ofst;

        //additional information
        m_rec->param.add_info[i].axis    =   axis;
        m_rec->param.add_info[i].addr    =   fram_addr;

        //axis information
        m_rec->param.inf[i].base  = p_wave_info->base;
        m_rec->param.inf[i].ofst  = p_wave_info->ofst;
        m_rec->param.inf[i].bytes = p_wave_info->bytes;

        m_rec->param.sum += m_rec->param.inf[i].bytes;
    }

    if ((WAVE_SCENE_FIXED_WORDS(m_rec->info_type) + (m_rec->param.sum / 2U)) >
        (sizeof(sSysprm_buf) / sizeof(sSysprm_buf[0])))
    {
        rtn = SERVO_NG;
        goto _exit;
    }


    //set wave record config
    //memcpy(&gWaveRecord.prm,&p_info->RecP,sizeof(wave_record_head_t));
    gWaveRecord.prm.cfg.all       = p_info->RecP.cfg.all;

    if (gWaveRecord.prm.cfg.bit.NUM > MAX_WAVE_RECORD_NUM)
    {
        rtn = SERVO_NG;
        goto _exit;
    }
    gWaveRecord.prm.and_or_data   = p_info->RecP.and_or_data;
    gWaveRecord.prm.delay_num     = p_info->RecP.delay_num;
    gWaveRecord.prm.frame_max_num = p_info->RecP.frame_max_num;
    gWaveRecord.prm.frame_size    = p_info->RecP.frame_size;
    gWaveRecord.prm.opera_cond    = p_info->RecP.opera_cond;
    gWaveRecord.prm.opera_data    = p_info->RecP.opera_data;
    gWaveRecord.prm.samp_div_num  = p_info->RecP.samp_div_num;
    gWaveRecord.prm.wave_buff_lth = p_info->RecP.wave_buff_lth;
    gWaveRecord.prm.wave_sel      = p_info->RecP.wave_sel;
    if (gWaveRecord.prm.wave_buff_lth > WAVE_RECORD_BUF_MAX_SIZE)         //FRAM恢复值钳位到RAM物理上限
    {
        gWaveRecord.prm.wave_buff_lth = WAVE_RECORD_BUF_MAX_SIZE;
    }


    for(i = 0;i < gWaveRecord.prm.cfg.bit.NUM;i++)
    {
        j = head_offset + (i + p_info->SysP.bit.NUM) * wave_offset;
        p_wave_info = (wave_flash_info_t   *)&data_buff[j];
        m_obwd	    = p_wave_info->ofst;
        axis        = p_wave_info->axis;

        if ((m_obwd < SEV_OBJ_WORD_OFST_LLIM) || (m_obwd > SEV_OBJ_WORD_OFST_ULIM ) || (axis >= SERVO_AXIS_NUM))
        {
            rtn = SERVO_NG;
            goto _exit;
        }

    	visit_region                    =   (m_obwd  -   SEV_OBJ_WORD_OFST_LLIM) >> 11;
//---------------------------------------------------------------------------------------------------------
// ram variable visit
        if (visit_region == 0)
        {
            inx_tmp                 =   m_obwd  -   SEV_PRM_BEGIN_OBWD_OFST;
            inx_tmp                 =   IQSatLimit(inx_tmp, (SEV_PMT_OBJ_DICT_MAX-1), 0);

            adr_ofst                =   gSevPmtRamAdrMapTbl[inx_tmp];
        }
        else if (visit_region == 1)
        {
            inx_tmp                 =   m_obwd  -   SYS_PRM_BEGIN_OBWD_OFST;
            inx_tmp                 =   IQSatLimit(inx_tmp, (SYS_PMT_OBJ_DICT_MAX-1), 0);

            adr_ofst                =   gSysPmtRamAdrMapTbl[inx_tmp];
        }
        else if (visit_region == 2)
        {
            inx_tmp                 =   m_obwd  -   SEV_VAR_BEGIN_OBWD_OFST;
            inx_tmp                 =   IQSatLimit(inx_tmp, (SEV_VAR_OBJ_DICT_MAX-1), 0);

            adr_ofst                =   gSevVarRamAdrMapTbl[inx_tmp];
        }
        else
        {
            adr_ofst                =   0;
        }

//---------------------------------------------------------------------------------------------------------
        if (axis > 0)
        {
            if (adr_ofst < sev_chd_ofst)
            {
                adr_ofst            =   adr_ofst + axis * delta_chd_ofst;
            }
            else if (adr_ofst < sev_task_ofst)
            {
                adr_ofst            =   adr_ofst + axis * delta_task_ofst;
            }
            else
            {
                adr_ofst            =   adr_ofst + axis * delta_obj_ofst;
            }
        }

        p_wave_info->ofst		=	adr_ofst;

        gWaveRecord.prm.inf[i].base = p_wave_info->base;
        gWaveRecord.prm.inf[i].ofst = p_wave_info->ofst;
        gWaveRecord.prm.inf[i].bytes = p_wave_info->bytes;

        //length of frame
        bytes_sum += gWaveRecord.prm.inf[i].bytes;
    }

    //two bytes --> bytes
    bytes_sum = bytes_sum >> 1;

    if (bytes_sum == 0U)
    {
        rtn = SERVO_NG;                                     // 无有效通道, 防止后续除零
        goto _exit;
    }

    //frame size (words per frame)
    gWaveRecord.prm.frame_size = bytes_sum;

    //每组捕获帧数: 优先用配置下发的 frame_max_num, 但不超过缓冲容量
    //(解开原先"强制填满 100K-word 缓冲"的写死——让每组变小, 多组录制才真正可行)
    frame_num = WAVE_RECORD_BUF_MAX_SIZE / bytes_sum;          //缓冲能容纳的最大帧数
    frame_num = (frame_num > 65535) ? 65535 : frame_num;
    if ((gWaveRecord.prm.frame_max_num != 0) && (gWaveRecord.prm.frame_max_num < frame_num))
    {
        frame_num = gWaveRecord.prm.frame_max_num;            //配置值(更小的捕获)
    }
    gWaveRecord.prm.frame_max_num = frame_num;

    //bytes num (words)
    gWaveRecord.prm.wave_buff_lth = frame_num * bytes_sum;

    // === 多组录制: 从保留字段解析槽配置 ===
    {
        m_rec->max_groups  = (uint16_t)p_info->Head.SlotCtrl.bit.max_groups;
        m_rec->overwrite_en = (uint8_t)p_info->Head.SlotCtrl.bit.overwrite_en;
        m_rec->auto_rearm  = (uint8_t)p_info->Head.SlotCtrl.bit.auto_rearm;
        m_rec->write_limit = p_info->Head.WriteLimit;    // 0=不限(老配置保留字=0)
        m_rec->slot_size = (uint32_t)(p_info->Head.SlotSizeL) | ((uint32_t)(p_info->Head.SlotSizeH) << 16);

        // 默认值: 未配置槽字段(老 Type1 配置) → 单组整区
        if (m_rec->max_groups == 0)
        {
            m_rec->max_groups = 1;
        }
        if (m_rec->slot_size == 0)
        {
            m_rec->slot_size = WAVE_RECORD_SIZE;
        }

        // 校验: 所有槽之和不能超过数据区, 超过视为配置错误(返回 NG → flag=FALSE →
        // 状态读 cfg_valid=0), 上位机读状态即可感知并修正重下。
        // 不做静默退化单组: 退化无任何痕迹, 上位机无从得知实际只剩 1 组。
        if ((uint32_t)(m_rec->max_groups) * m_rec->slot_size > WAVE_RECORD_SIZE)
        {
            rtn = SERVO_NG;
            goto _exit;
        }

        // 校验(白名单式): 非 FRAM_NVRAM 介质一律要求 write_limit 在 [1, WAVE_RECORD_WRITE_LIMIT_MAX],
        // UNKNOWN/误配 TYPE 也不漏保护(防磨损有擦写寿命的介质); 0=不限或过大均拒。FRAM 免检(0 合法)。
        // 拒绝路径与上面槽大小门同语义: NG→EN 强制 0→不录制, 0x2305_05 cfg_valid=0 可感知。
#if (WAVE_RECORD_STORAGE_TYPE != WAVE_RECORD_STORAGE_FRAM_NVRAM)
        if ((m_rec->write_limit == 0U) || (m_rec->write_limit > WAVE_RECORD_WRITE_LIMIT_MAX))
        {
            rtn = SERVO_NG;
            goto _exit;
        }
#endif

        // frame_num 还要受槽大小限制: 槽里除波形外还存 head + scene
        // (时刻/指纹/trig_num/stop_num/total_frames/group_id/sys_time + 系统参数),
        // 这部分开销必须预留, 剩余空间才给波形。scene 固定头字数与 scence 拷贝同源
        // (WAVE_SCENE_FIXED_WORDS), 两处永不脱节。
        {
            uint32_t scene_words      = WAVE_SCENE_FIXED_WORDS(m_rec->info_type) + (m_rec->param.sum / 2U);
            uint32_t overhead        = (uint32_t)sizeof(flash_region_head_t) + scene_words * 2U;  // bytes
            uint32_t bytes_per_frame = (uint32_t)bytes_sum * 2U;
            uint32_t slot_cap;

            if ((overhead >= m_rec->slot_size) || (bytes_per_frame == 0U))
            {
                rtn = SERVO_NG;                              // 槽太小, 连开销/一帧都放不下
                goto _exit;
            }
            slot_cap = (m_rec->slot_size - overhead) / bytes_per_frame;
            if (slot_cap < 1U)
            {
                rtn = SERVO_NG;
                goto _exit;
            }
            if (frame_num > slot_cap)
            {
                frame_num = slot_cap;                        // 受槽大小限制, 自动缩小捕获
            }
            gWaveRecord.prm.frame_max_num = frame_num;
            gWaveRecord.prm.wave_buff_lth = frame_num * bytes_sum;
        }

        // 从FRAM恢复写入索引
        _fram_state_restore(m_rec);
    }

_exit:

    gWaveRecord.prm.cfg.bit.EN = (rtn == SERVO_NG) ? (0) :(gWaveRecord.prm.cfg.bit.EN);

    return rtn;
}


//运行态与多组字段默认值(init/reset 共用, 两处必须完全一致):
//FSM 各状态标志/计数器/地址全部归零, 多组配置回单组整区(Type1)。
//随后两者都会调 _wave_info_init 按实际 INFO 配置覆盖。
static void _record_state_defaults(wave_record_flash_t *m_rec)
{
    //variables
    m_rec->scence_flag    = SERVO_FALSE;
    m_rec->scence_cnt     = 0;
    m_rec->sysbuf_pointer = sSysprm_buf;

    m_rec->Fingerprint = 0;
    m_rec->flag      = 0;                //config sucess

    m_rec->verify_flag = 0;
    m_rec->verify_sys  = 0;
    m_rec->verify_wave = 0;
    m_rec->verify_wave_cnt = 0;
    m_rec->verify_wave_num = 0;
    m_rec->verify_wave_rem = 0;
    m_rec->verify_crc      = 0;

    m_rec->erase_flag  = 0;
    m_rec->erase_num   = 0;
    m_rec->erase_cnt   = 0;
    m_rec->erase_block = 0;
    m_rec->erase_addr  = 0;
    m_rec->erase_len   = 0;

    m_rec->write_flag      = 0;
    m_rec->write_head_flag = 0;
    m_rec->write_info_flag = 0;
    m_rec->write_wave_flag = 0;
    m_rec->write_addr  = 0;
    m_rec->write_num   = 0;
    m_rec->write_rem   = 0;
    m_rec->write_cnt   = 0;
    m_rec->write_block = 0;

    // === 多组录制: 默认值 ===
    m_rec->write_index    = 0;
    m_rec->group_count    = 0;
    m_rec->write_limit    = 0;             //0=不限(老配置保留字=0, 同此默认)
    m_rec->max_groups     = 1;
    m_rec->slot_size      = WAVE_RECORD_SIZE;
    m_rec->overwrite_en   = 0;
    m_rec->auto_rearm     = 1;
    m_rec->write_stopped  = 0;
    m_rec->info_type      = 1;
    m_rec->paused         = 0;
    m_rec->data_ready     = 0;
    m_rec->fram_last_fingerprint = 0;
}

int16_t wave_record_flash_init(wave_record_flash_t *m_rec)
{
    int16_t rtn = SERVO_OK;

    //DONE
    // idle
	misc_fsm_state_create(&m_rec->idle_state,IDLE_STATE_NAME,idle_state_event_handler, idle_state_task,NULL);
    // sence
	misc_fsm_state_create(&m_rec->scence_state,SCENCE_STATE_NAME,scence_state_event_handler, scence_state_task,NULL);
    // verify
	misc_fsm_state_create(&m_rec->verify_state,VERIFY_STATE_NAME,verify_state_event_handler, verify_state_task,NULL);
    // erase
	misc_fsm_state_create(&m_rec->erase_state,ERASE_STATE_NAME,erase_state_event_handler, erase_state_task,NULL);
    // write
	misc_fsm_state_create(&m_rec->write_state,WRITE_STATE_NAME,write_state_event_handler, write_state_task,NULL);
    // init
    misc_fsm_create(&m_rec->fsm, &m_rec->idle_state);

    //运行态/多组默认值(init 与 reset 共用一份)
    _record_state_defaults(m_rec);

    //config param
    rtn = _wave_info_init(m_rec);

    m_rec->flag = (rtn == SERVO_OK)?(SERVO_TRUE):(SERVO_FALSE);

    //functions
    m_rec->func.fp_wave_record_flash_init = wave_record_flash_init;
    m_rec->func.fp_wave_record_flash_reset = wave_record_flash_reset;
    m_rec->func.fp_wave_record_state_machine = wave_record_state_machine;

    return rtn;
}


int16_t wave_record_flash_reset(wave_record_flash_t *m_rec)
{
    int16_t rtn = SERVO_OK;

    //运行态/多组默认值(init 与 reset 共用一份)
    _record_state_defaults(m_rec);

    //config param
    rtn = _wave_info_init(m_rec);

    m_rec->flag = (rtn == SERVO_OK)?(SERVO_TRUE):(SERVO_FALSE);

    // === Restart 语义: 清空黑匣子, 回到槽 0 重新开始 ===
    // _wave_info_init 会按 FRAM 恢复旧游标/冻结态; 这里强制清零并回写 FRAM,
    // 真正"清空重启"(write_index/group_count/write_stopped 全归零)
    m_rec->write_index   = 0;
    m_rec->group_count   = 0;
    m_rec->write_stopped = 0;
    _fram_state_save(m_rec);

    // FSM 硬拉回 idle(不走 transfer: write 的 EXIT 会 write_index++, 把刚清零的游标又推进)。
    // Restart 可能落在 FSM 写盘中途(本函数开头清了 write_flag, 事件5 永不再来, FSM 卡死
    // write_state 且 write_state_task 会拿被清零的 write_addr 从头再写——直赋 current_state
    // 绕过 ENTER/EXIT 链, 下轮 main loop 从 idle 干净起步)。
    m_rec->fsm.current_state = &m_rec->idle_state;

    return rtn;
}




int16_t wave_record_state_machine(wave_record_flash_t *m_rec)
{
    int16_t rtn = SERVO_OK;
    //state event
	misc_fsm_event_t m_event = MISC_FSM_EVENT_NULL;

    //config failure
    if(m_rec->flag != SERVO_TRUE)
    {
        return SERVO_NG;
    }

    //暂停: 冻结槽位供上位机安全读出(覆写模式防覆盖前读走)。只挡写不挡采集。
    if (m_rec->paused)
    {
        return rtn;
    }

    //TODO:add event
    if((gWaveRecord.flag.bit.FINISH == TRUE) && \
       (m_rec->write_flag == SERVO_FALSE) && \
        (m_rec->fsm.current_state == &m_rec->idle_state) && \
        (m_rec->write_stopped == 0))
    {
        m_event = SERVO_EVENT_1;
    }

    if(m_rec->scence_flag == SERVO_TRUE &&\
        m_rec->fsm.current_state == &m_rec->scence_state)
    {
        m_event = SERVO_EVENT_2;
    }

    if(m_rec->verify_flag == SERVO_TRUE &&\
        m_rec->fsm.current_state == &m_rec->verify_state)
    {
        m_event = SERVO_EVENT_3;
    }

    if(m_rec->erase_flag == SERVO_TRUE &&\
        m_rec->fsm.current_state == &m_rec->erase_state)
    {
        m_event = SERVO_EVENT_4;
    }

    if(m_rec->write_flag == SERVO_TRUE &&\
        m_rec->fsm.current_state == &m_rec->write_state)
    {
        m_event = SERVO_EVENT_5;
    }

    //fsm dispatch
    m_rec->fsm.func.dispatch(&m_rec->fsm,m_event,m_rec);

    //current state task
    m_rec->fsm.func.task(&m_rec->fsm,m_rec);

    return rtn;
}


/**
 * @brief 单发模式(AutoRearm=0)外部 arm 入口
 *        仅 re-arm gWaveRecord 运行态(保留配置); 槽位游标在上一组写完时已推进。
 *        连续模式(AutoRearm=1)无需调用——FSM 写完一组会自动 re-arm。
 *        拒绝 arm 的情形(返回 NG, 上位机重试):
 *          - write_stopped=1(写满冻结, 需 Restart 清除非 arm);
 *          - FSM 非 idle(正在 verify/erase/write 读 record_buf, arm 清 FINISH 会让 ISR 改 record_buf 与之相撞);
 *          - FINISH!=TRUE(采集进行中, arm 与 ISR 抢清计数器 -> record_buf 半新半旧 + 丢触发)。
 *        合法 arm 时刻恒为"idle 且上一次捕获已完成(FINISH==TRUE)"; 首次捕获 boot 后自动开始, 不经 arm。
 */
int16_t wave_record_flash_arm(wave_record_flash_t *m_rec)
{
    if (m_rec->write_stopped)
    {
        return SERVO_NG;
    }

    // 时机守卫(防 re-arm 竞态): arm 只有在"idle 且上一次捕获已完成(FINISH==TRUE)"时才合法。
    if (m_rec->fsm.current_state != &m_rec->idle_state)
    {
        return SERVO_NG;
    }
    if (gWaveRecord.flag.bit.FINISH != TRUE)
    {
        return SERVO_NG;
    }

    m_rec->data_ready = 0;              // 新一轮 arm: 清"上次写完"标志, 写完再置位
    m_rec->write_flag = SERVO_FALSE;    // 单发模式: 上次 write EXIT 已闭门(write_flag=TRUE), arm 重新开门
    KpiRearmWaveRecord(&gWaveRecord);

    return SERVO_OK;
}
