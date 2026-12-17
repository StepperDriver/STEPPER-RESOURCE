//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system tuning Ring Net function interface				//
//	file				:	rn_com.c													//
//	Description			:	use for SERVO system Ring Net communication					//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		wang.bin(1420)	|	2016/12/29	|	googoltech		|		2016 - 2021			//
//      huang.lz(1407)  |	2020/01/10	|	googoltech		|		2020 - 2025			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////
#include "DspCpu.h"
#include "HalHardResRZT2M.h"
#include "rn_com.h"
#include "TuningCmd.h"

#include "inter_slave.h"
#include "inter_access.h"

// 存在FPGA
#define COM_IS_EXIST_FPGA               1

// 指令来源使能
#define COM_TRANS_GLINK_ENABLE          1
#define COM_TRANS_UDP_ENABLE            0 //V150: 暂无以太网UDP通道
#define COM_TRANS_LOCAL_ENABLE          1

// 指令处理使能
#define COM_GENERAL_CMD_ENABLE          1
#define COM_SDO_CMD_ENABLE              1
#define COM_SCRIPT_CMD_ENABLE           1
#define COM_FPGA_CMD_ENABLE             1

// 透传队列模块
#define COM_RELAY_PACKET_ENABLE         1

#if COM_RELAY_PACKET_ENABLE
#include "relay_packet.h"
#endif


#define RNC_SUCCESS                     0
#define RNC_ERROR                       -1
#define RNC_ERR_NO_PACKET               -2
#define RNC_ERR_INVALID_PARAM           -3
#define RNC_ERR_DATA_INCORRECT          -5
#define RNC_ERR_INVALID_PACKET          -4
#define RNC_ERR_SEND_FAILED             -6
#define RNC_ERR_STATION_MISMATCH        -7
#define RNC_ERR_CHANNEL_MISMATCH        -8
#define RNC_ERR_CHECKSUM_ERR            -9
#define RNC_ERR_UNKNOWN_PACKET          -10
#define RNC_ERR_SEND_BUSY               -11
#define RNC_ERR_NOT_READY               -12

#define PCI_IDLE					    (0)
#define PCI_PC_BUSY                     (1)
#define PCI_PC_FINISH                   (2)
#define PCI_DSP_BUSY                    (3)
#define PCI_DSP_FINISH                  (4)

#define CMD_HANDLER_STATUS_IDLE         1
#define CMD_HANDLER_STATUS_PROCESS      2
#define CMD_HANDLER_STATUS_RESPOND      3
#define TRY_TRANS_MAX_CNT               0xFFFE

// #define ADDR_COM_LOCAL_CMD_BASE               	(0x2000) //r688s
// vUint16* RN_DSP_BASE 		= (Uint16 *)(FPGA_AMB1_ADRR_BASE + ADDR_COM_RN_FPGA_BASE);    //define Ring net FPGA base address
// vUint32* LOCAL_DSP_BASE 	= (Uint32 *)(FPGA_AMB1_ADRR_BASE + ADDR_COM_LOCAL_CMD_BASE - 0x80000 + 0x200);    //define local cmd base address

// #define _RN_READ_(address) RN_DSP_BASE[address]
// //#define _RN_WRITE_(a, b) do{RN_DSP_BASE[a] = b;\
// //            __asm volatile (" dsb \n "::: "memory");\
// //              }while(0);
// #define _RN_WRITE_(a, b)  RN_DSP_BASE[a] = b


#define ADDR_COM_LOCAL_CMD_BASE (0x2000 - 0x80000 + 0x200) //r688s

#define ADDR16TO8(addr) ((addr) << 1)
#define ADDR32TO8(addr) ((addr) << 2)

#if COM_IS_EXIST_FPGA
#define _COM_READ16_(addr) (*((vUint16*)(FPGA_AMB1_ADRR_BASE + addr)))
#define _COM_WRITE16_(addr, val) (*((vUint16*)(FPGA_AMB1_ADRR_BASE + addr)) = (val))
#define _COM_READ32_(addr) (*((vUint32*)(FPGA_AMB1_ADRR_BASE + addr)))
#define _COM_WRITE32_(addr, val) (*((vUint32*)(FPGA_AMB1_ADRR_BASE + addr)) = (val))
#else
#define _COM_READ16_(addr) ((Uint16)0)
#define _COM_WRITE16_(addr, val) ((void)0)
#define _COM_READ32_(addr) ((Uint32)0)
#define _COM_WRITE32_(addr, val) ((void)0)
#endif

#define READ_FIFO_DEPTH_MASK        0x07

static int16 s_local_cmd_enable     = 0;

static Uint8 s_local_station_id     = 0xF0; // gLink方式下不使用
static Uint8 s_local_channel        = RN_DSP_CH_ID;

static Uint8 s_pdu_station_id;
static Uint8 s_pdu_channel;
static Uint32 s_pdu_index;


static rn_packet_t s_cmd_packet;
// 为节省内存以及减少拷贝次数，s_general_cmd_packet、s_sdo_cmd_packet与s_cmd_packet共用空间
// static rn_packet_t s_general_cmd_packet;
// static rn_packet_t s_sdo_cmd_packet;
#define s_general_cmd_packet s_cmd_packet
#define s_sdo_cmd_packet s_cmd_packet

static rn_packet_t s_script_cmd_packet;
// 为节省内存，s_fpga_cmd_packet与s_script_cmd_packet共用空间
// static rn_packet_t s_fpga_cmd_packet;
#define s_fpga_cmd_packet s_script_cmd_packet

static rn_packet_t s_pdu_packet;

static Uint16 s_general_cmd_status  = CMD_HANDLER_STATUS_IDLE;
static Uint16 s_sdo_cmd_status      = CMD_HANDLER_STATUS_IDLE;
static Uint16 s_script_cmd_status   = CMD_HANDLER_STATUS_IDLE;
static Uint16 s_fpga_cmd_status     = CMD_HANDLER_STATUS_IDLE;

// int8* g_debug_piont = s_general_cmd_packet.payload.data;
TDebug gDebug; //define pcdebug struct to Get the same results with pcdebug mode



static void ScriptCmdHandler(rn_packet_t* packet_p);
static void SdoCmdHandler(rn_packet_t* packet_p);
static void GeneralCmdHandler(rn_packet_t* packet_p);
static void FpgaCmdHandler(rn_packet_t* packet_p);


Uint8 CalcRingNetHeadCheckSum(Uint8* data)
{
    return (Uint8)(data[0] + data[1] + data[2] + data[3] + data[4]);
}

#if COM_TRANS_UDP_ENABLE
// 检测是否有udp数据包
static Uint16 GetUdpData(int8* data, Uint16 max_len)
{
    int16_t len = udp_pdu_recv((uint8_t*)data);

    return len;
}

static Uint16 SendUdpData(int8* data, Uint16 len)
{
    int32_t rtn;
	rtn = udp_pdu_send((int8_t*)data, len, UDP_MBX_REG);
    if (rtn != 0)
    {
        return 0;
    }

    return len;
}
#endif

