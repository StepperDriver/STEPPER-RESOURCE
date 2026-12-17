
#ifndef __LC_RN_LINK_H__
#define __LC_RN_LINK_H__

#include "lc_common.h"

#define		RN_COM_SOFT_VERSION					101									// rn com version of servo driver software


#define		RN_USER_PROTOCOL_DRIVER				0x0000		//gtsd41 and gtsd61 uesd the protocol cmd
//0x10
#define		RN_USER_PROTOCOL_MOTION				0x00FF		//0x0020  which kesai gtsd13 used
#define		RN_USER_PROTOCOL_DEBUG				0x0001
#define		RN_USER_PROTOCOL_PLOT				0x0002

#define		RN_USER_PROTOCOL_PC					0x0010

#define		GT_DRIVER_OVER_RN					0x0100
#define		GT_DRIVER_SCRIPT_OVER_RN			0x0101
#define		GT_MOTION_OVER_RN					0x01FF
#define		CANOPEN_OVER_RN						0x0004
#define		FILE_OVER_RN						0x0008
#define		STREAM_OVER_RN						0x0003
//---------------------------------------------------------------------------------------
#define     ADDR_COM_RN_FPGA_BASE               0x2000  
//offset Address define
//-----------------------------------pdu--------------------------------------------------
#define     ADDR_RN_PDU_TX_CTRL		            0x20                            //pdu Tx control address
#define     ADDR_RN_PDU_RX_CTRL		            0x22                            //pdu Rx control address

#define     ADDR_RN_PDU_TX_STATUS		        0x20                            //pdu Tx status address
#define     ADDR_RN_PDU_RX_STATUS		        0x22                            //pdu Rx status address

#define     ADDR_RN_PDU_TX_WE		            0x40                            //pdu Tx write address
#define     ADDR_RN_PDU_RX_RD		            0x50                            //pdu Rx write address

//-----------------------------------mail----------------------------------------------
#define     ADDR_RN_MAIL_TX_CTRL		        0x21                            //mail Tx control address
#define     ADDR_RN_MAIL_RX_CTRL		        0x23                            //mail Rx control address

#define     ADDR_RN_MAIL_TX_STATUS		        0x21                            //mail Tx status address
#define     ADDR_RN_MAIL_RX_STATUS		        0x23                            //mail Rx status address

#define     ADDR_RN_MAIL_TX_WE		            0x60                            //mail Tx write address
#define     ADDR_RN_MAIL_RX_RD		            0x70                            //mail Rx write address



//------------------------------------------------------------------------------------------
#define     RN_FIFO_ADDR_SIZE		            0xF                             //FiFo size 
#define     MAX_STATION_NUM			            0xff                            //max station number
//------------------------------------------------------------------------------------------

////////////////REG_RN_PDU_TX_CTRL////////////////////////////
typedef struct
{
	Uint16				clr					: 1;                                //only write //write 1 to clear PDU_TX_STATUS all bit
                                                                                //at the same time it can clear all the buffer data of this channel
                                                                                //it must be used in the pdu not send situation
	Uint16				rsvd_bit1to11		: 11;                               //rsvd

	Uint16				active				: 1;                                //only write  used in WAIT_ACTIVE mode,write 1 to start send data once
                                                                                //it will send the all the packet in the buffer until the buffer is empty
	Uint16				data_valid			: 1;                                //only write ,write 1 means a full packet has send to fpga 

	Uint16				model				: 2;                                //only write ,
                                                                                //0=ATUO_END_TX。when FPGA is tx_ing=0，when FPGA receive len's data，
                                                                                //it will send automatic
                                                                                //1=WAIT_ACTIVE。when FPGA is tx_ing=0,when FPGA receive len's data，
                                                                                //it will wait for active signal and then send the data。
                                                                                //2=WAIT_SYNC。when FPGA is tx_ing=0，when FPGA receive len's data，
                                                                                //it will wait for external sync signal and then send the data。
                                                                                //3=ATUO_TX。when FPGA is tx_ing=0，when FPGA receive the first data，
                                                                                //it will start send data。this mode means the dma send speed must be faster than the RN speed
                                                                                //this mode just uses in the little delay situation


	//Uint16				rsvd_bit16to31		: 16;
}REG_RN_PDU_TX_CTRL_BITS;

