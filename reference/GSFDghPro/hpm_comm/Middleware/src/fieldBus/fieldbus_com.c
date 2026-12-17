#include "fieldbus_com.h"
#include "shm_io.h"
/*-----------------------------------------------------------------------------
 * 当前生效的总线实例。
 * 由 gs_device_manager_bind() 通过 fieldbus_bind() 注入，之后全局只读。
 * 单固件同一时刻只跑一种总线，所以用单例；若将来要多总线共存，
 * 把下面所有 s_fb 换成显式传入的 p_inst 即可，接口形态不变。
 *---------------------------------------------------------------------------*/
static fieldbus_instance_t *s_fb = NULL;

/*===========================================================================*/
/* 绑定 / 初始化                                                              */
/*===========================================================================*/
void fieldbus_bind(fieldbus_instance_t *p_inst)
{
    s_fb = p_inst;
}

void fieldbus_init(fieldbus_instance_t *p_inst)
{
    if (p_inst == NULL)
    {
        return;
    }

    s_fb = p_inst;

    /* 初始化公共运行态 */
    if (p_inst->p_ctl != NULL)
    {
        p_inst->p_ctl->fieldbus_sts = (uint16_t)FB_ERR_NONE;
        p_inst->p_ctl->err_raw      = 0u;
        p_inst->p_ctl->err_cnt      = 0u;
        p_inst->p_ctl->link_state   = (uint16_t)FB_LINK_DOWN;
    }

    if ((p_inst->p_api != NULL) && (p_inst->p_api->init != NULL))
    {
        p_inst->p_api->init(p_inst);
    }
}

int16_t fieldbus_start(void)
{
    if ((s_fb != NULL) && (s_fb->p_api != NULL) && (s_fb->p_api->start != NULL))
    {
        return s_fb->p_api->start(s_fb);
    }
    return (int16_t)DRIVER_SUCCESS;
}

int16_t fieldbus_stop(void)
{
    if ((s_fb != NULL) && (s_fb->p_api != NULL) && (s_fb->p_api->stop != NULL))
    {
        return s_fb->p_api->stop(s_fb);
    }
    return (int16_t)DRIVER_SUCCESS;
}

int16_t fieldbus_poll(void)
{
    int16_t rtn = (int16_t)DRIVER_SUCCESS;

    if ((s_fb != NULL) && (s_fb->p_api != NULL) && (s_fb->p_api->poll != NULL))
    {
        rtn = s_fb->p_api->poll(s_fb);
    }

    /* 状态发布放在这里，而不是放在 fieldbus_set_err() 里。
       set_err() 可能在 EtherCAT 中断上下文被调用，
       不应该在中断里写跨核共享内存。 */
    fieldbus_shm_publish();

    return rtn;
}

/*===========================================================================*/
/* 跨核状态发布                                                               */
/*                                                                            */
/* err 拼成一个 32 bit 一次写出，保证读侧拿到的统一码和原始码永远属于         */
/* 同一次故障，不会出现撕裂。                                                 */
/*===========================================================================*/
void fieldbus_shm_publish(void)
{
    static uint32_t s_last_err  = 0xFFFFFFFFu;
    //static uint16_t s_last_link = 0xFFFFu;
    //static uint16_t s_last_cnt  = 0xFFFFu;
    //static uint16_t s_last_type = 0xFFFFu;
    //static uint16_t s_heartbeat = 0u;

    uint32_t err;

    if ((s_fb == NULL) || (s_fb->p_ctl == NULL))
    {
        return;
    }

    err = ((uint32_t)s_fb->p_ctl->err_raw << 16) | (uint32_t)s_fb->p_ctl->fieldbus_sts;

    if (err != s_last_err)
    {
        if (shm_write_u16(0u, SHM_F_FIELDBUS_ERR, err) == 0)
        {
            s_last_err = err;
        }
    }

    //if (s_fb->p_ctl->link_state != s_last_link)
    //{
    //    if (shm_write_u16(0u, SHM_F_FIELDBUS_LINK, s_fb->p_ctl->link_state) == 0)
    //    {
    //        s_last_link = s_fb->p_ctl->link_state;
    //    }
    //}

    //if (s_fb->p_ctl->err_cnt != s_last_cnt)
    //{
    //    if (shm_write_u16(0u, SHM_F_FIELDBUS_ERR_CNT, s_fb->p_ctl->err_cnt) == 0)
    //    {
    //        s_last_cnt = s_fb->p_ctl->err_cnt;
    //    }
    //}

    //if ((uint16_t)s_fb->type != s_last_type)
    //{
    //    if (shm_write_u16(0u, SHM_F_FIELDBUS_BUS_TYPE, (uint16_t)s_fb->type) == 0)
    //    {
    //        s_last_type = (uint16_t)s_fb->type;
    //    }
    //}

    ///* 心跳无条件递增：其它核看到它卡住就知道通讯核挂了。
    //   只看故障码是发现不了的 —— 核死掉时故障码会停在最后一个值。 */
    //s_heartbeat++;
    //(void)shm_write_u16(0u, SHM_F_FIELDBUS_HEARTBEAT, s_heartbeat);
}