#if COM_TRANS_GLINK_ENABLE
static int16 ReceiveGLinkPacket(rn_packet_t* packet_p)
{
	REG_RN_MAIL_RX_STATUS   sts;
	REG_RN_MAIL_RX_CTRL     ctrl;
    RN_DSP_PACKET_HEAD      dsp_head;
    Uint16 num_byte;
    Uint16 len_byte;
    Uint16 len_word;
    Uint16 i;

	sts.all = _COM_READ16_(ADDR_RN_MAIL_RX_STATUS);
    // check MAIL rx status to see whether has packet waiting for receive
	if (sts.bit.rx_mail_valid != 1)
    {
        return RNC_ERR_NO_PACKET;
    }

	dsp_head.all.data0 = _COM_READ16_(ADDR_RN_MAIL_RX_RD + ADDR16TO8(RN_FIFO_ADDR_SIZE - 1));
	dsp_head.all.data1 = _COM_READ16_(ADDR_RN_MAIL_RX_RD + ADDR16TO8(RN_FIFO_ADDR_SIZE));
	dsp_head.all.data2 = _COM_READ16_(ADDR_RN_MAIL_RX_RD + ADDR16TO8(2));
	dsp_head.all.data3 = _COM_READ16_(ADDR_RN_MAIL_RX_RD + ADDR16TO8(3));

    packet_p->rn_head.src_id = dsp_head.bit.id.src_id; // 存储源站点ID，用于发送回包时使用
    memcpy(packet_p->payload_head.all, &dsp_head.all.data1, sizeof(suUserPayloadHead));

	len_byte = (packet_p->payload_head.bit.len_bit8 << 8) + packet_p->payload_head.bit.len_low;
	num_byte = (packet_p->payload_head.bit.num_bit8 << 8) + packet_p->payload_head.bit.num_low;

    // 数据校验
    if (len_byte & 0x1 || num_byte & 0x1 || (num_byte + 4) > len_byte || len_byte > RN_PACKET_DATA_LEN || \
        packet_p->rn_head.src_id >= MAX_STATION_NUM)
    {
		ctrl.all 		= 0;
		ctrl.bit.clr 	= 1;
		_COM_WRITE16_(ADDR_RN_MAIL_RX_CTRL, ctrl.all);

        return RNC_ERR_INVALID_PACKET;
    }

    // 读取数据到packet结构体中
    len_word = (len_byte >> 1) - 2;
    for (i = 0; i < len_word; i++)
    {
        ((Uint16*)packet_p->payload.data)[i] = _COM_READ16_(ADDR_RN_MAIL_RX_RD + ADDR16TO8(i & READ_FIFO_DEPTH_MASK)); // 在某驱动器中FPGA需根据读取不同地址来判断是否读取下一数据
    }

    // wirte rd_over to finish mailbox receive
    ctrl.all            = 0;
    ctrl.bit.rd_over    = 1;
	_COM_WRITE16_(ADDR_RN_MAIL_RX_CTRL, ctrl.all);

    // pc端发送的mode是RN_MODE_MAIL(1)，不清楚为何gLink方式读回来值是RN_MODE_PDU(0)，这里直接赋值
    packet_p->payload_head.bit.mode = RN_MODE_MAIL;

    packet_p->attr.all = 0;
    packet_p->attr.bit.trans_type = PACKET_TRANS_TYPE_GLINK;

    return RNC_SUCCESS;
}

static int16 SendGLinkPacket(rn_packet_t* packet_p)
{
    RN_DSP_PACKET_HEAD      dsp_head;
    REG_RN_MAIL_TX_CTRL		mail_ctrl;
    REG_RN_MAIL_TX_STATUS	mail_sts;
	REG_RN_PDU_TX_CTRL		pdu_ctrl;
    REG_RN_PDU_TX_STATUS	pdu_sts;
    Uint16 num_byte;
    Uint16 len_byte;
    Uint16 len_word;
    Uint16 i;

    memcpy(&dsp_head.all.data1, packet_p->payload_head.all, sizeof(suUserPayloadHead));
    dsp_head.bit.checksum = 0x00;

    // 计算数据长度
    num_byte = (dsp_head.bit.num_bit8 << 8) + dsp_head.bit.num_low;
    len_byte = (num_byte + 4 + 3) & 0xFFFC; // 4字节对齐
    dsp_head.bit.len_low = (len_byte & 0x00FF);
    dsp_head.bit.len_bit8 = ((len_byte >> 8) & 0x00FF);

    if (packet_p->payload_head.bit.mode == RN_MODE_MAIL)
    {
        // 获取发送权限
        mail_ctrl.all            	= 0;
        mail_ctrl.bit.mail_req   	= 1;
        _COM_WRITE16_(ADDR_RN_MAIL_TX_CTRL, mail_ctrl.all);
        mail_sts.all = _COM_READ16_(ADDR_RN_MAIL_TX_STATUS); //read tx state
        if (mail_sts.bit.mail_ready != 1)
        {
            return RNC_ERR_SEND_FAILED;
        }

        // 设置目标站号ID与通道，源站号ID与通道由FPGA自动填充
        dsp_head.bit.id.des_id = packet_p->rn_head.src_id;
        dsp_head.bit.des_ch = dsp_head.bit.src_ch;

        // 设置响应数据包标志位
        dsp_head.bit.resp = 1;

        _COM_WRITE16_(ADDR_RN_MAIL_TX_WE + ADDR16TO8(RN_FIFO_ADDR_SIZE - 1), dsp_head.all.data0);
        _COM_WRITE16_(ADDR_RN_MAIL_TX_WE + ADDR16TO8(RN_FIFO_ADDR_SIZE), dsp_head.all.data1);
        _COM_WRITE16_(ADDR_RN_MAIL_TX_WE + ADDR16TO8(2), dsp_head.all.data2);
        _COM_WRITE16_(ADDR_RN_MAIL_TX_WE + ADDR16TO8(3), dsp_head.all.data3);

        len_word = (len_byte >> 1) - 2;
        for (i = 0; i < len_word; i++)
        {
            _COM_WRITE16_(ADDR_RN_MAIL_TX_WE + ADDR16TO8(i & READ_FIFO_DEPTH_MASK), ((Uint16*)packet_p->payload.data)[i]);
        }

        // tell fpga the full packet has been send to FPGA
        mail_ctrl.all            	= 0;
        mail_ctrl.bit.data_valid    = 1;
        _COM_WRITE16_(ADDR_RN_MAIL_TX_CTRL , mail_ctrl.all);
    }
    else
    {
        pdu_sts.all = _COM_READ16_(ADDR_RN_PDU_TX_STATUS);

        //check status
        if (pdu_sts.bit.overflow || pdu_sts.bit.underflow)
        {
            pdu_ctrl.all        = 0;
            pdu_ctrl.bit.clr    = 1;
            _COM_WRITE16_(ADDR_RN_PDU_TX_CTRL , pdu_ctrl.all);
        }

        //check space used ,if left space less than packet
        if ((1024 - pdu_sts.bit.bf_cnt) < (len_byte + (Uint16)RN_PACKET_HEAD_LENTH + (Uint16)RN_STS_SPACE_REDUNDANT))
        {
            return RNC_ERR_SEND_FAILED;
        }

        // 设置目标站号ID与通道，源站号ID与通道由FPGA自动填充
        dsp_head.bit.id.des_id = s_pdu_station_id;
        dsp_head.bit.des_ch = s_pdu_channel;

        // 清除响应数据包标志位
        dsp_head.bit.resp_req   = 0;
        dsp_head.bit.resp       = 0;

        _COM_WRITE16_(ADDR_RN_PDU_TX_WE + ADDR16TO8(RN_FIFO_ADDR_SIZE - 1), dsp_head.all.data0);
        _COM_WRITE16_(ADDR_RN_PDU_TX_WE + ADDR16TO8(RN_FIFO_ADDR_SIZE), dsp_head.all.data1);
        _COM_WRITE16_(ADDR_RN_PDU_TX_WE + ADDR16TO8(2), dsp_head.all.data2);
        _COM_WRITE16_(ADDR_RN_PDU_TX_WE + ADDR16TO8(3), dsp_head.all.data3);

        len_word = (len_byte >> 1) - 2;
        for (i = 0; i < len_word; i++)
        {
            _COM_WRITE16_(ADDR_RN_PDU_TX_WE + ADDR16TO8(i & READ_FIFO_DEPTH_MASK), ((Uint16*)packet_p->payload.data)[i]);
        }

        // tell fpga the full packet has been send to FPGA
        pdu_ctrl.all            = 0;
        pdu_ctrl.bit.data_valid = 1;
        _COM_WRITE16_(ADDR_RN_PDU_TX_CTRL, pdu_ctrl.all);
    }

    return RNC_SUCCESS;
}
#endif

