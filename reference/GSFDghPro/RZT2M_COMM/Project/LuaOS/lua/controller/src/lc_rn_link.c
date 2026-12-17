
#include "lc_rn_link.h"

#define FPGA_AMB1_ADRR_BASE			0x50000000

volatile Uint16* RN_DSP_BASE 		= (Uint16 *)(FPGA_AMB1_ADRR_BASE+ADDR_COM_RN_FPGA_BASE);    //define Ring net FPGA base address

#define _RN_READ_(address) RN_DSP_BASE[address]
//Modified by zhang.dechong 
//#define _RN_WRITE_(a, b) do{RN_DSP_BASE[a] = b;\
//            __asm volatile (" dsb \n "::: "memory");\
//              }while(0);
#define _RN_WRITE_(a, b)  RN_DSP_BASE[a] = b

RN_DSP_PACKET_HEAD  rn_dsp_packet_head_mail;                                    //define packet head mailbox
// RN_DSP_PACKET_HEAD  rn_dsp_packet_head_wave;                                    //define packet head wave pdu use
StRnOverCmdHead		rn_cmd_head;												//define packet head mailbox head
// StRnOverStreamHead	rn_stream_head;												//define packet head wave pdu head use

Uint16 rn_protocol_type;

// Uint16 g_log_protocol;
// int16  g_log_RnId;                                                              //log rn id for plotwave
// int16  g_log_RnChannel;                                                         //log rn channel for plotware
//-------------------------------------------------------------------------------------------
// be carefull, as the dsp ebiu operation(only rd, until now) can't be interrupt by high level program, 
// so the operation below must do(this fifo address size must larger then one), 
// and also the FPGA must do some patch-code.
int16 RnNetInit()
{
	REG_RN_MAIL_RX_CTRL      ctrl;
    
    ctrl.all 		= 0;
    ctrl.bit.clr 	= 1;
    _RN_WRITE_(ADDR_RN_MAIL_RX_CTRL, ctrl.all);
    
	return 0;
}


int16 RnNetCmdDecode(Uint16 *dat, Uint16 len, Uint16 *rlen)
{
	Uint16 data_num;
	Uint16 length;
	Uint16 rn_check_sum;
	Uint16 i;
	Uint16 index;
	Uint16 check_sum;
	//----------------------------------------------------

	//----------------------------------------------------
	rn_dsp_packet_head_mail.all.data0 = _RN_READ_(ADDR_RN_MAIL_RX_RD + RN_FIFO_ADDR_SIZE -1);
	rn_dsp_packet_head_mail.all.data1 = _RN_READ_(ADDR_RN_MAIL_RX_RD + RN_FIFO_ADDR_SIZE);
	rn_dsp_packet_head_mail.all.data2 = _RN_READ_(ADDR_RN_MAIL_RX_RD + 2);
	rn_dsp_packet_head_mail.all.data3 = _RN_READ_(ADDR_RN_MAIL_RX_RD + 3);

	//aligin 4 byte ,packet_num is short number,because len is num+4,//no

	length		= (rn_dsp_packet_head_mail.bit.len_bit8 << 8) + rn_dsp_packet_head_mail.bit.len_low;//byte_cnt
	data_num 	= (rn_dsp_packet_head_mail.bit.num_bit8 << 8) + rn_dsp_packet_head_mail.bit.num_low;//byte_cnt

	//if the valid byte number + 4 > packet len number ,error
	//if the byte_number is odd then err, and if the packet len is odd, then err too.
	//if the des_id > max id, error
	//if the valid byte num > the buffer size RN_TDebug_MAX_SIZE , err;
	rn_protocol_type = rn_dsp_packet_head_mail.bit.start_addr;
	if ((length & 0x1) ||
		(data_num + 4) > length ||
		(data_num & 0x1) ||
		rn_dsp_packet_head_mail.bit.id.des_id >= MAX_STATION_NUM)
	{
		return -2;
	}

	//change packet_num from  byte number to short

	rn_check_sum 	= 0;
	index 			= 0;
	switch (rn_protocol_type)
	{
	case GT_DRIVER_SCRIPT_OVER_RN:
        if (dat == NULL)
        {
            return -7;
        }
		for (i = 0; i < (sizeof(StRnOverCmdHead) >> 1); i++)//
		{
			((Uint16*)&rn_cmd_head)[i] 	= _RN_READ_(ADDR_RN_MAIL_RX_RD + (index & 0x7));
			index++;
			rn_check_sum 				+= ((Uint16*)&rn_cmd_head)[i];
		}
		if (data_num < sizeof(rn_cmd_head) + rn_cmd_head.len + sizeof(rn_check_sum) || rn_cmd_head.len - sizeof(check_sum) > (len << 1))
		{
			return -3;
		}
		data_num 		= (rn_cmd_head.len - sizeof(check_sum)) >> 1;
		check_sum 		= 0;
        if (data_num > len)
        {
            return -8;
        }
		for (i = 0; i < data_num; i++)
		{
			dat[i] 		= _RN_READ_(ADDR_RN_MAIL_RX_RD + (index & 0x7));
			index++;
			check_sum 					+= dat[i];
		}
        *rlen = data_num;

		check_sum 		+= _RN_READ_(ADDR_RN_MAIL_RX_RD + (index & 0x7));
		index++;
		if (check_sum != 0xFFFF)//check enable
		{
			return -4;
		}
		rn_check_sum 	+= check_sum;
		check_sum 		= _RN_READ_(ADDR_RN_MAIL_RX_RD + (index & 0x7));
		rn_check_sum 	+= check_sum;
		index++;
		if (rn_check_sum != 0xFFFF)//check enable
		{
			return -5;
		}
		break;
	default:
		return -6;
	}
	length = (length >> 1) - 2;//2 words
	//read the fifo empty
	for (; index < length; index++)
	{
		data_num 		= _RN_READ_(ADDR_RN_MAIL_RX_RD + (index & 0x7));
	}

	return 0;
}

