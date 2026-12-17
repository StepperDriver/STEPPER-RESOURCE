#include "rn_mailbox.h"
#include "d_shm_struct.h"
#include "hal_interface.h"

uint8_t rn_rx_pdu_push_stack(int8_t *data, int8_t region, uint16_t len)
{
    if (len > EN_MAX_PACKET_LEN || len == 0)
    {
        return RNERR_PDUDATASIZE;
    }

    if (region == UDP_MBX_REG)
    {
        PutInPduQue(data, region, len, getMbxRxBufInfo());
    }

    return 0;
}

/// 下面是串口才需要的函数，只是测试的时候用，同时现在不能同时调试和串口用
uint8_t rn_tx_pdu_push_stack(int8_t *data, int8_t region, uint16_t len)
{
    uint8_t ret = 0;

    if (len > EN_MAX_PACKET_LEN || len == 0)
    {
        return RNERR_PDUDATASIZE;
    }

    if (region == UDP_PDU_REG)
    {
        // ret = PutInPduQue(data, region, len, (ST_PACKETBUF_INFO *)&pGS_SHMDATA->AC_TxPduData.Pkt_Info);
    }
    else
    {

    }

    return ret;
}

/*
void rn_pdu_handler(void)
{
    ST_RNDEBUGDATA *tmp;

    if (mData_Mge.DebugInfo.PktAux <= 0) /// mailbox报文和Pdu报文交替传输
    {
        tmp = GetOutOfPduQueue((ST_PACKETBUF_INFO *)&pGS_SHMDATA->Tx_MbxData.Pkt_Info);

        if (tmp != NULL)
        {
            Udp_Send((int8_t *)&tmp->Data, tmp->Info.BIT.Len);

            // if(tmp->Info.BIT.Region==UDP_MBX_RESET_REG)
            //     pGS_SHMDATA->Info_Data.Reset_Ready=1;
        }

        mData_Mge.DebugInfo.PktAux = 2;
    }
    else
    {
        tmp = GetOutOfPduQueue((ST_PACKETBUF_INFO *)&pGS_SHMDATA->MC_TxPduData.Pkt_Info);

        if (tmp != NULL)
        {
            Udp_Send((int8_t *)&tmp->Data, tmp->Info.BIT.Len);
            mData_Mge.DebugInfo.PktAux--;
        }
        else
        {
            mData_Mge.DebugInfo.PktAux = 0;
        }
    }
}
*/

void rn_pdu_handler(void)
{
    int32_t rn_len;
    ST_RNDEBUGDATA *tmp;


    tmp = GetOutOfPduQueue(getMbxTxBufInfo());

    if (tmp != NULL)
    {
        hal_enet_send_data(gdev_group.p_udp,tmp->Data, tmp->Info.BIT.Len);
    }

    tmp = GetOutOfPduQueue(getPlotPdoInfo());

    if (tmp != NULL)
    {
        hal_enet_send_data(gdev_group.p_udp,tmp->Data, tmp->Info.BIT.Len);
    }

    tmp=GetFreeInPduQue(getMbxRxBufInfo());
    
    if(tmp!=NULL)
    {
      rn_len = hal_enet_receive_data(gdev_group.p_udp,tmp->Data,EN_MAX_PACKET_LEN);
      if(rn_len>0)
      {
        CommitInPduQue(UDP_MBX_REG,rn_len,getMbxRxBufInfo());
      }
    }

}

void rn_pdu_init(void)
{
    
}
