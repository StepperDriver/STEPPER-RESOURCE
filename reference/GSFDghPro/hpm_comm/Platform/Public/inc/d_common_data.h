#ifndef _D_COMMON_DATA_API_
#define _D_COMMON_DATA_API_

#include "d_common_api.h"

typedef union 
{

    struct
    {

        uint16_t bit_1    :   1;      //Whether all axes are available 
        uint16_t rsv      :   15;
    }ubit16Val[2];
    uint16_t u16Val[2];
    int16_t  i16Val[2];
    uint32_t u32Val;
    int32_t  i32Val;
    uint8_t u8Val[4];
    int8_t  i8Val[4];
}data_all_type;




#endif
