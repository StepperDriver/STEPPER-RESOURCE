#ifndef _D_COMMON_API_
#define _D_COMMON_API_

#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <limits.h>
/** Determine if a C++ compiler is being used.
* If so, ensure that standard C is used to process the API information.  */
#if defined(__cplusplus)
#define DRIVER_CPP_HEADER    extern "C" {
#define DRIVER_CPP_FOOTER    }
#else
#define DRIVER_CPP_HEADER
#define DRIVER_CPP_FOOTER
#endif

/** FSP Header and Footer definitions */
#define DRIVER_HEADER             DRIVER_CPP_HEADER
#define DRIVER_FOOTER             DRIVER_CPP_FOOTER


#define ECAT_PDO_DATA_ADDR 0x20000000

//------------------------------------------------------------------------------------------------
typedef		volatile signed char			vint8;
typedef		volatile short				vint16;
typedef		volatile long				vint32;

typedef		volatile unsigned char			vUint8;
typedef		volatile unsigned short			vUint16;
typedef		volatile unsigned long			vUint32;
//------------------------------------------------------------------------------------------------

/** Common error codes */
typedef enum st_driver_err
{
	DRIVER_SUCCESS=0,
        
        MODBUS_ERR_INVALID_SLAVE_ID=40,
        MODBUS_ERR_CRC_CHECK,
        MODBUS_ERR_ILLEGAL_FUNCTION,
        MODBUS_ERR_ILLEGAL_DATA_VALUE,
        MODBUS_ERR_OK_WITH_NO_RESPONSE,
        MODBUS_ERR_MEM_ALLOC,
        MODBUS_TIMER_ERR_PARAM,
        MODBUS_ERR_INVALID_REGISTER_ADDR,
        MODBUS_ERR_ECAT_ADDR_NULL,
        MODBUS_ERR_INVALID_DATA_SIZE,
        MODBUS_ERR_DATA_IS_ONLY_READ,
        MODBUS_ERR_DATA_NULL_POINTER,
        MODBUS_ERR_DATA_TYPE_NOALLOW,
        MODBUS_ERR_DATA_TYPE_ADR_BOUNDARY,
        MODBUS_ERR_ETRYDESC_NULL_POINTER,
        MODBUS_ERR_TSDOINFOENTRYDESC_NULL_POINTER,
        
        DRIVER_ERR_IIC_ARGERROR,
	DRIVER_ERR_IIC_ACK_TIMEOUT,
        DRIVER_ERR_HMI_WRITE,
        DRIVER_ERR_HMI_SUBINDEX_BIG,
        INTER_CORE_COMM_ERR_READ,
        INTER_CORE_COMM_ERR_WRITE,
        INTER_CORE_COMM_ERR_DATA_TYPE,
        ECAT_OBJ_READ_FUNC_ERR_NULL,
        ECAT_OBJ_WRITE_FUNC_ERR_NULL,
        DATA_TRANS_OBJ_ERR_WRITE,
        DRIVER_ERR_ECAT_READ_FAILURE,
          
        RTOS_ERR_INVALID_ID,
        RTOS_ERR_ABORTED,
        RTOS_ERR_TIMEOUT,

        RNERR_PDUNOMOREMEMORY,
        RNERR_PDUDATASIZE,
}driver_err_t;

#define DEVICE_ENC_NUM          2
#define DEVICE_AXIS_NUM         2

#define GS_ALIGN_UP(x, a)   (((x) + ((a) - 1)) & ~((a) - 1))
/* ¸ù¾ÝÏîÄ¿Êµ¼ÊÀàÐÍ¸Ä */
#ifndef MAX_ALIGN_SIZE
#define MAX_ALIGN_SIZE     (8U)
#endif

#endif
