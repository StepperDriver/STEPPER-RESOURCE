#include "d_shm_struct.h"
#include "d_shm_api.h"

#define SHARE_MEM_RAM_SECTION  __attribute__((section(".share_mem_ram"))) __attribute__((aligned(4)))

SHARE_MEM_RAM_SECTION volatile struct st_shm g_share_mem;

volatile struct st_shm *pGS_SHMDATA=&g_share_mem;

#define PACKET_QUEUE_ITEM_SIZE    ((uint16_t)sizeof(ST_RNDEBUGDATA))

static uint16_t PacketQueue_BufferBytes(uint16_t item_capacity)
{
    return (uint16_t)(item_capacity * PACKET_QUEUE_ITEM_SIZE);
}

void PacketQueue_Init(ST_PACKETBUF_INFO *pQueue, uint16_t item_capacity)
{
    if (pQueue == NULL)
    {
        return;
    }

    if ((item_capacity == 0U) || (item_capacity > MAX_EN_PKT_QUEUE_SIZE))
    {
        item_capacity = MAX_EN_PKT_QUEUE_SIZE;
    }

    queue_init(&pQueue->queue,
               (uint8_t *)pQueue->St_Data,
               PacketQueue_BufferBytes(item_capacity),
               false);

    pQueue->item_size = PACKET_QUEUE_ITEM_SIZE;
    pQueue->item_capacity = item_capacity;

    pQueue->firstInQueue=0;
    pQueue->lastInQueue=0;
    pQueue->maxQueueSize=MAX_EN_PKT_QUEUE_SIZE;
}

uint16_t PacketQueue_Count(const ST_PACKETBUF_INFO *pQueue)
{
    if (pQueue == NULL)
    {
        return 0U;
    }

    return (uint16_t)(get_queue_count((byte_queue_t *)&pQueue->queue) / PACKET_QUEUE_ITEM_SIZE);
}

uint16_t PacketQueue_FreeBytes(const ST_PACKETBUF_INFO *pQueue)
{
    if (pQueue == NULL)
    {
        return 0U;
    }

    return (uint16_t)get_queue_available_count((byte_queue_t *)&pQueue->queue);
}

uint8_t PacketQueue_Push(ST_PACKETBUF_INFO *pQueue, const int8_t *pData, int8_t region, uint16_t len)
{
    ST_RNDEBUGDATA item;
    RN_DEBUGINFO info;

    if ((pQueue == NULL) || (pData == NULL))
    {
        return RNERR_PDUNOMOREMEMORY;
    }

    if (len > EN_MAX_PACKET_LEN)
    {
        return RNERR_PDUDATASIZE;
    }

    memset(&item, 0, sizeof(item));
    info.ALL = 0U;
    info.BIT.Region = (uint16_t)region;
    info.BIT.Len = len;
    item.Info.ALL = info.ALL;
    memcpy(item.Data, pData, len);

    if (enqueue_bytes(&pQueue->queue, &item, sizeof(item)) != sizeof(item))
    {
        return RNERR_PDUNOMOREMEMORY;
    }

    return 0U;
}

uint8_t PacketQueue_Pop(ST_PACKETBUF_INFO *pQueue, ST_RNDEBUGDATA *pOut)
{
    if ((pQueue == NULL) || (pOut == NULL))
    {
        return RNERR_PDUNOMOREMEMORY;
    }

    if (dequeue_bytes(&pQueue->queue, pOut, sizeof(*pOut)) != sizeof(*pOut))
    {
        return RNERR_PDUNOMOREMEMORY;
    }

    return 0U;
}

void RNMailbox_Init(ST_RNMAILBOX_HDL *pMailbox)
{
    if (pMailbox == NULL)
    {
        return;
    }

    PacketQueue_Init(&pMailbox->Pkt_Info, MAX_EN_MBX_QUEUE_SIZE);
}

void RNPdu_Init(ST_RNPDU_HDL *pPdu)
{
    if (pPdu == NULL)
    {
        return;
    }

    PacketQueue_Init(&pPdu->Pkt_Info, MAX_EN_PDU_QUEUE_SIZE);
}

int16_t QueueByteSize(ST_PACKETBUF_INFO *pQueue, int16_t Que_Size)
{
    uint16_t free_items;

    (void)Que_Size;

    if (pQueue == NULL)
    {
        return 0;
    }

    free_items = (uint16_t)(PacketQueue_FreeBytes(pQueue) / PACKET_QUEUE_ITEM_SIZE);
    return (int16_t)(free_items << 9);
}

uint8_t PutInPduQueByte(int8_t *pPdu, int8_t Region, uint16_t len, ST_PACKETBUF_INFO *pQueue)
{
    return PacketQueue_Push(pQueue, pPdu, Region, len);
}

ST_RNDEBUGDATA * GetOutOfPduQueueByte(ST_PACKETBUF_INFO *pQueue)
{
    static ST_RNDEBUGDATA s_item;

    if (PacketQueue_Pop(pQueue, &s_item) != 0U)
    {
        return NULL;
    }

    return &s_item;
}

const volatile ST_RNMAILBOX_HDL* getMbxRxBufCtl()
{
  return &pGS_SHMDATA->Rx_MbxData;
}

const volatile ST_RNMAILBOX_HDL* getMbxTxBufCtl()
{
  return &pGS_SHMDATA->Tx_MbxData;
}

const volatile ST_RNPDU_HDL* getPlotPdoCtl()
{
  return &pGS_SHMDATA->MC_TxPduData;
}