#if COM_TRANS_UDP_ENABLE
static int16 ReceiveUdpPacket(rn_packet_t* packet_p)
{
    Uint16 num_byte;
    Uint16 len_byte;

    Uint16 packet_len = GetUdpData((int8*)&packet_p->rn_head, sizeof(rn_packet_t) - sizeof(packet_attribute_t) - sizeof(ETHERNET_HEAD));
    if (packet_len == 0)
    {
        return RNC_ERR_NO_PACKET;
    }

    if (packet_len < sizeof(RN_HEAD_FORMAT) + sizeof(suUserPayloadHead)) // 最小包长度校验，接收时不包含以太网头
    {
        return RNC_ERR_INVALID_PACKET;
    }

	len_byte = (packet_p->payload_head.bit.len_bit8 << 8) + packet_p->payload_head.bit.len_low;
	num_byte = (packet_p->payload_head.bit.num_bit8 << 8) + packet_p->payload_head.bit.num_low;

    // 数据校验
    if (packet_len < (sizeof(RN_HEAD_FORMAT) + sizeof(Uint16) + len_byte) || \
        len_byte & 0x1 || num_byte & 0x1 || (num_byte + 4) > len_byte || len_byte > RN_PACKET_DATA_LEN || \
        packet_p->rn_head.src_id >= MAX_STATION_NUM || \
        CalcRingNetHeadCheckSum((Uint8*)&packet_p->rn_head) != packet_p->rn_head.sum)
    {
        return RNC_ERR_INVALID_PACKET;
    }

    // 检测目的地址是否为本地站点或者广播地址
    if (packet_p->rn_head.des_id != s_local_station_id && packet_p->rn_head.des_id != 0xFF)
    {
        return RNC_ERR_STATION_MISMATCH;
    }

    packet_p->attr.all = 0;
    if ((packet_p->payload_head.bit.des_ch & 0x0003) == RN_FPGA_CH_ID)
    {
        // 判断为FPGA通道则将数据包直接透传给FPGA
        packet_p->attr.bit.pass_through = 1;
    }
    else
    {
        // 检测目标通道是否为本地通道
        if ((packet_p->payload_head.bit.des_ch & 0x0003) != s_local_channel)
        {
            return RNC_ERR_CHANNEL_MISMATCH;
        }

        // 高4位为拓展通道，暂不支持
        if ((packet_p->payload_head.bit.start_addr & 0xF000) != 0)
        {
            return RNC_ERR_INVALID_PACKET;
        }
    }
    packet_p->attr.bit.trans_type = PACKET_TRANS_TYPE_UDP;

    return RNC_SUCCESS;
}

static int16 SendUdpPacket(rn_packet_t* packet_p)
{
    Uint16 num_byte;
    Uint16 len_byte;
    Uint16 send_len;
    Uint16 sent_len;

    const ETHERNET_HEAD ethernet_head = {
        .dmac = {0x55, 0x55, 0x55, 0x55, 0x55, 0x55},
        .smac = {0x55, 0x55, 0x55, 0x55, 0x55, 0x55},
        .ethertype = {0x55, 0xD5} // Ethertype for RingNet
    };

    if (packet_p->attr.bit.pass_through == 1)
    {
        // 透传数据包，直接使用原始长度
	    len_byte = (packet_p->payload_head.bit.len_bit8 << 8) + packet_p->payload_head.bit.len_low;
    }
    else
    {
        packet_p->ethernet_head = ethernet_head;
        packet_p->rn_head.ttl = 0;
        packet_p->rn_head.ttlbase = 0xF0;
        packet_p->rn_head.protocolType0 = 0xFF;
        packet_p->rn_head.protocolType1 = 0xFF;

        if (packet_p->payload_head.bit.mode == RN_MODE_MAIL)
        {
            // 设置目标站号ID与通道
            packet_p->rn_head.des_id = packet_p->rn_head.src_id;
            packet_p->rn_head.src_id = s_local_station_id;

            // 设置目标通道
            packet_p->payload_head.bit.des_ch &= 0xFFFC;
            packet_p->payload_head.bit.des_ch |= packet_p->payload_head.bit.src_ch;
            packet_p->payload_head.bit.src_ch = s_local_channel;

            // 设置响应数据包标志位
            packet_p->payload_head.bit.resp		= 1;
        }
        else
        {
            // 设置目标站号ID与通道
            packet_p->rn_head.des_id = s_pdu_station_id;
            packet_p->rn_head.src_id = s_local_station_id;

            // 设置目标通道
            packet_p->payload_head.bit.des_ch &= 0xFFFC;
            packet_p->payload_head.bit.des_ch |= s_pdu_channel;
            packet_p->payload_head.bit.src_ch = s_local_channel;

            // 清除响应数据包标志位
            packet_p->payload_head.bit.resp_req = 0;
            packet_p->payload_head.bit.resp     = 0;
        }

        // 计算校验和
        packet_p->rn_head.sum = CalcRingNetHeadCheckSum((Uint8*)&packet_p->rn_head);

        // 计算数据长度
        num_byte = (packet_p->payload_head.bit.num_bit8 << 8) + packet_p->payload_head.bit.num_low;
        len_byte = (num_byte + 4 + 3) & 0xFFFC; // 4字节对齐
        packet_p->payload_head.bit.len_low = (len_byte & 0x00FF);
        packet_p->payload_head.bit.len_bit8 = ((len_byte >> 8) & 0x00FF);
    }

    send_len = sizeof(ETHERNET_HEAD) + sizeof(RN_HEAD_FORMAT) + sizeof(Uint16) + len_byte;
    sent_len = SendUdpData((int8*)&packet_p->ethernet_head, send_len);
    if (sent_len != send_len)
    {
        return RNC_ERR_SEND_FAILED;
    }

    return RNC_SUCCESS;
}
#endif

#if COM_TRANS_LOCAL_ENABLE
static int16 ReceiveLocalPacket(rn_packet_t* packet_p)
{
    StLocalCmdHead* local_cmd_head_p = (StLocalCmdHead*)&packet_p->payload.local_cmd.head;
    Uint32* buff_dword = (Uint32*)packet_p->payload.data;
    Uint16 num_byte;
	Uint16 i;

    buff_dword[0] = _COM_READ32_(ADDR_COM_LOCAL_CMD_BASE);
    switch (local_cmd_head_p->ctrl)
    {
    case PCI_DSP_BUSY:
		for (i = 0; i < 3; i++)
		{
			buff_dword[0] = _COM_READ32_(ADDR_COM_LOCAL_CMD_BASE);
			if (local_cmd_head_p->ctrl != PCI_DSP_BUSY)
			{
				break;
			}
		}
		if (i == 3)
		{
            _COM_WRITE32_(ADDR_COM_LOCAL_CMD_BASE, (Uint32)PCI_DSP_FINISH | (0 << 16));
			return RNC_ERR_NO_PACKET;
		}
		break;

	case PCI_PC_FINISH:
		break;

	default:
		return RNC_ERR_NO_PACKET;
    }

    if ((local_cmd_head_p->len_word > RN_PACKET_LOCAL_CMD_DATA_LEN >> 1)) //the length err
	{
        _COM_WRITE32_(ADDR_COM_LOCAL_CMD_BASE, (Uint32)PCI_DSP_FINISH | (0 << 16));
		return RNC_ERR_INVALID_PACKET;
	}

    // 读取剩余的数据
    for (i = 1; i <= (local_cmd_head_p->len_word + (sizeof(StLocalCmdHead) >> 1) + 1) >> 1; i++)
	{
		buff_dword[i] = _COM_READ32_(ADDR_COM_LOCAL_CMD_BASE + ADDR32TO8(i));
	}

    _COM_WRITE32_(ADDR_COM_LOCAL_CMD_BASE, (Uint32)PCI_DSP_BUSY | (0 << 16));

    packet_p->payload_head.bit.start_addr = GT_DRIVER_LOCAL_VRITUAL_PROTO;
    num_byte = (local_cmd_head_p->len_word << 1) + sizeof(StLocalCmdHead);
    packet_p->payload_head.bit.num_low = (num_byte & 0x00FF);
    packet_p->payload_head.bit.num_bit8 = ((num_byte >> 8) & 0x00FF);

    packet_p->attr.all = 0;
    packet_p->attr.bit.trans_type = PACKET_TRANS_TYPE_LOCAL;

    return RNC_SUCCESS;
}

static int16 SendLocalPacket(rn_packet_t* packet_p)
{
    StLocalCmdHead* local_cmd_head_p = (StLocalCmdHead*)&packet_p->payload.local_cmd.head;
    Uint32* buff_dword = (Uint32*)packet_p->payload.data;
	Uint16 i;
    Uint32 data_temp;

	data_temp = _COM_READ32_(ADDR_COM_LOCAL_CMD_BASE);
    switch (data_temp & 0x0000FFFF)
	{
	case PCI_DSP_BUSY:
		break;

	default:
		return RNC_ERR_SEND_FAILED;
	}

    for (i = 1; i < (local_cmd_head_p->len_word + (sizeof(StLocalCmdHead) >> 1) + 1) >> 1; i++)
	{
        _COM_WRITE32_(ADDR_COM_LOCAL_CMD_BASE + ADDR32TO8(i), buff_dword[i]);
	}

    _COM_WRITE32_(ADDR_COM_LOCAL_CMD_BASE, buff_dword[0]); //write the statemechine

    return RNC_SUCCESS;
}
#endif

