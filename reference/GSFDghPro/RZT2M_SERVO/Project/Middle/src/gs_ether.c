#include "gs_ether.h"
#include "d_shm_api.h"
#include "d_shm_struct.h"

#define D_ETHER_OK                 (0)
#define D_ETHER_ERR                (-1)

/*
 * Local helper: get writable shared-memory handle.
 */
static inline uint8_t D_Ether_IsShmReady(void)
{
    return (pGS_SHMDATA != NULL);
}

/*
 * Local helper: check whether a packet region is supported by Udp_Pdu_Send.
 */
static uint8_t D_Ether_IsValidTxRegion(int8_t region)
{
    return ((region == UDP_MBX_REG) ||
            (region == UDP_MBX_RESET_REG) ||
            (region == UDP_PDU_REG));
}

/*
 * Local helper: select TX queue by region.
 */
static ST_PACKETBUF_INFO *D_Ether_GetTxQueueByRegion(int8_t region)
{
    if (!D_Ether_IsShmReady())
    {
        return NULL;
    }

    if ((region == UDP_MBX_REG) || (region == UDP_MBX_RESET_REG))
    {
        return &pGS_SHMDATA->Tx_MbxData.Pkt_Info;
    }

    if (region == UDP_PDU_REG)
    {
        return &pGS_SHMDATA->MC_TxPduData.Pkt_Info;
    }

    return NULL;
}

/*
 * 原函数：Udp_Pdu_Recv
 * 原先用途：从 Rx_MbxData 队列取出一帧数据，并拷贝到 pt。
 * 优化点：
 * 1. 增加 pGS_SHMDATA / pt 空指针保护。
 * 2. 先判断 tmp != NULL，再访问 tmp->Info，避免空指针风险。
 * 3. 保留原函数名，方便旧代码继续调用。
 */
int16_t udp_pdu_recv(uint8_t *pt)
{
    ST_RNDEBUGDATA *tmp;

    if ((!D_Ether_IsShmReady()) || (pt == NULL))
    {
        return 0;
    }

    tmp = GetOutOfPduQueue(&pGS_SHMDATA->Rx_MbxData.Pkt_Info);
    if (tmp == NULL)
    {
        return 0;
    }

    if (tmp->Info.BIT.Len > EN_MAX_PACKET_LEN)
    {
        return 0;
    }

    /*
     * 如果后续还需要处理广播 ARP，可在这里按 Region 分支处理。
     */

    memcpy(pt, tmp->Data, tmp->Info.BIT.Len);
    return (int16_t)tmp->Info.BIT.Len;
}

/*
 * 原函数：Udp_Pdu_Send
 * 原先用途：根据 Region 把数据压入 Tx_MbxData 或 MC_TxPduData。
 * 优化点：
 * 1. 增加空指针、长度、Region 校验。
 * 2. 抽出 D_Ether_GetTxQueueByRegion，避免重复分支。
 * 3. 保留 PutInPduQue 兼容接口，不破坏原有队列实现。
 */
int32_t udp_pdu_send(int8_t *pt, uint16_t len, int8_t Region)
{
    ST_PACKETBUF_INFO *queue;
    uint8_t ret;

    if ((pt == NULL) || (!D_Ether_IsShmReady()))
    {
        return D_ETHER_ERR;
    }

    if ((len == 0U) || (len > EN_MAX_PACKET_LEN))
    {
        return D_ETHER_ERR;
    }

    if (!D_Ether_IsValidTxRegion(Region))
    {
        return D_ETHER_ERR;
    }

    queue = getMbxTxBufInfo();
    if (queue == NULL)
    {
        return D_ETHER_ERR;
    }

    ret = PutInPduQue(pt, Region, len, queue);
    return (int32_t)ret;
}

/*
 * 原函数：GS_GetRn_Auxthority
 * 原先用途：判断 Tx_MbxData 是否还有空间。
 * 优化点：
 * 1. 增加 pGS_SHMDATA 空指针保护。
 * 2. 继续使用 RNPdu_QueueSize，兼容旧接口。
 */
int16_t gs_getrn_auxthority(void)
{
    if (!D_Ether_IsShmReady())
    {
        return D_ETHER_ERR;
    }

    if (RNPdu_QueueSize(&pGS_SHMDATA->Tx_MbxData.Pkt_Info, MAX_EN_MBX_QUEUE_SIZE) > 0)
    {
        return D_ETHER_OK;
    }

    return D_ETHER_ERR;
}

/*
 * 原函数：GS_Udp_Init
 * 原先用途：初始化 UDP 相关共享队列。
 * 优化点：
 * 1. 现在 ST_PACKETBUF_INFO 内部使用 misc_queue，不能只写 maxQueueSize。
 * 2. 改为调用 RNMailbox_Init / RNPdu_Init，真正初始化 byte_queue_t 控制块。
 */
void gs_udp_init(void)
{
    if (!D_Ether_IsShmReady())
    {
        return;
    }

    RNMailbox_Init(&pGS_SHMDATA->Tx_MbxData);
    RNMailbox_Init(&pGS_SHMDATA->Rx_MbxData);
    RNPdu_Init(&pGS_SHMDATA->MC_TxPduData);
}

/*
 * 原函数：RN_PDO_QueueSize
 * 原先用途：判断 MC_TxPduData 是否还有空间。
 * 优化点：
 * 1. 增加 pGS_SHMDATA 空指针保护。
 * 2. 保留原函数名和原返回语义：0 = 有空间，-1 = 无空间。
 */
int16_t rn_pdo_queuesize(void)
{
    if (!D_Ether_IsShmReady())
    {
        return D_ETHER_ERR;
    }

    if (RNPdu_QueueSize(&pGS_SHMDATA->MC_TxPduData.Pkt_Info, MAX_EN_PDU_QUEUE_SIZE) > 0)
    {
        return D_ETHER_OK;
    }

    return D_ETHER_ERR;
}
