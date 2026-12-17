#ifndef __MISC_LOG_H
#define __MISC_LOG_H

#include "misc_config.h"

#ifdef __cplusplus
extern "C"{
#endif // DEBUG



/*
 *@brief : define level for log
 */

#define MISC_LOG_TRACE_LEVLE     0
#define MISC_LOG_DEBUG_LEVLE     1
#define MISC_LOG_INFO_LEVLE      2
#define MISC_LOG_WARNING_LEVLE   3
#define MISC_LOG_ERROR_LEVLE     4
#define MISC_LOG_MAX_LEVLE       5



#ifndef MISC_LOG_LEVEL
#define MISC_LOG_LEVEL(level , tag , format ,...)\
        MISC_LOGGER("["tag":"#level"]"format,##__VA_ARGS__)
#endif // !MISC_LOG_LEVEL

//enable log
#if (MISC_LOG_FLAG == 1)
#define MISC_LOG_LEVLE_LOCAL(level , tag , format ,...) do {\
        if(MISC_LOG_LEVLE_THRESHOLD >=level)\
        MISC_LOG_LEVEL(level , tag , format ,##__VA_ARGS__);\
        }while(0)
#endif

//disable log
#if (MISC_LOG_FLAG == 0)
#define MISC_LOG_LEVLE_LOCAL(level , tag , format ,...) do {\
        }while(0)
#endif


#define MISC_LOG_ERROR(format ,...)\
        MISC_LOG_LEVLE_LOCAL(MISC_LOG_ERROR_LEVLE,"ERROR",format,##__VA_ARGS__)

#define MISC_LOG_WARNING(format ,...)\
        MISC_LOG_LEVLE_LOCAL(MISC_LOG_WARNING_LEVLE,"WARNING",format,##__VA_ARGS__)

#define MISC_LOG_INFO(format ,...)\
        MISC_LOG_LEVLE_LOCAL(MISC_LOG_INFO_LEVLE,"INFO",format,##__VA_ARGS__)

#define MISC_LOG_DEBUG(format ,...)\
        MISC_LOG_LEVLE_LOCAL(MISC_LOG_DEBUG_LEVLE,"DEBUG",format,##__VA_ARGS__)

#define MISC_LOG_TRACE(format ,...)\
        MISC_LOG_LEVLE_LOCAL(MISC_LOG_TRACE_LEVLE,"TRACE",format,##__VA_ARGS__)



#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__MISC_LOG_H