static int16 ReceivePacket(rn_packet_t* packet_p)
{
    int16 rtn = RNC_ERR_NO_PACKET;

#if COM_TRANS_GLINK_ENABLE
    rtn = ReceiveGLinkPacket(packet_p);
    if (rtn == RNC_SUCCESS)
    {
        return RNC_SUCCESS;
    }
#endif

#if COM_TRANS_UDP_ENABLE
    rtn = ReceiveUdpPacket(packet_p);
    if (rtn == RNC_SUCCESS)
    {
        return RNC_SUCCESS;
    }
#endif

#if COM_TRANS_LOCAL_ENABLE
    if (s_local_cmd_enable)
    {
        rtn = ReceiveLocalPacket(packet_p);
        if (rtn == RNC_SUCCESS)
        {
            return RNC_SUCCESS;
        }
    }
#endif

    return rtn;
}

static int16 SendPacket(rn_packet_t* packet_p)
{
    int16 rtn = RNC_SUCCESS;

    switch (packet_p->attr.bit.trans_type)
    {
#if COM_TRANS_GLINK_ENABLE
    case PACKET_TRANS_TYPE_GLINK:
        rtn = SendGLinkPacket(packet_p);
        break;
#endif

#if COM_TRANS_UDP_ENABLE
    case PACKET_TRANS_TYPE_UDP:
        rtn = SendUdpPacket(packet_p);
        break;
#endif

#if COM_TRANS_LOCAL_ENABLE
    case PACKET_TRANS_TYPE_LOCAL:
        if (s_local_cmd_enable)
        {
            rtn = SendLocalPacket(packet_p);
        }
        break;
#endif

    default:
        rtn = RNC_ERR_INVALID_PARAM;
        break;
    }

    return rtn;
}

static int16 PacketDecode(rn_packet_t* packet_p)
{
    suUserPayloadHead* payload_head_p = &packet_p->payload_head;
    Uint16* payload_data_p = (Uint16*)packet_p->payload.data;
    StRnOverCmdHead* cmd_head_p = &packet_p->payload.over_cmd.head;
    Uint16* cmd_data_p = (Uint16*)packet_p->payload.over_cmd.data;
    // StLocalCmdHead* local_cmd_head_p = (StLocalCmdHead*)&packet_p->payload.local_cmd.head;
    Uint16* local_cmd_data_p = (Uint16*)packet_p->payload.local_cmd.data;
    REG_COM_PTH_TX_CTRL_STS pth_tx_cs;
	Uint16 len_byte;
	Uint16 num_byte;
    Uint16 old_check_sum;
    Uint16 check_sum;
    Uint16 calc_num;
    Uint16 i;

    if (packet_p->attr.bit.pass_through == 1)
    {
        // 判断为fpga透传数据包，则将数据包完整地透传给fpga
        pth_tx_cs.all = _COM_READ16_(ADDR_COM_PTH_TX_CTRL_STS);
        if (pth_tx_cs.bit.ready != 1)
        {
            return RNC_ERR_NOT_READY;
        }

	    len_byte = (payload_head_p->bit.len_bit8 << 8) + payload_head_p->bit.len_low;
        calc_num = (sizeof(RN_HEAD_FORMAT) + sizeof(Uint16) + len_byte) >> 1;
        for (i = 0; i < calc_num; i++)
        {
            _COM_WRITE16_(ADDR_COM_PTH_TX_WE + ADDR16TO8(i & READ_FIFO_DEPTH_MASK), ((Uint16*)&packet_p->rn_head)[i]);
        }
        pth_tx_cs.all = 0;
        pth_tx_cs.bit.valid = 1;
        _COM_WRITE16_(ADDR_COM_PTH_TX_CTRL_STS, pth_tx_cs.all);

        return RNC_SUCCESS;
    }

    if (payload_head_p->bit.mode != RN_MODE_MAIL)
    {
        return RNC_ERR_INVALID_PACKET;
    }

    num_byte = (payload_head_p->bit.num_bit8 << 8) + payload_head_p->bit.num_low;
    check_sum = 0;
    switch (payload_head_p->bit.start_addr & 0x0FFF)
    {
	case RN_USER_PROTOCOL_DRIVER:
        if (((TDebug *)payload_data_p)->mode & 0x8)
        {
            calc_num = num_byte >> 1;
            for (i = 0; i < calc_num; i++)
            {
                check_sum += payload_data_p[i];
            }
            if (check_sum != 0xFFFF)
            {
                return RNC_ERR_CHECKSUM_ERR;
            }
        }

        if(s_general_cmd_status == CMD_HANDLER_STATUS_IDLE)
        {
            // memcpy(&s_general_cmd_packet, packet_p, RN_PACKET_TOTAL_HEAD_LEN + num_byte);
            s_general_cmd_status = CMD_HANDLER_STATUS_PROCESS;
            GeneralCmdHandler(&s_general_cmd_packet);
        }
        break;

    case GT_DRIVER_LOCAL_VRITUAL_PROTO:
        calc_num = num_byte >> 1;
        for (i = 0; i < calc_num; i++)
        {
            check_sum += payload_data_p[i];
        }
        if (check_sum != 0xFFFF)
        {
            return RNC_ERR_CHECKSUM_ERR;
        }
        if (((TDebug *)local_cmd_data_p)->mode & 0x8)
        {
            for (i = 0; i < sizeof(StLocalCmdHead) >> 1; i++)
            {
                check_sum -= payload_data_p[i];
            }
            if (check_sum != 0xFFFF)
            {
                return RNC_ERR_CHECKSUM_ERR;
            }
        }
        break;

	case GT_DRIVER_OVER_RN:
        calc_num = (sizeof(StRnOverCmdHead) + cmd_head_p->len + sizeof(Uint16));
        if (num_byte < calc_num || cmd_head_p->len & 0x1)
        {
            return RNC_ERR_INVALID_PACKET;
        }
        calc_num = calc_num >> 1;
        for (i = 0; i < calc_num; i++)
        {
            check_sum += payload_data_p[i];
        }
        if (check_sum != 0xFFFF)
        {
            return RNC_ERR_CHECKSUM_ERR;
        }
        if (((TDebug *)cmd_data_p)->mode & 0x8)
        {
            for (i = 0; i < sizeof(StRnOverCmdHead) >> 1; i++)
            {
                check_sum -= payload_data_p[i];
            }
            check_sum -= payload_data_p[calc_num - 1];
            if (check_sum != 0xFFFF)
            {
                return RNC_ERR_CHECKSUM_ERR;
            }
        }

        if(s_general_cmd_status == CMD_HANDLER_STATUS_IDLE)
        {
            // memcpy(&s_general_cmd_packet, packet_p, RN_PACKET_TOTAL_CMD_HEAD_LEN + cmd_head_p->len);
            s_general_cmd_status = CMD_HANDLER_STATUS_PROCESS;
            GeneralCmdHandler(&s_general_cmd_packet);
        }
        break;

    case STREAM_OVER_RN:
        return RNC_ERR_INVALID_PACKET;

    case CANOPEN_OVER_RN:
        // 由于开发人员对协议不熟悉，对cmd_head_p->len定义以及计算校验和理解有出入，因而存在以下两个问题。
        // 问题1：cmd_head_p->len原意仅表示为数据长度，此处被错误理解为包含了StRnOverCmdHead、数据与校验和的长度；
        // 问题2：上位机以错误方式计算了校验和，跳步计算了StRnOverCmdHead与数据，每参与16位数据校验就间隔16位数据；
        // 有问题版本库以及固件已经发布，为了保持兼容性保留错误处理逻辑。

        // 此处cmd_head_p->len表示包含了StRnOverCmdHead、数据与校验和的长度
        calc_num = cmd_head_p->len;
        if (num_byte < calc_num || cmd_head_p->len & 0x1)
        {
            return RNC_ERR_INVALID_PACKET;
        }
        calc_num = calc_num >> 1;
        for (i = 0; i < calc_num; i++)
        {
            check_sum += payload_data_p[i];
        }

        old_check_sum = 0;
        for (i = 0; i < calc_num - 1; i += 2)
        {
            old_check_sum += payload_data_p[i];
        }
        old_check_sum += payload_data_p[calc_num - 1];

        // 兼容之前错误计算方式的校验和，只有当两种计算方式的校验和都不正确时才返回校验错误
        if (check_sum != 0xFFFF && old_check_sum != 0xFFFF)
        {
            return RNC_ERR_CHECKSUM_ERR;
        }

        if(s_sdo_cmd_status == CMD_HANDLER_STATUS_IDLE)
        {
            // memcpy(&s_sdo_cmd_packet, packet_p, RN_PACKET_TOTAL_CMD_HEAD_LEN + cmd_head_p->len - sizeof(StRnOverCmdHead) - 2 + 4);
            s_sdo_cmd_status = CMD_HANDLER_STATUS_PROCESS;
	        SdoCmdHandler(&s_sdo_cmd_packet);
        }
        break;

	case GT_DRIVER_SCRIPT_OVER_RN:
    case GT_DRIVER_SDO_OVER_RN:
        calc_num = (sizeof(StRnOverCmdHead) + cmd_head_p->len + sizeof(Uint16));
        if (num_byte < calc_num || cmd_head_p->len & 0x1)
        {
            return RNC_ERR_INVALID_PACKET;
        }
        calc_num = calc_num >> 1;
        for (i = 0; i < calc_num; i++)
        {
            check_sum += payload_data_p[i];
        }
        if (check_sum != 0xFFFF)
        {
            return RNC_ERR_CHECKSUM_ERR;
        }

        if((payload_head_p->bit.start_addr & 0x0FFF) == GT_DRIVER_SCRIPT_OVER_RN)
        {
            // memcpy(&s_script_cmd_packet, packet_p, RN_PACKET_TOTAL_CMD_HEAD_LEN + cmd_head_p->len);
#if COM_RELAY_PACKET_ENABLE
            relay_packet_req_wr((int8_t *)packet_p, RN_PACKET_TOTAL_CMD_HEAD_LEN + cmd_head_p->len);
#endif
            ScriptCmdHandler(&s_script_cmd_packet);
        }
        else if ((payload_head_p->bit.start_addr & 0x0FFF) == GT_DRIVER_SDO_OVER_RN)
        {
            if(s_sdo_cmd_status == CMD_HANDLER_STATUS_IDLE)
            {
                // memcpy(&s_sdo_cmd_packet, packet_p, RN_PACKET_TOTAL_CMD_HEAD_LEN + cmd_head_p->len);
                s_sdo_cmd_status = CMD_HANDLER_STATUS_PROCESS;
	            SdoCmdHandler(&s_sdo_cmd_packet);
            }
        }
        break;

    default:
        return RNC_ERR_UNKNOWN_PACKET;
    }

    return RNC_SUCCESS;
}

