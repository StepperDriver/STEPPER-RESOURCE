//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	background task 			                                //
//	file				:	BackGround.h												//
//	Description			:	use for background tasks  allocation					    //
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		wang.bin(1420)		|	2016/9/22	|	googoltech		|		2015 - 2020		//
//      change by wang.bin : add alarm code log and write fram
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////
/**************************************************************************************/

#ifndef __BACKGROUND_TASK__
#define __BACKGROUND_TASK__

//--------------------------------------------------------------------------------
//ring net plot used 
#define     RN_PW_BUF_MAX         512                                           //define RN plot buffer 
#define     RN_PW_BUF_LFT         16                                            //if write too fast ,then keep spce left to stop write more,if read too fast, the same as write
#define     RN_PW_PKT_NUM         128                                           //if number reach this num,rn send one packet 128 short 256 byte          
#define     MAIL_CHK_TM_LIM       8000000                                          //check times limit, if exceed this limit ,discard this mail cmd

//define state machine state
typedef enum
{
    MAIL_RECEIVE_AND_REQ  = 0,
    MAIL_CHECK_REQ        = 1,
    MAIL_UNKNOWN_STS      = 100
}MailStS;

//-------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------
typedef enum
{
    RN_NET_COM = 0,
    PC_DEBUG_COM  = 1,
	BOX_COM = 2,
}BG_ComType;

//-------------------------------------------------------------------------------------
//					   define the type of background function structure
//-------------------------------------------------------------------------------------
typedef	struct	bg_bits
{
    Uint16		rst		: 1;												    // software reset mask bit       1:mask 0:unmask(default)
    Uint16		wave	: 1;												    // rn wave pdu send mask bit     1:mask 0:unmask(default)
    Uint16		comtype	: 3;												    // comtype bit                   0:ring net(default)   1:pcdebug
	Uint16		DIV2	: 1;													// wave plot divide			     0/no divide, 1/divide two
	
	Uint16		rsvd	: 10;												    // rsvd
}BG_BITS;

//-------------------------------------------------------------------------------------
//					   define the type of background function union
//-------------------------------------------------------------------------------------
typedef	union
{
	Uint16		all;
	BG_BITS	    bit; 
}tBgFlag;

//-------------------------------------------------------------------------------------
//					   define the type of rst sys structure
//-------------------------------------------------------------------------------------	
typedef struct rst_sys_task
{
 //-----------------------------------------------------------------------------
 //var define
    int16  rst_sys_flag;                                                        //system reset flag 
//-----------------------------------------------------------------------------------
//function pointer     
    void  (* pfInitRstSysTask)(struct rst_sys_task* rst);			            //point to initialize reset system task function
    void  (* pfRstSysTask)(struct rst_sys_task* rst);                           //point to reset system task
}RST_SYS_TASK;


//-------------------------------------------------------------------------------------
//					   define the type of RN pdu send structure
//-------------------------------------------------------------------------------------	
typedef struct rn_plotSend_task
{
//-----------------------------------------------------------------------------------
    int16           buf[RN_PW_BUF_MAX];                                         //now is 2048                                                                
    int16           SdBuf[RN_PW_PKT_NUM];                                       //send packet buffer
    int16           Idx_w;                                                      //buffer write index
    int16           Idx_r;                                                      //buffer read index
    int16           Can_r;                                                      //how many number can be read out
    int16           Can_w;                                                      //how many space left can be write in
    int16           Sync_flg;                                                   //sync frame flag
    int16           sum;                                                        //plot wave number sum
    int16           Idx_tr;                                                     //buffer turnaround index ,this index use to know which varible need turn around to the begin of the buffer
    int16           Tr_flg;                                                     //turnaround flag,this flag means this time need to turn around the index to the begin of the buffer
//-----------------------------------------------------------------------------------
//function pointer     
    void  (* pfInitRnPlotWaveTask)(struct rn_plotSend_task* pw);			    //point to initialize rn plot wave task function
    void  (* pfRnPlotWaveTask)(struct rn_plotSend_task* pw);                    //point to rn plot wave task
     
}RN_PLOT_SEND_TASK;


typedef struct rn_tuning_cmd_task
{
	int16 comEable	;															  //define the close or open, the default value is open
    int16  mailCmdSts;                                                          //define the states in the rn tuning cmd
    Uint32 mailChkTimes;                                                        //check authority times
//-----------------------------------------------------------------------------------
//function pointer     
    void  (* pfInitRnTuningCmdTask)(struct rn_tuning_cmd_task* cmd);			//point to initialize rn tuning cmd task function
    void  (* pfRnTuningCmdTask)(struct rn_tuning_cmd_task* cmd,int16 comtype);  //point to rn tuning cmd task
  
}RN_TUNING_CMD_TASK;

typedef struct bg_manager
{
    //prm
    tBgFlag                 bgMaskFlag;                                         //mask flag                          
    
    RST_SYS_TASK            rstSys;                                             //rst sys task
    RN_PLOT_SEND_TASK       rnPw;                                               //rn plot send task
    RN_TUNING_CMD_TASK      rnTuncmd;                                           //rn tuning cmd task
	RN_TUNING_CMD_TASK      boxTuncmd;                                           //box tuning cmd task
//-----------------------------------------------------------------------------------
//function pointer     
    void  (* pfInitBackGroundHandler)(struct bg_manager* bg);			        //point to initialize rn plot wave task function
    void  (* pfBackGroundHandler)(struct bg_manager* bg);                       //point to rn plot wave task

}BG_MANAGER;

//reset system declare
void InitRstSysTask(RST_SYS_TASK* rst);
void RstSystemTask(RST_SYS_TASK* rst);

//rn plot wave data send pdu task
void InitRnPlotWaveTask(RN_PLOT_SEND_TASK* pw);
void RnPlotWaveTask(RN_PLOT_SEND_TASK* pw);

//rn tuning cmd task
void InitRnTuningCmdTask(RN_TUNING_CMD_TASK* cmd);
void RnTuningCmdTask(RN_TUNING_CMD_TASK* cmd,int16 comtype);

//box tuning cmd task
void InitBoxTuningCmdTask(RN_TUNING_CMD_TASK* cmd);
void BoxTuningCmdTask(RN_TUNING_CMD_TASK* cmd,int16 comtype);

//background handler
void InitBackGroundHandler(BG_MANAGER* bg);
void BackGroundHandler(BG_MANAGER* bg);

extern BG_MANAGER gBgMang;

#endif
