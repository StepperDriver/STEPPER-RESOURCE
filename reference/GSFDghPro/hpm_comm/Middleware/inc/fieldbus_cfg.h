#ifndef _FIELDBUS_CFG_H_
#define _FIELDBUS_CFG_H_

/*
 * 现场总线选型配置
 *
 * 整个工程里"认识具体总线类型"的地方只有两处：
 *   1) 本文件的 FIELDBUS_SEL 宏
 *   2) gs_device_manager_bind() 里的绑定代码
 * 其余任何地方都不允许出现 #if FIELDBUS_SEL == ... 之类的分支。
 */

#define FIELDBUS_SEL_ECAT       1
#define FIELDBUS_SEL_CANOPEN    2
#define FIELDBUS_SEL_PROFINET   3
#define FIELDBUS_SEL_MODBUS     4

#ifndef FIELDBUS_SEL
#define FIELDBUS_SEL            FIELDBUS_SEL_ECAT
#endif

/* 是否启用错误码去抖：同一个错误码重复上报时不再触发 err_notify */
#ifndef FIELDBUS_ERR_DEBOUNCE
#define FIELDBUS_ERR_DEBOUNCE   1
#endif

#endif