static int16 PacketEncode(rn_packet_t* packet_p)
{
    Uint16 check_sum;
    Uint16 calc_num;
    Uint16 i;
    suUserPayloadHead* payload_head_p = &packet_p->payload_head;
    Uint16* payload_data_p = (Uint16*)packet_p->payload.data;
    StRnOverCmdHead* cmd_head_p = &packet_p->payload.over_cmd.head;
    Uint16* cmd_data_p = (Uint16*)packet_p->payload.over_cmd.data;
    StLocalCmdHead* local_cmd_head_p = (StLocalCmdHead*)&packet_p->payload.local_cmd.head;
    Uint16* local_cmd_data_p = (Uint16*)packet_p->payload.local_cmd.data;
    StRnOverStreamHead *stream_head_p = &packet_p->payload.over_stream.head;
	Uint16 num_byte;


    check_sum = 0xFFFF;
    switch (payload_head_p->bit.start_addr & 0x0FFF)
    {
    case RN_USER_PROTOCOL_DRIVER:
        if (payload_head_p->bit.mode == RN_MODE_MAIL && ((TDebug *)payload_data_p)->mode & 0x8)
        {
            num_byte = (payload_head_p->bit.num_bit8 << 8) + payload_head_p->bit.num_low;
            calc_num = (num_byte >> 1) - 1;
            for (i = 0; i < calc_num; i++)
            {
                check_sum -= payload_data_p[i];
            }
            payload_data_p[calc_num] = check_sum;
        }
        break;

    case GT_DRIVER_LOCAL_VRITUAL_PROTO:
        num_byte = (local_cmd_head_p->len_word << 1) + sizeof(StLocalCmdHead);

        payload_head_p->bit.num_low = (num_byte & 0x00FF);
        payload_head_p->bit.num_bit8 = ((num_byte >> 8) & 0x00FF);

        calc_num = local_cmd_head_p->len_word - 1;
        for (i = 0; i < calc_num; i++)
        {
            check_sum -= local_cmd_data_p[i];
        }
        if (((TDebug *)local_cmd_data_p)->mode & 0x8)
        {
            local_cmd_data_p[calc_num] = check_sum;
            check_sum = 0x0000;
        }
        else
        {
            check_sum -= local_cmd_data_p[calc_num];
        }

        local_cmd_head_p->ctrl = PCI_DSP_FINISH;
        check_sum -= local_cmd_head_p->ctrl;
        check_sum -= local_cmd_head_p->len_word;
        local_cmd_head_p->check_sum = check_sum;
        break;

	case GT_DRIVER_OVER_RN:
        cmd_head_p->flag_resp 		= 1;
        cmd_head_p->flag_resp_ok 	= 1;

        num_byte = cmd_head_p->len + sizeof(StRnOverCmdHead) + sizeof(Uint16);

        payload_head_p->bit.num_low = (num_byte & 0x00FF);
        payload_head_p->bit.num_bit8 = ((num_byte >> 8) & 0x00FF);

        calc_num = (cmd_head_p->len >> 1) - 1;
        for (i = 0; i < calc_num; i++)
        {
            check_sum -= cmd_data_p[i];
        }
        if (((TDebug *)cmd_data_p)->mode & 0x8)
        {
            cmd_data_p[calc_num] = check_sum;
            check_sum = 0x0000;
        }
        else
        {
            check_sum -= cmd_data_p[calc_num];
        }

        for (i = 0; i < sizeof(StRnOverCmdHead) >> 1; i++)
        {
            check_sum -= payload_data_p[i];
        }
        calc_num = (num_byte >> 1) - 1;
        payload_data_p[calc_num] = check_sum;
        break;

    case STREAM_OVER_RN:
        num_byte = stream_head_p->len + sizeof(StRnOverStreamHead) + sizeof(Uint16);
        payload_head_p->bit.num_low = (num_byte & 0x00FF);
		payload_head_p->bit.num_bit8 = ((num_byte >> 8) & 0x00FF);

        calc_num = (num_byte >> 1) - 1;
        for (i = 0; i < calc_num; i++)
        {
            check_sum -= payload_data_p[i];
        }
        payload_data_p[calc_num] = check_sum;
		break;

    case CANOPEN_OVER_RN:
        cmd_head_p->flag_resp 		= 1;
        cmd_head_p->flag_resp_ok 	= 1;

        // 此处cmd_head_p->len表示包含了StRnOverCmdHead、数据与校验和的长度
        num_byte = cmd_head_p->len;
        payload_head_p->bit.num_low = (num_byte & 0x00FF);
		payload_head_p->bit.num_bit8 = ((num_byte >> 8) & 0x00FF);

        calc_num = (num_byte >> 1) - 1;
        for (i = 0; i < calc_num; i++)
        {
            check_sum -= payload_data_p[i];
        }
        payload_data_p[calc_num] = check_sum;
		break;

    case GT_DRIVER_SCRIPT_OVER_RN:
    case GT_DRIVER_SDO_OVER_RN:
        cmd_head_p->flag_resp 		= 1;
        cmd_head_p->flag_resp_ok 	= 1;

        num_byte = cmd_head_p->len + sizeof(StRnOverCmdHead) + sizeof(Uint16);
        payload_head_p->bit.num_low = (num_byte & 0x00FF);
		payload_head_p->bit.num_bit8 = ((num_byte >> 8) & 0x00FF);

        calc_num = (num_byte >> 1) - 1;
        for (i = 0; i < calc_num; i++)
        {
            check_sum -= payload_data_p[i];
        }
        payload_data_p[calc_num] = check_sum;
        break;

    default:
        return RNC_ERR_INVALID_PARAM;
    }

    return RNC_SUCCESS;
}

static int16 GetUserDataPiont(rn_packet_t* packet_p, int8** data)
{
    switch (packet_p->payload_head.bit.start_addr & 0x0FFF)
    {
    case RN_USER_PROTOCOL_DRIVER:
        *data = (int8*)packet_p->payload.data;
        break;

    case GT_DRIVER_LOCAL_VRITUAL_PROTO:
        *data = (int8*)packet_p->payload.local_cmd.data;
        break;

	case GT_DRIVER_OVER_RN:
        *data = (int8*)packet_p->payload.over_cmd.data;
        break;

    case STREAM_OVER_RN:
        *data = (int8*)packet_p->payload.over_stream.data;
        break;

    case CANOPEN_OVER_RN:
        *data = (int8*)&packet_p->payload.over_cmd.head.data_rvs1;
        break;

    case GT_DRIVER_SCRIPT_OVER_RN:
    case GT_DRIVER_SDO_OVER_RN:
        *data = (int8*)packet_p->payload.over_cmd.data;
        break;

    default:
        return RNC_ERR_INVALID_PARAM;
    }

    return RNC_SUCCESS;
}

