/*********************
 *      INCLUDES
 *********************/
#include "lc_cmd.h"
#include "lc_rn_link.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  STATIC FUNCTIONS
 **********************/


/**********************
 *  GLOBAL FUNCTIONS
 **********************/

int16_t lc_com_init()
{
#if IS_DIRECT_VISIT_ADDR
    RnNetInit();
#else
    relay_packet_init();
#endif
    return RSLT_SUCCESS;
}

int16_t lc_com_send(int8_t *dat, uint16_t len)
{
#if IS_DIRECT_VISIT_ADDR
    if (RnMailCheckCmdSendAuthority() == 0)
    {
        len = (len + 1) >> 1; // 等环网协议以16bit数据宽度基础单位，dat同样需预留足够空间
        if (RnMailboxCmdSend((Uint16 *)dat, len) != 0)
        {
            return RSLT_ERR_COM_SEND;
        }
        else
        {
            return RSLT_SUCCESS;
        }
    }
    else
    {
        return RSLT_ERR_COM_SEND_BUSY;
    }
#else
    if (relay_packet_resp_wr(dat, len) == 0)
    {
        return RSLT_SUCCESS;
    }
    else
    {
        return RSLT_ERR_COM_SEND;
    }
#endif
}

int16_t lc_com_rece(int8_t *dat, uint16_t len, uint16_t *rlen)
{
#if IS_DIRECT_VISIT_ADDR
    len = len >> 1;
    if (RnMailboxCmdReceive((Uint16 *)dat, len, rlen) == 0)
    {
        *rlen = *rlen << 1;
        return RSLT_SUCCESS;
    }
    else
    {
        return RSLT_ERR_COM_RECE_EMPTY;
    }
#else
    if (relay_packet_req_rd(dat, len, rlen) == 0)
    {
        return RSLT_SUCCESS;
    }
    else
    {
        return RSLT_ERR_COM_SEND;
    }
#endif
}