typedef union 
{	
	REG_RN_PDU_TX_CTRL_BITS bit;
	Uint16 all;

}REG_RN_PDU_TX_CTRL;

////////////////REG_RN_PDU_TX_STATUS////////////////////////////
typedef struct
{
	Uint16				bf_cnt				: 11;                               //read only , buffer used state currently 
	Uint16				rsvd_bit11			: 1;                                //rsvd

	Uint16				underflow			: 1;                                //read only ,when the packet send error
	Uint16				overflow			: 1;                                //read only ,when the buffer overflow, clr can clear

	Uint16				model				: 2;                                //only read ,
                                                                                //0=ATUO_END_TX。when FPGA is tx_ing=0，when FPGA receive len's data，
                                                                                //it will send automatic
                                                                                //1=WAIT_ACTIVE。when FPGA is tx_ing=0,when FPGA receive len's data，
                                                                                //it will wait for active signal and then send the data。
                                                                                //2=WAIT_SYNC。when FPGA is tx_ing=0，when FPGA receive len's data，
                                                                                //it will wait for external sync signal and then send the data。
                                                                                //3=ATUO_TX。when FPGA is tx_ing=0，when FPGA receive the first data，
                                                                                //it will start send data。this mode means the dma send speed must be faster than the RN speed
                                                                                //this mode just uses in the little delay situation

	//Uint16				rsvd_bit16to31		: 16;
}REG_RN_PDU_TX_STATUS_BITS;
typedef union 
{	
	Uint16 all;
	REG_RN_PDU_TX_STATUS_BITS bit;
	
}REG_RN_PDU_TX_STATUS;

////////////////REG_RN_MAIL_TX_CTRL////////////////////////////
typedef struct
{
	Uint16				clr					: 1;                                //only write //write 1 to clear MAIL_TX_STATUS all bit
                                                                                //at the same time it can clear all the buffer data of this channel
                                                                                //it must be used in the pdu not send situation
	Uint16				rsvd_bit1to10		: 10;                               //rsvd

	Uint16				mail_req			: 1;                                //only write,write 1 means request send mailbox data once
	Uint16				rsvd_bit12			: 1;
	Uint16				data_valid			: 1;                                //only write ,write 1 means a full packet has send to fpga 
	
	Uint16				rsvd_bit14to15		: 2;                                //rsvd

	//Uint16				rsvd_bit16to31		: 16;
}REG_RN_MAIL_TX_CTRL_BITS;
typedef union 
{	
	Uint16 all;
	REG_RN_MAIL_TX_CTRL_BITS bit;

}REG_RN_MAIL_TX_CTRL;

////////////////REG_RN_MAIL_TX_STATUS////////////////////////////
typedef struct
{
	Uint16				rsvd_bit0to8		: 9;                                //rsvd
    Uint16              mail_req_ing        : 1;                                //waiting for the requested bus
	Uint16				mail_over			: 1;                                //read only ,mailbox packet has been send to RN

	Uint16				mail_ready			: 1;                                //read only ,get the mailbox  authority, fpga can send
	Uint16				underflow			: 1;                                //read only ,when the packet send error
	Uint16				overflow			: 1;                                //read only ,when the buffer overflow, clr can clear
	Uint16				rsvd_bit14to15		: 2;                                //rsvd

	//Uint16				rsvd_bit16to31		: 16;
}REG_RN_MAIL_TX_STATUS_BITS;
typedef union 
{	
	Uint16 all;
	REG_RN_MAIL_TX_STATUS_BITS bit;

}REG_RN_MAIL_TX_STATUS;

////////////////REG_RN_PDU_RX_CTRL////////////////////////////
typedef	struct
{
	Uint16				clr					: 1;                                //only write //write 1 to clear PDU_RX_STATUS all bit
                                                                                //if the buffer has bad packet(just part of packet left),it can clear the bad packet
	Uint16				rd_over				: 1;                                //only write,write 1 means read full packet has finish once 

	Uint16				rsvd_bit2to15		: 14;                               //rsvd

	//Uint16				rsvd_bit16to31		: 16;
}REG_RN_PDU_RX_CTRL_BITS;
	