static int16 GetUserDataLen(rn_packet_t* packet_p, Uint16* len)
{
    suUserPayloadHead* payload_head_p = &packet_p->payload_head;
    Uint16* payload_data_p = (Uint16*)packet_p->payload.data;
    StRnOverCmdHead* cmd_head_p = &packet_p->payload.over_cmd.head;
    Uint16* cmd_data_p = (Uint16*)packet_p->payload.over_cmd.data;
    StLocalCmdHead* local_cmd_head_p = (StLocalCmdHead*)&packet_p->payload.local_cmd.head;
    StRnOverStreamHead *stream_head_p = &packet_p->payload.over_stream.head;
    Uint16 data_len = 0;

    switch (payload_head_p->bit.start_addr & 0x0FFF)
    {
    case RN_USER_PROTOCOL_DRIVER:
        data_len = (payload_head_p->bit.num_bit8 << 8) + payload_head_p->bit.num_low;
        if (payload_head_p->bit.mode == RN_MODE_MAIL && ((TDebug *)payload_data_p)->mode & 0x8)
        {
            data_len -= sizeof(Uint16);
            if (data_len > RN_PACKET_DATA_LEN - sizeof(Uint16))
            {
                return RNC_ERR_INVALID_PARAM;
            }
        }
        else
        {
            if (data_len > RN_PACKET_DATA_LEN)
            {
                return RNC_ERR_INVALID_PARAM;
            }
        }
        break;

    case GT_DRIVER_LOCAL_VRITUAL_PROTO:
        data_len = local_cmd_head_p->len_word << 1;
        if (data_len > RN_PACKET_LOCAL_CMD_DATA_LEN)
        {
            return RNC_ERR_INVALID_PARAM;
        }
        break;

	case GT_DRIVER_OVER_RN:
        data_len = cmd_head_p->len;
        if (((TDebug *)cmd_data_p)->mode & 0x8)
        {
            data_len -= sizeof(Uint16);
            if (data_len > RN_PACKET_CMD_DATA_LEN - sizeof(Uint16))
            {
                return RNC_ERR_INVALID_PARAM;
            }
        }
        else
        {
            if (data_len > RN_PACKET_CMD_DATA_LEN)
            {
                return RNC_ERR_INVALID_PARAM;
            }
        }
        break;

    case STREAM_OVER_RN:
        data_len = stream_head_p->len;
        if (data_len > RN_PACKET_STREAM_DATA_LEN)
        {
            return RNC_ERR_INVALID_PARAM;
        }
        break;

    case CANOPEN_OVER_RN:
        data_len = cmd_head_p->len - sizeof(StRnOverCmdHead) - 2 + 4;
        if (data_len > RN_PACKET_CMD_DATA_LEN + 4)
        {
            return RNC_ERR_INVALID_PARAM;
        }
        break;

    case GT_DRIVER_SCRIPT_OVER_RN:
    case GT_DRIVER_SDO_OVER_RN:
        data_len = cmd_head_p->len;
        if (data_len > RN_PACKET_CMD_DATA_LEN)
        {
            return RNC_ERR_INVALID_PARAM;
        }
        break;

    default:
        return RNC_ERR_INVALID_PARAM;
    }
    *len = data_len;

    return RNC_SUCCESS;
}

static int16 SetUserDataLen(rn_packet_t* packet_p, Uint16 len)
{
    suUserPayloadHead* payload_head_p = &packet_p->payload_head;
    Uint16* payload_data_p = (Uint16*)packet_p->payload.data;
    StRnOverCmdHead* cmd_head_p = &packet_p->payload.over_cmd.head;
    Uint16* cmd_data_p = (Uint16*)packet_p->payload.over_cmd.data;
    StLocalCmdHead* local_cmd_head_p = (StLocalCmdHead*)&packet_p->payload.local_cmd.head;
    StRnOverStreamHead *stream_head_p = &packet_p->payload.over_stream.head;

    len = (len + 1) & 0xFFFE; // 数据最小单位16位
    switch (payload_head_p->bit.start_addr & 0x0FFF)
    {
    case RN_USER_PROTOCOL_DRIVER:
        if (payload_head_p->bit.mode == RN_MODE_MAIL && ((TDebug *)payload_data_p)->mode & 0x8)
        {
            if (len > RN_PACKET_DATA_LEN - sizeof(Uint16))
            {
                return RNC_ERR_INVALID_PARAM;
            }
            len += sizeof(Uint16);
        }
        else
        {
            if (len > RN_PACKET_DATA_LEN)
            {
                return RNC_ERR_INVALID_PARAM;
            }
        }

        payload_head_p->bit.num_low = (len & 0x00FF);
        payload_head_p->bit.num_bit8 = ((len >> 8) & 0x00FF);
        break;

    case GT_DRIVER_LOCAL_VRITUAL_PROTO:
        if (len > RN_PACKET_LOCAL_CMD_DATA_LEN)
        {
            return RNC_ERR_INVALID_PARAM;
        }

        local_cmd_head_p->len_word = len >> 1;
        break;

	case GT_DRIVER_OVER_RN:
        if (((TDebug *)cmd_data_p)->mode & 0x8)
        {
            if (len > RN_PACKET_CMD_DATA_LEN - sizeof(Uint16))
            {
                return RNC_ERR_INVALID_PARAM;
            }
            len = len + sizeof(Uint16);
        }
        else
        {
            if (len > RN_PACKET_CMD_DATA_LEN)
            {
                return RNC_ERR_INVALID_PARAM;
            }
        }

        cmd_head_p->len = len;
        break;

    case STREAM_OVER_RN:
        if (len > RN_PACKET_STREAM_DATA_LEN)
        {
            return RNC_ERR_INVALID_PARAM;
        }

        stream_head_p->len = len;
        break;

    case CANOPEN_OVER_RN:
        if (len > RN_PACKET_CMD_DATA_LEN + 4)
        {
            return RNC_ERR_INVALID_PARAM;
        }

        cmd_head_p->len = len + sizeof(StRnOverCmdHead) + 2 - 4;
        break;

    case GT_DRIVER_SCRIPT_OVER_RN:
    case GT_DRIVER_SDO_OVER_RN:
        if (len > RN_PACKET_CMD_DATA_LEN)
        {
            return RNC_ERR_INVALID_PARAM;
        }

        cmd_head_p->len = len;
        break;

    default:
        return RNC_ERR_INVALID_PARAM;
    }

    return RNC_SUCCESS;
}

static int16 ReadUserData(rn_packet_t* packet_p, int8* data, Uint16 size, Uint16* len)
{
    int16 rtn;
    int8* user_data = NULL;

    GetUserDataPiont(packet_p, &user_data);
    rtn = GetUserDataLen(packet_p, len);
    if (rtn != RNC_SUCCESS)
    {
        return rtn;
    }

    if (*len > size)
    {
        return RNC_ERR_INVALID_PARAM;
    }
    memcpy(data, user_data, *len);

    return RNC_SUCCESS;
}

static int16 WriteUserData(rn_packet_t* packet_p, int8* data, Uint16 len)
{
    int16 rtn;
    int8* user_data = NULL;

    GetUserDataPiont(packet_p, &user_data);
    rtn = SetUserDataLen(packet_p, len);
    if (rtn != RNC_SUCCESS)
    {
        return rtn;
    }
    memcpy(user_data, data, len);

    return RNC_SUCCESS;
}

