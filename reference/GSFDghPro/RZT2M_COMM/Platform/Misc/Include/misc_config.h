#ifndef __MISC_CONFIG_H
#define __MISC_CONFIG_H

//#include "misc_basic.h"


#ifdef __cplusplus
extern "C" {
#endif // DEBUG

/*-----------------[export]------------------*/

#ifndef MISC_CFG_AUTO_INIT
#define MISC_CFG_AUTO_INIT (0)
#endif


/*---------------[software version]----------*/
//protocol core software version: published over shared memory st_shm.proto_ver
//(0 = not maintained/reported yet)
#define		PROTOCOL_DRV_SOFTWARE_VERSION		0
#define		PROTOCOL_SOFTWARE_MINI_VERSION		0
#define		PROTOCOL_SOFTWARE_TINY_VERSION		0

  
/*---------------[device name]---------------*/
#ifndef DEV_NAME_CORE_COM
#define DEV_NAME_CORE_COM		"core_com"
#endif


//release the define if want to use fast read
//#define SFLASH_USING_FAST_READ

/*-----------------[logger]------------------*/

#ifndef MISC_LOG_FLAG
#define MISC_LOG_FLAG (0)
#endif

#ifndef MISC_LOG_LEVLE_THRESHOLD 
#define MISC_LOG_LEVLE_THRESHOLD (6)
#endif

#ifndef MISC_LOGGER
#define MISC_LOGGER(format,...) printf(format , ##__VA_ARGS__)
#endif // !MISC_LOGGER



/*------------------[assert]-----------------*/

/*
 *@brief : 1: Enbale assert 
 *         0: Disable assert
*/
#ifndef MISC_ASSERT_FLAG
#define MISC_ASSERT_FLAG (1)
#endif




/*----------[interactive protocol]----------*/
#define TPDO_MAX_MAPPINGS    (10)



#define MISC_VIRTUAL_ADDRESS_MAX_BLOCK (256)


#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__MISC_CONFIG_H