int16 RnNetCmdReceive(Uint16 *dat, Uint16 len, Uint16 *rlen)
{
	REG_RN_MAIL_RX_STATUS    sts;
	REG_RN_MAIL_RX_CTRL      ctrl;
	int16 rtn;
    //----------------------------------------------------
	//sts.all     = RN_DSP_BASE[ADDR_RN_MAIL_RX_STATUS];
	sts.all     = _RN_READ_(ADDR_RN_MAIL_RX_STATUS);

    //check MAIL rx status to see whether has packet waiting for receive
	if (sts.bit.rx_mail_valid != 1)
      return -1;
    rtn = RnNetCmdDecode(dat, len, rlen);
	if (rtn)
	{
		ctrl.all 		= 0;
		ctrl.bit.clr 	= 1;
		_RN_WRITE_(ADDR_RN_MAIL_RX_CTRL, ctrl.all);
		//RN_DSP_BASE[ADDR_RN_MAIL_RX_CTRL] = ctrl.all;
		return rtn;
	}
    //-----------------------------------------------------------------------
    //wirte rd_over to finish mailbox receive
    ctrl.all            = 0;
    ctrl.bit.rd_over    = 1;
	_RN_WRITE_(ADDR_RN_MAIL_RX_CTRL, ctrl.all);
	//RN_DSP_BASE[ADDR_RN_MAIL_RX_CTRL] = ctrl.all;

	//////////////////////////////////////////////////////////////////////////
	return 0;
}

int16 RnMailboxCmdReceive(Uint16 *dat, Uint16 len, Uint16 *rlen)
{	
	return RnNetCmdReceive(dat, len, rlen);
}

int16 RnMailReqCmdSendAuthority()
{
    REG_RN_MAIL_TX_CTRL		ctrl;
    //request mailbox send limits of authority

    ctrl.all            	= 0;
	ctrl.bit.mail_req   	= 1;
	_RN_WRITE_(ADDR_RN_MAIL_TX_CTRL, ctrl.all);
    ctrl.bit.mail_req   	= 0;
    
    return 0;
}

int16 RnMailCheckCmdSendAuthority()
{
    int16 i = 0;
    REG_RN_MAIL_TX_STATUS	sts;

   for (i = 0; i < 5; ++i)
   {        
       //read tx state
       sts.all = _RN_READ_(ADDR_RN_MAIL_TX_STATUS);

      //get the authority
		if (sts.bit.mail_req_ing == 0)
		{
			RnMailReqCmdSendAuthority();
			return 1;
		}
		if (sts.bit.mail_ready == 1)
		{
			return 0;
		}
   }
   return 1;
}