static void GeneralCmdHandler(rn_packet_t* packet_p)
{
#if COM_GENERAL_CMD_ENABLE
    static Uint16 s_try_trans_cnt = 0;
    int16 rtn;
    Uint16 len;

    switch (s_general_cmd_status)
    {
        case CMD_HANDLER_STATUS_IDLE:
            s_try_trans_cnt = 0;
            break;

        case CMD_HANDLER_STATUS_PROCESS:
            // rtn = GetUserDataPiont(packet_p, &g_debug_piont);
            rtn = ReadUserData(packet_p, (int8*)&gDebug, sizeof(TDebug), &len); // 因地址不对齐问题不能直接使用指针
            if (rtn != RNC_SUCCESS)
            {
                s_general_cmd_status = CMD_HANDLER_STATUS_IDLE;
                break ;
            }

            gTungComm.pfTuningMessageProcessing(&gTungComm, 0); // RN_NET_COM

            rtn = WriteUserData(packet_p, (int8*)&gDebug, len);
            if (rtn != RNC_SUCCESS)
            {
                s_general_cmd_status = CMD_HANDLER_STATUS_IDLE;
                break ;
            }

            rtn = PacketEncode(packet_p);
            if (rtn == RNC_SUCCESS)
            {
                s_general_cmd_status = CMD_HANDLER_STATUS_RESPOND;
            }
            else
            {
                s_general_cmd_status = CMD_HANDLER_STATUS_IDLE;
                break;
            }

        case CMD_HANDLER_STATUS_RESPOND:
            rtn = SendPacket(packet_p);
            if (rtn == RNC_SUCCESS)
            {
                s_general_cmd_status = CMD_HANDLER_STATUS_IDLE;
            }
            else
            {
                s_try_trans_cnt++;
            }

            if (s_try_trans_cnt >= TRY_TRANS_MAX_CNT)
            {
                s_general_cmd_status = CMD_HANDLER_STATUS_IDLE;
            }
            break;

        default:
            break;
    }
#else
    s_general_cmd_status = CMD_HANDLER_STATUS_IDLE;
#endif
}

static void SdoCmdHandler(rn_packet_t* packet_p)
{
#if COM_SDO_CMD_ENABLE
    static Uint16 s_try_trans_cnt = 0;
    int16 rtn;
    Uint16 len;

    switch (s_sdo_cmd_status)
    {
        case CMD_HANDLER_STATUS_IDLE:
            s_try_trans_cnt = 0;
            break;

        case CMD_HANDLER_STATUS_PROCESS:
            rtn = ReadUserData(packet_p, (int8*)ginter_slave_glink.p_sdo_in, 512, &len);
            if (rtn != RNC_SUCCESS)
            {
                s_sdo_cmd_status = CMD_HANDLER_STATUS_IDLE;
                break ;
            }
            ginter_slave_glink.rsdo_len = len;

            if(ginter_slave_glink.p_sdo_in->head.CO.bits.rsvd == 0)//old 对应CANOPEN_OVER_RN
            {
                //old frame structure handle
                inter_sdo_process(ginter_slave_glink.p_sdo_in->head.opcode,\
                                                        (inter_sdo_structure_t *)(void*)&ginter_slave_glink.p_sdo_in->head.len,
                                                        (inter_sdo_structure_t *)(void*)&ginter_slave_glink.p_sdo_out->head.len,0);

                ginter_slave_glink.p_sdo_out->head.axis_id = ginter_slave_glink.p_sdo_in->head.axis_id;
                ginter_slave_glink.p_sdo_out->head.opcode  = ginter_slave_glink.p_sdo_in->head.opcode;
                ginter_slave_glink.p_sdo_out->head.CO.all  = 0x00;							//clear
                ginter_slave_glink.p_sdo_out->head.CO.bits.cotype = 0x03;
                len     = 24;

                rtn = WriteUserData(packet_p, (int8*)ginter_slave_glink.p_sdo_out, len);
                if (rtn != RNC_SUCCESS)
                {
                    s_sdo_cmd_status = CMD_HANDLER_STATUS_IDLE;
                    break ;
                }
            }
            else if (ginter_slave_glink.p_sdo_in->head.CO.bits.rsvd == 1)//new 对应GT_DRIVER_SDO_OVER_RN
            {
                inter_slaves_sdo_process(&ginter_slave_glink, ginter_slave_glink.p_sdo_in->head.axis_id);

                rtn = WriteUserData(packet_p, (int8*)ginter_slave_glink.p_sdo_out, ginter_slave_glink.p_sdo_out->head.len);
                if (rtn != RNC_SUCCESS)
                {
                    s_sdo_cmd_status = CMD_HANDLER_STATUS_IDLE;
                    break ;
                }
            }
            else
            {
                s_sdo_cmd_status = CMD_HANDLER_STATUS_IDLE;
                break ;
            }

            rtn = PacketEncode(packet_p);
            if (rtn == RNC_SUCCESS)
            {
                s_sdo_cmd_status = CMD_HANDLER_STATUS_RESPOND;
            }
            else
            {
                s_sdo_cmd_status = CMD_HANDLER_STATUS_IDLE;
                break;
            }

        case CMD_HANDLER_STATUS_RESPOND:
            rtn = SendPacket(packet_p);
            if (rtn == RNC_SUCCESS)
            {
                s_sdo_cmd_status = CMD_HANDLER_STATUS_IDLE;
            }
            else
            {
                s_try_trans_cnt++;
            }

            if (s_try_trans_cnt >= TRY_TRANS_MAX_CNT)
            {
                s_sdo_cmd_status = CMD_HANDLER_STATUS_IDLE;
            }
            break;

        default:
            break;
    }
#else
    s_sdo_cmd_status = CMD_HANDLER_STATUS_IDLE;
#endif
}

static void ScriptCmdHandler(rn_packet_t* packet_p)
{
#if COM_SCRIPT_CMD_ENABLE
    static Uint16 s_try_trans_cnt = 0;
    int16 rtn = RNC_ERROR;
    Uint16 rlen;

    switch (s_script_cmd_status)
    {
        case CMD_HANDLER_STATUS_IDLE:
        case CMD_HANDLER_STATUS_PROCESS:
#if COM_RELAY_PACKET_ENABLE
            rtn = relay_packet_resp_rd((int8_t *)packet_p, sizeof(rn_packet_t), &rlen);
#endif
            if (rtn == 0 && rlen == RN_PACKET_TOTAL_CMD_HEAD_LEN + packet_p->payload.over_cmd.head.len)
            {
                rtn = PacketEncode(packet_p);
                if (rtn == RNC_SUCCESS)
                {
                    s_try_trans_cnt = 0;
                    s_script_cmd_status = CMD_HANDLER_STATUS_RESPOND;
                }
            }
            else
            {
                break;
            }

        case CMD_HANDLER_STATUS_RESPOND:
            rtn = SendPacket(packet_p);
            if (rtn == RNC_SUCCESS)
            {
                s_script_cmd_status = CMD_HANDLER_STATUS_IDLE;
            }
            else
            {
                s_try_trans_cnt++;
            }

            if (s_try_trans_cnt >= TRY_TRANS_MAX_CNT)
            {
                s_script_cmd_status = CMD_HANDLER_STATUS_IDLE;
            }
            break;

        default:
            break;
    }
#else
    s_script_cmd_status = CMD_HANDLER_STATUS_IDLE;
#endif
}

