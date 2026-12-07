#include "aux_object_operation_func.h"
#include "aux_servo_param_access.h"
#include "misc_log.h"


uint32_t sdo_3000_01_callback(uint16_t m_cmd,aux_object_desc_t* m_desc,void* m_servo,uint32_t *m_in,uint32_t *m_out)
{
    uint16_t wrcmd = m_cmd & 0xFFFF;
    switch (wrcmd)
    {
    case ACC_CMD_READ:
        MISC_LOG_DEBUG("run in 3000_01 ACC_CMD_READ\r\n");
        if(m_out == NULL)
        {
            return PARAM_PARV_GENERAL_ERROR;
        }
        *m_out = m_desc->default_value;
        break;
    case ACC_CMD_WRITE:
        MISC_LOG_DEBUG("run in 3000_01 ACC_CMD_WRITE_FRAM\r\n");
        if(m_in == NULL)
        {
            return PARAM_PARV_GENERAL_ERROR;
        }
        //m_desc->llim = 0x0;
        *(uint16_t*)m_desc->ram_addr = (uint16_t)*m_in;
        break;
    default:
        break;
    }

    return PARAM_PARV_SUCCESS;
}