/*===========================================================================*/
/* 读：纯字段访问，无函数指针、无分支，可在中断 / 伺服周期内调用              */
/*===========================================================================*/
uint16_t fieldbus_get_err(void)
{
    return ((s_fb != NULL) && (s_fb->p_ctl != NULL))
           ? s_fb->p_ctl->fieldbus_sts : (uint16_t)FB_ERR_NONE;
}

uint16_t fieldbus_get_err_raw(void)
{
    return ((s_fb != NULL) && (s_fb->p_ctl != NULL)) ? s_fb->p_ctl->err_raw : 0u;
}

uint16_t fieldbus_get_err_cnt(void)
{
    return ((s_fb != NULL) && (s_fb->p_ctl != NULL)) ? s_fb->p_ctl->err_cnt : 0u;
}

uint16_t fieldbus_get_link_state(void)
{
    return ((s_fb != NULL) && (s_fb->p_ctl != NULL))
           ? s_fb->p_ctl->link_state : (uint16_t)FB_LINK_DOWN;
}

uint16_t fieldbus_get_save_flash_flag(void)
{
    return ((s_fb != NULL) && (s_fb->p_ctl != NULL))
           ? s_fb->p_ctl->all_save_flash_flag : 0u;
}

fieldbus_type_en fieldbus_get_type(void)
{
    return (s_fb != NULL) ? s_fb->type : FIELDBUS_TYPE_NONE;
}

fieldbus_instance_t *fieldbus_get_instance(void)
{
    return s_fb;
}

/*===========================================================================*/
/* 写：公共字段先落地，再让具体总线做自己的上报动作                          */
/*===========================================================================*/
void fieldbus_set_err(uint16_t code, uint16_t raw)
{
    if ((s_fb == NULL) || (s_fb->p_ctl == NULL))
    {
        return;
    }

#if (FIELDBUS_ERR_DEBOUNCE)
    /* 同一故障重复上报直接返回，避免反复发 EMCY / 反复触发 AL 状态迁移 */
    if (s_fb->p_ctl->fieldbus_sts == code)
    {
        return;
    }
#endif

    s_fb->p_ctl->fieldbus_sts = code;
    s_fb->p_ctl->err_raw      = raw;

    if (code != (uint16_t)FB_ERR_NONE)
    {
        s_fb->p_ctl->err_cnt++;
    }

    if ((s_fb->p_api != NULL) && (s_fb->p_api->err_notify != NULL))
    {
        s_fb->p_api->err_notify(s_fb, code, raw);
    }
}

void fieldbus_clr_err(void)
{
    fieldbus_set_err((uint16_t)FB_ERR_NONE, 0u);
}

void fieldbus_set_link_state(uint16_t state)
{
    if ((s_fb != NULL) && (s_fb->p_ctl != NULL))
    {
        s_fb->p_ctl->link_state = state;
    }
}

void fieldbus_set_save_flash_flag(uint16_t flag)
{
    if ((s_fb != NULL) && (s_fb->p_ctl != NULL))
    {
        s_fb->p_ctl->all_save_flash_flag = flag;
    }
}

/*===========================================================================*/
/* 对象访问                                                                   */
/*===========================================================================*/
int16_t fieldbus_read_obj(uint16_t idx, uint8_t sub, void *p_buf, uint16_t len)
{
    if ((s_fb != NULL) && (s_fb->p_api != NULL) && (s_fb->p_api->read_obj != NULL))
    {
        return s_fb->p_api->read_obj(s_fb, idx, sub, p_buf, len);
    }
    return (int16_t)-1;
}

int16_t fieldbus_write_obj(uint16_t idx, uint8_t sub, const void *p_buf, uint16_t len)
{
    if ((s_fb != NULL) && (s_fb->p_api != NULL) && (s_fb->p_api->write_obj != NULL))
    {
        return s_fb->p_api->write_obj(s_fb, idx, sub, p_buf, len);
    }
    return (int16_t)-1;
}