static void FpgaCmdHandler(rn_packet_t* packet_p)
{
#if COM_FPGA_CMD_ENABLE
    static Uint16 s_try_trans_cnt = 0;
    REG_COM_PTH_RX_CTRL_STS pth_rx_cs;
    Uint16 len_byte;
	Uint16 calc_num;
    Uint8 check_num;
	Uint16 i;
    int16 rtn;
    Uint16 pre_code[4];

    switch (s_fpga_cmd_status)
    {
        case CMD_HANDLER_STATUS_IDLE:
        case CMD_HANDLER_STATUS_PROCESS:
            // 检查是否有FPGA数据包
            pth_rx_cs.all = _COM_READ16_(ADDR_COM_PTH_RX_CTRL_STS);
            if (pth_rx_cs.bit.valid == 1)
            {
                // 存在有效数据包
                // 检查数据包长度是否在有效范围内
                len_byte = pth_rx_cs.bit.len << 1;
                if (len_byte < RN_PACKET_PROTO_TOTAL_HEAD_LEN + sizeof(pre_code) || \
                    len_byte > (RN_PACKET_PROTO_TOTAL_HEAD_LEN + RN_PACKET_DATA_LEN + sizeof(pre_code)))
                {
                    pth_rx_cs.all = 0;
                    pth_rx_cs.bit.clear = 1;
                    _COM_WRITE16_(ADDR_COM_PTH_RX_CTRL_STS, pth_rx_cs.all);
                    break;
                }

                // 读取前导码
                calc_num = sizeof(pre_code) >> 1;
                for (i = 0; i < calc_num; i++)
                {
                    pre_code[i] = _COM_READ16_(ADDR_COM_PTH_RX_RD + ADDR16TO8(i & READ_FIFO_DEPTH_MASK));
                }

                // 读取整个数据包
                calc_num = (len_byte - sizeof(pre_code)) >> 1;
                for (i = 0; i < calc_num; i++)
                {
                    ((Uint16*)&packet_p->ethernet_head)[i] = _COM_READ16_(ADDR_COM_PTH_RX_RD + ADDR16TO8(i & READ_FIFO_DEPTH_MASK));
                }

                // 校验数据包头信息
                check_num = CalcRingNetHeadCheckSum((Uint8*)&packet_p->rn_head);
                len_byte = (packet_p->payload_head.bit.len_bit8 << 8) + packet_p->payload_head.bit.len_low;
                if (check_num != packet_p->rn_head.sum || len_byte > RN_PACKET_DATA_LEN + 4)
                {
                    pth_rx_cs.all = 0;
                    pth_rx_cs.bit.clear = 1;
                    _COM_WRITE16_(ADDR_COM_PTH_RX_CTRL_STS, pth_rx_cs.all);
                    break;
                }

                // 现固定将FPGA指令透传到UDP通道
                packet_p->attr.bit.trans_type = PACKET_TRANS_TYPE_UDP;
                packet_p->attr.bit.pass_through = 1;

                s_try_trans_cnt = 0;
                s_fpga_cmd_status = CMD_HANDLER_STATUS_RESPOND;
            }
            else
            {
                break;
            }

        case CMD_HANDLER_STATUS_RESPOND:
            rtn = SendPacket(packet_p);
            if (rtn == RNC_SUCCESS)
            {
                s_fpga_cmd_status = CMD_HANDLER_STATUS_IDLE;
            }
            else
            {
                s_try_trans_cnt++;
            }

            if (s_try_trans_cnt >= TRY_TRANS_MAX_CNT)
            {
                s_fpga_cmd_status = CMD_HANDLER_STATUS_IDLE;
            }
            break;

        default:
            break;
    }
#else
    s_fpga_cmd_status = CMD_HANDLER_STATUS_IDLE;
#endif
}

int16 InitialRemoteCmd()
{
	Uint16 station_msg = _COM_READ16_(ADDR_RN_STATION_MSG);
	if (station_msg == 0x3110 || station_msg == 0x3100 || station_msg == 0x3F00) //kesai r688s device.
	{
		s_local_cmd_enable = 1;
	}

    // 初始化SDO指令处理相关的通讯结构体
    inter_slaves_init();
    // 初始化透传脚本指令的通讯队列
#if COM_RELAY_PACKET_ENABLE
    relay_packet_init();
#endif

	return 0;
}

int16 InitialStation(DSP_STORE_MSG dsp_store_msg, Uint16 db_station_msg)
{
	REG_RN_NET_RUN_STATUS status = {0};
	REG_RN_SYNC_CYCLE cycle = {0};
	REG_RN_ONLINE_MSG msg = {0};
    //Uint16 fieldbus_type = *pFPGA_FIELDBUS_TYPY;
    Uint16 fieldbus_type = 0; // V150：FPGA未实现该地址，暂固定为0(=gLinkII)，待FPGA支持后恢复原读取
    Uint8 db_station_id = db_station_msg & 0x00FF;

    if (fieldbus_type == 0) // gLinkII
    {
        if (dsp_store_msg.bit.station_type == 0) //master
        {
            status.all 					= _COM_READ16_(ADDR_RN_NET_RUN_STATUS); //net run status;
            msg.bit.device_id 			= 0;
            _COM_WRITE16_(ADDR_RN_ONLINE_MSG, msg.all); //write reg set id to 0;

            cycle.bit.sync_cycle 		= 125*250; //250us.
            _COM_WRITE16_(ADDR_RN_SYNC_CYCLE, cycle.all);

            status.bit.local_id_src 	= 1; //local
            status.bit.master_flag 		= 1;
            _COM_WRITE16_(ADDR_RN_NET_RUN_STATUS, status.all);

            status.bit.sync_on 			= 1; //open sync
            _COM_WRITE16_(ADDR_RN_NET_RUN_STATUS, status.all);
        }
        else
        {
            status.all 					= _COM_READ16_(ADDR_RN_NET_RUN_STATUS); //net run status;
            msg.bit.device_id 			= dsp_store_msg.bit.station_id;
            _COM_WRITE16_(ADDR_RN_ONLINE_MSG, msg.all); //write reg set id;

            status.bit.local_id_src 	= dsp_store_msg.bit.id_auto_set_en ? 0 : 1;
            status.bit.master_flag 		= 0;
            _COM_WRITE16_(ADDR_RN_NET_RUN_STATUS, status.all);
        }
    }
    else if (fieldbus_type == 1) // Ethercat
    {
        // test暂固定为240
        db_station_id = 240;

        if (db_station_id == 0)
        {
            // TODO: 读取拨码盘设置的站号
            // db_station_id =
        }

        status.all 					= _COM_READ16_(ADDR_RN_NET_RUN_STATUS); //net run status;
        msg.bit.device_id 			= db_station_id;
        _COM_WRITE16_(ADDR_RN_ONLINE_MSG, msg.all); //write reg set id;

        status.bit.local_id_src 	= 1;
        status.bit.master_flag 		= 0;
        _COM_WRITE16_(ADDR_RN_NET_RUN_STATUS, status.all);

        s_local_station_id = db_station_id;

        // TODO: 根据站号设置UDP通讯的IP与MAC地址


    }
    else
    {

    }

    return TRUE;
}

void RnCmdHandler()
{
    int16 rtn;

    FpgaCmdHandler(&s_fpga_cmd_packet);
    ScriptCmdHandler(&s_script_cmd_packet);
    GeneralCmdHandler(&s_general_cmd_packet);
	SdoCmdHandler(&s_sdo_cmd_packet);

	if (s_general_cmd_status == CMD_HANDLER_STATUS_IDLE && \
        s_sdo_cmd_status == CMD_HANDLER_STATUS_IDLE)
    {
        // 只有通用指令与SDO指令都处理完毕，才接收下一条指令
        rtn = ReceivePacket(&s_cmd_packet);
        if (rtn == RNC_SUCCESS)
        {
            PacketDecode(&s_cmd_packet);
        }
    }
}

void RnPduSendWaveDataInit()
{
    memcpy(&s_pdu_packet, &s_cmd_packet, RN_PACKET_TOTAL_HEAD_LEN);
    for (int16 i = 0; i < sizeof(StRnOverStreamHead); i++)
    {
        ((int8*)&s_pdu_packet.payload.over_stream.head)[i] = 0;
    }
    if ((s_pdu_packet.payload_head.bit.start_addr & 0x0FFF) != RN_USER_PROTOCOL_DRIVER)
    {
        s_pdu_packet.payload_head.bit.start_addr &= 0xF000;
        s_pdu_packet.payload_head.bit.start_addr |= STREAM_OVER_RN;
        s_pdu_packet.payload.over_stream.head.flag_beg = 1;
    }
    s_pdu_packet.payload_head.bit.mode = RN_MODE_PDU;
    s_pdu_station_id = s_pdu_packet.rn_head.src_id;
    s_pdu_channel = s_pdu_packet.payload_head.bit.src_ch;
    s_pdu_index = 0;
}

int16 RnPduSendWaveData(Uint16 len, int16* pdata)
{
    int16 rtn;
    suUserPayloadHead* payload_head_p = &s_pdu_packet.payload_head;
    StRnOverStreamHead* rn_stream_head_p = &s_pdu_packet.payload.over_stream.head;
    Uint16 num_byte = len << 1;

    ((Uint32*)&rn_stream_head_p->index_low)[0] = s_pdu_index + num_byte;
    rtn = WriteUserData(&s_pdu_packet, (int8*)pdata, num_byte);
    if (rtn != RNC_SUCCESS)
    {
        return rtn;
    }
    rtn = PacketEncode(&s_pdu_packet);
    if (rtn != RNC_SUCCESS)
    {
        return rtn;
    }
    rtn = SendPacket(&s_pdu_packet);
    if (rtn != RNC_SUCCESS)
    {
        return rtn;
    }

    s_pdu_index += num_byte;
    if ((payload_head_p->bit.start_addr & 0x0FFF) == STREAM_OVER_RN)
    {
        if (rn_stream_head_p->flag_beg == 1)
        {
            rn_stream_head_p->flag_beg = 0;
        }
    }

    return RNC_SUCCESS;
}