int16 RnNetCmdEncode(Uint16 *dat, Uint16 len)
{
	Uint16 i;
	Uint16 lenth;
	Uint16 num;
	Uint16 check_sum;
	Uint16 rn_check_sum;
	//Uint16 index;
	Uint16 data_num;
	//-------------------------------------------------

	//cfg return header
	//----------------------------------------------------------------------------
	//write respond
	rn_dsp_packet_head_mail.bit.resp		= 1;
	//change the channel
	rn_dsp_packet_head_mail.bit.des_ch		= rn_dsp_packet_head_mail.bit.src_ch;

	switch (rn_protocol_type)
	{
	case GT_DRIVER_SCRIPT_OVER_RN:
		if (rn_cmd_head.flag_req == 0)
        {
			return 0;
        }
        if (dat == NULL)
        {
            return -7;
        }
		rn_cmd_head.flag_resp 		= 1;
		rn_cmd_head.flag_resp_ok 	= 1;
        rn_cmd_head.len = (len << 1) + sizeof(check_sum);

		//data byte lenth
		num  = rn_cmd_head.len + sizeof(StRnOverCmdHead) + sizeof(rn_check_sum);//4 head

		rn_dsp_packet_head_mail.bit.num_low  	= (num&0x00ff);
		rn_dsp_packet_head_mail.bit.num_bit8  	= ((num>>8)&0x00ff);
		//aligin 4 byte , so +3 >>2 << 2;
		lenth = (num + 4 + 3) & 0xFFFC;

		rn_dsp_packet_head_mail.bit.len_low  	= (lenth&0x00ff);
		rn_dsp_packet_head_mail.bit.len_bit8 	= ((lenth>>8)&0x00ff);

		//write return header
		_RN_WRITE_(ADDR_RN_MAIL_TX_WE + RN_FIFO_ADDR_SIZE -1, rn_dsp_packet_head_mail.all.data0);
		_RN_WRITE_(ADDR_RN_MAIL_TX_WE + RN_FIFO_ADDR_SIZE, rn_dsp_packet_head_mail.all.data1);
		_RN_WRITE_(ADDR_RN_MAIL_TX_WE + 2, rn_dsp_packet_head_mail.all.data2);
		_RN_WRITE_(ADDR_RN_MAIL_TX_WE + 3, rn_dsp_packet_head_mail.all.data3);

		rn_check_sum = 0xffff;
		for (i = 0; i < (sizeof(StRnOverCmdHead) >> 1); i++)
		{
			_RN_WRITE_(ADDR_RN_MAIL_TX_WE + (i), ((Uint16*)&rn_cmd_head)[i]);
			rn_check_sum 	-= ((Uint16*)&rn_cmd_head)[i];
		}

        //////////////////////////////////////////////////////////////////////////
        data_num 		= (rn_cmd_head.len >> 1) - 1;
        check_sum 		= 0xffff;
        for (i = 0; i < data_num; i++)
        {
            _RN_WRITE_(ADDR_RN_MAIL_TX_WE + (i & 0x7), dat[i]);
            check_sum -= dat[i];
        }
        _RN_WRITE_(ADDR_RN_MAIL_TX_WE + (i & 0x7), check_sum);
        i++;
        //////////////////////////////////////////////////////////////////////////
		rn_check_sum 	-= 0xffff;

		_RN_WRITE_(ADDR_RN_MAIL_TX_WE + (i & 0x7), rn_check_sum);
		i++;
		break;
	default:
		return -1;
		break;
	}
	//append int16; because pci data width is 32bits; align 32bit
	if ((num>>1) & 0x1)
	{
		_RN_WRITE_(ADDR_RN_MAIL_TX_WE + (i & 0x7), 0x0);
		//RN_DSP_BASE[ADDR_RN_MAIL_TX_WE+(i&0x7)] = 0x0;
	}
	return 0;
}