typedef union 
{	
	Uint16 all;
	REG_RN_PDU_RX_CTRL_BITS bit;

}REG_RN_PDU_RX_CTRL;

////////////////REG_RN_PDU_RX_STATUS////////////////////////////
typedef	struct
{
	Uint16				bf_cnt				: 11;                               //read only , buffer used state currently 
	Uint16				packet_cnt			: 4;                                //full packet number in the buffer

	Uint16				rsvd_bit15			: 1;

	//Uint16				rsvd_bit16to31		: 16;
}REG_RN_PDU_RX_STATUS_BITS;

typedef union 
{	
	Uint16 all;
	REG_RN_PDU_RX_STATUS_BITS bit;

}REG_RN_PDU_RX_STATUS;

////////////////REG_RN_MAIL_RX_CTRL////////////////////////////
typedef	struct
{
	Uint16				clr					: 1;                                //only write //write 1 to clear MAIL_RX_STATUS all bit
                                                                                //if the buffer has bad packet(just part of packet left),it can clear the bad packet
	
	Uint16				rd_over				: 1;                                //only write,write 1 means read full packet has finish once
                                                                                //at this time the mailbox authority can be release.
	Uint16				rsvd_bit2to15		: 14;                               //rsvd

	//Uint16				rsvd_bit16to31		: 16;
}REG_RN_MAIL_RX_CTRL_BITS;
typedef union 
{	
	Uint16 all;
	REG_RN_MAIL_RX_CTRL_BITS bit;

}REG_RN_MAIL_RX_CTRL;

////////////////REG_RN_MAIL_RX_STATUS////////////////////////////
typedef struct
{
	Uint16				rx_mail_valid		: 1;                                //it means whether it is waiting for the packet need to be receive
	Uint16				rsvd_bit1to15		: 15;                               //rsvd

	//Uint16				rsvd_bit16to31		: 16;
}REG_RN_MAIL_RX_STATUS_BITS;
typedef union 
{	
	Uint16 all;
	REG_RN_MAIL_RX_STATUS_BITS bit;
	
}REG_RN_MAIL_RX_STATUS;

//-----------------------------------------------------------------------------
//cmd define 
#define		RN_LWR		0x0                                                     //logic address write
#define		RN_AWR		0x1                                                     //abs address write
#define		RN_LMWR		0x2                                                     //logic address map write
#define		RN_TCWR		0x3                                                     //packet send cfg address write
#define		RN_LRD		0x4                                                     //logic address read
#define		RN_ARD		0x5                                                     //abs address write
#define		RN_LMRD		0x6                                                     //logic address map read
#define		RN_TCRD		0x7                                                     //packet send cfg address read

//------------------------------------------------------------------------------
//channel define
#define		RN_PCI_CH_ID	1                                                   
#define		RN_FPGA_CH_ID	0
#define		RN_DSP_CH_ID	2

//mailbox read write ask 
#define		RN_PACKET_MAIL_RD_ASK	0
#define		RN_PACKET_MAIL_WR_ASK	1

//mailbox read write respond
#define		RN_PACKET_MAIL_RD_RESP	0
#define		RN_PACKET_MAIL_WR_RESP	1

#define		RN_PACKET_TX_PDU_WR		1
#define		RN_PACKET_RX_PDU_WR		2

//-----------------------------------------------------------------------------
typedef	struct
{
	Uint16 data0;
	Uint16 data1;
	Uint16 data2;
	Uint16 data3;
}RN_DSP_PACKET_HEAD_ALL;

typedef struct
{
	 Uint8 station_type   : 4;////0:主站；1:主显；2：从站
	 Uint8 id_auto_set_en   : 1;
	 Uint8 master_flag    : 1;
	 Uint8 ehmin_close    : 1;
	 Uint8 sample_dir_rev   : 1;
	// Uint8 rsvd_bit7    : 1;
	 Uint8 station_id    : 8;
}DSP_STORE_MSG_BIT;


typedef union
{
	 Uint16 all;
	 DSP_STORE_MSG_BIT bit;
}DSP_STORE_MSG;