const volatile ST_PACKETBUF_INFO* getMbxTxBufInfo()
{
  return &pGS_SHMDATA->Tx_MbxData.Pkt_Info;
}

const volatile  ST_PACKETBUF_INFO* getMbxRxBufInfo()
{
  return &pGS_SHMDATA->Rx_MbxData.Pkt_Info;
}

const volatile ST_PACKETBUF_INFO* getPlotPdoInfo()
{
  return &pGS_SHMDATA->MC_TxPduData.Pkt_Info;
}

ST_RNDEBUGDATA * PacketQueue_GetFreeItem(ST_PACKETBUF_INFO *pQueue)
{
    byte_queue_t *q;
    uint16_t item_size;

    if (pQueue == NULL)
    {
        return NULL;
    }

    q = &pQueue->queue;
    item_size = PACKET_QUEUE_ITEM_SIZE;

    if (get_queue_available_count(q) < item_size)
    {
        return NULL;
    }

    if ((q->hwTail % item_size) != 0U)
    {
        return NULL;
    }

    return (ST_RNDEBUGDATA *)((uint8_t *)q->pchBuffer + q->hwTail);
}

uint8_t PacketQueue_CommitFreeItem(ST_PACKETBUF_INFO *pQueue)
{
    byte_queue_t *q;
    uint16_t item_size;

    if (pQueue == NULL)
    {
        return RNERR_PDUNOMOREMEMORY;
    }

    q = &pQueue->queue;
    item_size = PACKET_QUEUE_ITEM_SIZE;

    if (get_queue_available_count(q) < item_size)
    {
        return RNERR_PDUNOMOREMEMORY;
    }

    q->hwTail += item_size;
    if (q->hwTail >= q->hwSize)
    {
        q->hwTail = 0U;
    }

    q->hwLength += item_size;
    q->hwPeekLength += item_size;

    return 0U;
}


int16_t RNPdu_QueueSize(ST_PACKETBUF_INFO *queue,int16_t Que_Size)
{
  int16_t pdu_resize=0;
  if(queue->firstInQueue<=queue->lastInQueue)
  {
    pdu_resize=Que_Size-(queue->lastInQueue-queue->firstInQueue)-1;
  }
  else
  {
    pdu_resize=queue->firstInQueue-queue->lastInQueue-1;
  }
  
  pdu_resize=pdu_resize<<9;
   
  return pdu_resize;
}

//压数据时候，在溢出的情况下，压序号比取序号少一个，取数据的时候，两序号可以相同
//从1开始压数据，0的话不压数据，所以数据空间默认开始的大小就是9
uint8_t PutInPduQue(int8_t *pPdu, int8_t Region,uint16_t len,ST_PACKETBUF_INFO *pQueue)
{
    uint8_t lastInQueue;

    lastInQueue = pQueue->lastInQueue+1;
    if (lastInQueue == pQueue->maxQueueSize)
    {
        // Umbruch der Queue
        lastInQueue = 0;
    }

    if (pQueue->firstInQueue == lastInQueue)
    {
        return RNERR_PDUNOMOREMEMORY;
    }
    
    RN_DEBUGINFO info;
    info.BIT.Region=Region;
    info.BIT.Len=len;
    memcpy(pQueue->St_Data[pQueue->lastInQueue].Data,pPdu,len);
    pQueue->St_Data[pQueue->lastInQueue].Info.ALL=info.ALL;
    pQueue->lastInQueue = lastInQueue;

    return 0;
}

ST_RNDEBUGDATA * GetOutOfPduQueue(ST_PACKETBUF_INFO * pQueue)
{
    ST_RNDEBUGDATA * pMbx;

    if (pQueue->firstInQueue != pQueue->lastInQueue)
    {
        // Queue ist nicht leer
        uint16_t firstInQueue = pQueue->firstInQueue;
        pMbx = &pQueue->St_Data[firstInQueue];
        firstInQueue++;
        pQueue->firstInQueue = firstInQueue;
        
        if (pQueue->firstInQueue == pQueue->maxQueueSize)
        {
            // Umbruch der Queue
            pQueue->firstInQueue = 0;
        }
    }
    else
    {
        pMbx = NULL;
    }

    return pMbx;
}

ST_RNDEBUGDATA * GetFreeInPduQue(ST_PACKETBUF_INFO *pQueue)
{
    uint8_t lastInQueue;

    lastInQueue = pQueue->lastInQueue+1;
    if (lastInQueue == pQueue->maxQueueSize)
    {
        // Umbruch der Queue
        lastInQueue = 0;
    }

    if (pQueue->firstInQueue == lastInQueue)
    {
        return NULL;
    }

    return &pQueue->St_Data[pQueue->lastInQueue];
}

uint8_t CommitInPduQue(int8_t Region,uint16_t len,ST_PACKETBUF_INFO *pQueue)
{
    uint8_t lastInQueue;

    lastInQueue = pQueue->lastInQueue+1;
    if (lastInQueue == pQueue->maxQueueSize)
    {
        // Umbruch der Queue
        lastInQueue = 0;
    }

    if (pQueue->firstInQueue == lastInQueue)
    {
        return RNERR_PDUNOMOREMEMORY;
    }
    
    RN_DEBUGINFO info;
    info.BIT.Region=Region;
    info.BIT.Len=len;
    pQueue->St_Data[pQueue->lastInQueue].Info.ALL=info.ALL;
    pQueue->lastInQueue = lastInQueue;

    return 0;
}