int16 RnNetCmdSend(Uint16 *dat, Uint16 len)
{
    REG_RN_MAIL_TX_STATUS	sts;
	REG_RN_MAIL_TX_CTRL		ctrl;
	Uint16 rtn;
    //-------------------------------------------------

    //if do not need response ,return
	if (rn_dsp_packet_head_mail.bit.resp_req == 0)
	{
		return 2;
	}

    //read tx state
	//_RN_READ_(ADDR_RN_MAIL_TX_STATUS , sts.all);
	//sts.all = RN_DSP_BASE[ADDR_RN_MAIL_TX_STATUS];
	sts.all = _RN_READ_(ADDR_RN_MAIL_TX_STATUS);

    //check status
	ctrl.all = 0;
	if (sts.bit.overflow || sts.bit.underflow)
	{
        //clear status
        ctrl.all        = 0;
		ctrl.bit.clr    = 1;
		_RN_WRITE_(ADDR_RN_MAIL_TX_CTRL, ctrl.all);
		//RN_DSP_BASE[ADDR_RN_MAIL_TX_CTRL] = ctrl.all;
		ctrl.bit.clr    = 0;
        
        sts.all = _RN_READ_(ADDR_RN_MAIL_TX_STATUS);
        
	}
	rtn = RnNetCmdEncode(dat, len);
	if (rtn)
		return rtn;
    //cfg return header
    //-------------------------------------------------------------------------
    //tell fpga the full packet has been send to FPGA
	ctrl.bit.data_valid = 1;
	_RN_WRITE_(ADDR_RN_MAIL_TX_CTRL , ctrl.all);
	//RN_DSP_BASE[ADDR_RN_MAIL_TX_CTRL] = ctrl.all;

    //check status, return last status
	if (sts.bit.overflow || sts.bit.underflow)
      return 1;
	else
      return 0;
}

int16 RnMailboxCmdSend(Uint16 *dat, Uint16 len)
{
	return RnNetCmdSend(dat, len);
}

// void RnPduSendWaveDataInit()
// {
//     Uint16 i;
// 	g_log_RnId        = rn_dsp_packet_head_mail.bit.id.src_id;
// 	g_log_RnChannel   = rn_dsp_packet_head_mail.bit.src_ch;
// 	g_log_protocol	= rn_protocol_type == RN_USER_PROTOCOL_DRIVER ? RN_USER_PROTOCOL_DRIVER : STREAM_OVER_RN;

// 	for(i = 0; i < (sizeof(StRnOverStreamHead)>>1);i++)
// 	{
// 	  ((Uint16*)(&rn_stream_head))[i] = 0;
// 	}
// 	rn_stream_head.flag_beg = 1;
// }

// //----------------------------------------------------------------------------
// int16 RnPduSendWaveData(int16 stationId, int16 channel, Uint16 len, int16* pdata)
// {
//     REG_RN_PDU_TX_STATUS	sts;
// 	REG_RN_PDU_TX_CTRL		ctrl;
// 	Uint16 i; 
//     Uint16 dataLenth;
//     Uint16 packetLenth;
// 	Uint16 checksum;

//     //byte number

// 	dataLenth   = g_log_protocol == STREAM_OVER_RN ? (len << 1) + sizeof(StRnOverStreamHead) + sizeof(checksum) : (len << 1);
//     packetLenth = (dataLenth + 4 + 3) & 0xFFFC;
//     //-------------------------------------------------
//     //read tx state
// 	//_RN_READ_(ADDR_RN_PDU_TX_STATUS , sts.all);
// 	//sts.all     = RN_DSP_BASE[ADDR_RN_PDU_TX_STATUS];
// 	sts.all     = _RN_READ_(ADDR_RN_PDU_TX_STATUS);
	
//     //check status
// 	ctrl.all    = 0;
// 	if (sts.bit.overflow || sts.bit.underflow)
// 	{
//         //clear status
// 		ctrl.bit.clr      	= 1;
// 		_RN_WRITE_(ADDR_RN_PDU_TX_CTRL , ctrl.all);
// 		//RN_DSP_BASE[ADDR_RN_PDU_TX_CTRL]    = ctrl.all;
// 		ctrl.bit.clr   		= 0;
// 	}
	
//     //check space used ,if left space less than packet
//     if ((1024 - sts.bit.bf_cnt) < (dataLenth + (Uint16)RN_PACKET_HEAD_LENTH + (Uint16)RN_STS_SPACE_REDUNDANT))
//     {
//       return 1;
//     }