///////////////REG_RN_NET_RUN_STATUS//////////////////
typedef struct
{
 Uint16    dc_status     : 2;//00：关闭状态  01：正常状态  10：偏差过大  11：长期错误
 Uint16    sync_on      : 1;//该值只有主站可以操作有效，其他站点修改该值无意义。主站写1使能系统的同步功能。 1：同步正常 0：没有同步
 Uint16    mac_tx_overflow_a  : 1;//1:macport_a发生过读取fifo oveflow错误情况，clr清除

 Uint16    mac_tx_underflow_a : 1;//1:macport_a发生过读取fifo underflow错误情况，clr清除
 Uint16    mac_tx_packet_err_a : 1;//1:mac port_a发生过”组包"错误情况，clr清除
 Uint16    local_id_src    : 1;//该值仅能在本地修改，且在网络没有构建前。0自动分配，1本地分配 0 : auto, 1 : local

 Uint16    offset_calc_rst   : 1;//

 Uint16    rsvd_bit8to9  : 2;

 Uint16    rollback_valid  : 1;

 Uint16    mac_tx_overflow_b : 1;
 Uint16    mac_tx_underflow_b : 1;
 Uint16    mac_tx_packet_err_b : 1;

 Uint16    station_ready  : 1;

 Uint16    master_flag    : 1;//1：表示该站点为主站，否则为从站

}REG_RN_NET_RUN_STATUS_BIT;

typedef union
{
 Uint16 all;
 REG_RN_NET_RUN_STATUS_BIT bit;
}REG_RN_NET_RUN_STATUS;


////////////////REG_RN_SYNC_CYCLE/////////////////////////////
typedef struct
{
 Uint16    sync_cycle    : 16;//只能主站可以修改，其他站点只读。
}REG_RN_SYNC_CYCLE_BIT;


typedef union
{
 Uint16 all;
 REG_RN_SYNC_CYCLE_BIT bit;
}REG_RN_SYNC_CYCLE;


////////////////REG_RN_ONLINE_MSG/////////////////////////////
typedef struct
{
 Uint8    device_id    : 8;//当local_id_src为自动分配时，该值自动分配值，否则该值可写。 当自动分配时，auto_id = 8'hf0;表示还没有分配。

 Uint8    device_num   : 8;//线上站点个数（包括自己）。
}REG_RN_ONLINE_MSG_BIT;

typedef union
{
 Uint16 all;
 REG_RN_ONLINE_MSG_BIT bit;
}REG_RN_ONLINE_MSG;

typedef union
{
	Uint8			des_id				: 8;
	Uint8			src_id				: 8;
}RN_DSP_PACKET_HEAD_ID;	

typedef	struct
{
    ///////////////the fisrt uint16/////////////////////////
	Uint16				        checksum	        : 8;                        // this var isn't used in rx/tx packet, except pdu dma cfg

	RN_DSP_PACKET_HEAD_ID		id;                                             //source or destination id
	///////////////the second uint16/////////////////////////
	Uint16				        len_bit8			: 1;                        //data lenth bit 8
	Uint16				        des_ch				: 3;                        //when dsp response,the user[2:0] and user[5:3]change the position
	Uint16				        src_ch				: 3;                        //user[5:3] accoring to the dsp channel
	Uint16				        mode			    : 1;                        //1：mailbox 0：pdu
	Uint16				        len_low				: 8;                        //data lenth low bit7-0
	///////////////the third uint16////////////////////////
	Uint16				        cmd				    : 3;                        //this cmd is refer to the cmd define
	Uint16				        delta			    : 1;                        //address delta 0:acess the same address,1:acess the address++
	Uint16				        resp_req		    : 1;                        //whether need response, 0:do not need response.1:need response when the cmd is 4,5,6,7,this bit must be 1 
	Uint16				        resp			    : 1;                        //resp state
	Uint16				        num_bit8		    : 1;                        //address times bit8
	Uint16				        resp_ok			    : 1;                        //not use
	Uint16				        num_low			    : 8;                        //address times lowbit7-0
    /////////////the fourth uint16///////////////////////////
	Uint16 				        start_addr;                                     //start address ,low 8bit in the start, high 8bit in the end 
}RN_DSP_PACKET_HEAD_BITS;
			
