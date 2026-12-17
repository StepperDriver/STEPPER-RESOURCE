#ifndef __SA_IAR_SYS_H__
#define __SA_IAR_SYS_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

/*********************
 *      DEFINES
 *********************/
#define __IAR_SYS_THREAD_SUPPORT__ 1

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/
void iar_sys_init(void);
void iar_tls_thread_init(void *xTask);
void iar_tls_thread_destroy(void *xTask);

/**********************
 *      MACROS
 **********************/



#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /* !__SA_IAR_SYS_H__ */
