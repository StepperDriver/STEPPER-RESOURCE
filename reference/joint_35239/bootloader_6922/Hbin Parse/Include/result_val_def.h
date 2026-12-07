#ifndef __RESULT_VAL_DEF_H__
#define __RESULT_VAL_DEF_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/
typedef enum
{
	MODBUS_EXCEPTION_ILLEGAL_FUNCTION = 1,
	MODBUS_EXCEPTION_ILLEGAL_ADDRESS,
	MODBUS_EXCEPTION_ILLEGAL_DATA,
	MODBUS_EXCEPTION_SLAVE_FAILURE,
	MODBUS_EXCEPTION_ACKNOWLEDGE,
	MODBUS_EXCEPTION_SLAVE_BUSY,

	MODBUS_EXCEPTION_MAX
} modbus_exception_t;

typedef enum
{
    RC_SUCCESS                  			= 0,
    RC_ERROR                    			= -1,
    RC_ERROR_INVALID_PARAM      			= -2,
    RC_ERROR_TIMEOUT            			= -3,
	RC_ERROR_OBJ_NOT_CREATED				= -4,
	RC_ERROR_OBJ_DUPLICATE_CREATED			= -5,
	RC_ERROR_MALLOC_MEM						= -6,
	RC_ERROR_OBJ_NOT_FOUND					= -7,
	RC_ERROR_DATA_SIZE_ILLEGAL				= -8,
    RC_ERROR_DATA_TYPE_MISMATCH             = -9,
	RC_ERROR_OUT_OF_RANGE					= -10,
	RC_ERROR_CHECK_CRC						= -11,
    RC_ERROR_OBJ_CREATED_FAIL               = -12,
    RC_ERROR_DATA_EMPTY                     = -13,
    RC_ERROR_DATA_INCOMPLETE                = -14,
    RC_ERROR_DATA_INCORRECT                 = -15,
    RC_ERROR_PROCESS_INCOMPLETE             = -16,

	RC_ERROR_FILE_OPEN						= -30,
    RC_ERROR_FILE_FORMAT                    = -31,
    RC_ERROR_FILE_READBACK_CHECK            = -32,

	RC_ERROR_EEPROM_WR						= -50,
	RC_ERROR_EEPROM_RD						= -51,
    RC_ERROR_FLASH_ERASE                    = -52,
    RC_ERROR_FLASH_WR                       = -53,
    RC_ERROR_FLASH_RD                       = -54,

	RC_ERROR_PACKET_SEND_TIMEOUT			= -102,
	RC_ERROR_PACKET_RECR_TIMEOUT			= -103,
	RC_ERROR_PACKET_RESP_REQ				= -104,
	RC_ERROR_PACKET_LOST					= -105,

	RC_ERROR_PACKET_MBEXP_BASE				= -130,
	RC_ERROR_PACKET_MBEXP_ILLEGAL_FUNC		= RC_ERROR_PACKET_MBEXP_BASE - MODBUS_EXCEPTION_ILLEGAL_FUNCTION,
	RC_ERROR_PACKET_MBEXP_ILLEGAL_ADDR		= RC_ERROR_PACKET_MBEXP_BASE - MODBUS_EXCEPTION_ILLEGAL_ADDRESS,
	RC_ERROR_PACKET_MBEXP_ILLEGAL_DATA		= RC_ERROR_PACKET_MBEXP_BASE - MODBUS_EXCEPTION_ILLEGAL_DATA,
	RC_ERROR_PACKET_MBEXP_SLAVE_FAILURE		= RC_ERROR_PACKET_MBEXP_BASE - MODBUS_EXCEPTION_SLAVE_FAILURE,
	RC_ERROR_PACKET_MBEXP_ACKNOWLEDGE		= RC_ERROR_PACKET_MBEXP_BASE - MODBUS_EXCEPTION_ACKNOWLEDGE,
	RC_ERROR_PACKET_MBEXP_SLAVE_BUSY		= RC_ERROR_PACKET_MBEXP_BASE - MODBUS_EXCEPTION_SLAVE_BUSY,

	RC_ERROR_GUI_SWITCH						= -201,


} retcode_t;

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
