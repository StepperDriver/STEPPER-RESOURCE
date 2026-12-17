#ifndef __RESULT_DEF_H__
#define __RESULT_DEF_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

/*********************
 *      DEFINES
 *********************/
// 伺服脚本错误码需偏移12200
#define RSLT_SCRIPT_ERR(c)      ((c < 0)? (c - 12200) : (c + 12200))

#define RSLT_SUCCESS                                          0
#define RSLT_ERROR                                            RSLT_SCRIPT_ERR(-1)
#define RSLT_ERR_MALLOC_MEM                                   RSLT_SCRIPT_ERR(-2)
#define RSLT_ERR_INVALID_PARAM                                RSLT_SCRIPT_ERR(-3)
#define RSLT_ERR_OUT_OF_RANGE                                 RSLT_SCRIPT_ERR(-4)
#define RSLT_ERR_OBJ_CREATED_FAIL                             RSLT_SCRIPT_ERR(-5)
#define RSLT_ERR_OBJ_NOT_CREATED                              RSLT_SCRIPT_ERR(-6)
#define RSLT_ERR_OBJ_NOT_FOUND                                RSLT_SCRIPT_ERR(-7)
#define RSLT_ERR_DATA_INCOMPLETE                              RSLT_SCRIPT_ERR(-8)
#define RSLT_ERR_DATA_INCORRECT                               RSLT_SCRIPT_ERR(-9)
#define RSLT_ERR_DATA_SIZE_ILLEGAL                            RSLT_SCRIPT_ERR(-10)
#define RSLT_ERR_DATA_TYPE_MISMATCH                           RSLT_SCRIPT_ERR(-11)
#define RSLT_ERR_WRITE_DATA                                   RSLT_SCRIPT_ERR(-12)
#define RSLT_ERR_READ_DATA                                    RSLT_SCRIPT_ERR(-13)
#define RSLT_ERR_NO_DATA                                      RSLT_SCRIPT_ERR(-14)
#define RSLT_ERR_NO_SPACE                                     RSLT_SCRIPT_ERR(-15)
#define RSLT_ERR_TIMEOUT                                      RSLT_SCRIPT_ERR(-16)
#define RSLT_ERR_CHECK                                        RSLT_SCRIPT_ERR(-17)
#define RSLT_ERR_ACCESS_DENIED                                RSLT_SCRIPT_ERR(-18)

#define RSLT_ERR_TASK_NO_INIT                                 RSLT_SCRIPT_ERR(-50)
#define RSLT_ERR_TASK_REPEATED_INIT                           RSLT_SCRIPT_ERR(-51)
#define RSLT_ERR_TASK_RUNNING                                 RSLT_SCRIPT_ERR(-52)
#define RSLT_ERR_TASK_NOT_RUNNING                             RSLT_SCRIPT_ERR(-53)
#define RSLT_ERR_TASK_BLOCKED                                 RSLT_SCRIPT_ERR(54)
#define RSLT_ERR_TASK_LOAD_FILE_FAIL                          RSLT_SCRIPT_ERR(-55)
#define RSLT_ERR_TASK_ENTRY_NOT_EXIST                         RSLT_SCRIPT_ERR(-56)
#define RSLT_ERR_TASK_CREATE_FAIL                             RSLT_SCRIPT_ERR(-57)
#define RSLT_ERR_TASK_NO_DEBUG_INFO                           RSLT_SCRIPT_ERR(-58)
#define RSLT_ERR_TERMINAL_TASK_CREATE_FAIL                    RSLT_SCRIPT_ERR(-59)
#define RSLT_ERR_CMD_TASK_CREATE_FAIL                         RSLT_SCRIPT_ERR(-60)
#define RSLT_ERR_TERMINAL_RUN_ERR                             RSLT_SCRIPT_ERR(-61)

#define RSLT_ERR_FILE_OPEN_FAIL                               RSLT_SCRIPT_ERR(-65)
#define RSLT_ERR_FILE_READ_FAIL                               RSLT_SCRIPT_ERR(-66)
#define RSLT_ERR_FILE_WRITE_FAIL                              RSLT_SCRIPT_ERR(-67)
#define RSLT_ERR_FILE_OBJ_NOT_CREATE                          RSLT_SCRIPT_ERR(-68)
#define RSLT_ERR_FILE_CONT_SIZE_ILLEGAL                       RSLT_SCRIPT_ERR(-69)
#define RSLT_ERR_FILE_REMOVE_FAIL                             RSLT_SCRIPT_ERR(-70)
#define RSLT_ERR_FILE_NOT_OPEN                                RSLT_SCRIPT_ERR(-71)
#define RSLT_ERR_FILE_GET_INFO_FAIL                           RSLT_SCRIPT_ERR(-72)
#define RSLT_ERR_FILE_OP_DIR_FAIL                             RSLT_SCRIPT_ERR(-73)
#define RSLT_ERR_FILE_FORMAT_ERR                              RSLT_SCRIPT_ERR(-74)

#define RSLT_ERR_COM_SEND_BUSY                                RSLT_SCRIPT_ERR(-80)
#define RSLT_ERR_COM_SEND                                     RSLT_SCRIPT_ERR(-81)
#define RSLT_ERR_COM_RECE_EMPTY                               RSLT_SCRIPT_ERR(-82)
#define RSLT_ERR_CMD_NOT_EXIST                                RSLT_SCRIPT_ERR(-83)
#define RSLT_ERR_CMD_NOT_SUPPORT                              RSLT_SCRIPT_ERR(-84)
#define RSLT_ERR_CMD_FRAME                                    RSLT_SCRIPT_ERR(-85)
#define RSLT_ERR_CMD_TASK_NOT_EXIST                           RSLT_SCRIPT_ERR(-86)
#define RSLT_ERR_CMD_IDLE                                     RSLT_SCRIPT_ERR(-87)
#define RSLT_ERR_CMD_BUSY                                     RSLT_SCRIPT_ERR(-88)

#define RSLT_ERR_LUA_EXEC_EXCEPTION                           RSLT_SCRIPT_ERR(-95)
#define RSLT_ERR_LUA_FUNC_CALL_FAIL                           RSLT_SCRIPT_ERR(-96)

// #define RSLT_ERR_LTHREAD_NOT_ENOUGH_MEMORY                    RSLT_SCRIPT_ERR(-110)

// #define RSLT_ERR_LTHREAD_NOT_ENOUGH_MEMORY_INFO               "LThread: Not enough memory"

#define RSLT_TOSTRING(x)                                     #x
#define RSLT_CONCAT(x, y)                                    x##y
#define RSLT_CODE(x)                                         RSLT_ERR_##x
#define RSLT_INFO(x)                                         RSLT_ERR_##x##_INFO


/**********************
 *      TYPEDEFS
 **********************/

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