//     //fill header
//     //----------------------------------------------------------------------------
//     //write respond 
//     rn_dsp_packet_head_wave.bit.id.des_id   = stationId;                        //des station id
//     rn_dsp_packet_head_wave.bit.des_ch      = channel;                          //des station channel
//     rn_dsp_packet_head_wave.bit.src_ch      = 0;                                //src channel ,fpga can add it
//     rn_dsp_packet_head_wave.bit.mode        = 0;                                //pdu
// 	rn_dsp_packet_head_wave.bit.resp		= 0;                                //is not response
// 	rn_dsp_packet_head_wave.bit.resp_req	= 0;                                //do not need response
//     rn_dsp_packet_head_wave.bit.num_bit8    = ((dataLenth)>>8&0x00ff);          //data lenth
//     rn_dsp_packet_head_wave.bit.num_low     = ((dataLenth)&0x00ff);
//     rn_dsp_packet_head_wave.bit.len_low     = (packetLenth&0x00ff);             //packet lenth
//     rn_dsp_packet_head_wave.bit.len_bit8    = ((packetLenth>>8)&0x00ff);
// 	rn_dsp_packet_head_wave.bit.start_addr  = g_log_protocol;

	
	
//     //write return header
// 	_RN_WRITE_(ADDR_RN_PDU_TX_WE + RN_FIFO_ADDR_SIZE - 1 , rn_dsp_packet_head_wave.all.data0);
// 	_RN_WRITE_(ADDR_RN_PDU_TX_WE + RN_FIFO_ADDR_SIZE , rn_dsp_packet_head_wave.all.data1);
// 	_RN_WRITE_(ADDR_RN_PDU_TX_WE + 2 , rn_dsp_packet_head_wave.all.data2);
// 	_RN_WRITE_(ADDR_RN_PDU_TX_WE + 3 , rn_dsp_packet_head_wave.all.data3);
// // 	RN_DSP_BASE[ADDR_RN_PDU_TX_WE + RN_FIFO_ADDR_SIZE]  = rn_dsp_packet_head_wave.all.data0;
// // 	RN_DSP_BASE[ADDR_RN_PDU_TX_WE+1]                    = rn_dsp_packet_head_wave.all.data1;
// // 	RN_DSP_BASE[ADDR_RN_PDU_TX_WE+2]                    = rn_dsp_packet_head_wave.all.data2;
// // 	RN_DSP_BASE[ADDR_RN_PDU_TX_WE+3]                    = rn_dsp_packet_head_wave.all.data3;

// 	if (g_log_protocol == STREAM_OVER_RN)
// 	{
// 		rn_stream_head.flag_autor 	= 0;
// 		((Uint32*)(&rn_stream_head.index_low))[0] = rn_stream_head.flag_beg ? 0 : ((Uint32*)(&rn_stream_head.index_low))[0];
// 		rn_stream_head.len 			= len<<1;
// 		checksum 					= 0xffff;

// 		for (i = 0; i < (sizeof(StRnOverStreamHead) >> 1);i++)
// 		{
// 			checksum -= ((Uint16*)(&rn_stream_head))[i];
// 			_RN_WRITE_(ADDR_RN_PDU_TX_WE + (i&0x7) , ((Uint16*)(&rn_stream_head))[i]);
// 		}
// 		rn_stream_head.flag_beg 	= 0;
// 		((Uint32*)(&rn_stream_head.index_low))[0] += rn_stream_head.len;
// 	}
//     for (i = 0; i < len; i++)
// 	{
// 		checksum -= pdata[i];
// 		_RN_WRITE_(ADDR_RN_PDU_TX_WE + (i & 0x7) , pdata[i]);
// 		//RN_DSP_BASE[ADDR_RN_PDU_TX_WE+(i&0x7)] = pdata[i];
// 	}
// 	if (g_log_protocol == STREAM_OVER_RN)
// 	{
// 		_RN_WRITE_(ADDR_RN_PDU_TX_WE + (i & 0x7) , checksum);
// 		i++;
// 	}
//     //append int16; because pci data width is 32bits; align 32bit
// 	if ((dataLenth >> 1) & 0x1)
// 	{
// 		_RN_WRITE_(ADDR_RN_PDU_TX_WE + (i & 0x7), 0x0);
// 		//RN_DSP_BASE[ADDR_RN_PDU_TX_WE+(i&0x7)] = 0x0;
// 	}
//     //-------------------------------------------------------------------------
//     //tell fpga the full packet has been send to FPGA
// 	ctrl.bit.data_valid                     = 1;
// 	_RN_WRITE_(ADDR_RN_PDU_TX_CTRL, ctrl.all);
// 	//RN_DSP_BASE[ADDR_RN_PDU_TX_CTRL]        = ctrl.all;

//     return 0;
// }
//-------------------------------end-------------------------------------------------------