typedef union 
{	
	RN_DSP_PACKET_HEAD_ALL	    all;
	RN_DSP_PACKET_HEAD_BITS     bit;

}RN_DSP_PACKET_HEAD;

typedef struct
{
	Uint16 flag_priority : 2;//reserved. keep it to 0.
	Uint16 flag_req : 1;//0 : don't not need resp the req ;1 : need resp the resp
	Uint16 flag_retry : 1;
	Uint16 flag_resp : 1;//0 : not resp packet; 1 is resp packet.
	Uint16 flag_resp_ok : 1;
	Uint16 flag_rvs : 10;
	Uint16 len;//total data byte len.
	//Uint16 checksum;//sum of the head and all the data is 0xffff;
	Uint16 index;
	Uint16 t_rx;//the rx packet time, just need the responser to lock the time
	Uint16 t_tx;//the tx packet time, just need the responser to lock the time
	Uint16 data_rvs1;
	Uint16 data_rvs2;
}StRnOverCmdHead;

typedef struct
{
	Uint16 flag_priority : 2;//reserved. keep it to 0.
	Uint16 flag_autor : 1;// 0 : this packet is sent by stream-generator. 1 : this packet is sent by stream-responser.
	Uint16 flag_retry : 1;//
	Uint16 flag_beg : 1;//
	Uint16 flag_last : 1;//
	Uint16 flag_rvs : 10;

	Uint16 len;//total data byte len.
	//uint16 checksum;//sum of the head and all the data is 0xffff;
	Uint16 index_low;//stream index. index the packet index. when the  flag_autor = 0 , index is the packet index, otherwise it means the responser set the index.
	Uint16 index_high;
	Uint16 t_tx;//the tx packet time, just need the stream-generator to lock the time
	Uint16 data_rvs1;
	Uint16 data_rvs2;
}StRnOverStreamHead;

// #define RN_PACKET_HEAD_LENTH            7
// #define RN_STS_SPACE_REDUNDANT          16
//------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// debug define
//-----------------------------------------------------------------------------
// #define COMMAND_DATA_LENGTH sizeof(StRnOverCmdHead)+128+5

// #define		RN_TDebug_MAX_SIZE		((COMMAND_DATA_LENGTH+3)*2+4)               //byte number


// typedef struct
// {
//     int16 CmdID_Axis;                                                           //com cmd id and axis bit15-12 axis bit11-0 cmd id
//     int16 mode;                                                                 //command mode 0:write,1:read
//     int16 return_value;                                                         //return value
//     int16 data[COMMAND_DATA_LENGTH];                                            //command data
// } TDebug;



//-----------------------------------------------------------------------
//funciton declare
// int16 InitialRemoteCmd();
// int16 InitialStation(DSP_STORE_MSG dsp_store_msg);
int16 RnNetInit();

//mail cmd used in background
int16 RnMailboxCmdReceive(Uint16 *dat, Uint16 len, Uint16 *rlen);
int16 RnMailboxCmdSend(Uint16 *dat, Uint16 len);
int16 RnMailReqCmdSendAuthority();
int16 RnMailCheckCmdSendAuthority();

//pdu cmd used in background
//int16 RnPduCmdReceive();
//int16 RnPduCmdSend();

// void RnPduSendWaveDataInit();
// //packet used in interrupt
// int16 RnPduSendWaveData(int16 stationId,int16 channel,Uint16 len,int16* pdata);
//--------------------------------------------------------------------------
// extern RN_DSP_PACKET_HEAD  rn_dsp_packet_head_pdu;                                     //define packet head pdu
// extern RN_DSP_PACKET_HEAD  rn_dsp_packet_head_mail;                                    //define packet head mailbox
// extern RN_DSP_PACKET_HEAD  rn_dsp_packet_head_wave;                                    //define packet head wave pdu use

// extern TDebug   gDebug;
// extern vUint16*  RN_DSP_BASE;
// extern int16    g_log_RnId;                                                              
// extern int16    g_log_RnChannel;
// extern Uint16 	g_log_protocol;
// extern Uint16 	rn_protocol_type;
// extern StRnOverStreamHead	rn_stream_head;
//---------------------------------------------------------------------------
#endif
