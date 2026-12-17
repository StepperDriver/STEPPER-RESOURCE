/*********************
 *      INCLUDES
 *********************/
#include "relay_packet.h"
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>

#include "rn_com.h"
#include "hal_core_com.h"
/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/
rqueue_header_t *s_req_packets  = NULL;
rqueue_header_t *s_resp_packets = NULL;

rn_packet_t s_script_packet;

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  STATIC FUNCTIONS
 **********************/
static int16_t relay_packet_wr(rqueue_header_t *header, int8_t *dat, uint16_t len)
{
    if (dat == NULL || len > RELAY_PACKET_DATA_LEN)
    {
        return -1; // RSLT_ERR_INVALID_PARAM
    }
    if (len > RELAY_PACKET_DATA_LEN)
    {
        return -2; //RSLT_ERR_NO_DATA;
    }
    if (rqueue_is_full(header))
    {
        return -3; // RSLT_ERR_NO_SPACE
    }
    if (rqueue_wr_dat(header, dat, 1, &len) != 1)
    {
        return -4; // RSLT_ERR_WRITE_DATA
    }

    return 0; // RSLT_SUCCESS
}

static int16_t relay_packet_rd(rqueue_header_t *header, int8_t *dat, uint16_t len, uint16_t *rlen)
{
    uint16_t rddata_len;

    if (dat == NULL)
    {
        return -1; //RSLT_ERR_INVALID_PARAM
    }
    if (rqueue_has_dat(header) != TRUE)
    {
        return -2; //RSLT_ERR_NO_DATA
    }
    rddata_len = rqueue_get_rddata_len(header);
    if (rddata_len > len)
    {
        return -3; //RSLT_ERR_NO_SPACE
    }
    if (rqueue_rd_dat(header, dat, 1, rlen) != 1)
    {
        return -4; //RSLT_ERR_READ_DATA
    }

    return 0; // RSLT_SUCCESS
}

/**********************
 *  GLOBAL FUNCTIONS
 **********************/
void relay_packet_init()
{
    uint8_t *data_ptr;
    uint32_t len;
    hal_device_t *h_dev;
    h_dev = hal_device_find(DEV_NAME_CORE_COM);

    hal_core_get_region_ptr(h_dev,&data_ptr, &len, HAL_CORE_COM_PTR_SCR_TX);
    rqueue_init(&s_req_packets, RELAY_PACKET_DATA_LEN, RELAY_PACKET_BUFF_SIZE, RQUEUE_TYPE_NON_FIXED_LEN, data_ptr);

    hal_core_get_region_ptr(h_dev,&data_ptr, &len, HAL_CORE_COM_PTR_SCR_RX);
    rqueue_init(&s_resp_packets, RELAY_PACKET_DATA_LEN, RELAY_PACKET_BUFF_SIZE, RQUEUE_TYPE_NON_FIXED_LEN, data_ptr);


}

int16_t relay_packet_req_wr(int8_t *dat, uint16_t len)
{
    return relay_packet_wr(s_req_packets, dat, len);
}

int16_t relay_packet_req_rd(int8_t *dat, uint16_t len, uint16_t *rlen)
{
    int16_t rtn;
    uint16_t real_len;

    rtn = relay_packet_rd(s_req_packets, (int8_t *)&s_script_packet, len + RN_PACKET_TOTAL_CMD_HEAD_LEN, &real_len);
    if (rtn == 0 && real_len > RN_PACKET_TOTAL_CMD_HEAD_LEN)
    {
        *rlen = real_len - RN_PACKET_TOTAL_CMD_HEAD_LEN;
        memcpy(dat, s_script_packet.payload.over_cmd.data, *rlen);
    }

    return rtn;
}

int16_t relay_packet_resp_wr(int8_t *dat, uint16_t len)
{
    if (dat == NULL)
    {
        return -1; // RSLT_ERR_INVALID_PARAM
    }
    memcpy(s_script_packet.payload.over_cmd.data, dat, len);
    len = (len + 1) & 0xFFFE; // 等环网协议以16bit数据宽度基础单位
    s_script_packet.payload.over_cmd.head.len = len;
    return relay_packet_wr(s_resp_packets, (int8_t *)&s_script_packet, s_script_packet.payload.over_cmd.head.len + RN_PACKET_TOTAL_CMD_HEAD_LEN);
}

int16_t relay_packet_resp_rd(int8_t *dat, uint16_t len, uint16_t *rlen)
{
    return relay_packet_rd(s_resp_packets, dat, len, rlen);
}
