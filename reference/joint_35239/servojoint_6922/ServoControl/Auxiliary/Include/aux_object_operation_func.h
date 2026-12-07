#ifndef __AUX_OBJECT_OPERATION_FUNC_H
#define __AUX_OBJECT_OPERATION_FUNC_H

#include "misc_basic.h"
#include "aux_servo_object_table.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG


uint32_t sdo_3000_01_callback(uint16_t m_cmd,aux_object_desc_t* m_desc,void* m_servo,uint32_t *m_in,uint32_t *m_out);



#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__AUX_OBJECT_OPERATION_FUNC_H
