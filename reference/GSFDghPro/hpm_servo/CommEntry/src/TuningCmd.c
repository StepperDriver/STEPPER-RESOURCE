//=========================================================================================================
// project		:	servo system tuning message process
// File			:	TuningCmd.c
// discription	:	use in servo system tuning message prcess
//
//---------------------------------------------------------------------------------------------------------
// programmer	:	liu.g
// date			:	2015/10/28
// copyright(C)	:	googoltech	(2016-2020)
//=========================================================================================================

#include	"SevObjMang.h"
#include	"SevTaskSched.h"
#include    "spiFramOpt.h"
#include    "BackGround.h"
#include	"BackGroundTask.h"
#include	"ServoApp.h"
#include    "rn_com.h"
#include    "SevObjDictTbl.h"
#include	"TuningCmd.h"
#include 	"Kernel.h"
#include    "hal_interface.h"

#include "inter_slave.h"
#include "app_virtual_memory.h"
TUNG_COMM		gTungComm;


//*********************************************************************************************************
//*                         INITIALIZATION OF TUNING MESSAGE PROCESS VARIABLE OR FUNCTION
//*
//* Description: This function is used to initialize message process variable of function
//*
//*
//* Arguments  : TUNG_COMM
//*
//* Returns    : 1/call success,0/fall
//*********************************************************************************************************
int16	TpiInitTuningMessageProcessModule(TUNG_COMM * m_comm)								// Init tuning message process function
{
  	m_comm->cmd_flag.all			=	(Uint16)(*pFPGA_TUNING_ACP_FLAG);
	m_comm->cmd_flag.bit.ACPT		=	0;
	m_comm->cmd_flag.bit.RETN		=	0;
	*pFPGA_TUNING_ACP_FLAG			=	m_comm->cmd_flag.all;

  	m_comm->pfInitTuningMessageProcessModule					=	TpiInitTuningMessageProcessModule;
	m_comm->pfTuningMessageProcessing							=	TpiTuningMessageProcessing;

//---------------------------------------------------------------------------------------------------------
  	m_comm->pfTuningMessagePump[SERVO_EN_COMM]					=	MpiServoEnable;
	m_comm->pfTuningMessagePump[SERVO_TASK_COMM]				=	MpiServoTaskMode;
	m_comm->pfTuningMessagePump[MIX_MODE_COMM]					=	MpiMixMode;
//---------------------------------------------------------------------------------------------------------
	m_comm->pfTuningMessagePump[WR_16BIT_COMM]					=	MpiWr16BitByAdr;
	m_comm->pfTuningMessagePump[WR_32BIT_COMM]					=	MpiWr32BitByAdr;
	m_comm->pfTuningMessagePump[WR_64BIT_COMM]					=	MpiWr64BitByAdr;
//---------------------------------------------------------------------------------------------------------
	m_comm->pfTuningMessagePump[ID_REF_WR_COMM]					=	MpiIdRefWr;
	m_comm->pfTuningMessagePump[IQ_REF_WR_COMM]					=	MpiIqRefWr;
	m_comm->pfTuningMessagePump[SPD_REF_WR_COMM]				=	MpiSpdRefWr;
	m_comm->pfTuningMessagePump[PRE_REF_WR_COMM]				=	MpiPreRefWr;
	m_comm->pfTuningMessagePump[UD_REF_WR_COMM]					=	MpiUdRefWr;
	m_comm->pfTuningMessagePump[UQ_REF_WR_COMM]					=	MpiUqRefWr;
	m_comm->pfTuningMessagePump[UA_REF_WR_COMM]					=	MpiUaRefWr;
	m_comm->pfTuningMessagePump[UB_REF_WR_COMM]					=	MpiUbRefWr;
	m_comm->pfTuningMessagePump[UC_REF_WR_COMM]					=	MpiUcRefWr;
	m_comm->pfTuningMessagePump[POS_ADJ_IREF_COMM]				=	MpiPosAdjRefWr;
	m_comm->pfTuningMessagePump[POS_REF_WR_COMM]				=	MpiPosRefWr;
//---------------------------------------------------------------------------------------------------------
	m_comm->pfTuningMessagePump[FND_CURR_WR_COMM]				=	MpiFndCurrWr;
	m_comm->pfTuningMessagePump[FNQ_CURR_WR_COMM]				=	MpiFnqCurrWr;
	m_comm->pfTuningMessagePump[TID_CURR_WR_COMM]				=	MpiTidCurrWr;
	m_comm->pfTuningMessagePump[TIQ_CURR_WR_COMM]				=	MpiTiqCurrWr;
//---------------------------------------------------------------------------------------------------------
	m_comm->pfTuningMessagePump[FN_VEL_WR_COMM]					=	MpiFnVelWr;
	m_comm->pfTuningMessagePump[TI_VEL_WR_COMM]					=	MpiTiVelWr;
	m_comm->pfTuningMessagePump[ABS_LIM_VEL_WR_COMM]			=	MpiAbsLimVelWr;
	m_comm->pfTuningMessagePump[POS_LIM_VEL_WR_COMM]			=	MpiPosLimVelWr;
	m_comm->pfTuningMessagePump[NEG_LIM_VEL_WR_COMM]			=	MpiNegLimVelWr;
//---------------------------------------------------------------------------------------------------------
	m_comm->pfTuningMessagePump[FN_POS_WR_COMM]					=	MpiFnPosWr;
	m_comm->pfTuningMessagePump[ABS_LIM_POS_WR_COMM]			=	MpiAbsLimPosWr;
	m_comm->pfTuningMessagePump[POS_LIM_POS_WR_COMM]			=	MpiPosLimPosWr;
	m_comm->pfTuningMessagePump[NEG_LIM_POS_WR_COMM]			=	MpiNegLimPosWr;
	m_comm->pfTuningMessagePump[KGA_FF_POS_WR_COMM]				=	MpiKgaFfdPosWr;
	m_comm->pfTuningMessagePump[KGV_FF_POS_WR_COMM]				=	MpiKgvFfdPosWr;
	m_comm->pfTuningMessagePump[TFA_FF_POS_WR_COMM]				=	MpiTfaFfdPosWr;
	m_comm->pfTuningMessagePump[TFV_FF_POS_WR_COMM]				=	MpiTfvFfdPosWr;
//---------------------------------------------------------------------------------------------------------
	m_comm->pfTuningMessagePump[WAVE_BUF_SET_WR_COMM]			=	MpiWaveBufSet;
	m_comm->pfTuningMessagePump[WR_FRAM_16BIT_COMM]			    =	MpiFramWr16BitByAdr;
	m_comm->pfTuningMessagePump[WR_FRAM_32BIT_COMM]			    =	MpiFramWr32BitByAdr;
	m_comm->pfTuningMessagePump[WR_FRAM_64BIT_COMM]			    =	MpiFramWr64BitByAdr;
  	m_comm->pfTuningMessagePump[WR_SPI_FLASH_COMM]			    =	MpiSpiFlashWr;
	m_comm->pfTuningMessagePump[SPI_ERASE_FLASH_COMM]			=	MpiSpiEraseFlash;
	m_comm->pfTuningMessagePump[INTERRUPT_SWITCH_COMM]			=   MpiInterruptSwitch;
    m_comm->pfTuningMessagePump[GET_DRV_VAR_INFO_COMM]          =   MpiDrvInfoWr;
    m_comm->pfTuningMessagePump[RESET_SYSTEM_COMM]              =   MpiResetSystem;
    m_comm->pfTuningMessagePump[CHECK_RESET_FINISH_COMM]        =   MpiCheckResetFinish;
    m_comm->pfTuningMessagePump[RD_PROCESSOR_VER_COMM]          =   MpiRdDspVersion;
    m_comm->pfTuningMessagePump[ALARM_CLEAR_COMM]               =   MpiClrAlram;
    m_comm->pfTuningMessagePump[RD_ALARM_LOG_CODE_COM]          =   MpiRdAlarmCodeLog;
    m_comm->pfTuningMessagePump[RD_ALARM_LOG_TIMES_COM]         =   MpiRdAlarmTimesLog;
//---------------------------------------------------------------------------------------------------------
	m_comm->pfTuningMessagePump[FN_SEC_VEL_WR_COMM]				=	MpiFnSecVelWr;
	m_comm->pfTuningMessagePump[TI_SEC_VEL_WR_COMM]				=	MpiTiSecVelWr;
	m_comm->pfTuningMessagePump[FN_SEC_POS_WR_COMM]				=	MpiFnSecPosWr;
//---------------------------------------------------------------------------------------------------------
	m_comm->pfTuningMessagePump[OUT_BRAKE_RELEASE_COMM]					=	MpiOutBkRelease;

	m_comm->pfTuningMessagePump[VEL_CTL_MUTI_SEG_COMM]					=	MpiVctlMutiSegMode;
	m_comm->pfTuningMessagePump[VEL_CTL_PI_SW_TIM]						=	MpiVctlPiSwTim;
	m_comm->pfTuningMessagePump[VEL_CTL_PI_SW_USPD]						=	MpiVctlSwUpperSpd;
	m_comm->pfTuningMessagePump[VEL_CTL_PI_SW_LSPD]						=	MpiVctlSwLowerSpd;

	m_comm->pfTuningMessagePump[POS_CTL_MUTI_SEF_COMM]					=	MpiPctlMutiSegMode;
	m_comm->pfTuningMessagePump[POS_CTL_P_SW_TIM_COMM]					=	MpiPctlFnSwTim;
	m_comm->pfTuningMessagePump[POS_CTL_P_SW_USPD_COMM]					=	MpiPctlSwUpperSpd;
	m_comm->pfTuningMessagePump[POS_CTL_P_SW_LSPD_COMM]					=	MpiPctlSwLowerSpd;

	m_comm->pfTuningMessagePump[CUR_REF_FIT_SEL_COMM]					=	MpiIcmdFitSel;
	m_comm->pfTuningMessagePump[CUR_REF_ONE_LPF_FN_COMM]				=	MpiIcmdOneLpfFn;
	m_comm->pfTuningMessagePump[CUR_REF_TWO_LPF_FN_COMM]				=	MpiIcmdSecLpfFn;
	m_comm->pfTuningMessagePump[CUR_REF_TWO_LPF_QX_COMM]				=	MpiIcmdSecLpfQx;
	m_comm->pfTuningMessagePump[CUR_REF_NCH_FIT_FN_COMM]				=	MpiIcmdNchFn;
	m_comm->pfTuningMessagePump[CUR_REF_NCH_FIT_QX_COMM]				=	MpiIcmdNchQx;
	m_comm->pfTuningMessagePump[CUR_REF_NCH_FIT_KN_COMM]				=	MpiIcmdNchKn;

	m_comm->pfTuningMessagePump[POS_REF_IIR_FIT_SEL_COMM]				=	MpiPcmdFitSel;
	m_comm->pfTuningMessagePump[POS_REF_ONE_LPF_FN_COMM]				=	MpiPcmdOneLpfFn;
	m_comm->pfTuningMessagePump[POS_REF_TWO_LPF_FN_COMM]				=	MpiPcmdSecLpfFn;
	m_comm->pfTuningMessagePump[POS_REF_TWO_LPF_QX_COMM]				=	MpiPcmdSecLpfQx;
	m_comm->pfTuningMessagePump[POS_REF_NCH_FIT_FN_COMM]				=	MpiPcmdNchFn;
	m_comm->pfTuningMessagePump[POS_REF_NCH_FIT_QX_COMM]				=	MpiPcmdNchQx;
	m_comm->pfTuningMessagePump[POS_REF_NCH_FIT_KN_COMM]				=	MpiPcmdNchKn;
	m_comm->pfTuningMessagePump[POS_REF_FIT_MASK_COMM]					=	MpiPcmdFitMask;
	m_comm->pfTuningMessagePump[POS_REF_FIR_MAF_TIM_COMM]				=	MpiPcmdFirMafTim;
	m_comm->pfTuningMessagePump[POS_REF_DIR_COMM]						=	MpiPcmdDirSet;

	m_comm->pfTuningMessagePump[POS_MAKER_MAX_SPD_COMM]					=	MpiMotionProfVel;
	m_comm->pfTuningMessagePump[POS_MAKER_ACC_COMM]						=	MpiMotionProfAcc;
	m_comm->pfTuningMessagePump[POS_MAKER_DEC_COMM]						=	MpiMotionProfDec;
	m_comm->pfTuningMessagePump[POS_MAKER_ZDELAY_TIM_COMM]				=	MpiMotionZeroDelay;
	m_comm->pfTuningMessagePump[MOTION_MODE_COMM]						=	MpiMotionModeSet;
	m_comm->pfTuningMessagePump[MOTION_OPEA_EN_COMM]					=	MpiMotionEnOperation;

	m_comm->pfTuningMessagePump[POS_REF_SRC_SEL_COMM]					=	MpiPcmdSrcSel;
	m_comm->pfTuningMessagePump[VEL_REF_SRC_SEL_COMM]					=	MpiVcmdSrcSel;

	m_comm->pfTuningMessagePump[NOL_POS_CTL_SEL_COMM]					=	MpiNolOrLinCtlSel;
	m_comm->pfTuningMessagePump[DIFF_GAIN_NOL_COMM]						=	MpiNolDiffGain;
	m_comm->pfTuningMessagePump[PROP_GAIN_NOL_COMM]						=	MpiNolPropGain;
	m_comm->pfTuningMessagePump[INTG_GAIN_NOL_COMM]						=	MpiNolInteGain;
	m_comm->pfTuningMessagePump[NOL_GAIN_NOL_COMM]						=	MpiNolNolGain;
	m_comm->pfTuningMessagePump[TQR_SAT_LIM_NOL_COMM]					=	MpiNolTqrSatLim;
	m_comm->pfTuningMessagePump[TQR_PLIM_NOL_COMM]						=	MpiNolTqrPosLim;
	m_comm->pfTuningMessagePump[TQR_NLIM_NOL_COMM]						=	MpiNolTqrNegLim;
	m_comm->pfTuningMessagePump[GROBAL_GAIN_NOL_COMM]					=	MpiNolGrobalGain;
	m_comm->pfTuningMessagePump[GROBAL_GAIN_TWO_NOL_COMM]				=	MpiNolGrobalGainTwo;
	m_comm->pfTuningMessagePump[GAIN_SW_MODE_NOL_COMM]					=	MpiNolGrobalGainSwMode;
	m_comm->pfTuningMessagePump[GAIN_SW_TIM_NOL_COMM]					=	MpiNolGrobalGainSwTim;
	m_comm->pfTuningMessagePump[GAIN_SW_USPD_NOL_COMM]					=	MpiNolGrobalGainSwUpperSpd;
	m_comm->pfTuningMessagePump[GAIN_SW_LSPD_NOL_COMM]					=	MpiNolGrobalGainSwLowerSpd;

	m_comm->pfTuningMessagePump[ADV_ANTI_VIBRA_EN_COMM]					=	MpiAdvAntiVbraEn;
	m_comm->pfTuningMessagePump[ADV_ANTI_VIBRA_FN_COMM]					=	MpiAdvAntiVbraFn;
	m_comm->pfTuningMessagePump[ADV_ANTI_VIBRA_BW_COMM]					=	MpiAdvAntiVbraBw;
	m_comm->pfTuningMessagePump[ADV_ANTI_VIBRA_GAIN_COMM]				=	MpiAdvAntiVbraGain;

	m_comm->pfTuningMessagePump[AUTG_DIFF_GAIN_NOL_COMM]				=	MpiAtugDiffGain;
	m_comm->pfTuningMessagePump[AUTG_PROP_GAIN_NOL_COMM]				=	MpiAtugPropGain;
	m_comm->pfTuningMessagePump[AUTG_INTG_GAIN_NOL_COMM]				=	MpiAtugIntegGain;
	m_comm->pfTuningMessagePump[AUTG_NOL_GAIN_NOL_COMM]					=	MpiAtugNolGain;
	m_comm->pfTuningMessagePump[AUTG_FINISH_STS_NOL_COMM]				=	MpiAtugFinishState;

	m_comm->pfTuningMessagePump[IO_DIGIT_INPUT_COMM]                    =	MpiDigitIoInputState;
    m_comm->pfTuningMessagePump[IO_DIGIT_OUTPUT_COMM]                   = 	MpiDigitIoOutputState;
    m_comm->pfTuningMessagePump[ACQ_MOTOR_FIX_POS_COMM]                 = 	MpiAcquareMotorFixPos;

    m_comm->pfTuningMessagePump[PT_MOTION_ENABLE_COMM]					=	MpiPtMotionEnable;
	m_comm->pfTuningMessagePump[PT_BUF_DATA_PUSH_COMM]					=	MpiPtBuffDataPush;
	m_comm->pfTuningMessagePump[PT_GET_BUF_DATA_NUM_COMM]				=	MpiPtBuffDataNumGet;
	m_comm->pfTuningMessagePump[PT_CLEAR_BUF_DATA_COMM]					=	MpiPtClearBuffData;
	m_comm->pfTuningMessagePump[PT_KESAI_CMD_DATA_COMM]					=	MpiPtKesaiSetAndGet;
//---------------------------------------------------------------------------------------------------------
	m_comm->pfTuningMessagePump[CURR_REF_SRC_SEL_COMM]					=	MpiCCmdSrcSel;
	m_comm->pfTuningMessagePump[MOT_PHA_ADJ_MODE_COMM]					=	MpiMotPhaAdjMode;
	m_comm->pfTuningMessagePump[AUTG_MODE_SEL_COMM]						=	MpiAutgModeSel;
	m_comm->pfTuningMessagePump[JM_IDF_SPD_REF_AMP_COMM]				=	MpiJmIdfSpdRefAmp;
	m_comm->pfTuningMessagePump[JM_IDF_MOTION_PERIOD_COMM]				=	MpiJmIdfMotionPeriod;
	m_comm->pfTuningMessagePump[JM_IDF_FINISH_FALG_COMM]				=	MpiJmIdfFinishFlag;
//---------------------------------------------------------------------------------------------------------
	m_comm->pfTuningMessagePump[SERVO_VISIT_BY_OBJ_WORD]				=	MpiServoVisitByObjWord;
	m_comm->pfTuningMessagePump[SERVO_WAVE_SET_BY_OBJ_WORD]				=	MpiSevObjWordWaveBufSet;
	m_comm->pfTuningMessagePump[SERVO_WAVE_SET_EX_BY_OBJ_WORD]			=	MpiSevObjWordWaveBufSetEx;
//---------------------------------------------------------------------------------------------------------
	return	TRUE;
}

//*********************************************************************************************************
//*                         			TUNING MESSAGE PROCESS
//*
//* Description: This function is used to do essage process
//*
//*
//* Arguments  : TUNG_COMM
//*
//* Returns    : 1/call success,0/fall
//*********************************************************************************************************
int16	TpiTuningMessageProcessing(TUNG_COMM * m_comm,int16 com_type)										// tuning message processing
{
    int16 rtn;
	int16 i;
    if(com_type == (int16)PC_DEBUG_COM)
    {
        m_comm->cmd_flag.all		=	(Uint16)(*pFPGA_TUNING_ACP_FLAG);

        if (m_comm->cmd_flag.bit.ACPT == 1)
        {
            m_comm->id_pack.all			=	(Uint16)(*pFPGA_TUNING_CMD_START);
            m_comm->info_pack.all	    =	(Uint16)(*(pFPGA_TUNING_CMD_START+ 1));

            if ((m_comm->id_pack.bit.ID >= 0) && (m_comm->id_pack.bit.ID < TUNING_MESSAGE_ID_MAX_NUM) \
                    && (m_comm->id_pack.bit.AXIS >= 0) && (m_comm->id_pack.bit.AXIS < TUNING_MESSAGE_AXIS_MAX_NUM))
            {
                m_comm->pfTuningMessagePump[m_comm->id_pack.bit.ID]((void *)(pFPGA_TUNING_CMD_START+2));

                m_comm->cmd_flag.bit.RETN		=	1;
            }
            else
            {
                m_comm->cmd_flag.bit.RETN		=	0;
            }

            m_comm->cmd_flag.bit.ACPT		=	0;
            *pFPGA_TUNING_ACP_FLAG			=	m_comm->cmd_flag.all;
        }
    }
    else if(com_type == (int16)RN_NET_COM)
    {
        // first judge whether the rn has mailbox cmd coming
        // rtn = RnMailboxCmdReceive();
        // if(rtn < 0)
        // {
        //   return -1;
        // }

        //this means has cmd
        m_comm->id_pack.all			    =	(Uint16)gDebug.CmdID_Axis;
        m_comm->info_pack.all			=	(Uint16)(gDebug.mode);

        if ((m_comm->id_pack.bit.ID >= 0) && (m_comm->id_pack.bit.ID < TUNING_MESSAGE_ID_MAX_NUM) \
                && (m_comm->id_pack.bit.AXIS >= 0) && (m_comm->id_pack.bit.AXIS < TUNING_MESSAGE_AXIS_MAX_NUM))
        {
            m_comm->pfTuningMessagePump[m_comm->id_pack.bit.ID]((void *)(&(gDebug.return_value)));
        }

        //plot wave special case,need log the id and channel
        if((m_comm->id_pack.bit.ID  == WAVE_BUF_SET_WR_COMM) ||
           (m_comm->id_pack.bit.ID  == SERVO_WAVE_SET_BY_OBJ_WORD) ||
           (m_comm->id_pack.bit.ID  == SERVO_WAVE_SET_EX_BY_OBJ_WORD))
        {
        	RnPduSendWaveDataInit();
        }

        //request send authority
        // RnMailReqCmdSendAuthority();
    }
 //---------------------------------------------------------------------------------------------------------
  	return	TRUE;

}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiServoEnable(void * m_data)
{
  	Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
		if (DISABLE == pdata[1])
		{
	  		gSevDrv.sev_chd[axis].act_on_tmp		=	FALSE;
	  		rt_state								=	OK_MPRS;
		}
		else if (ENABLE == pdata[1])
		{
			gSevDrv.sev_chd[axis].act_on_tmp		=	TRUE;
	  		rt_state								=	OK_MPRS;
		}
		else{ rt_state		=	INVALID_DATA_MPRS;	}
	}
	else
	{

	  	pdata[1]	=	gSevDrv.sev_chd[axis].act_on_tmp;
		pdata[2]	=	gSevDrv.sev_chd[axis].act_on;
		pdata[3]	=	gSevDrv.sev_chd[axis].sec_on;
		pdata[4]	=	gSevDrv.sev_chd[axis].sof_st_on;
		pdata[5]	=	gSevDrv.sev_chd[axis].serv_ready;


		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiServoTaskMode(void * m_data)
{
   	Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
		if ((pdata[1] >= 0) && (pdata[1] < 28))
		{
	  		gSevDrv.sev_obj[axis].pos.seq.prm.usr_mode		=   (tSeqWorkMode)pdata[1];
//---------------------------------------------------------------------------------------------------------
	  		rt_state										=	OK_MPRS;
		}
		else{ rt_state		=	INVALID_DATA_MPRS;	}
	}
	else
	{
	  	pdata[1]	=	gSevDrv.sev_obj[axis].pos.seq.prm.usr_mode;
	  	pdata[2]	=	gSevDrv.sev_chd[axis].cmd_id;
	  	pdata[3]	=	gSevDrv.sev_chd[axis].curr_id;
	  	pdata[4]	=	gSevDrv.sev_chd[axis].curr_state;
//---------------------------------------------------------------------------------------------------------
		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiMixMode(void * m_data)
{
   	Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	tUsrLedDispMode		tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp							=	(tUsrLedDispMode)(pdata[1]);
		gLedStateDisp.usr_mode		=	tmp;
		*pFPGA_LED_DISP_MODE_AXIS0	=	tmp;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  pdata[1]		=	gLedStateDisp.usr_mode;
	  rt_state		=	OK_MPRS;
	}
//---------------------------------------------------------------------------------------------------------
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiWr16BitByAdr(void * m_data)
{
   	Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag,param;
    Uint32  baseAddr;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
    param   =   gTungComm.info_pack.bit.Param;
    switch(param)
    {
    case ((Uint16)SEV_SECTION):
      baseAddr = (Uint32)&gSevDrv;
      break;
    default:
      baseAddr = (Uint32)&gSevDrv;
      break;
    }
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
        *((Uint16 *)((Uint32)(baseAddr) + (Uint32)(pdata[1])))		=	pdata[2];
//---------------------------------------------------------------------------------------------------------
	  	rt_state			=	OK_MPRS;
	}
	else
	{
        pdata[2]			=	*((Uint16 *)((Uint32)(baseAddr) + (Uint32)(pdata[1])));
//---------------------------------------------------------------------------------------------------------
		rt_state			=	OK_MPRS;
	}
//---------------------------------------------------------------------------------------------------------
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiWr32BitByAdr(void * m_data)
{
   	Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag,param;
    Uint32  baseAddr;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
    param   =   gTungComm.info_pack.bit.Param;
    switch(param)
    {
    case ((Uint16)SEV_SECTION):
      baseAddr = (Uint32)&gSevDrv;
      break;
    default:
      baseAddr = (Uint32)&gSevDrv;
      break;
    }
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
        *((Uint32 *)((Uint32)(baseAddr) + (Uint32)(pdata[1])))		=	*((Uint32 *)(pdata + 2));
//---------------------------------------------------------------------------------------------------------
	  	rt_state							=	OK_MPRS;
	}
	else
	{
        *((Uint32 *)(pdata + 2))			=	*((Uint32 *)((Uint32)(baseAddr) + (Uint32)(pdata[1])));
//---------------------------------------------------------------------------------------------------------
		rt_state							=	OK_MPRS;
	}
//---------------------------------------------------------------------------------------------------------
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiWr64BitByAdr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag,param;
    Uint32  baseAddr;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
    param   =   gTungComm.info_pack.bit.Param;
    switch(param)
    {
    case ((Uint16)SEV_SECTION):
      baseAddr = (Uint32)&gSevDrv;
      break;
    default:
      baseAddr = (Uint32)&gSevDrv;
      break;
    }
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
        *((Uint64 *)((Uint32)(baseAddr) + (Uint32)(pdata[1])))		=	*((Uint64 *)(pdata + 2));
//---------------------------------------------------------------------------------------------------------
	  	rt_state							=	OK_MPRS;
	}
	else
	{
        *((Uint64 *)(pdata + 2))			=	*((Uint64 *)((Uint32)(baseAddr) + (Uint32)(pdata[1])));
//---------------------------------------------------------------------------------------------------------
		rt_state							=	OK_MPRS;
	}
//---------------------------------------------------------------------------------------------------------
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiIdRefWr(void * m_data)
{
  	Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_chd[axis].idr_tmp		=	tmp;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]	=	gSevDrv.sev_chd[axis].idr_tmp;
		pdata[2]	=	gSevDrv.sev_task[axis].id_ref;;
		pdata[3]	=	gSevDrv.sev_obj[axis].cur.ctl.id_ref;
		pdata[4]	=	gSevDrv.sev_obj[axis].cur.ctl.id;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiIqRefWr(void * m_data)
{
  	Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_chd[axis].iqr_tmp		=	tmp;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]	=	gSevDrv.sev_chd[axis].iqr_tmp;
		pdata[2]	=	gSevDrv.sev_task[axis].iq_ref;;
		pdata[3]	=	gSevDrv.sev_obj[axis].cur.ctl.iq_ref;
		pdata[4]	=	gSevDrv.sev_obj[axis].cur.ctl.iq;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiSpdRefWr(void * m_data)
{
  	Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp								=	*((Uint32 *)(pdata + 1));
		gSevDrv.sev_chd[axis].spdr_tmp		=	ltmp;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))	=	gSevDrv.sev_chd[axis].spdr_tmp;
		*((Uint32 *)(pdata + 3))	=	gSevDrv.sev_task[axis].spd_ref;;
		*((Uint32 *)(pdata + 5))	=	gSevDrv.sev_obj[axis].vel.ctl.spd_ref;
		*((Uint32 *)(pdata + 7))	=	gSevDrv.sev_obj[axis].vel.ctl.spd_fb;
		*((Uint32 *)(pdata + 9))	=	gSevDrv.sev_obj[axis].cur.rsv.mot_spd;
		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiPreRefWr(void * m_data)
{
  	Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

	  	rt_state	=	OK_MPRS;
	}
	else
	{

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiUdRefWr(void * m_data)
{
  	Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_chd[axis].udr_tmp		=	tmp;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]	=	gSevDrv.sev_chd[axis].udr_tmp;
		pdata[2]	=	gSevDrv.sev_task[axis].ud_ref;
		pdata[3]	=	gSevDrv.sev_obj[axis].cur.ud;
		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiUqRefWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_chd[axis].uqr_tmp		=	tmp;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]	=	gSevDrv.sev_chd[axis].uqr_tmp;
		pdata[2]	=	gSevDrv.sev_task[axis].uq_ref;
		pdata[3]	=	gSevDrv.sev_obj[axis].cur.uq;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiUaRefWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_chd[axis].uar_tmp		=	tmp;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]	=	gSevDrv.sev_chd[axis].uar_tmp;
		pdata[2]	=	gSevDrv.sev_task[axis].ua_ref;
		pdata[3]	=	gSevDrv.sev_obj[axis].cur.ua;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiUbRefWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_chd[axis].ubr_tmp		=	tmp;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]	=	gSevDrv.sev_chd[axis].ubr_tmp;
		pdata[2]	=	gSevDrv.sev_task[axis].ub_ref;
		pdata[3]	=	gSevDrv.sev_obj[axis].cur.ub;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiUcRefWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_chd[axis].ucr_tmp		=	tmp;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]	=	gSevDrv.sev_chd[axis].ucr_tmp;
		pdata[2]	=	gSevDrv.sev_task[axis].uc_ref;
		pdata[3]	=	gSevDrv.sev_obj[axis].cur.uc;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiPosAdjRefWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_chd[axis].pos_adjr_tmp		=	tmp;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_chd[axis].pos_adjr_tmp;
		pdata[2]					=	gSevDrv.sev_task[axis].pos_adj_ref;
		pdata[3]					=	gSevDrv.sev_obj[axis].cur.ctl.id_ref;
		pdata[4]					=	gSevDrv.sev_obj[axis].cur.ctl.id;
		pdata[5]					=	gSevDrv.sev_obj[axis].cur.ctl.iq_ref;
		pdata[6]					=	gSevDrv.sev_obj[axis].cur.ctl.iq;
		pdata[7]					=	gSevDrv.sev_obj[axis].cur.rsv.pos_elec;
		*((Uint32 *)(pdata + 8))	=	gSevDrv.sev_obj[axis].cur.rsv.pos;
		*((Uint32 *)(pdata + 10))	=	gSevDrv.sev_obj[axis].cur.rsv.pos_in;
		pdata[12]					=	gSevDrv.sev_obj[axis].mfj.pos_adj_flag;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiPosRefWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));
		gSevDrv.sev_chd[axis].posr_tmp		=	ltmp;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
		*((Uint32 *)(pdata + 1))	=	gSevDrv.sev_chd[axis].posr_tmp;
		*((Uint32 *)(pdata + 3))	=	gSevDrv.sev_task[axis].pos_ref;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiFndCurrWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp1, ltmp2;
	int64	lltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].cur.ctl.prm.fnd_4			=		IQSatLimit(tmp, 30000, 1);

		ltmp1											=		(int32)(gSevDrv.sev_obj[axis].cur.mot.Ldm_1) * (int32)(gSevDrv.sev_obj[axis].cur.mot.Imax_1);
		ltmp2											=		IQmpy(gSevDrv.sev_obj[axis].cur.ctl.prm.fnd_4,IQ13(1.79907),9);
		lltmp											=		((int64)(ltmp1) * (int64)(ltmp2)) >> 13;
		lltmp											=		lltmp / gSevDrv.sev_obj[axis].cur.mot.Vmax_1;
		gSevDrv.sev_obj[axis].cur.ctl.prm.kpd			=		IQSatLimit(lltmp, 32767, 0);

		ltmp1											=		((int32)(gSevDrv.sev_obj[axis].cur.ctl.prm.kpd) * (int32)(gSevDrv.sev_obj[axis].cur.mot.TS))/100;
		ltmp1											=		(ltmp1 << 4) / gSevDrv.sev_obj[axis].cur.ctl.prm.Tid_4;
		gSevDrv.sev_obj[axis].cur.ctl.prm.kid			=		IQSatLimit(ltmp1,32767,0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].cur.ctl.prm.fnd_4;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiFnqCurrWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp1, ltmp2;
	int64	lltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].cur.ctl.prm.fnq_4			=		IQSatLimit(tmp, 30000, 1);

		ltmp1											=		(int32)(gSevDrv.sev_obj[axis].cur.mot.Lqm_1) * (int32)(gSevDrv.sev_obj[axis].cur.mot.Imax_1);
		ltmp2											=		IQmpy(gSevDrv.sev_obj[axis].cur.ctl.prm.fnq_4,IQ13(1.79907),9);
		lltmp											=		((int64)(ltmp1) * (int64)(ltmp2)) >> 13;
		lltmp											=		lltmp / gSevDrv.sev_obj[axis].cur.mot.Vmax_1;
		gSevDrv.sev_obj[axis].cur.ctl.prm.kpq			=		IQSatLimit(lltmp, 32767, 0);

		ltmp1											=		((int32)(gSevDrv.sev_obj[axis].cur.ctl.prm.kpq) * (int32)(gSevDrv.sev_obj[axis].cur.mot.TS))/100;
		ltmp1											=		(ltmp1 << 4) / gSevDrv.sev_obj[axis].cur.ctl.prm.Tiq_4;
		gSevDrv.sev_obj[axis].cur.ctl.prm.kiq			=		IQSatLimit(ltmp1,32767,0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].cur.ctl.prm.fnq_4;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiTidCurrWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	ltmp;
	int32	ltmp1, ltmp2;
	int64	lltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));
		gSevDrv.sev_obj[axis].cur.ctl.prm.Tid_4			=		IQSatLimit(ltmp, 0x3fffffff, 1);

		ltmp1											=		(int32)(gSevDrv.sev_obj[axis].cur.mot.Ldm_1) * (int32)(gSevDrv.sev_obj[axis].cur.mot.Imax_1);
		ltmp2											=		IQmpy(gSevDrv.sev_obj[axis].cur.ctl.prm.fnd_4,IQ13(1.79907),9);
		lltmp											=		((int64)(ltmp1) * (int64)(ltmp2)) >> 13;
		lltmp											=		lltmp / gSevDrv.sev_obj[axis].cur.mot.Vmax_1;
		gSevDrv.sev_obj[axis].cur.ctl.prm.kpd			=		IQSatLimit(lltmp, 32767, 0);

		ltmp1											=		((int32)(gSevDrv.sev_obj[axis].cur.ctl.prm.kpd) * (int32)(gSevDrv.sev_obj[axis].cur.mot.TS))/100;
		ltmp1											=		(ltmp1 << 4) / gSevDrv.sev_obj[axis].cur.ctl.prm.Tid_4;
		gSevDrv.sev_obj[axis].cur.ctl.prm.kid			=		IQSatLimit(ltmp1,32767,0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))						=		gSevDrv.sev_obj[axis].cur.ctl.prm.Tid_4;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiTiqCurrWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	ltmp;
	int32	ltmp1, ltmp2;
	int64	lltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));
		gSevDrv.sev_obj[axis].cur.ctl.prm.Tiq_4			=		IQSatLimit(ltmp, 0x3fffffff, 1);

		ltmp1											=		(int32)(gSevDrv.sev_obj[axis].cur.mot.Lqm_1) * (int32)(gSevDrv.sev_obj[axis].cur.mot.Imax_1);
		ltmp2											=		IQmpy(gSevDrv.sev_obj[axis].cur.ctl.prm.fnq_4,IQ13(1.79907),9);
		lltmp											=		((int64)(ltmp1) * (int64)(ltmp2)) >> 13;
		lltmp											=		lltmp / gSevDrv.sev_obj[axis].cur.mot.Vmax_1;
		gSevDrv.sev_obj[axis].cur.ctl.prm.kpq			=		IQSatLimit(lltmp, 32767, 0);

		ltmp1											=		((int32)(gSevDrv.sev_obj[axis].cur.ctl.prm.kpq) * (int32)(gSevDrv.sev_obj[axis].cur.mot.TS))/100;
		ltmp1											=		(ltmp1 << 4) / gSevDrv.sev_obj[axis].cur.ctl.prm.Tiq_4;
		gSevDrv.sev_obj[axis].cur.ctl.prm.kiq			=		IQSatLimit(ltmp1,32767,0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))						=		gSevDrv.sev_obj[axis].cur.ctl.prm.Tiq_4;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiFnVelWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	sx, sy, kx, ky;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].vel.ctl.prm.fn_fst_5		=	IQSatLimit(tmp, 30000, 1);

		sx												=	24;
	 	kx												=	IQPcalKxmulx(IQ24(0.404258996),gSevDrv.sev_obj[axis].cur.mot.Nos_1, gSevDrv.sev_obj[axis].cur.mot.Jm_1, &sx);
		kx												=	IQPcalKxmulx(kx,gSevDrv.sev_obj[axis].vel.ctl.prm.fn_fst_5,(100+gSevDrv.sev_obj[axis].cur.mot.Jrat_1) , &sx);

	 	sy												=	0;
		ky												=	IQPcalKxmulx(gSevDrv.sev_obj[axis].cur.mot.Imax_1,gSevDrv.sev_obj[axis].cur.mot.Kti,6000, &sy);
	 	gSevDrv.sev_obj[axis].vel.ctl.prm.kv_fst		=	IQPcalKxdivx(kx,sx,ky,sy,24);

		if (gSevDrv.sev_obj[axis].vel.ctl.prm.ti_fst_5 == 32767)
		{
		  	gSevDrv.sev_obj[axis].vel.ctl.prm.ki_fst	=	0;
		}
		else
		{
	 		sx						=	0;
	 		gSevDrv.sev_obj[axis].vel.ctl.prm.ki_fst		=	IQScalKskxkx(gSevDrv.sev_obj[axis].vel.ctl.prm.kv_fst,gSevDrv.sev_obj[axis].vel.ctl.prm.ts,(10*gSevDrv.sev_obj[axis].vel.ctl.prm.ti_fst_5), &sx, 24);
		}
//--------------------------------------------------------------------------------------------------------
	 if (gSevDrv.sev_obj[axis].vel.ctl.prm.kvi_sel == KVI_FST)
	 {
		 gSevDrv.sev_obj[axis].vel.ctl.prm.kv		=	gSevDrv.sev_obj[axis].vel.ctl.prm.kv_fst;
		 gSevDrv.sev_obj[axis].vel.ctl.prm.ki		=	gSevDrv.sev_obj[axis].vel.ctl.prm.ki_fst;
	 }
	 else
	 {
		 gSevDrv.sev_obj[axis].vel.ctl.prm.kv		=	gSevDrv.sev_obj[axis].vel.ctl.prm.kv_sec;
		 gSevDrv.sev_obj[axis].vel.ctl.prm.ki		=	gSevDrv.sev_obj[axis].vel.ctl.prm.ki_sec;
	 }
//--------------------------------------------------------------------------------------------------------

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.ctl.prm.fn_fst_5;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiTiVelWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	sx, sy, kx, ky;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].vel.ctl.prm.ti_fst_5		=	IQSatLimit(tmp, 32767, 1);

		sx												=	24;
	 	kx												=	IQPcalKxmulx(IQ24(0.404258996),gSevDrv.sev_obj[axis].cur.mot.Nos_1, gSevDrv.sev_obj[axis].cur.mot.Jm_1, &sx);
		kx												=	IQPcalKxmulx(kx,gSevDrv.sev_obj[axis].vel.ctl.prm.fn_fst_5,(100+gSevDrv.sev_obj[axis].cur.mot.Jrat_1) , &sx);

	 	sy												=	0;
		ky												=	IQPcalKxmulx(gSevDrv.sev_obj[axis].cur.mot.Imax_1,gSevDrv.sev_obj[axis].cur.mot.Kti,6000, &sy);
	 	gSevDrv.sev_obj[axis].vel.ctl.prm.kv_fst		=	IQPcalKxdivx(kx,sx,ky,sy,24);

		if (gSevDrv.sev_obj[axis].vel.ctl.prm.ti_fst_5 == 32767)
		{
		  	gSevDrv.sev_obj[axis].vel.ctl.prm.ki_fst	=	0;
		}
		else
		{
	 		sx						=	0;
	 		gSevDrv.sev_obj[axis].vel.ctl.prm.ki_fst		=	IQScalKskxkx(gSevDrv.sev_obj[axis].vel.ctl.prm.kv_fst,gSevDrv.sev_obj[axis].vel.ctl.prm.ts,(10*gSevDrv.sev_obj[axis].vel.ctl.prm.ti_fst_5), &sx, 24);
		}
//--------------------------------------------------------------------------------------------------------
	 if (gSevDrv.sev_obj[axis].vel.ctl.prm.kvi_sel == KVI_FST)
	 {
		 gSevDrv.sev_obj[axis].vel.ctl.prm.kv		=	gSevDrv.sev_obj[axis].vel.ctl.prm.kv_fst;
		 gSevDrv.sev_obj[axis].vel.ctl.prm.ki		=	gSevDrv.sev_obj[axis].vel.ctl.prm.ki_fst;
	 }
	 else
	 {
		 gSevDrv.sev_obj[axis].vel.ctl.prm.kv		=	gSevDrv.sev_obj[axis].vel.ctl.prm.kv_sec;
		 gSevDrv.sev_obj[axis].vel.ctl.prm.ki		=	gSevDrv.sev_obj[axis].vel.ctl.prm.ki_sec;
	 }
//--------------------------------------------------------------------------------------------------------

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.ctl.prm.ti_fst_5;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiAbsLimVelWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	kx, ky;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].vel.ctl.prm.abs_rat_5		=	tmp;
        gSevDrv.sev_obj[axis].mfj.prm.tqr_abs_rat_init  =   tmp;

	 	kx						=	(int32)(gSevDrv.sev_obj[axis].vel.ctl.prm.abs_rat_5) * \
		  							(int32)(gSevDrv.sev_obj[axis].vel.ctl.prm.pos_rat_5);				// Q24 = Q12 * Q12
		ky						=	-((int32)(gSevDrv.sev_obj[axis].vel.ctl.prm.abs_rat_5) * \
		  							(int32)(gSevDrv.sev_obj[axis].vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

	 	gSevDrv.sev_obj[axis].vel.ctl.prm.vo_ulim		=	IQSatLimit(kx,0x04000000,0);
	 	gSevDrv.sev_obj[axis].vel.ctl.prm.vo_llim		=	IQSatLimit(ky,0,-0x04000000);

	 	gSevDrv.sev_obj[axis].vel.ctl.prm.vi_ulim		=	gSevDrv.sev_obj[axis].vel.ctl.prm.vo_ulim << 1;
	 	gSevDrv.sev_obj[axis].vel.ctl.prm.vi_llim		=	gSevDrv.sev_obj[axis].vel.ctl.prm.vo_llim << 1;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.ctl.prm.abs_rat_5;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiPosLimVelWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].vel.ctl.prm.pos_rat_5		=	tmp;
        gSevDrv.sev_obj[axis].ebap.fpc.prm.tqr_ulim_rat_init    =   tmp;

	 	ltmp					=	(int32)(gSevDrv.sev_obj[axis].vel.ctl.prm.abs_rat_5) * \
		  							(int32)(gSevDrv.sev_obj[axis].vel.ctl.prm.pos_rat_5);				// Q24 = Q12 * Q12

	 	gSevDrv.sev_obj[axis].vel.ctl.prm.vo_ulim		=	IQSatLimit(ltmp,0x04000000,0);
	 	gSevDrv.sev_obj[axis].vel.ctl.prm.vi_ulim		=	gSevDrv.sev_obj[axis].vel.ctl.prm.vo_ulim << 1;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.ctl.prm.pos_rat_5;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiNegLimVelWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].vel.ctl.prm.neg_rat_5		=	tmp;
        gSevDrv.sev_obj[axis].ebap.fpc.prm.tqr_llim_rat_init    =   tmp;

		ltmp					=	-((int32)(gSevDrv.sev_obj[axis].vel.ctl.prm.abs_rat_5) * \
		  							(int32)(gSevDrv.sev_obj[axis].vel.ctl.prm.neg_rat_5));						// Q24 = Q12 * Q12

	 	gSevDrv.sev_obj[axis].vel.ctl.prm.vo_llim		=	IQSatLimit(ltmp,0,-0x04000000);
	 	gSevDrv.sev_obj[axis].vel.ctl.prm.vi_llim		=	gSevDrv.sev_obj[axis].vel.ctl.prm.vo_llim << 1;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.ctl.prm.neg_rat_5;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiFnPosWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp, sx;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].pos.ctl.prm.fn_fst_6		=	IQSatLimit(tmp, 32000, 0);

		sx												=	0;
		ltmp											=	IQScalKxgain(gSevDrv.sev_obj[axis].pos.ctl.prm.fn_fst_6, 603, gSevDrv.sev_obj[axis].cur.mot.Nos_1,&sx,0);
		gSevDrv.sev_obj[axis].pos.ctl.prm.kp_fst		=	IQPcalKxgain(ltmp,0x100000,gSevDrv.sev_obj[axis].cur.rsv.prm.line_num_pctl,&sx,24);


		if (gSevDrv.sev_obj[axis].pos.ctl.prm.kp_sel == KP_FST)
		{
			gSevDrv.sev_obj[axis].pos.ctl.prm.kp		=	gSevDrv.sev_obj[axis].pos.ctl.prm.kp_fst;
		}
		else
		{
			gSevDrv.sev_obj[axis].pos.ctl.prm.kp		=	gSevDrv.sev_obj[axis].pos.ctl.prm.kp_sec;
		}

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.ctl.prm.fn_fst_6;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiAbsLimPosWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].pos.ctl.prm.abs_rat_6		=	tmp;

		ltmp					=	(int32)(gSevDrv.sev_obj[axis].pos.ctl.prm.abs_rat_6) * \
		  							(int32)(gSevDrv.sev_obj[axis].pos.ctl.prm.pos_rat_6);
		gSevDrv.sev_obj[axis].pos.ctl.prm.po_ulim		=	IQSatLimit(ltmp,0x04000000,0);

		ltmp					=	-((int32)(gSevDrv.sev_obj[axis].pos.ctl.prm.abs_rat_6) * \
		  							(int32)(gSevDrv.sev_obj[axis].pos.ctl.prm.neg_rat_6));
		gSevDrv.sev_obj[axis].pos.ctl.prm.po_llim		=	IQSatLimit(ltmp,0,-0x04000000);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.ctl.prm.abs_rat_6;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiPosLimPosWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].pos.ctl.prm.pos_rat_6		=	tmp;

		ltmp					=	(int32)(gSevDrv.sev_obj[axis].pos.ctl.prm.abs_rat_6) * \
		  							(int32)(gSevDrv.sev_obj[axis].pos.ctl.prm.pos_rat_6);
		gSevDrv.sev_obj[axis].pos.ctl.prm.po_ulim		=	IQSatLimit(ltmp,0x04000000,0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.ctl.prm.pos_rat_6;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiNegLimPosWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].pos.ctl.prm.neg_rat_6	=	tmp;

		ltmp					=	-((int32)(gSevDrv.sev_obj[axis].pos.ctl.prm.abs_rat_6) * \
		  							(int32)(gSevDrv.sev_obj[axis].pos.ctl.prm.neg_rat_6));
		gSevDrv.sev_obj[axis].pos.ctl.prm.po_llim		=	IQSatLimit(ltmp,0,-0x04000000);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.ctl.prm.neg_rat_6;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiKgaFfdPosWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].pos.ffd.prm.kga_6		=	tmp;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.ffd.prm.kga_6;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiKgvFfdPosWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].pos.ffd.prm.kgv_6		=	tmp;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.ffd.prm.kgv_6;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}



////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiTfaFfdPosWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));
		gSevDrv.sev_obj[axis].pos.ffd.prm.tfa		=	ltmp;

		insel										=	gSevDrv.sev_obj[axis].pos.ffd.prm.un_sel & 0x00FF;

		gSevDrv.sev_obj[axis].pos.ffd.prm.kfa		=	KENPcalKf1gain(gSevDrv.sev_obj[axis].pos.ffd.prm.tfa, gSevDrv.sev_obj[axis].pos.ffd.prm.ts, insel);


	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].pos.ffd.prm.tfa;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiTfvFfdPosWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));
		gSevDrv.sev_obj[axis].pos.ffd.prm.tfv		=	ltmp;

		insel										=	gSevDrv.sev_obj[axis].pos.ffd.prm.un_sel & 0x00FF;

		gSevDrv.sev_obj[axis].pos.ffd.prm.kfv		=	KENPcalKf1gain(gSevDrv.sev_obj[axis].pos.ffd.prm.tfv, gSevDrv.sev_obj[axis].pos.ffd.prm.ts, insel);


	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].pos.ffd.prm.tfv;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiWaveBufSet(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16			i, j;
	tWaveBufCmd		cmd_tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	cmd_tmp.all		=	pdata[1];
		if (cmd_tmp.bit.NUM >= MAX_WAVE_PLOT_NUM)
		{
			cmd_tmp.bit.NUM		=	MAX_WAVE_PLOT_NUM;
		}

		gWaveBuf.sum = 0;	                                                    //init short sum

        for (i = 0 ;i < cmd_tmp.bit.NUM;i++)
		{
		  	j	=	(((i+1) << 1)+(1*i));
			gWaveBuf.prm.inf[i]		=	*((WAVE_INFO *)(pdata + j ));
            gWaveBuf.sum += gWaveBuf.prm.inf[i].bytes;
		}
        gWaveBuf.sum >>= 1;

        //if enable， reset variable
        if(cmd_tmp.bit.ENP == 1)
        {
            gBgMang.rnPw.Idx_w       = 0;
            gBgMang.rnPw.Idx_r       = 0;
            gBgMang.rnPw.Can_r       = 0;
            gBgMang.rnPw.Can_w       = ((int16)RN_PW_BUF_MAX);
            gBgMang.rnPw.Sync_flg    = FALSE;
            gBgMang.rnPw.Idx_tr      = 0;
            gBgMang.rnPw.sum         = 0;
            gBgMang.rnPw.Tr_flg      = FALSE;
        }

		gWaveBuf.prm.cmd.all	=	 cmd_tmp.all;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gWaveBuf.prm.cmd.all;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiFramWr16BitByAdr(void * m_data)
{
   	Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
                SclFramOpt_Write16((Uint32)pdata[1], (Uint16*)(&pdata[2]));
//---------------------------------------------------------------------------------------------------------
	  	rt_state			=	OK_MPRS;
	}
	else
	{
                SclFramOpt_Read16((Uint32)pdata[1], (Uint16*)(&pdata[2]));
//---------------------------------------------------------------------------------------------------------
		rt_state			=	OK_MPRS;
	}
//---------------------------------------------------------------------------------------------------------
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiFramWr32BitByAdr(void * m_data)
{
   	Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
                SclFramOpt_Write32((Uint32)(pdata[1]),(Uint32 *)(pdata + 2));
//---------------------------------------------------------------------------------------------------------
	  	rt_state							=	OK_MPRS;
	}
	else
	{
                SclFramOpt_Read32((Uint32)(pdata[1]), (Uint32 *)(pdata + 2));
//---------------------------------------------------------------------------------------------------------
		rt_state							=	OK_MPRS;
	}
//---------------------------------------------------------------------------------------------------------
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiFramWr64BitByAdr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
                SclFramOpt_Write64((Uint32)(pdata[1]),(Uint64 *)(pdata + 2));
//---------------------------------------------------------------------------------------------------------
	  	rt_state							=	OK_MPRS;
	}
	else
	{
                SclFramOpt_Read64((Uint32)(pdata[1]), (Uint64 *)(pdata + 2));
//---------------------------------------------------------------------------------------------------------
		rt_state							=	OK_MPRS;
	}
//---------------------------------------------------------------------------------------------------------
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void    MpiSpiFlashWr(void * m_data)
{
    Uint16	rt_state	= 	OK_MPRS;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

    int16   i,rtn;
    Uint32  address;
    Uint16  data_len;
    Uint16  check_sum;
    Uint8   * frame_pdata;
    Uint32  sum = 0;

 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	data_len		= 	pdata[1]*2;
	address 		= 	((pdata[2] << 16) & 0xFFFF0000) | (pdata[3] & 0x0000FFFF);

	if (WRITE_TUN_COMM == wr_flag)
	{
		frame_pdata 	= 	(Uint8*)(&(pdata[5]));
		check_sum 			= 	pdata[(data_len>>1)+5];
		for(i = 0; i<data_len; i++)
		{
			sum 	   	   +=	frame_pdata[i];
		}

		if(((sum & 0x00FF)+check_sum) != 0x0100)
		{
			rt_state		=	FALL_MPRS;
		}
		else
		{
//			rtn = fhWrFirmware(address, data_len, frame_pdata);
            //rtn = qspi_flash_buffer_write(frame_pdata,address,data_len);
			hal_sysctl_disable_interrupt(gdev_group.p_stsctrl);
            //rtn = hal_sflash_write(gdev_group.p_flash, address,frame_pdata, data_len);
            rtn = app_virtual_memory_write(address,frame_pdata, data_len);
			hal_sysctl_enable_interrupt(gdev_group.p_stsctrl);
            //rtn = hal_sflash_write(gdev_group.p_flash, address,frame_pdata,data_len);

			if(rtn != SERVO_OK)
			{
				rt_state	=	FALL_MPRS;
			}
		}
	}
	else
	{
		frame_pdata 	= 	(Uint8*)(&(pdata[4]));
//		rtn = FlashReadQspi(address, data_len, frame_pdata);
         //rtn = qspi_flash_buffer_read(frame_pdata,address,data_len);

        hal_sysctl_disable_interrupt(gdev_group.p_stsctrl);
        //rtn = hal_sflash_read(gdev_group.p_flash,address,frame_pdata,data_len);
        rtn = app_virtual_memory_read(address,frame_pdata, data_len);
		hal_sysctl_enable_interrupt(gdev_group.p_stsctrl);

		if(rtn != SERVO_OK)
		{
			rt_state		=	FALL_MPRS;
		}
		else
		{
			for(i = 0; i<data_len; i++)
			{
				sum 	   	+=	frame_pdata[i];
			}
			check_sum 				= 0x100 - (sum & 0xFF);
			pdata[(data_len>>1)+4] 	= check_sum;
		}
	}

	pdata[0]			=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void    MpiSpiEraseFlash(void * m_data)
{
    Uint16	rt_state	= 	OK_MPRS;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
    int16   rtn;
    Uint16 	blockNum;
    Uint32  address;

 //---------------------------------------------------------------------------------------------------------
	pdata 	                        = 	m_data;
	axis  	                        =	gTungComm.id_pack.bit.AXIS;
	wr_flag	                        =	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	blockNum = pdata[1];
	address = ((pdata[2] << 16) & 0xFFFF0000) | (pdata[3] & 0x0000FFFF);

	if (WRITE_TUN_COMM == wr_flag)
	{
//		rtn = fhErase(address, blockNum);
        //rtn = qspi_flash_sector_erase(address,blockNum);
		hal_sysctl_disable_interrupt(gdev_group.p_stsctrl);
        rtn = SERVO_OK;//hal_sflash_erase(gdev_group.p_flash,address,blockNum);
		hal_sysctl_enable_interrupt(gdev_group.p_stsctrl);
		if(rtn != SERVO_OK)
		{
			rt_state	    =	FALL_MPRS;
		}
	}
	else
	{

	}
	pdata[0]		        =	rt_state;

}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void    MpiInterruptSwitch(void* m_data)
{
    Uint16	rt_state	= 	OK_MPRS;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
    int16   tmp;
    int16   i,rtn;
 //---------------------------------------------------------------------------------------------------------
	pdata 	                        = 	m_data;
	axis  	                        =	gTungComm.id_pack.bit.AXIS;
	wr_flag	                        =	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
//if servo on
	for(i = 0;i<SERVO_AXIS_NUM;++i)
	{
		if(gSevDrv.sev_chd[i].serv_ready)
		{
			rt_state        =   ILLEGAL_OPEA_MPRS;
		}
	}

	if(rt_state == OK_MPRS)
	{
		if (WRITE_TUN_COMM == wr_flag)
		{
			tmp		    	=	pdata[1];
			if(tmp)
			{
//				rtn = hps_interrupt_enable();
                rtn = hal_sysctl_enable_interrupt(gdev_group.p_stsctrl);

			}
			else
			{
//				rtn = hps_interrupt_disable();
                rtn = hal_sysctl_disable_interrupt(gdev_group.p_stsctrl);
			}

			if(rtn != SERVO_OK)
			{
				rt_state	=	FALL_MPRS;
			}
		}
		else
		{

		}
	}

	pdata[0]		        =	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void    MpiDrvInfoWr(void* m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	int32	ltmp;
	int64	lltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
//---------------------------------------------------------------------------------------------------------
        switch(pdata[1])
        {
        case VAR_ID_SEQ_CMD_SRC_SEL:
          {
            gSevDrv.sev_obj[axis].pos.seq.prm.cmd_src_sel = pdata[2];
            break;
          }
        case VAR_ID_SEQ_POSREF_DIR:
          {
            gSevDrv.sev_obj[axis].pos.seq.prm.posr_dir = (tSeqPcmdDir)pdata[2];
            break;
          }
        case VAR_ID_SEQ_VELREF_DIR:
          {
            gSevDrv.sev_obj[axis].pos.seq.prm.velr_dir  = (tSeqVcmdDir)pdata[2];
            break;
          }
        case VAR_ID_SEQ_CURREF_DIR:
          {
            gSevDrv.sev_obj[axis].pos.seq.prm.ccmd_dir  = (tSeqCcmdDir)pdata[2];
            break;
          }
		case VAR_ID_ENC_ALARM_INFO:
		  {
			if (axis == 0)
			{
			  	*pFPGA_CFG_ENCD0	|=	0x0400;
			}
			else
			{
			  	*pFPGA_CFG_ENCD1	|=	0x0400;
			}
			break;
		  }
		case	VAR_ID_DOB_PRM_JL_EST:
		  {

			break;
		  }
		case	VAR_ID_MOT_BRK_OUT_POL:
		  {
			ltmp		=	pdata[2];
			if (axis == 0)
			{
				if (ltmp == 1)
				{
			  		*pFPGA_POWER_CTL_AXIS0			|= 		FPGA_MOT_BRAKE_POL_BIT;
				}
				else
				{
			  		*pFPGA_POWER_CTL_AXIS0			&= 		~FPGA_MOT_BRAKE_POL_BIT;
				}
			}
			else
			{
				if (ltmp == 1)
				{
			  		*pFPGA_POWER_CTL_AXIS1			|= 		FPGA_MOT_BRAKE_POL_BIT;
				}
				else
				{
			  		*pFPGA_POWER_CTL_AXIS1			&= 		~FPGA_MOT_BRAKE_POL_BIT;
				}
			}
		    break;
		  }
		case	VAR_ID_DYN_BRAK_WAIT_TIM:
		  {
				ltmp		=	pdata[2];
				gSevDrv.sev_obj[axis].cur.pwr.prm.dyn_brak_wait_tim		=	IQSatLimit(ltmp, 32767, 1);
				break;
		  }
		  case	VAR_ID_DYN_BRAK_HOLD_TIM:
		  {
				ltmp		=	pdata[2];
				gSevDrv.sev_obj[axis].cur.pwr.prm.dyn_brak_hold_tim		=	IQSatLimit(ltmp, 32767, 1);
				break;
		  }
		  case	VAR_ID_OUT_BRAK_DELAY_TIM:
		  {
				ltmp		=	pdata[2];
				gSevDrv.sev_obj[axis].cur.pwr.prm.out_brak_delay_tim		=	IQSatLimit(ltmp, 32767, 1);
				break;
		  }
		  case	VAR_ID_OUT_BRAK_WAIT_TIM:
		  {
				ltmp		=	pdata[2];
				gSevDrv.sev_obj[axis].cur.pwr.prm.out_brak_wait_tim		=	IQSatLimit(ltmp, 32767, 1);
				break;
		  }
		  case	VAR_ID_OUT_BRAK_HOLD_TIM:
		  {
				ltmp		=	pdata[2];
				gSevDrv.sev_obj[axis].cur.pwr.prm.out_brake_hold_tim		=	IQSatLimit(ltmp, 32767, 1);
				break;
		  }
		  case	VAR_ID_DYN_BRAK_LAG_TIM:
		  {
				ltmp		=	pdata[2];
				gSevDrv.sev_obj[axis].cur.pwr.prm.dyn_brake_lag_tim		=	IQSatLimit(ltmp, 32767, 1);
				break;
		  }
		  case	VAR_ID_OUT_BRAK_LAG_TIM:
		  {
				ltmp		=	pdata[2];
				gSevDrv.sev_obj[axis].cur.pwr.prm.out_brake_lag_tim		=	IQSatLimit(ltmp, 32767, 1);
				break;
		  }
		  case	VAR_ID_VEL_REF_RMP_TF:
		  {
				ltmp		=	*((Uint32 *)(pdata + 2));
				gSevDrv.sev_obj[axis].vel.vrf.prm.tf_rmp		=	IQSatLimit(ltmp, 0x20000000, 1);

				lltmp					=	(int64)(gSevDrv.sev_obj[axis].vel.vrf.prm.tf_rmp) * (int64)(1000);
				lltmp					=	((int64)(gSevDrv.sev_obj[axis].vel.vrf.prm.ts) << 24) / lltmp;
				gSevDrv.sev_obj[axis].vel.vrf.prm.delt_rmp		=	IQSatLimit(lltmp, 0x01000000,0);

				break;
		  }
		  case	VAR_ID_IO_IN_POL_VALUE:
		  {
				if (axis == 0)
				{
				  	*pFPGA_DIGIT_IO_IN_POL_AXIS0		=	pdata[2];
				}
				else
				{
				  	*pFPGA_DIGIT_IO_IN_POL_AXIS1		=	pdata[2];
				}
			  	break;
		  }
		  case	VAR_ID_GANTRY_EN_VALUE:
		  {
				ltmp		=	pdata[2];

				if ((gSevDrv.sev_chd[axis].curr_state == OFF) && (gSevDrv.sev_obj[axis].pos.seq.prm.cfg_opt.bit.GTRYW == FALSE))
				{
				  gSevDrv.sev_obj[axis].pos.seq.prm.mask_flag.bit.GTRY	=	((ltmp == 1)? TRUE : FALSE);
				}

				break;
		  }
          case  VAR_ID_DAC_OUT_VALUE:
          {
                *pFPGA_DAC_OUTPUT_AXIS0     =   pdata[2];
                break;
          }
        default:
          break;
        }
	  	rt_state							=	OK_MPRS;
	}
	else
	{
	  switch(pdata[1])
	  {
        case VAR_ID_MOT_IRAT:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.mot.Irat_1;
            break;
          }
        case VAR_ID_MOT_IMAX:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.mot.Imax_1;
            break;
          }
        case VAR_ID_MOT_SCT:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.mot.Sct_1;
            break;
          }
        case VAR_ID_MOT_SRAT:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.mot.Srat_1;
            break;
          }
        case VAR_ID_MOT_NOS:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.mot.Nos_1;
            break;
          }
        case VAR_ID_MOT_TQR:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.mot.Tqr_1;
            break;
          }
        case VAR_ID_MOT_PPN:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.mot.PPN_1;
            break;
          }
        case VAR_ID_MOT_VMAX:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.mot.Vmax_1;
            break;
          }
        case VAR_ID_MOT_PHIM:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.mot.PHIm_1;
            break;
          }
        case VAR_ID_MOT_LDM:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.mot.Ldm_1;
            break;
          }
        case VAR_ID_MOT_LQM:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.mot.Lqm_1;
            break;
          }
        case VAR_ID_MOT_RM:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.mot.Rm_1;
            break;
          }
        case VAR_ID_MOT_JM:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.mot.Jm_1;
            break;
          }
        case VAR_ID_MOT_JAT:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.mot.Jrat_1;
            break;
          }
        case VAR_ID_MOT_FM:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.mot.Fm_1;
            break;
          }
        case VAR_ID_VDC_ULIM:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.pro.prm.vdc_ulim_2;
            break;
          }
        case VAR_ID_VDC_LLIM:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.pro.prm.vdc_llim_2;
            break;
          }
        case VAR_ID_BK_ULIM:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.pro.prm.bk_ulim_2;
            break;
          }
        case VAR_ID_BK_LLIM:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.pro.prm.bk_llim_2;
            break;
          }
        case VAR_ID_SOFT_ON_THD:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.pwr.prm.soft_on_thd_2;
            break;
          }
        case VAR_ID_SOFT_OFF_THD:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.pwr.prm.soft_off_thd_2;
            break;
          }
        case VAR_ID_CODER_TYPE:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.rsv.prm.coder_typ_3;
            break;
          }
        case VAR_ID_LINENUMBER:
          {
            pdata[2] = (Uint16)(gSevDrv.sev_obj[axis].cur.rsv.prm.line_num_3&0x0000ffff);
            pdata[3] = (Uint16)((gSevDrv.sev_obj[axis].cur.rsv.prm.line_num_3>>16)&0x0000ffff);
            break;
          }
        case VAR_ID_CURR_STATE:
          {
            pdata[2] = gSevDrv.sev_chd[axis].curr_state;
            break;
          }
        case VAR_ID_VDC:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.adc.vdc;
            break;
          }
        case VAR_ID_PRO_ALARM_FLAG:
          {
            pdata[2] = gSevDrv.sev_obj[axis].cur.pro.alm_flag;
            break;
          }
        case VAR_ID_PRO_ALARM_CODE:
          {
            pdata[2] = (Uint16)(gSevDrv.sev_obj[axis].cur.pro.alm_code.all&0x0000ffff);
            pdata[3] = (Uint16)((gSevDrv.sev_obj[axis].cur.pro.alm_code.all>>16)&0x0000ffff);
            break;
          }
        case VAR_ID_CMD_ID:
          {
            pdata[2] = gSevDrv.sev_chd[axis].cmd_id;
            break;
          }
        case VAR_ID_CURR_ID:
          {
            pdata[2] = gSevDrv.sev_chd[axis].curr_id;
            break;
          }
        case VAR_ID_SEQ_USER_MODE:
          {
            pdata[2] = gSevDrv.sev_obj[axis].pos.seq.prm.usr_mode;
            break;
          }
        case VAR_ID_RSV_POS_IN:
          {
            pdata[2] = (Uint16)(gSevDrv.sev_obj[axis].cur.rsv.pos_in&0x0000ffff);
            pdata[3] = (Uint16)((gSevDrv.sev_obj[axis].cur.rsv.pos_in>>16)&0x0000ffff);
            break;
          }
        case VAR_ID_RSV_POS:
          {
            pdata[2] = (Uint16)(gSevDrv.sev_obj[axis].cur.rsv.pos&0x0000ffff);
            pdata[3] = (Uint16)((gSevDrv.sev_obj[axis].cur.rsv.pos>>16)&0x0000ffff);
            break;
          }
        case VAR_ID_RSV_POS_OFST:
          {
            pdata[2] = (Uint16)(gSevDrv.sev_obj[axis].cur.rsv.prm.pos_ofst_3&0x0000ffff);
            pdata[3] = (Uint16)((gSevDrv.sev_obj[axis].cur.rsv.prm.pos_ofst_3>>16)&0x0000ffff);
            break;
          }
        case VAR_ID_POS_ADJ_FLAG:
          {
            pdata[2] = (Uint16)(gSevDrv.sev_obj[axis].mfj.pos_adj_flag);
            break;
          }
        case VAR_ID_SEQ_CMD_SRC_SEL:
          {
            pdata[2] = (Uint16)(gSevDrv.sev_obj[axis].pos.seq.prm.cmd_src_sel);
            break;
          }
        case VAR_ID_SEQ_POSREF_DIR:
          {
            pdata[2] = (Uint16)(gSevDrv.sev_obj[axis].pos.seq.prm.posr_dir) ;
            break;
          }
        case VAR_ID_SEQ_VELREF_DIR:
          {
            pdata[2] = (Uint16)(gSevDrv.sev_obj[axis].pos.seq.prm.velr_dir);
            break;
          }
        case VAR_ID_SEQ_CURREF_DIR:
          {
            pdata[2] = (Uint16)(gSevDrv.sev_obj[axis].pos.seq.prm.ccmd_dir);
            break;
          }
	  	case VAR_ID_ENC_ALARM_INFO:
		  {
			pdata[2] = (Uint16)(gSevDrv.sev_obj[axis].cur.pro.enc_info.all);
		  	break;
		  }
	  	case VAR_ID_RSV_POS_SEQ_DIR:
		  {
			pdata[2] = (Uint16)(gSevDrv.sev_obj[axis].cur.rsv.prm.seq_dir);
		  	break;
		  }
	   case VAR_ID_SOFT_MINI_VERSION:
		  {
			pdata[2] = gDspSoftMiniVersion;
			pdata[3] = SERVO_SOFTWARE_TINY_VERSION;
			pdata[4] = RN_COM_SOFT_VERSION;
		   break;
		  }
	   case VAR_ID_ENC_CFG_STS:
		  {
			pdata[2] = (Uint16)(gSevDrv.sev_obj[axis].cur.rsv.prm.abs_type.all);
			break;
		  }
		case	VAR_ID_DYN_BRAK_WAIT_TIM:
		  {
			pdata[2] =	gSevDrv.sev_obj[axis].cur.pwr.prm.dyn_brak_wait_tim;
			break;
		  }
		  case	VAR_ID_DYN_BRAK_HOLD_TIM:
		  {
			pdata[2] =	gSevDrv.sev_obj[axis].cur.pwr.prm.dyn_brak_hold_tim;
			break;
		  }
		  case	VAR_ID_OUT_BRAK_DELAY_TIM:
		  {
			pdata[2] =	gSevDrv.sev_obj[axis].cur.pwr.prm.out_brak_delay_tim;
			break;
		  }
		  case	VAR_ID_OUT_BRAK_WAIT_TIM:
		  {
			pdata[2] =	gSevDrv.sev_obj[axis].cur.pwr.prm.out_brak_wait_tim;
			break;
		  }
		  case	VAR_ID_OUT_BRAK_HOLD_TIM:
		  {
			pdata[2] =	gSevDrv.sev_obj[axis].cur.pwr.prm.out_brake_hold_tim;
			break;
		  }
		  case	VAR_ID_DYN_BRAK_LAG_TIM:
		  {
			pdata[2] = gSevDrv.sev_obj[axis].cur.pwr.prm.dyn_brake_lag_tim;
			break;
		  }
		  case	VAR_ID_OUT_BRAK_LAG_TIM:
		  {
			pdata[2] = gSevDrv.sev_obj[axis].cur.pwr.prm.out_brake_lag_tim;
			break;
		  }
		  case	VAR_ID_VEL_REF_RMP_TF:
		  {
            pdata[2] = (Uint16)(gSevDrv.sev_obj[axis].vel.vrf.prm.tf_rmp&0x0000ffff);
            pdata[3] = (Uint16)((gSevDrv.sev_obj[axis].vel.vrf.prm.tf_rmp>>16)&0x0000ffff);

			break;
		  }
		  case	VAR_ID_ENC_ABS_PROTOCOL:
		  {
	  		*pFPGA_ENCD_AXIS_SEL_ID         	=       axis;
			*pFPGA_ENCD_PAGE_ID               	=       4;

			pdata[2]							=		*pFPGA_PULSE_ABS_PROTOCOL_LOW;
			pdata[3]  							=		*pFPGA_PULSE_ABS_PROTOCOL_HIGH;
			break;
		  }
		  case	VAR_ID_EX_ADC_SAMPLE:
		  {
                pdata[2]             =      *pFPGA_EX_CMD_ADC_AXIS0;
                pdata[3]             =      *pFPGA_EX_CMD_ADC_AXIS1;

                //zhang.dechong adc
                volatile int32_t adc_data0 = 0;
                volatile int32_t adc_data1 = 0;

                hal_adc_read((axis == 0) ? gdev_group.p_adc_ain0 : gdev_group.p_adc_ain1, HAL_ADC_AIN1_SLOT, &adc_data0);
                hal_adc_read((axis == 0) ? gdev_group.p_adc_ain0 : gdev_group.p_adc_ain1, HAL_ADC_AIN2_SLOT, &adc_data1);
                // // adc_data0          = (adc_data0 > 49640)?	49640 : adc_data0;
                // // adc_data1          = (adc_data1 > 49640)?	49640 : adc_data1;
                // adc_data0=(adc_data0-(int32_t)24933);
                // adc_data1=(adc_data1-(int32_t)24933);
                // //pdata[4]             =       		(int16_t)(((uint32_t)adc_data0 * (uint32_t)21627 + (uint32_t)16384) >> 15);
                // //pdata[5]             =      		(int16_t)(((uint32_t)adc_data1 * (uint32_t)21627 + (uint32_t)16384) >> 15);
                // adc_data0=  ((int32_t)adc_data0 * 27034 + 8192) >> 14;//1.65
                // adc_data1=  ((int32_t)adc_data1 * 27034 + 8192) >> 14;
                // pdata[4]=   (adc_data0 > 32767)? 32767 : (adc_data0 < -32768)? -32768 : adc_data0;
                // pdata[5]=   (adc_data1 > 32767)? 32767 : (adc_data1 < -32768)? -32768 : adc_data1;

                pdata[4]            =       (int16)(adc_data0 - 32768);
                pdata[5]            =       (int16)(adc_data1 - 32768);

                pdata[6]            =       (axis == 0) ? *pFPGA_EX_CMD_ADC_AXIS0 : *pFPGA_EX_CMD_ADC_AXIS1;      // fpga ai1 raw code of addressed axis
                pdata[7]            =       (axis == 0) ? *pFPGA_CHANNEL2_ADC_AXIS0 : *pFPGA_CHANNEL2_ADC_AXIS1;  // fpga ai2 raw code of addressed axis

  			break;
		  }
		  case	VAR_ID_IDF_JRATE_VALUE:
		  {
			pdata[2] 				 = 		gSevDrv.sev_obj[axis].vel.atn.jrate;
			break;
		  }
		  case	VAR_ID_POS_CTL_ERR_VALUE:
		  {
			*((int32 *)(pdata + 2))  =		gSevDrv.sev_obj[axis].pos.ctl.err;
			break;
		  }
		  case	VAR_ID_IO_IN_POL_VALUE:
		  {
			if (axis == 0)
			{
				  pdata[2]			=		*pFPGA_DIGIT_IO_IN_POL_AXIS0;
			}
			else
			{
				  pdata[2]			=		*pFPGA_DIGIT_IO_IN_POL_AXIS1;
			}
			break;
		  }
		  case	VAR_ID_GANTRY_EN_VALUE:
		  {
				pdata[2]			=		gSevDrv.sev_obj[axis].pos.seq.prm.mask_flag.bit.GTRY;

				break;
		  }
          case  VAR_ID_MPD_PRM_RM_VALUE:
          {
                pdata[2]			=		gSevDrv.sev_obj[axis].mpd.prm.pm.Rm;
                pdata[3]			=		gSevDrv.sev_obj[axis].mpd.prm.pm.Ld;
                pdata[4]			=		gSevDrv.sev_obj[axis].mpd.lrp_state;
                pdata[5]            =       gSevDrv.sev_obj[axis].mpd.prm.pm.PHIm;
                pdata[6]            =       gSevDrv.sev_obj[axis].mpd.prm.pm.PPN;

                break;
          }
      case  VAR_ID_ENC_ABS_PROTOCOL2:
          {
                *pFPGA_ENCD_AXIS_SEL_ID         	=       (axis + 2);
                *pFPGA_ENCD_PAGE_ID               	=       4;

                pdata[2]							=		*pFPGA_PULSE_ABS_PROTOCOL_LOW;
                pdata[3]  							=		*pFPGA_PULSE_ABS_PROTOCOL_HIGH;
                break;
          }
        default:
		  {
          	break;
		  }
        }
//---------------------------------------------------------------------------------------------------------
		rt_state							=	OK_MPRS;
	}
//---------------------------------------------------------------------------------------------------------
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void    MpiResetSystem(void* m_data)
{
    Uint16	rt_state = OK_MPRS;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
    int16   i;

 //---------------------------------------------------------------------------------------------------------
	pdata 	                        = 	m_data;
	axis  	                        =	gTungComm.id_pack.bit.AXIS;
	wr_flag	                        =	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
    //if servo on
	for(i = 0;i<SERVO_AXIS_NUM;++i)
	{
	  if(gSevDrv.sev_chd[i].serv_ready)
	  {
		rt_state                    =       ILLEGAL_OPEA_MPRS;
	  }
	}

	if(rt_state == OK_MPRS)
	{
	  //write cmd
	  if (WRITE_TUN_COMM == wr_flag)
	  {
        gBgMang.rstSys.rst_sys_flag = 1;
		rt_state	                =		OK_MPRS;
	  }
	  else
	  {
		rt_state	                =		OK_MPRS;
	  }
	}
	pdata[0]		        =	rt_state;
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////
void    MpiCheckResetFinish(void* m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))	=	gSevDrv.sev_task[axis].idle_cnt;
		rt_state	                =	OK_MPRS;
	}
	pdata[0]		                =	rt_state;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////
void    MpiRdDspVersion(void* m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]	                =	gDspSoftMainVersion;
		rt_state	                =	OK_MPRS;
	}
	pdata[0]		                =	rt_state;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////
void    MpiClrAlram(void* m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
		if (gSevDrv.sev_obj[axis].cur.pro.alm_flag == TRUE)
		{
        	gSevDrv.sev_task[axis].clr_sts  =   TRUE;
		}

	  	rt_state	                    =	OK_MPRS;
	}
	else
	{
		rt_state	                =	OK_MPRS;
	}
	pdata[0]		                =	rt_state;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////
void    MpiRdAlarmCodeLog(void* m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
    Uint32  alarm_code_tmp = 0;
    Uint16  cur_index_tmp = 0;
    Uint16  i = 1,j = 0;

 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	rt_state	=	OK_MPRS;
	}
	else
	{
		rt_state	                =	OK_MPRS;
	}
	pdata[0]		                =	rt_state;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////
void    MpiRdAlarmTimesLog(void* m_data)
{
    Uint16	rt_state;
  	Uint16 	*pdata;
	Uint16	axis, wr_flag;
    Uint16  alarm_times_tmp = 0;

    Uint16  i = 1,j = 0;

 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	rt_state	=	OK_MPRS;
	}
	else
	{
       rt_state	                =	OK_MPRS;
	}
	pdata[0]		            =	rt_state;
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiFnSecVelWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	sx, sy, kx, ky;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].vel.ctl.prm.fn_sec_5		=	IQSatLimit(tmp, 30000, 1);

		sx												=	24;
	 	kx												=	IQPcalKxmulx(IQ24(0.404258996),gSevDrv.sev_obj[axis].cur.mot.Nos_1, gSevDrv.sev_obj[axis].cur.mot.Jm_1, &sx);
		kx												=	IQPcalKxmulx(kx,gSevDrv.sev_obj[axis].vel.ctl.prm.fn_sec_5,(100+gSevDrv.sev_obj[axis].cur.mot.Jrat_1) , &sx);

	 	sy												=	0;
		ky												=	IQPcalKxmulx(gSevDrv.sev_obj[axis].cur.mot.Imax_1,gSevDrv.sev_obj[axis].cur.mot.Kti,6000, &sy);
	 	gSevDrv.sev_obj[axis].vel.ctl.prm.kv_sec		=	IQPcalKxdivx(kx,sx,ky,sy,24);

		if (gSevDrv.sev_obj[axis].vel.ctl.prm.ti_sec_5 == 32767)
		{
		  	gSevDrv.sev_obj[axis].vel.ctl.prm.ki_sec	=	0;
		}
		else
		{
	 		sx						=	0;
	 		gSevDrv.sev_obj[axis].vel.ctl.prm.ki_sec		=	IQScalKskxkx(gSevDrv.sev_obj[axis].vel.ctl.prm.kv_sec,gSevDrv.sev_obj[axis].vel.ctl.prm.ts,(10*gSevDrv.sev_obj[axis].vel.ctl.prm.ti_sec_5), &sx, 24);
		}
//--------------------------------------------------------------------------------------------------------
	 if (gSevDrv.sev_obj[axis].vel.ctl.prm.kvi_sel == KVI_FST)
	 {
		 gSevDrv.sev_obj[axis].vel.ctl.prm.kv		=	gSevDrv.sev_obj[axis].vel.ctl.prm.kv_fst;
		 gSevDrv.sev_obj[axis].vel.ctl.prm.ki		=	gSevDrv.sev_obj[axis].vel.ctl.prm.ki_fst;
	 }
	 else
	 {
		 gSevDrv.sev_obj[axis].vel.ctl.prm.kv		=	gSevDrv.sev_obj[axis].vel.ctl.prm.kv_sec;
		 gSevDrv.sev_obj[axis].vel.ctl.prm.ki		=	gSevDrv.sev_obj[axis].vel.ctl.prm.ki_sec;
	 }
//--------------------------------------------------------------------------------------------------------

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.ctl.prm.fn_sec_5;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
void	MpiTiSecVelWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	sx, sy, kx, ky;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].vel.ctl.prm.ti_sec_5		=	IQSatLimit(tmp, 32767, 1);

		sx												=	24;
	 	kx												=	IQPcalKxmulx(IQ24(0.404258996),gSevDrv.sev_obj[axis].cur.mot.Nos_1, gSevDrv.sev_obj[axis].cur.mot.Jm_1, &sx);
		kx												=	IQPcalKxmulx(kx,gSevDrv.sev_obj[axis].vel.ctl.prm.fn_sec_5,(100+gSevDrv.sev_obj[axis].cur.mot.Jrat_1) , &sx);

	 	sy												=	0;
		ky												=	IQPcalKxmulx(gSevDrv.sev_obj[axis].cur.mot.Imax_1,gSevDrv.sev_obj[axis].cur.mot.Kti,6000, &sy);
	 	gSevDrv.sev_obj[axis].vel.ctl.prm.kv_sec		=	IQPcalKxdivx(kx,sx,ky,sy,24);

		if (gSevDrv.sev_obj[axis].vel.ctl.prm.ti_sec_5 == 32767)
		{
		  	gSevDrv.sev_obj[axis].vel.ctl.prm.ki_sec	=	0;
		}
		else
		{
	 		sx						=	0;
	 		gSevDrv.sev_obj[axis].vel.ctl.prm.ki_sec		=	IQScalKskxkx(gSevDrv.sev_obj[axis].vel.ctl.prm.kv_sec,gSevDrv.sev_obj[axis].vel.ctl.prm.ts,(10*gSevDrv.sev_obj[axis].vel.ctl.prm.ti_sec_5), &sx, 24);
		}
//--------------------------------------------------------------------------------------------------------
	 if (gSevDrv.sev_obj[axis].vel.ctl.prm.kvi_sel == KVI_FST)
	 {
		 gSevDrv.sev_obj[axis].vel.ctl.prm.kv		=	gSevDrv.sev_obj[axis].vel.ctl.prm.kv_fst;
		 gSevDrv.sev_obj[axis].vel.ctl.prm.ki		=	gSevDrv.sev_obj[axis].vel.ctl.prm.ki_fst;
	 }
	 else
	 {
		 gSevDrv.sev_obj[axis].vel.ctl.prm.kv		=	gSevDrv.sev_obj[axis].vel.ctl.prm.kv_sec;
		 gSevDrv.sev_obj[axis].vel.ctl.prm.ki		=	gSevDrv.sev_obj[axis].vel.ctl.prm.ki_sec;
	 }
//--------------------------------------------------------------------------------------------------------

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.ctl.prm.ti_sec_5;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiFnSecPosWr(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp, sx;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].pos.ctl.prm.fn_sec_6		=	IQSatLimit(tmp, 32000, 0);

		sx												=	0;
		ltmp											=	IQScalKxgain(gSevDrv.sev_obj[axis].pos.ctl.prm.fn_sec_6, 603, gSevDrv.sev_obj[axis].cur.mot.Nos_1,&sx,0);
		gSevDrv.sev_obj[axis].pos.ctl.prm.kp_sec		=	IQPcalKxgain(ltmp,0x100000,gSevDrv.sev_obj[axis].cur.rsv.prm.line_num_pctl,&sx,24);


		if (gSevDrv.sev_obj[axis].pos.ctl.prm.kp_sel == KP_FST)
		{
			gSevDrv.sev_obj[axis].pos.ctl.prm.kp		=	gSevDrv.sev_obj[axis].pos.ctl.prm.kp_fst;
		}
		else
		{
			gSevDrv.sev_obj[axis].pos.ctl.prm.kp		=	gSevDrv.sev_obj[axis].pos.ctl.prm.kp_sec;
		}

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.ctl.prm.fn_sec_6;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiOutBkRelease(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		if (tmp != 1)
		{
			gSevDrv.sev_obj[axis].cur.pwr.act_res_ob_flag		=	FALSE;
		}
		else
		{
			gSevDrv.sev_obj[axis].cur.pwr.act_res_ob_flag		=	TRUE;
		}


	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].cur.pwr.act_res_ob_flag;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiVctlMutiSegMode(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		if ((tmp == 1) || (tmp == 2))
		{
			gSevDrv.sev_obj[axis].vel.ctl.prm.kvi_sw_en	=	tmp;
		}
		else
		{
			gSevDrv.sev_obj[axis].vel.ctl.prm.kvi_sw_en	=	0;
		}

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.ctl.prm.kvi_sw_en;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
void	MpiVctlPiSwTim(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].vel.ctl.prm.kvi_sw_tim		=	IQSatLimit(tmp, 32767, 1);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.ctl.prm.kvi_sw_tim;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiVctlSwUpperSpd(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));
		gSevDrv.sev_obj[axis].vel.ctl.prm.kvi_sw_spd_ulim		=	IQSatLimit(ltmp, 0x2000000, 0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))				=	gSevDrv.sev_obj[axis].vel.ctl.prm.kvi_sw_spd_ulim;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiVctlSwLowerSpd(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));
		gSevDrv.sev_obj[axis].vel.ctl.prm.kvi_sw_spd_llim		=	IQSatLimit(ltmp, 0x2000000, 0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].vel.ctl.prm.kvi_sw_spd_llim;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
//---------------------------------------------------------------------------------------------------------
void	MpiPctlMutiSegMode(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		if ((tmp == 1) || (tmp == 2))
		{
			gSevDrv.sev_obj[axis].pos.ctl.prm.kp_sw_en		=	tmp;
		}
		else
		{
			gSevDrv.sev_obj[axis].pos.ctl.prm.kp_sw_en		=	0;
		}

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.ctl.prm.kp_sw_en;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
void	MpiPctlFnSwTim(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		gSevDrv.sev_obj[axis].pos.ctl.prm.kp_sw_tim		=	IQSatLimit(tmp, 32767, 1);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.ctl.prm.kp_sw_tim;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiPctlSwUpperSpd(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));
		gSevDrv.sev_obj[axis].pos.ctl.prm.kp_sw_spd_ulim		=	IQSatLimit(ltmp, 0x2000000, 0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].pos.ctl.prm.kp_sw_spd_ulim;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
void	MpiPctlSwLowerSpd(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));
		gSevDrv.sev_obj[axis].pos.ctl.prm.kp_sw_spd_llim		=	IQSatLimit(ltmp, 0x2000000, 0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].pos.ctl.prm.kp_sw_spd_llim;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
//---------------------------------------------------------------------------------------------------------
void	MpiIcmdFitSel(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		if ((tmp >= 1) && (tmp <= 4))
		{
			gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fit_sel		=	(tFitSel)(tmp);
		}
		else
		{
		  	gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fit_sel		=	SHORT_CIRCUIT;
		}

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fit_sel;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiIcmdOneLpfFn(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fn1		=	IQSatLimit(ltmp, 30000, 1);

		insel	=	gSevDrv.sev_obj[axis].vel.trf.prm.un_sel & 0x00FF;

		gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kf1			=	KENPcalKf1gain(gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fn1, gSevDrv.sev_obj[axis].vel.trf.prm.ts, insel);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))			=	gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fn1;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiIcmdSecLpfFn(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fn2		=	IQSatLimit(ltmp, 30000, 1);

		insel	=	gSevDrv.sev_obj[axis].vel.trf.prm.un_sel & 0x00FF;

		KENPcalKf2gain(gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fn2, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].qx2, \
		  			gSevDrv.sev_obj[axis].vel.trf.prm.ts, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kf2, insel);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))			=	gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fn2;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiIcmdSecLpfQx(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].qx2		=	IQSatLimit(ltmp, 30000, 1);

		insel	=	gSevDrv.sev_obj[axis].vel.trf.prm.un_sel & 0x00FF;

		KENPcalKf2gain(gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fn2, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].qx2, \
		  			gSevDrv.sev_obj[axis].vel.trf.prm.ts, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kf2, insel);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))			=	gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].qx2;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiIcmdNchFn(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fn_nch		=	IQSatLimit(ltmp, 30000, 1);

		ltmp		=	(gSevDrv.sev_obj[axis].vel.trf.prm.un_sel >> 8) & 0x000F;
		insel		=	(gSevDrv.sev_obj[axis].vel.trf.prm.un_sel & 0x00F0)| ltmp;

		if (gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fit_sel == NOTCH_FIT)
		{
			KENPcalKnf2gain(gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fn_nch, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].qx_nch, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kn_nch, \
						gSevDrv.sev_obj[axis].vel.trf.prm.ts, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kfn, insel);

		}
		else
		{
			KENPcalAdvKnf2gain(gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fn_nch, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].qx_nch, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kn_nch, \
						gSevDrv.sev_obj[axis].vel.trf.prm.ts, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kfn_ad, insel);
		}

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))			=	gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fn_nch;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiIcmdNchQx(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].qx_nch		=	IQSatLimit(ltmp, 30000, 1);

		ltmp		=	(gSevDrv.sev_obj[axis].vel.trf.prm.un_sel >> 8) & 0x000F;
		insel		=	(gSevDrv.sev_obj[axis].vel.trf.prm.un_sel & 0x00F0)| ltmp;

		if (gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fit_sel == NOTCH_FIT)
		{
			KENPcalKnf2gain(gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fn_nch, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].qx_nch, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kn_nch, \
						gSevDrv.sev_obj[axis].vel.trf.prm.ts, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kfn, insel);

		}
		else
		{
			KENPcalAdvKnf2gain(gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fn_nch, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].qx_nch, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kn_nch, \
						gSevDrv.sev_obj[axis].vel.trf.prm.ts, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kfn_ad, insel);
		}

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))				=	gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].qx_nch;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiIcmdNchKn(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kn_nch		=	IQSatLimit(ltmp, 30000, 1);

		ltmp		=	(gSevDrv.sev_obj[axis].vel.trf.prm.un_sel >> 8) & 0x000F;
		insel		=	(gSevDrv.sev_obj[axis].vel.trf.prm.un_sel & 0x00F0)| ltmp;

		if (gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fit_sel == NOTCH_FIT)
		{
			KENPcalKnf2gain(gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fn_nch, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].qx_nch, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kn_nch, \
						gSevDrv.sev_obj[axis].vel.trf.prm.ts, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kfn, insel);

		}
		else
		{
			KENPcalAdvKnf2gain(gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].fn_nch, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].qx_nch, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kn_nch, \
						gSevDrv.sev_obj[axis].vel.trf.prm.ts, gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kfn_ad, insel);
		}

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))				=	gSevDrv.sev_obj[axis].vel.trf.prm.prmf[0].kn_nch;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
//---------------------------------------------------------------------------------------------------------
void	MpiPcmdFitSel(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		if ((tmp >= 1) && (tmp <= 4))
		{
			gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fit_sel		=	(tFitSel)(tmp);
		}
		else
		{
		  	gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fit_sel		=	SHORT_CIRCUIT;
		}

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fit_sel;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiPcmdOneLpfFn(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fn1		=	IQSatLimit(ltmp, 30000, 1);

		insel	=	gSevDrv.sev_obj[axis].pos.fit.prm.un_sel & 0x00FF;

		gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kf1			=	KENPcalKf1gain(gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fn1, gSevDrv.sev_obj[axis].pos.fit.prm.ts, insel);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fn1;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiPcmdSecLpfFn(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fn2		=	IQSatLimit(ltmp, 30000, 1);

		insel	=	gSevDrv.sev_obj[axis].pos.fit.prm.un_sel & 0x00FF;

		KENPcalKf2gain(gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fn2, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].qx2, \
		  		gSevDrv.sev_obj[axis].pos.fit.prm.ts, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kf2, insel);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fn2;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiPcmdSecLpfQx(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].qx2		=	IQSatLimit(ltmp, 30000, 1);

		insel	=	gSevDrv.sev_obj[axis].pos.fit.prm.un_sel & 0x00FF;

		KENPcalKf2gain(gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fn2, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].qx2, \
		  		gSevDrv.sev_obj[axis].pos.fit.prm.ts, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kf2, insel);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))				=	gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].qx2;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiPcmdNchFn(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fn_nch		=	IQSatLimit(ltmp, 30000, 1);

		ltmp		=	(gSevDrv.sev_obj[axis].pos.fit.prm.un_sel >> 8) & 0x000F;
		insel		=	(gSevDrv.sev_obj[axis].pos.fit.prm.un_sel & 0x00F0)| ltmp;

		if (gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fit_sel == NOTCH_FIT)
		{
			KENPcalKnf2gain(gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fn_nch, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].qx_nch, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kn_nch, \
				gSevDrv.sev_obj[axis].pos.fit.prm.ts, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kfn, insel);
		}
		else
		{
			KENPcalAdvKnf2gain(gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fn_nch, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].qx_nch, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kn_nch, \
				gSevDrv.sev_obj[axis].pos.fit.prm.ts, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kfn_ad, insel);
		}

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))				=	gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fn_nch;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiPcmdNchQx(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].qx_nch		=	IQSatLimit(ltmp, 30000, 1);

		ltmp		=	(gSevDrv.sev_obj[axis].pos.fit.prm.un_sel >> 8) & 0x000F;
		insel		=	(gSevDrv.sev_obj[axis].pos.fit.prm.un_sel & 0x00F0)| ltmp;

		if (gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fit_sel == NOTCH_FIT)
		{
			KENPcalKnf2gain(gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fn_nch, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].qx_nch, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kn_nch, \
				gSevDrv.sev_obj[axis].pos.fit.prm.ts, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kfn, insel);
		}
		else
		{
			KENPcalAdvKnf2gain(gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fn_nch, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].qx_nch, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kn_nch, \
				gSevDrv.sev_obj[axis].pos.fit.prm.ts, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kfn_ad, insel);
		}

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].qx_nch;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiPcmdNchKn(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kn_nch		=	IQSatLimit(ltmp, 30000, 1);

		ltmp		=	(gSevDrv.sev_obj[axis].pos.fit.prm.un_sel >> 8) & 0x000F;
		insel		=	(gSevDrv.sev_obj[axis].pos.fit.prm.un_sel & 0x00F0)| ltmp;

		if (gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fit_sel == NOTCH_FIT)
		{
			KENPcalKnf2gain(gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fn_nch, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].qx_nch, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kn_nch, \
				gSevDrv.sev_obj[axis].pos.fit.prm.ts, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kfn, insel);
		}
		else
		{
			KENPcalAdvKnf2gain(gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].fn_nch, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].qx_nch, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kn_nch, \
				gSevDrv.sev_obj[axis].pos.fit.prm.ts, gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kfn_ad, insel);
		}

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))				=	gSevDrv.sev_obj[axis].pos.fit.prm.prmf[0].kn_nch;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiPcmdFitMask(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].pos.fit.prm.mask_flag.all		=	(Uint16)(tmp);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.fit.prm.mask_flag.all;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiPcmdFirMafTim(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].pos.fit.prm.maf_num		=	IQSatLimit(tmp, 1001, 1);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.fit.prm.maf_num;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiPcmdDirSet(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		if (tmp == NEGATIVE_DIR_PCMD)
		{
			gSevDrv.sev_obj[axis].pos.seq.prm.posr_dir		=	NEGATIVE_DIR_PCMD;
		}
		else
		{
			gSevDrv.sev_obj[axis].pos.seq.prm.posr_dir		=	POSITIVE_DIR_PCMD;
		}



	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.seq.prm.posr_dir;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
//---------------------------------------------------------------------------------------------------------
void	MpiMotionProfVel(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	ltmp;
	Uint32	xx[2];
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].pos.mkr.prm.maxspd		=	IQSatLimit(ltmp, 0x4000000, 1);

		MPY3232(((int64)(gSevDrv.sev_obj[axis].pos.mkr.prm.osvpm) << 4), ((int64)(gSevDrv.sev_obj[axis].pos.mkr.prm.maxspd) << 4),xx);
    	gSevDrv.sev_obj[axis].pos.mkr.prm.maxvp		=	xx[1] >> (8 - gSevDrv.sev_obj[axis].pos.mkr.prm.pshlx);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].pos.mkr.prm.maxspd;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiMotionProfAcc(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	kx, sx;
	int32	kunit, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].pos.mkr.prm.accrate		=	IQSatLimit(ltmp, 0x40000000, 1);

//---------------------------------------------------------------------------------------------------------
		kunit					=	((gSevDrv.sev_obj[axis].pos.mkr.prm.insel & 0xF0)==0)? 1 : 1000;

		sx						=	gSevDrv.sev_obj[axis].pos.mkr.prm.pshlx;
		kx						=	IQPcalKxmulx(kunit, kunit, 100000000, &sx );
		sx						=	-sx;
		kx						=	IQPcalKxgain(gSevDrv.sev_obj[axis].pos.mkr.prm.ts, gSevDrv.sev_obj[axis].pos.mkr.prm.ts, kx, &sx, -1);
//---------------------------------------------------------------------------------------------------------
		sx						=	0;
		gSevDrv.sev_obj[axis].pos.mkr.prm.vpacc		=	IQPcalKskxkx(kx, gSevDrv.sev_obj[axis].pos.mkr.prm.accrate, 1, &sx, -24 );
		if (gSevDrv.sev_obj[axis].pos.mkr.prm.vpacc <= 0)
		{
			gSevDrv.sev_obj[axis].pos.mkr.prm.vpacc	=	1;
		}

		sx						=	0;
		gSevDrv.sev_obj[axis].pos.mkr.prm.vpdec		=	IQPcalKskxkx(kx, gSevDrv.sev_obj[axis].pos.mkr.prm.decrate, 1, &sx, -24 );
		if (gSevDrv.sev_obj[axis].pos.mkr.prm.vpdec <= 0)
		{
			gSevDrv.sev_obj[axis].pos.mkr.prm.vpdec	=	1;
		}
//---------------------------------------------------------------------------------------------------------
		gSevDrv.sev_obj[axis].pos.mkr.prm.vpamx		=	gSevDrv.sev_obj[axis].pos.mkr.prm.vpacc / gSevDrv.sev_obj[axis].pos.mkr.prm.vpdec;
		gSevDrv.sev_obj[axis].pos.mkr.prm.vparx		=	gSevDrv.sev_obj[axis].pos.mkr.prm.vpacc - (gSevDrv.sev_obj[axis].pos.mkr.prm.vpamx * gSevDrv.sev_obj[axis].pos.mkr.prm.vpdec);

		if (gSevDrv.sev_obj[axis].pos.mkr.prm.vpamx & 0x0001)
		{
			gSevDrv.sev_obj[axis].pos.mkr.prm.vpapx		=	((gSevDrv.sev_obj[axis].pos.mkr.prm.vpamx+1)>>1)*(gSevDrv.sev_obj[axis].pos.mkr.prm.vpacc + gSevDrv.sev_obj[axis].pos.mkr.prm.vparx);
		}
		else
		{
			gSevDrv.sev_obj[axis].pos.mkr.prm.vpapx		=	(gSevDrv.sev_obj[axis].pos.mkr.prm.vpamx+1)*((gSevDrv.sev_obj[axis].pos.mkr.prm.vpacc + gSevDrv.sev_obj[axis].pos.mkr.prm.vparx)>>1);
		}
//---------------------------------------------------------------------------------------------------------
	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].pos.mkr.prm.accrate;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiMotionProfDec(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	kx, sx;
	int32	kunit, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].pos.mkr.prm.decrate		=	IQSatLimit(ltmp, 0x40000000, 1);

//---------------------------------------------------------------------------------------------------------
		kunit					=	((gSevDrv.sev_obj[axis].pos.mkr.prm.insel & 0xF0)==0)? 1 : 1000;

		sx						=	gSevDrv.sev_obj[axis].pos.mkr.prm.pshlx;
		kx						=	IQPcalKxmulx(kunit, kunit, 100000000, &sx );
		sx						=	-sx;
		kx						=	IQPcalKxgain(gSevDrv.sev_obj[axis].pos.mkr.prm.ts, gSevDrv.sev_obj[axis].pos.mkr.prm.ts, kx, &sx, -1);
//---------------------------------------------------------------------------------------------------------
		sx						=	0;
		gSevDrv.sev_obj[axis].pos.mkr.prm.vpacc		=	IQPcalKskxkx(kx, gSevDrv.sev_obj[axis].pos.mkr.prm.accrate, 1, &sx, -24 );
		if (gSevDrv.sev_obj[axis].pos.mkr.prm.vpacc <= 0)
		{
			gSevDrv.sev_obj[axis].pos.mkr.prm.vpacc	=	1;
		}

		sx						=	0;
		gSevDrv.sev_obj[axis].pos.mkr.prm.vpdec		=	IQPcalKskxkx(kx, gSevDrv.sev_obj[axis].pos.mkr.prm.decrate, 1, &sx, -24 );
		if (gSevDrv.sev_obj[axis].pos.mkr.prm.vpdec <= 0)
		{
			gSevDrv.sev_obj[axis].pos.mkr.prm.vpdec	=	1;
		}
//---------------------------------------------------------------------------------------------------------
		gSevDrv.sev_obj[axis].pos.mkr.prm.vpamx		=	gSevDrv.sev_obj[axis].pos.mkr.prm.vpacc / gSevDrv.sev_obj[axis].pos.mkr.prm.vpdec;
		gSevDrv.sev_obj[axis].pos.mkr.prm.vparx		=	gSevDrv.sev_obj[axis].pos.mkr.prm.vpacc - (gSevDrv.sev_obj[axis].pos.mkr.prm.vpamx * gSevDrv.sev_obj[axis].pos.mkr.prm.vpdec);

		if (gSevDrv.sev_obj[axis].pos.mkr.prm.vpamx & 0x0001)
		{
			gSevDrv.sev_obj[axis].pos.mkr.prm.vpapx		=	((gSevDrv.sev_obj[axis].pos.mkr.prm.vpamx+1)>>1)*(gSevDrv.sev_obj[axis].pos.mkr.prm.vpacc + gSevDrv.sev_obj[axis].pos.mkr.prm.vparx);
		}
		else
		{
			gSevDrv.sev_obj[axis].pos.mkr.prm.vpapx		=	(gSevDrv.sev_obj[axis].pos.mkr.prm.vpamx+1)*((gSevDrv.sev_obj[axis].pos.mkr.prm.vpacc + gSevDrv.sev_obj[axis].pos.mkr.prm.vparx)>>1);
		}
//---------------------------------------------------------------------------------------------------------

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].pos.mkr.prm.decrate;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiMotionZeroDelay(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].pos.seq.prm.move_delay_times		=	IQSatLimit(ltmp, 0x40000000, 0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))			=	gSevDrv.sev_obj[axis].pos.seq.prm.move_delay_times;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiMotionModeSet(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		if (tmp == 1)
		{
			gSevDrv.sev_obj[axis].pos.seq.prm.move_mode		=	1;
		}
		else
		{
			gSevDrv.sev_obj[axis].pos.seq.prm.move_mode		=	0;
		}

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.seq.prm.move_mode;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiMotionEnOperation(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		if (tmp == 1)
		{
			gSevDrv.sev_obj[axis].pos.seq.prm.rec_mov_en		=	1;
		}
		else
		{
			gSevDrv.sev_obj[axis].pos.seq.prm.rec_mov_en		=	0;
		}

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.seq.prm.rec_mov_en;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
//---------------------------------------------------------------------------------------------------------
void	MpiPcmdSrcSel(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		gSevDrv.sev_obj[axis].pos.seq.prm.psrc_sel		=	IQSatLimit(tmp, 10, 0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.seq.prm.psrc_sel;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiVcmdSrcSel(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		gSevDrv.sev_obj[axis].pos.seq.prm.vsrc_sel		=	IQSatLimit(tmp, 10, 0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.seq.prm.vsrc_sel;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiNolOrLinCtlSel(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{

		gSevDrv.sev_obj[axis].pos.seq.prm.mask_flag.all				=	pdata[1];

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]			=	gSevDrv.sev_obj[axis].pos.seq.prm.mask_flag.all;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
//---------------------------------------------------------------------------------------------------------
void	MpiNolDiffGain(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp;
    int32	sx, sy, kx, ky;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].vel.nlc.prm.fgd		=	IQSatLimit(tmp, 30000, 1);
//---------------------------------------------------------------------------------------------------------
    	sx                              						=	24;
    	kx                              						=	IQPcalKxmulx(IQ24(0.643398175455), gSevDrv.sev_obj[axis].cur.mot.Nos_1, gSevDrv.sev_obj[axis].cur.mot.Jm_1, &sx);
    	kx                              						=	IQPcalKxmulx(kx, gSevDrv.sev_obj[axis].vel.nlc.prm.fgd, (100+gSevDrv.sev_obj[axis].cur.mot.Jrat_1) , &sx);

    	sy                              						=	0;
    	ky                              						=	IQPcalKxmulx(gSevDrv.sev_obj[axis].cur.mot.Imax_1, gSevDrv.sev_obj[axis].cur.mot.Kti, 60000, &sy);
    	gSevDrv.sev_obj[axis].vel.nlc.prm.kd                   	=	IQPcalKxdivx(kx,sx,ky,sy,24);

    	sx                              						=	0;
    	ltmp                            						=	IQScalKskxkx(gSevDrv.sev_obj[axis].vel.nlc.prm.kd, gSevDrv.sev_obj[axis].vel.nlc.prm.ts, 1000, &sx, 24);
    	sx                              						=	0;
    	gSevDrv.sev_obj[axis].vel.nlc.prm.kn                   	=   IQPcalKskxkx(ltmp, gSevDrv.sev_obj[axis].vel.nlc.prm.fgn, 1000, &sx, 24);
//---------------------------------------------------------------------------------------------------------
    	sx                              						=	0;
    	ltmp                            						=   IQScalKxgain(gSevDrv.sev_obj[axis].vel.nlc.prm.fgp, 60, gSevDrv.sev_obj[axis].cur.mot.Nos_1, &sx, 24);
    	sx                              						=   0;
    	gSevDrv.sev_obj[axis].vel.nlc.prm.kp                   	=   IQPcalKskskx(gSevDrv.sev_obj[axis].vel.nlc.prm.kd, ltmp, 1, &sx, 24);

    	sx                              						=	0;
    	ltmp                            						=   IQScalKxgain(gSevDrv.sev_obj[axis].vel.nlc.prm.fgi, 60, gSevDrv.sev_obj[axis].cur.mot.Nos_1, &sx, 24);
    	sx                              						=   0;
    	gSevDrv.sev_obj[axis].vel.nlc.prm.ki                   	=   IQPcalKskskx(gSevDrv.sev_obj[axis].vel.nlc.prm.kn, ltmp, 1, &sx, 24);
//---------------------------------------------------------------------------------------------------------
	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.nlc.prm.fgd;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiNolPropGain(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp;
    int32	sx, sy, kx, ky;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		gSevDrv.sev_obj[axis].vel.nlc.prm.fgp		=	IQSatLimit(tmp, 30000, 1);
//---------------------------------------------------------------------------------------------------------
    	sx                              						=	24;
    	kx                              						=	IQPcalKxmulx(IQ24(0.643398175455), gSevDrv.sev_obj[axis].cur.mot.Nos_1, gSevDrv.sev_obj[axis].cur.mot.Jm_1, &sx);
    	kx                              						=	IQPcalKxmulx(kx, gSevDrv.sev_obj[axis].vel.nlc.prm.fgd, (100+gSevDrv.sev_obj[axis].cur.mot.Jrat_1) , &sx);

    	sy                              						=	0;
    	ky                              						=	IQPcalKxmulx(gSevDrv.sev_obj[axis].cur.mot.Imax_1, gSevDrv.sev_obj[axis].cur.mot.Kti, 60000, &sy);
    	gSevDrv.sev_obj[axis].vel.nlc.prm.kd                   	=	IQPcalKxdivx(kx,sx,ky,sy,24);

    	sx                              						=	0;
    	ltmp                            						=	IQScalKskxkx(gSevDrv.sev_obj[axis].vel.nlc.prm.kd, gSevDrv.sev_obj[axis].vel.nlc.prm.ts, 1000, &sx, 24);
    	sx                              						=	0;
    	gSevDrv.sev_obj[axis].vel.nlc.prm.kn                   	=   IQPcalKskxkx(ltmp, gSevDrv.sev_obj[axis].vel.nlc.prm.fgn, 1000, &sx, 24);
//---------------------------------------------------------------------------------------------------------
    	sx                              						=	0;
    	ltmp                            						=   IQScalKxgain(gSevDrv.sev_obj[axis].vel.nlc.prm.fgp, 60, gSevDrv.sev_obj[axis].cur.mot.Nos_1, &sx, 24);
    	sx                              						=   0;
    	gSevDrv.sev_obj[axis].vel.nlc.prm.kp                   	=   IQPcalKskskx(gSevDrv.sev_obj[axis].vel.nlc.prm.kd, ltmp, 1, &sx, 24);

    	sx                              						=	0;
    	ltmp                            						=   IQScalKxgain(gSevDrv.sev_obj[axis].vel.nlc.prm.fgi, 60, gSevDrv.sev_obj[axis].cur.mot.Nos_1, &sx, 24);
    	sx                              						=   0;
    	gSevDrv.sev_obj[axis].vel.nlc.prm.ki                   	=   IQPcalKskskx(gSevDrv.sev_obj[axis].vel.nlc.prm.kn, ltmp, 1, &sx, 24);
//---------------------------------------------------------------------------------------------------------

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.nlc.prm.fgp;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiNolInteGain(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp;
    int32	sx, sy, kx, ky;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		gSevDrv.sev_obj[axis].vel.nlc.prm.fgi		=	IQSatLimit(tmp, 30000, 1);
//---------------------------------------------------------------------------------------------------------
    	sx                              						=	24;
    	kx                              						=	IQPcalKxmulx(IQ24(0.643398175455), gSevDrv.sev_obj[axis].cur.mot.Nos_1, gSevDrv.sev_obj[axis].cur.mot.Jm_1, &sx);
    	kx                              						=	IQPcalKxmulx(kx, gSevDrv.sev_obj[axis].vel.nlc.prm.fgd, (100+gSevDrv.sev_obj[axis].cur.mot.Jrat_1) , &sx);

    	sy                              						=	0;
    	ky                              						=	IQPcalKxmulx(gSevDrv.sev_obj[axis].cur.mot.Imax_1, gSevDrv.sev_obj[axis].cur.mot.Kti, 60000, &sy);
    	gSevDrv.sev_obj[axis].vel.nlc.prm.kd                   	=	IQPcalKxdivx(kx,sx,ky,sy,24);

    	sx                              						=	0;
    	ltmp                            						=	IQScalKskxkx(gSevDrv.sev_obj[axis].vel.nlc.prm.kd, gSevDrv.sev_obj[axis].vel.nlc.prm.ts, 1000, &sx, 24);
    	sx                              						=	0;
    	gSevDrv.sev_obj[axis].vel.nlc.prm.kn                   	=   IQPcalKskxkx(ltmp, gSevDrv.sev_obj[axis].vel.nlc.prm.fgn, 1000, &sx, 24);
//---------------------------------------------------------------------------------------------------------
    	sx                              						=	0;
    	ltmp                            						=   IQScalKxgain(gSevDrv.sev_obj[axis].vel.nlc.prm.fgp, 60, gSevDrv.sev_obj[axis].cur.mot.Nos_1, &sx, 24);
    	sx                              						=   0;
    	gSevDrv.sev_obj[axis].vel.nlc.prm.kp                   	=   IQPcalKskskx(gSevDrv.sev_obj[axis].vel.nlc.prm.kd, ltmp, 1, &sx, 24);

    	sx                              						=	0;
    	ltmp                            						=   IQScalKxgain(gSevDrv.sev_obj[axis].vel.nlc.prm.fgi, 60, gSevDrv.sev_obj[axis].cur.mot.Nos_1, &sx, 24);
    	sx                              						=   0;
    	gSevDrv.sev_obj[axis].vel.nlc.prm.ki                   	=   IQPcalKskskx(gSevDrv.sev_obj[axis].vel.nlc.prm.kn, ltmp, 1, &sx, 24);
//---------------------------------------------------------------------------------------------------------

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.nlc.prm.fgi;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiNolNolGain(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp;
    int32	sx, sy, kx, ky;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		gSevDrv.sev_obj[axis].vel.nlc.prm.fgn		=	IQSatLimit(tmp, 30000, 1);
//---------------------------------------------------------------------------------------------------------
    	sx                              						=	24;
    	kx                              						=	IQPcalKxmulx(IQ24(0.643398175455), gSevDrv.sev_obj[axis].cur.mot.Nos_1, gSevDrv.sev_obj[axis].cur.mot.Jm_1, &sx);
    	kx                              						=	IQPcalKxmulx(kx, gSevDrv.sev_obj[axis].vel.nlc.prm.fgd, (100+gSevDrv.sev_obj[axis].cur.mot.Jrat_1) , &sx);

    	sy                              						=	0;
    	ky                              						=	IQPcalKxmulx(gSevDrv.sev_obj[axis].cur.mot.Imax_1, gSevDrv.sev_obj[axis].cur.mot.Kti, 60000, &sy);
    	gSevDrv.sev_obj[axis].vel.nlc.prm.kd                   	=	IQPcalKxdivx(kx,sx,ky,sy,24);

    	sx                              						=	0;
    	ltmp                            						=	IQScalKskxkx(gSevDrv.sev_obj[axis].vel.nlc.prm.kd, gSevDrv.sev_obj[axis].vel.nlc.prm.ts, 1000, &sx, 24);
    	sx                              						=	0;
    	gSevDrv.sev_obj[axis].vel.nlc.prm.kn                   	=   IQPcalKskxkx(ltmp, gSevDrv.sev_obj[axis].vel.nlc.prm.fgn, 1000, &sx, 24);
//---------------------------------------------------------------------------------------------------------
    	sx                              						=	0;
    	ltmp                            						=   IQScalKxgain(gSevDrv.sev_obj[axis].vel.nlc.prm.fgp, 60, gSevDrv.sev_obj[axis].cur.mot.Nos_1, &sx, 24);
    	sx                              						=   0;
    	gSevDrv.sev_obj[axis].vel.nlc.prm.kp                   	=   IQPcalKskskx(gSevDrv.sev_obj[axis].vel.nlc.prm.kd, ltmp, 1, &sx, 24);

    	sx                              						=	0;
    	ltmp                            						=   IQScalKxgain(gSevDrv.sev_obj[axis].vel.nlc.prm.fgi, 60, gSevDrv.sev_obj[axis].cur.mot.Nos_1, &sx, 24);
    	sx                              						=   0;
    	gSevDrv.sev_obj[axis].vel.nlc.prm.ki                   	=   IQPcalKskskx(gSevDrv.sev_obj[axis].vel.nlc.prm.kn, ltmp, 1, &sx, 24);
//---------------------------------------------------------------------------------------------------------

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.nlc.prm.fgn;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiNolTqrSatLim(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	kx, ky;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].vel.nlc.prm.abs_rat		=	tmp;

	 	kx						=	(int32)(gSevDrv.sev_obj[axis].vel.nlc.prm.abs_rat) * \
		  							(int32)(gSevDrv.sev_obj[axis].vel.nlc.prm.pos_rat);				// Q24 = Q12 * Q12
		ky						=	-((int32)(gSevDrv.sev_obj[axis].vel.nlc.prm.abs_rat) * \
		  							(int32)(gSevDrv.sev_obj[axis].vel.nlc.prm.neg_rat));				// Q24 = Q12 * Q12

	 	gSevDrv.sev_obj[axis].vel.nlc.prm.xo_ulim		=	IQSatLimit(kx,0x04000000,0);
	 	gSevDrv.sev_obj[axis].vel.nlc.prm.xo_llim		=	IQSatLimit(ky,0,-0x04000000);

	 	gSevDrv.sev_obj[axis].vel.nlc.prm.xi_ulim		=	gSevDrv.sev_obj[axis].vel.nlc.prm.xo_ulim << 1;
	 	gSevDrv.sev_obj[axis].vel.nlc.prm.xi_llim		=	gSevDrv.sev_obj[axis].vel.nlc.prm.xo_llim << 1;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.nlc.prm.abs_rat;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiNolTqrPosLim(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	kx, ky;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		gSevDrv.sev_obj[axis].vel.nlc.prm.pos_rat		=	tmp;

	 	kx						=	(int32)(gSevDrv.sev_obj[axis].vel.nlc.prm.abs_rat) * \
		  							(int32)(gSevDrv.sev_obj[axis].vel.nlc.prm.pos_rat);				// Q24 = Q12 * Q12
		ky						=	-((int32)(gSevDrv.sev_obj[axis].vel.nlc.prm.abs_rat) * \
		  							(int32)(gSevDrv.sev_obj[axis].vel.nlc.prm.neg_rat));				// Q24 = Q12 * Q12

	 	gSevDrv.sev_obj[axis].vel.nlc.prm.xo_ulim		=	IQSatLimit(kx,0x04000000,0);
	 	gSevDrv.sev_obj[axis].vel.nlc.prm.xo_llim		=	IQSatLimit(ky,0,-0x04000000);

	 	gSevDrv.sev_obj[axis].vel.nlc.prm.xi_ulim		=	gSevDrv.sev_obj[axis].vel.nlc.prm.xo_ulim << 1;
	 	gSevDrv.sev_obj[axis].vel.nlc.prm.xi_llim		=	gSevDrv.sev_obj[axis].vel.nlc.prm.xo_llim << 1;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.nlc.prm.pos_rat;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiNolTqrNegLim(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32 	kx, ky;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		gSevDrv.sev_obj[axis].vel.nlc.prm.neg_rat		=	tmp;

	 	kx						=	(int32)(gSevDrv.sev_obj[axis].vel.nlc.prm.abs_rat) * \
		  							(int32)(gSevDrv.sev_obj[axis].vel.nlc.prm.pos_rat);				// Q24 = Q12 * Q12
		ky						=	-((int32)(gSevDrv.sev_obj[axis].vel.nlc.prm.abs_rat) * \
		  							(int32)(gSevDrv.sev_obj[axis].vel.nlc.prm.neg_rat));				// Q24 = Q12 * Q12

	 	gSevDrv.sev_obj[axis].vel.nlc.prm.xo_ulim		=	IQSatLimit(kx,0x04000000,0);
	 	gSevDrv.sev_obj[axis].vel.nlc.prm.xo_llim		=	IQSatLimit(ky,0,-0x04000000);

	 	gSevDrv.sev_obj[axis].vel.nlc.prm.xi_ulim		=	gSevDrv.sev_obj[axis].vel.nlc.prm.xo_ulim << 1;
	 	gSevDrv.sev_obj[axis].vel.nlc.prm.xi_llim		=	gSevDrv.sev_obj[axis].vel.nlc.prm.xo_llim << 1;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.nlc.prm.neg_rat;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiNolGrobalGain(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].vel.nlc.prm.ku_fst		=	IQSatLimit(ltmp, 0x40000000, 1);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].vel.nlc.prm.ku_fst;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiNolGrobalGainTwo(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].vel.nlc.prm.ku_sec		=	IQSatLimit(ltmp, 0x40000000, 1);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].vel.nlc.prm.ku_sec;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiNolGrobalGainSwMode(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		if ((tmp == 1) || (tmp == 2))
		{
			gSevDrv.sev_obj[axis].vel.nlc.prm.ku_sw_mode		=	(tCtlPrmSwMode)(tmp);
		}
		else
		{
		  	gSevDrv.sev_obj[axis].vel.nlc.prm.ku_sw_mode		=	ONE_SECTION_PRM;
		}
	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.nlc.prm.ku_sw_mode;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiNolGrobalGainSwTim(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		gSevDrv.sev_obj[axis].vel.nlc.prm.ku_sw_tim		=	IQSatLimit(tmp, 32000, 1);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.nlc.prm.ku_sw_tim;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiNolGrobalGainSwUpperSpd(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].vel.nlc.prm.ku_sw_spd_ulim		=	IQSatLimit(ltmp, 0x40000000, 0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))				=	gSevDrv.sev_obj[axis].vel.nlc.prm.ku_sw_spd_ulim;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiNolGrobalGainSwLowerSpd(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].vel.nlc.prm.ku_sw_spd_llim		=	IQSatLimit(ltmp, 0x40000000, 1);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].vel.nlc.prm.ku_sw_spd_llim;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
//---------------------------------------------------------------------------------------------------------
void	MpiAdvAntiVbraEn(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
		gSevDrv.sev_obj[axis].vel.nlc.prm.mask_flag.all		=	pdata[1];

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.nlc.prm.mask_flag.all;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiAdvAntiVbraFn(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));
		gSevDrv.sev_obj[axis].vel.nlc.prm.fn_bp			=	IQSatLimit(ltmp, 0x40000000, 1);

    	ltmp                            =	(gSevDrv.sev_obj[axis].vel.nlc.prm.un_sel >> 8) & 0x000F;
    	insel                           =	(gSevDrv.sev_obj[axis].vel.nlc.prm.un_sel & 0x00F0)| ltmp;

    	KENPcalAdvKnf2gain(gSevDrv.sev_obj[axis].vel.nlc.prm.fn_bp, gSevDrv.sev_obj[axis].vel.nlc.prm.qx_bp, gSevDrv.sev_obj[axis].vel.nlc.prm.kn_bp, \
		  			gSevDrv.sev_obj[axis].vel.nlc.prm.ts, gSevDrv.sev_obj[axis].vel.nlc.kf_bp, insel);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].vel.nlc.prm.fn_bp;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiAdvAntiVbraBw(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));
		gSevDrv.sev_obj[axis].vel.nlc.prm.qx_bp			=	IQSatLimit(ltmp, 0x40000000, 1);

    	ltmp                            =	(gSevDrv.sev_obj[axis].vel.nlc.prm.un_sel >> 8) & 0x000F;
    	insel                           =	(gSevDrv.sev_obj[axis].vel.nlc.prm.un_sel & 0x00F0)| ltmp;

    	KENPcalAdvKnf2gain(gSevDrv.sev_obj[axis].vel.nlc.prm.fn_bp, gSevDrv.sev_obj[axis].vel.nlc.prm.qx_bp, gSevDrv.sev_obj[axis].vel.nlc.prm.kn_bp, \
		  			gSevDrv.sev_obj[axis].vel.nlc.prm.ts, gSevDrv.sev_obj[axis].vel.nlc.kf_bp, insel);


	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].vel.nlc.prm.qx_bp;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiAdvAntiVbraGain(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));
		gSevDrv.sev_obj[axis].vel.nlc.prm.kav_to_perr			=	IQSatLimit(ltmp, 0x40000000, 0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].vel.nlc.prm.kav_to_perr;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
//---------------------------------------------------------------------------------------------------------
void	MpiAtugDiffGain(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].vel.atn.prm.fgd_stp		=	IQSatLimit(tmp, 30000, 1);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.atn.fgd;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiAtugPropGain(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].vel.atn.prm.fgp_stp		=	IQSatLimit(tmp, 30000, 1);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.atn.fgp;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiAtugIntegGain(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].vel.atn.prm.fgi_stp		=	IQSatLimit(tmp, 30000, 1);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.atn.fgi;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiAtugNolGain(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].vel.atn.prm.fgn_stp		=	IQSatLimit(tmp, 30000, 1);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.atn.fgn;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiAtugFinishState(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.atn.finish_flag;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
//---------------------------------------------------------------------------------------------------------
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void    MpiDigitIoInputState(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
		rt_state	=	OK_MPRS;
	}
	else
	{
	  if (axis == 0)
          {
              pdata[1]               =       *pFPGA_DIGIT_IO_IN_AXIS0;
          }
          else
          {
              pdata[1]               =       *pFPGA_DIGIT_IO_IN_AXIS1;
          }

          rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
//---------------------------------------------------------------------------------------------------------
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void    MpiDigitIoOutputState(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	 	if (axis == 0)
		{
		  	*pFPGA_DIGIT_IO_OUT_AXIS0               =       pdata[1];
		}
		else
		{
		  	*pFPGA_DIGIT_IO_OUT_AXIS1               =       pdata[1];
		}

		gSevDrv.sev_obj[axis].pos.apio.io_out_reg	=		pdata[1];

		rt_state	=	OK_MPRS;
	}
	else
	{
	 	if (axis == 0)
		{
		  	pdata[1]               =       *pFPGA_DIGIT_IO_OUT_AXIS0;
		}
		else
		{
		  	pdata[1]               =       *pFPGA_DIGIT_IO_OUT_AXIS1;
		}
		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
//---------------------------------------------------------------------------------------------------------
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void 	MpiAcquareMotorFixPos(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
		rt_state	=	OK_MPRS;
	}
	else
	{
	  	ltmp										=	gSevDrv.sev_obj[axis].cur.rsv.pos	-	gSevDrv.sev_obj[axis].pos.seq.prm.zcap_pos;
		gSevDrv.sev_obj[axis].pos.seq.prm.fix_pos	=	(ltmp < 0)?(ltmp + gSevDrv.sev_obj[axis].cur.rsv.prm.line_num_pctl) : ltmp;

		SclFram_Write32(axis, SEV_OBJ_POS_SEQ_PRM_FIX_POS, ((Uint32 *)(&gSevDrv.sev_obj[axis].pos.seq.prm.fix_pos)));

	  	*((Uint32 *)(pdata + 1))               		=       gSevDrv.sev_obj[axis].pos.seq.prm.fix_pos;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
//---------------------------------------------------------------------------------------------------------
}



////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiPtMotionEnable(void * m_data)
{
  	Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	(Uint16 * )(m_data);
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
		if (DISABLE == pdata[1])
		{
	  		gSevDrv.sev_obj[axis].pos.ptip.flag.bit.EN		=	FALSE;
	  		rt_state								=	OK_MPRS;
		}
		else if (ENABLE == pdata[1])
		{
			gSevDrv.sev_obj[axis].pos.ptip.flag.bit.EN			=	TRUE;
			gSevDrv.sev_obj[axis].pos.ptip.flag.bit.EMPTY		=	FALSE;

			if (gSevDrv.sev_obj[axis].pos.ptip.prm.mode == ROUND_LOOP_BUF_PT)
			{
			  gSevDrv.sev_obj[axis].pos.ptip.res_count                 =   (int32)(gSevDrv.sev_obj[axis].pos.ptip.wt_inx) * (int32)(gSevDrv.sev_obj[axis].pos.ptip.prm.round_tim);
			}

	  		rt_state								=	OK_MPRS;
		}
		else{ rt_state		=	INVALID_DATA_MPRS;	}
	}
	else
	{
	  	pdata[1]	=	gSevDrv.sev_obj[axis].pos.ptip.flag.bit.EN;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiPtBuffDataPush(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	int32	ltmp, count_tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	(Uint16 *)(m_data);
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	count_tmp    =   gSevDrv.sev_obj[axis].pos.ptip.wt_inx - gSevDrv.sev_obj[axis].pos.ptip.rd_inx;
	  	if (count_tmp < 0)
	  	{
			count_tmp    =   count_tmp + PT_BUFFER_MAX_LTH;
	  	}

		if (count_tmp <= (PT_BUFFER_MAX_LTH - 3))
		{
	  		ltmp				=	*((Uint32 *)(pdata + 1));
	  		gSevDrv.sev_obj[axis].pos.ptip.buffer[gSevDrv.sev_obj[axis].pos.ptip.wt_inx].pos		=	ltmp;

	  		ltmp				=	*((Uint32 *)(pdata + 3));
	  		gSevDrv.sev_obj[axis].pos.ptip.buffer[gSevDrv.sev_obj[axis].pos.ptip.wt_inx].tim		=	ltmp;

			gSevDrv.sev_obj[axis].pos.ptip.wt_inx++;

			if (gSevDrv.sev_obj[axis].pos.ptip.wt_inx >= PT_BUFFER_MAX_LTH)
			{
		  		gSevDrv.sev_obj[axis].pos.ptip.wt_inx	=	0;
			}
	  		rt_state	=	OK_MPRS;
		}
		else
		{
	  		rt_state	=	INVALID_DATA_MPRS;
		}
//---------------------------------------------------------------------------------------------------------

	}
	else
	{
		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

void	MpiPtBuffDataNumGet(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	int16	count_tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	(Uint16 *)(m_data);
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	rt_state	=	OK_MPRS;
//---------------------------------------------------------------------------------------------------------
	}
	else
	{
	  	count_tmp    =   gSevDrv.sev_obj[axis].pos.ptip.wt_inx - gSevDrv.sev_obj[axis].pos.ptip.rd_inx;
	  	if (count_tmp < 0)
	  	{
			count_tmp    =   count_tmp + PT_BUFFER_MAX_LTH;
	  	}
		pdata[1]	=	count_tmp;

		rt_state	=	OK_MPRS;
	}

	pdata[0]		=	rt_state;
}


void	MpiPtClearBuffData(void * m_data)
{
  	Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	(Uint16 * )(m_data);
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  if ((gSevDrv.sev_obj[axis].pos.ptip.flag.bit.EMPTY == TRUE)  || (gSevDrv.sev_obj[axis].pos.ptip.flag.bit.EN == FALSE))
	  {
		KpiInitPtInterpolatedVar(&gSevDrv.sev_obj[axis].pos.ptip, axis);
		rt_state	=	OK_MPRS;
	  }
	  else
	  {
		rt_state	=	ILLEGAL_OPEA_MPRS;
	  }
	}
	else
	{
	  	pdata[1]	=	gSevDrv.sev_obj[axis].pos.ptip.flag.all;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiPtKesaiSetAndGet(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	int32	ltmp, count_tmp;
	tKsSdoOpt	sdo_cfg_opt;
	int16	i;
	tDrvInsStsW		sts_word_tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	(Uint16 *)(m_data);
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
	sts_word_tmp.all		=	0;
//----------------------------------------------------------------------------------------------------------
	sdo_cfg_opt.all		=		pdata[5];										// read sdo config option parameter
//----------------------------------------------------------------------------------------------------------
	count_tmp    =   gSevDrv.sev_obj[axis].pos.ptip.wt_inx - gSevDrv.sev_obj[axis].pos.ptip.rd_inx;
	if (count_tmp < 0)
	{
	  	count_tmp    =   count_tmp + PT_BUFFER_MAX_LTH;
	}

	if (sdo_cfg_opt.bit.pt_data_valid == 1)
	{
		if (count_tmp <= (PT_BUFFER_MAX_LTH - 3))
		{
	  		ltmp				=	*((Uint32 *)(pdata + 1));
	  		gSevDrv.sev_obj[axis].pos.ptip.buffer[gSevDrv.sev_obj[axis].pos.ptip.wt_inx].pos		=	ltmp;

	  		ltmp				=	*((Uint32 *)(pdata + 3));
	  		gSevDrv.sev_obj[axis].pos.ptip.buffer[gSevDrv.sev_obj[axis].pos.ptip.wt_inx].tim		=	ltmp;

			gSevDrv.sev_obj[axis].pos.ptip.wt_inx++;

			if (gSevDrv.sev_obj[axis].pos.ptip.wt_inx >= PT_BUFFER_MAX_LTH)
			{
		  		gSevDrv.sev_obj[axis].pos.ptip.wt_inx	=	0;
			}
	  		rt_state	=	OK_MPRS;
		}
		else
		{
	  		rt_state	=	INVALID_DATA_MPRS;
		}
	}
	else
	{
	  	rt_state	=	OK_MPRS;
	}
//---------------------------------------------------------------------------------------------------------
	pdata[1]					=	count_tmp;
	pdata[2]					=	gSevDrv.sev_obj[axis].cur.adc.t_mot;

	*((int32 *)(pdata + 3))		=	gSevDrv.sev_obj[axis].pos.ptip.pos;

	*((int32 *)(pdata + 5))		=	gSevDrv.sev_obj[axis].pos.ctl.err;

	pdata[7]					=	gSevDrv.sev_obj[axis].cur.rsv.spd;

	sts_word_tmp.bit.FALT		=	gSevDrv.sev_obj[axis].cur.pro.alm_flag;
	sts_word_tmp.bit.SOS		=	(gSevDrv.sev_chd[axis].curr_state == ON);
	sts_word_tmp.bit.RTSO		=	gSevDrv.sev_chd[axis].serv_ready;
	sts_word_tmp.bit.OMSS  		=	gSevDrv.sev_chd[axis].curr_id;

	pdata[8]					=	gSevDrv.sev_obj[axis].pos.ptip.flag.all;

	if (sdo_cfg_opt.bit.mode == 0)
	{
		pdata[9]					=	(Uint16)(gSevDrv.sev_obj[axis].cur.pro.alm_code.all & 0xffff);

		pdata[10]					=	*pFPGA_RNNET_DUAT_STATE;

		pdata[11]					=	*pFPGA_STATION_RSVA;

		pdata[12]					=	*pFPGA_NET_PORT_ERR_A;

		pdata[13]					=	*pFPGA_NET_PORT_ERR_B;

		pdata[14]					=	sts_word_tmp.all;

		pdata[15]					=	*pFPGA_PT_SYNC_MODAL;

		pdata[16]					=	0;
		pdata[17]					=	0;

		pdata[18]					=	0;
		pdata[19]					=	(Uint16)((gSevDrv.sev_obj[axis].cur.pro.alm_code.all >> 16) & 0x0000ffff);
		pdata[20]					=	(Uint16)((gSevDrv.sev_obj[axis].cur.pro.alm_code.all) & 0x0000ffff);

		pdata[21]					=	gSevDrv.sev_obj[axis].cur.ctl.iq_ref;

		pdata[22]					=	gSevDrv.sev_obj[axis].cur.adc.t_igbt;
	}
	else
	{
	  	pdata[9]					=	gSevDrv.sev_obj[axis].cur.ctl.iq_ref;

		pdata[11]					=	(Uint16)((gSevDrv.sev_obj[axis].cur.pro.alm_code.all >> 16) & 0x0000ffff);
		pdata[12]					=	(Uint16)((gSevDrv.sev_obj[axis].cur.pro.alm_code.all) & 0x0000ffff);
		pdata[13]					=	sts_word_tmp.all;

		for (i = 0; i < 16; i++)
		{
		  	pFPGA_KESAI_SDO_ADR_BASE[i]				=	pdata[10 + i];
		}

		for (i = 0; i < 16; i++)
		{
		  	pdata[14 + i]							=	pFPGA_KESAI_SDO_ADR_BASE[i];
		}
	}
//---------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiCCmdSrcSel(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		gSevDrv.sev_obj[axis].pos.seq.prm.csrc_sel		=	IQSatLimit(tmp, 10, 0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].pos.seq.prm.csrc_sel;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiMotPhaAdjMode(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		gSevDrv.sev_obj[axis].mfj.prm.pos_adj_mod		=	IQSatLimit(tmp, 10, 0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].mfj.prm.pos_adj_mod;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiAutgModeSel(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		gSevDrv.sev_obj[axis].vel.atn.prm.cfg_flag.all		=	IQSatLimit(tmp, 32767, 0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].vel.atn.prm.cfg_flag.all;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiJmIdfSpdRefAmp(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int64	lltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		lltmp											=	IQSatLimit(tmp, 32767, 0);
		lltmp											=	(lltmp << 24)/(int64)(gSevDrv.sev_obj[axis].cur.mot.Nos_1);
		gSevDrv.sev_obj[axis].vel.atn.prm.spd_cmd_amp	=	IQSatLimit(lltmp, 0x1000000, 0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	lltmp						=	(int64)(gSevDrv.sev_obj[axis].vel.atn.prm.spd_cmd_amp) * (int64)(gSevDrv.sev_obj[axis].cur.mot.Nos_1);
		lltmp						=	lltmp >> 24;

	  	pdata[1]					=	IQSatLimit(lltmp, 32000, 0);

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiJmIdfMotionPeriod(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];

		ltmp											=	tmp << 3;
		gSevDrv.sev_obj[axis].vel.atn.prm.idf_mov_tim	=	IQSatLimit(ltmp, 32767, 0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	ltmp						=	gSevDrv.sev_obj[axis].vel.atn.prm.idf_mov_tim >> 3;
	  	pdata[1]					=	IQSatLimit(ltmp, 32000, 0);

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiJmIdfFinishFlag(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]						=	gSevDrv.sev_obj[axis].vel.atn.jm_idf_finish_flag;
		pdata[2]						=	gSevDrv.sev_obj[axis].vel.atn.jrate;
		*((Uint32 *)(pdata + 3))		=	gSevDrv.sev_obj[axis].vel.atn.jall;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiServoVisitByObjWord(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;
	tObjVisitInf m_inf;
	Uint16	m_obwd;

 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
/*
	if (WRITE_TUN_COMM == wr_flag)
	{

	}
	else
	{
		rt_state	=	OK_MPRS;
	}
*/
	m_inf.all	=	pdata[1];
	m_obwd		=	pdata[2];

	rt_state	=	VpiObjVisitInf(m_inf, m_obwd, &pdata[4]);
//---------------------------------------------------------------------------------------------------------
	if ((m_inf.bit.RORF == 0) && (m_inf.bit.RW == 1))													// RAM READ visit
	{
		switch (m_obwd)
		{
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_CUR_CTL_PRM_TID_2070H):
			{
			  	MpiTidCurrWr(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_CUR_CTL_PRM_TIQ_2071H):
			{
			  	MpiTiqCurrWr(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_CUR_CTL_PRM_FND_2072H):
			{
			  	MpiFndCurrWr(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_CUR_CTL_PRM_FNQ_2073H):
			{
			  	MpiFnqCurrWr(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_CTL_PRM_FN_FST_2098H):
			{
			  	MpiFnVelWr(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_CTL_PRM_TI_FST_2099H):
			{
			  	MpiTiVelWr(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_CTL_PRM_FN_SEC_209AH):
			{
			  	MpiFnSecVelWr(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_CTL_PRM_TI_SEC_209BH):
			{
			  	MpiTiSecVelWr(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_CTL_PRM_ABS_RAT_209DH):
			{
			  	MpiAbsLimVelWr(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_CTL_PRM_POS_RAT_209EH):
			{
			  	MpiPosLimVelWr(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_CTL_PRM_NEG_RAT_209FH):
			{
			  	MpiNegLimVelWr(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
//--------------------------------------------------------------------------------------------------------
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_CTL_PRM_FN_FST_2125H):
			{
			  	MpiFnPosWr(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_CTL_PRM_FN_SEC_2126H):
			{
			  	MpiFnSecPosWr(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_CTL_PRM_ABS_RAT_2128H):
			{
			  	MpiAbsLimPosWr(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_CTL_PRM_POS_RAT_2129H):
			{
			  	MpiPosLimPosWr(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_CTL_PRM_NEG_RAT_212AH):
			{
			  	MpiNegLimPosWr(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
//---------------------------------------------------------------------------------------------------------
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_TRF_PRM_PRMF_0_FIT_SEL_20A6H):
			{
			  	MpiIcmdFitSel(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN1_20A7H):
			{
			  	MpiIcmdOneLpfFn(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN2_20A9H):
			{
			  	MpiIcmdSecLpfFn(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_TRF_PRM_PRMF_0_QX2_20AAH):
			{
			  	MpiIcmdSecLpfQx(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN_NCH_20ABH):
			{
			  	MpiIcmdNchFn(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_TRF_PRM_PRMF_0_QX_NCH_20ACH):
			{
			  	MpiIcmdNchQx(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_TRF_PRM_PRMF_0_KN_NCH_20ADH):
			{
			  	MpiIcmdNchKn(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
//---------------------------------------------------------------------------------------------------------
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_FIT_PRM_PRMF_0_FIT_SEL_210CH):
			{
			  	MpiPcmdFitSel(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_FIT_PRM_PRMF_0_FN1_210DH):
			{
			  	MpiPcmdOneLpfFn(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_FIT_PRM_PRMF_0_FN2_210FH):
			{
			  	MpiPcmdSecLpfFn(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_FIT_PRM_PRMF_0_QX2_2110H):
			{
			  	MpiPcmdSecLpfQx(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_FIT_PRM_PRMF_0_FN_NCH_2111H):
			{
			  	MpiPcmdNchFn(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_FIT_PRM_PRMF_0_QX_NCH_2112H):
			{
			  	MpiPcmdNchQx(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_FIT_PRM_PRMF_0_KN_NCH_2113H):
			{
			  	MpiPcmdNchKn(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
//---------------------------------------------------------------------------------------------------------
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_NLC_PRM_FGD_20D6H):
			{
			  	MpiNolDiffGain(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_NLC_PRM_FGN_20D7H):
			{
			  	MpiNolNolGain(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_NLC_PRM_FGP_20D8H):
			{
			  	MpiNolPropGain(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_NLC_PRM_FGI_20D9H):
			{
			  	MpiNolInteGain(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_NLC_PRM_ABS_RAT_20DCH):
			{
			  	MpiNolTqrSatLim(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_NLC_PRM_POS_RAT_20DDH):
			{
			  	MpiNolTqrPosLim(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_NLC_PRM_NEG_RAT_20DEH):
			{
			  	MpiNolTqrNegLim(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_NLC_PRM_FN_BP_20E5H):
			{
			  	MpiAdvAntiVbraFn(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_NLC_PRM_QX_BP_20E6H):
			{
			  	MpiAdvAntiVbraBw(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
//---------------------------------------------------------------------------------------------------------
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_MKR_PRM_MAXSPD_215DH):
			{
			  	MpiMotionProfVel(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_MKR_PRM_ACCRATE_215BH):
			{
			  	MpiMotionProfAcc(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_MKR_PRM_DECRATE_215CH):
			{
			  	MpiMotionProfDec(&pdata[3]);
				rt_state		=	pdata[3];
	  			break;
			}
                        case        (SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_GEAR_PRM_C_2164H):
                        {
                                            MpiPcmdElecGearC(&pdata[3]);
                                            rt_state		=	pdata[3];
                            break;
                        }
                        case        (SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_POS_GEAR_PRM_D_2165H):
                        {
                                            MpiPcmdElecGearD(&pdata[3]);
                                            rt_state		=	pdata[3];
                            break;
                        }
                        case        (SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_VEL_VRF_PRM_TF_RMP_2086H):
                        {
                            MpiVctlFiltRampTf(&pdata[3]);
                                            rt_state		=	pdata[3];
                            break;
                        }
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_PREC_PRM_ABS_LIM_RAT_22BCH):
			{
			  	VpiPreCtlOutSatLim(&pdata[3]);
				rt_state		=	pdata[3];
			  	break;
			}
			case		(SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_PREC_PRM_TF_RMP_22BBH):
			{
			  	VpiPreRefRmpTfSet(&pdata[3]);
				rt_state		=	pdata[3];
			  	break;
			}
                        //zhang.dechong add the branch for leishen
                        case    (SEV_PRM_BEGIN_OBWD_OFST + SEV_OBJ_CUR_PRO_PRM_PRE_ULIM_2045H):
                        {
                                 MpiPosLimPreWr(&pdata[3]);
                                 rt_state		=	pdata[3];
                                 break;
                        }
//---------------------------------------------------------------------------------------------------------
			default:
			{
				break;
	 		}
		}
	}
//--------------------------------------------------------------------------------------------------------
	pdata[0]		=	rt_state;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiSevObjWordWaveBufSet(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16			i, j;
	tWaveBufCmd		cmd_tmp;
	WAVE_INFO		m_inf;

    Uint32  sev_chd_ofst, sev_task_ofst, sev_obj_ofst, adr_ofst;
    Uint32  delta_chd_ofst, delta_task_ofst, delta_obj_ofst;
	int16   visit_region, rt_value, inx_tmp;
	Uint16 	m_obwd;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	cmd_tmp.all		=	pdata[1];
		if (cmd_tmp.bit.NUM >= MAX_WAVE_PLOT_NUM)
		{
			cmd_tmp.bit.NUM		=	MAX_WAVE_PLOT_NUM;
		}

    	sev_chd_ofst            =   (((Uint32)(&(gSevDrv.sev_chd[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    	sev_task_ofst           =   (((Uint32)(&(gSevDrv.sev_task[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    	sev_obj_ofst            =   (((Uint32)(&(gSevDrv.sev_obj[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    	delta_chd_ofst          =   sev_chd_ofst;
    	delta_task_ofst         =   (((Uint32)(&(gSevDrv.sev_task[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv.sev_task[0]) & 0xffffffff);
    	delta_obj_ofst          =   (((Uint32)(&(gSevDrv.sev_obj[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv.sev_obj[0]) & 0xffffffff);

		gWaveBuf.sum = 0;	                                                    //init short sum

        for (i = 0 ;i < cmd_tmp.bit.NUM;i++)
		{
		  	j	=	(((i+1) << 1)+(1*i));
			m_inf				=	*((WAVE_INFO *)(pdata + j ));
//---------------------------------------------------------------------------------------------------------
    		m_obwd				=	m_inf.ofst;

			if ((m_obwd < SEV_OBJ_WORD_OFST_LLIM) || (m_obwd > SEV_OBJ_WORD_OFST_ULIM ) || (axis >= SERVO_AXIS_NUM))
    		{
        		rt_value            =   FALSE;
    		}
			else
			{
			  	rt_value			=	TRUE;
			}

    		visit_region                    =   (m_obwd  -   SEV_OBJ_WORD_OFST_LLIM) >> 11;
//---------------------------------------------------------------------------------------------------------
// ram variable visit
        	if (visit_region == 0)
        	{
            	inx_tmp                 =   m_obwd  -   SEV_PRM_BEGIN_OBWD_OFST;
            	inx_tmp                 =   IQSatLimit(inx_tmp, (SEV_PMT_OBJ_DICT_MAX-1), 0);

            	adr_ofst                =   gSevPmtRamAdrMapTbl[inx_tmp];
       	 	}
        	else if (visit_region == 1)
        	{
            	inx_tmp                 =   m_obwd  -   SYS_PRM_BEGIN_OBWD_OFST;
            	inx_tmp                 =   IQSatLimit(inx_tmp, (SYS_PMT_OBJ_DICT_MAX-1), 0);

            	adr_ofst                =   gSysPmtRamAdrMapTbl[inx_tmp];
        	}
       	 	else if (visit_region == 2)
        	{
            	inx_tmp                 =   m_obwd  -   SEV_VAR_BEGIN_OBWD_OFST;
            	inx_tmp                 =   IQSatLimit(inx_tmp, (SEV_VAR_OBJ_DICT_MAX-1), 0);

            	adr_ofst                =   gSevVarRamAdrMapTbl[inx_tmp];
        	}
        	else
        	{
            	adr_ofst                =   0;
        	}

//---------------------------------------------------------------------------------------------------------
            if (axis > 0)
            {
                if (adr_ofst < sev_chd_ofst)
                {
                    adr_ofst            =   adr_ofst + axis * delta_chd_ofst;
                }
                else if (adr_ofst < sev_task_ofst)
                {
                    adr_ofst            =   adr_ofst + axis * delta_task_ofst;
                }
                else
                {
                    adr_ofst            =   adr_ofst + axis * delta_obj_ofst;
                }
            }

			m_inf.ofst				=	adr_ofst;
			gWaveBuf.prm.inf[i]		=	m_inf;

            gWaveBuf.sum += gWaveBuf.prm.inf[i].bytes;
		}
        gWaveBuf.sum >>= 1;

        //if enable， reset variable
        if(cmd_tmp.bit.ENP == 1)
        {
            gBgMang.rnPw.Idx_w       = 0;
            gBgMang.rnPw.Idx_r       = 0;
            gBgMang.rnPw.Can_r       = 0;
            gBgMang.rnPw.Can_w       = ((int16)RN_PW_BUF_MAX);
            gBgMang.rnPw.Sync_flg    = FALSE;
            gBgMang.rnPw.Idx_tr      = 0;
            gBgMang.rnPw.sum         = 0;
            gBgMang.rnPw.Tr_flg      = FALSE;
        }

		gWaveBuf.prm.cmd.all	=	 cmd_tmp.all;

	  	rt_state	=	rt_value;
	}
	else
	{
	  	pdata[1]					=	gWaveBuf.prm.cmd.all;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// object dictionary visit function define
////////////////////////////////////////////////////////////////////////////////////////////////////////////
int16   VpiObjVisitInf(tObjVisitInf m_inf, Uint16 m_obwd, void * m_data)
{
    int16   rt_value;
    Uint32  sev_chd_ofst, sev_task_ofst, sev_obj_ofst, adr_ofst;
    Uint32  delta_chd_ofst, delta_task_ofst, delta_obj_ofst;

    int16   visit_region, inx_tmp;
//---------------------------------------------------------------------------------------------------------
    sev_chd_ofst            =   (((Uint32)(&(gSevDrv.sev_chd[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    sev_task_ofst           =   (((Uint32)(&(gSevDrv.sev_task[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    sev_obj_ofst            =   (((Uint32)(&(gSevDrv.sev_obj[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    delta_chd_ofst          =   sev_chd_ofst;
    delta_task_ofst         =   (((Uint32)(&(gSevDrv.sev_task[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv.sev_task[0]) & 0xffffffff);
    delta_obj_ofst          =   (((Uint32)(&(gSevDrv.sev_obj[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv.sev_obj[0]) & 0xffffffff);
//---------------------------------------------------------------------------------------------------------
    if ((m_obwd < SEV_OBJ_WORD_OFST_LLIM) || (m_obwd > SEV_OBJ_WORD_OFST_ULIM ) || (m_inf.bit.AXIS >= SERVO_AXIS_NUM))
    {
        rt_value            =   FALSE;
        return      rt_value;
    }

    visit_region                    =   (m_obwd  -   SEV_OBJ_WORD_OFST_LLIM) >> 11;
//---------------------------------------------------------------------------------------------------------
// ram variable visit
    if (m_inf.bit.RORF == 0)
    {
        if (visit_region == 0)
        {
            inx_tmp                 =   m_obwd  -   SEV_PRM_BEGIN_OBWD_OFST;
			if ((inx_tmp >= 0) &&  (inx_tmp < SEV_PMT_OBJ_DICT_MAX))
			{
            	adr_ofst                =   gSevPmtRamAdrMapTbl[inx_tmp];
			}
			else
			{
			  	adr_ofst				=	0xffff;
			}
        }
        else if (visit_region == 1)
        {
            inx_tmp                 =   m_obwd  -   SYS_PRM_BEGIN_OBWD_OFST;

			if ((inx_tmp >= 0) && (inx_tmp < SYS_PMT_OBJ_DICT_MAX))
			{
            	adr_ofst                =   gSysPmtRamAdrMapTbl[inx_tmp];
			}
            else
			{
			  	adr_ofst				=	0xffff;
			}
        }
        else if (visit_region == 2)
        {
            inx_tmp                 =   m_obwd  -   SEV_VAR_BEGIN_OBWD_OFST;
			if ((inx_tmp >= 0) && (inx_tmp < SEV_VAR_OBJ_DICT_MAX))
			{
            	adr_ofst                =   gSevVarRamAdrMapTbl[inx_tmp];
			}
			else
			{
			  	adr_ofst				=	0xffff;
			}
        }
        else
        {
            adr_ofst                =   0xffff;
        }

//---------------------------------------------------------------------------------------------------------
        if(adr_ofst != 0xffff)
        {
            if (m_inf.bit.AXIS > 0)
            {
                if (adr_ofst < sev_chd_ofst)
                {
                    adr_ofst            =   adr_ofst + m_inf.bit.AXIS * delta_chd_ofst;
                }
                else if (adr_ofst < sev_task_ofst)
                {
                    adr_ofst            =   adr_ofst + m_inf.bit.AXIS * delta_task_ofst;
                }
                else
                {
                    adr_ofst            =   adr_ofst + m_inf.bit.AXIS * delta_obj_ofst;
                }
            }
//---------------------------------------------------------------------------------------------------------
            if (m_inf.bit.RW  ==  0)
            {
                if (m_inf.bit.BYTES == 8)
                {
                    *((int64 *)(m_data))    =   *((int64 *)((Uint32)(&gSevDrv) + (Uint32)(adr_ofst)));
                }
                else if (m_inf.bit.BYTES == 4)
                {
                    *((int32 *)(m_data))    =   *((int32 *)((Uint32)(&gSevDrv) + (Uint32)(adr_ofst)));
                }
                else
                {
                    *((int16 *)(m_data))    =   *((int16 *)((Uint32)(&gSevDrv) + (Uint32)(adr_ofst)));

                }
            }
            else
            {
                if (m_inf.bit.BYTES == 8)
                {
                    *((int64 *)((Uint32)(&gSevDrv) + (Uint32)(adr_ofst)))       =    *((int64 *)(m_data));
                }
                else if (m_inf.bit.BYTES == 4)
                {
                    *((int32 *)((Uint32)(&gSevDrv) + (Uint32)(adr_ofst)))       =    *((int32 *)(m_data));
                }
                else
                {
                    *((int16 *)((Uint32)(&gSevDrv) + (Uint32)(adr_ofst)))       =    *((int16 *)(m_data));
                }
            }
			rt_value		=	TRUE;
        }
        else
        {
		  	rt_value		=	FALSE;
        }
//---------------------------------------------------------------------------------------------------------

    }
//---------------------------------------------------------------------------------------------------------
// flash parameter visit
    else
    {
        if (visit_region == 0)
        {
            inx_tmp                 =   m_obwd  -   SEV_PRM_BEGIN_OBWD_OFST;
			if ((inx_tmp >= 0) && (inx_tmp < SEV_PMT_OBJ_DICT_MAX))
			{
            	adr_ofst                =   gSevPmtFlashAdrMapTbl[inx_tmp];
			}
            else
			{
			  	adr_ofst				=	0xffff;
			}
        }
        else if (visit_region == 1)
        {
            inx_tmp                 =   m_obwd  -   SYS_PRM_BEGIN_OBWD_OFST;

			if ((inx_tmp >= 0) && (inx_tmp < SYS_PMT_OBJ_DICT_MAX))
			{
            	adr_ofst                =   gSysPmtFlashAdrMapTbl[inx_tmp];
			}
			else
			{
			  	adr_ofst				=	0xffff;
			}
        }
        else
        {
            adr_ofst                =   0xffff;
        }
//---------------------------------------------------------------------------------------------------------
        if (adr_ofst != 0xffff)
        {
            if (m_inf.bit.RW  ==  0)
            {
                if (m_inf.bit.BYTES == 8)
                {
                    SclFramInit_Read64(m_inf.bit.AXIS, adr_ofst, m_data);
                }
                else if (m_inf.bit.BYTES == 4)
                {
                    SclFramInit_Read32(m_inf.bit.AXIS, adr_ofst, m_data);
                }
                else
                {
                    SclFramInit_Read16(m_inf.bit.AXIS, adr_ofst, m_data);
                }
            }
            else
            {
                if (m_inf.bit.BYTES == 8)
                {
                    SclFram_Write64(m_inf.bit.AXIS, adr_ofst, m_data);
                }
                else if (m_inf.bit.BYTES == 4)
                {
                    SclFram_Write32(m_inf.bit.AXIS, adr_ofst, m_data);
                }
                else
                {
                    SclFram_Write16(m_inf.bit.AXIS, adr_ofst, m_data);
                }
            }
            rt_value		=	TRUE;
        }
        else
        {
            rt_value		=	FALSE;
        }

    }
	return      rt_value;
//---------------------------------------------------------------------------------------------------------
}



////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	MpiSevObjWordWaveBufSetEx(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16				i, j;
	tWaveBufCmd			cmd_tmp;
	WAVE_INFO_COMM		m_inf;

    Uint32  sev_chd_ofst, sev_task_ofst, sev_obj_ofst, adr_ofst;
    Uint32  delta_chd_ofst, delta_task_ofst, delta_obj_ofst;
	int16   visit_region, rt_value, inx_tmp;
	Uint16 	m_obwd;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	cmd_tmp.all		=	pdata[1];
		if (cmd_tmp.bit.NUM >= MAX_WAVE_PLOT_NUM)
		{
			cmd_tmp.bit.NUM		=	MAX_WAVE_PLOT_NUM;
		}

    	sev_chd_ofst            =   (((Uint32)(&(gSevDrv.sev_chd[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    	sev_task_ofst           =   (((Uint32)(&(gSevDrv.sev_task[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    	sev_obj_ofst            =   (((Uint32)(&(gSevDrv.sev_obj[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    	delta_chd_ofst          =   sev_chd_ofst;
    	delta_task_ofst         =   (((Uint32)(&(gSevDrv.sev_task[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv.sev_task[0]) & 0xffffffff);
    	delta_obj_ofst          =   (((Uint32)(&(gSevDrv.sev_obj[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv.sev_obj[0]) & 0xffffffff);

		gWaveBuf.sum = 0;	                                                    //init short sum

        for (i = 0 ;i < cmd_tmp.bit.NUM;i++)
		{
		  	j					=	(((i) << 2)+(2));
			m_inf				=	*((WAVE_INFO_COMM *)(pdata + j ));
//---------------------------------------------------------------------------------------------------------
			axis				=	(m_inf.axis != 0) ? 1 : 0;
    		m_obwd				=	m_inf.ofst;

			if ((m_obwd < SEV_OBJ_WORD_OFST_LLIM) || (m_obwd > SEV_OBJ_WORD_OFST_ULIM ) || (axis >= SERVO_AXIS_NUM))
    		{
        		rt_value            =   FALSE;
    		}
			else
			{
			  	rt_value			=	TRUE;
			}

    		visit_region                    =   (m_obwd  -   SEV_OBJ_WORD_OFST_LLIM) >> 11;
//---------------------------------------------------------------------------------------------------------
// ram variable visit
        	if (visit_region == 0)
        	{
            	inx_tmp                 =   m_obwd  -   SEV_PRM_BEGIN_OBWD_OFST;
            	inx_tmp                 =   IQSatLimit(inx_tmp, (SEV_PMT_OBJ_DICT_MAX-1), 0);

            	adr_ofst                =   gSevPmtRamAdrMapTbl[inx_tmp];
       	 	}
        	else if (visit_region == 1)
        	{
            	inx_tmp                 =   m_obwd  -   SYS_PRM_BEGIN_OBWD_OFST;
            	inx_tmp                 =   IQSatLimit(inx_tmp, (SYS_PMT_OBJ_DICT_MAX-1), 0);

            	adr_ofst                =   gSysPmtRamAdrMapTbl[inx_tmp];
        	}
       	 	else if (visit_region == 2)
        	{
            	inx_tmp                 =   m_obwd  -   SEV_VAR_BEGIN_OBWD_OFST;
            	inx_tmp                 =   IQSatLimit(inx_tmp, (SEV_VAR_OBJ_DICT_MAX-1), 0);

            	adr_ofst                =   gSevVarRamAdrMapTbl[inx_tmp];
        	}
        	else
        	{
            	adr_ofst                =   0;
        	}

//---------------------------------------------------------------------------------------------------------
            if (axis > 0)
            {
                if (adr_ofst < sev_chd_ofst)
                {
                    adr_ofst            =   adr_ofst + axis * delta_chd_ofst;
                }
                else if (adr_ofst < sev_task_ofst)
                {
                    adr_ofst            =   adr_ofst + axis * delta_task_ofst;
                }
                else
                {
                    adr_ofst            =   adr_ofst + axis * delta_obj_ofst;
                }
            }

			m_inf.ofst						=	adr_ofst;
//----------------------------------------------------------------------------------------------------------
			gWaveBuf.prm.inf[i].base		=	m_inf.base;
			gWaveBuf.prm.inf[i].bytes		=	m_inf.bytes;
			gWaveBuf.prm.inf[i].ofst		=	m_inf.ofst;

            gWaveBuf.sum += gWaveBuf.prm.inf[i].bytes;
		}
        gWaveBuf.sum >>= 1;

        //if enable， reset variable
        if(cmd_tmp.bit.ENP == 1)
        {
            gBgMang.rnPw.Idx_w       = 0;
            gBgMang.rnPw.Idx_r       = 0;
            gBgMang.rnPw.Can_r       = 0;
            gBgMang.rnPw.Can_w       = ((int16)RN_PW_BUF_MAX);
            gBgMang.rnPw.Sync_flg    = FALSE;
            gBgMang.rnPw.Idx_tr      = 0;
            gBgMang.rnPw.sum         = 0;
            gBgMang.rnPw.Tr_flg      = FALSE;
        }

		gWaveBuf.prm.cmd.all	=	 cmd_tmp.all;

	  	rt_state	=	rt_value;
	}
	else
	{
	  	pdata[1]					=	gWaveBuf.prm.cmd.all;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	VpiPreCtlOutSatLim(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	tmp		=	pdata[1];
		gSevDrv.sev_obj[axis].prec.prm.abs_lim_rat							=	tmp;

    	ltmp                                        						=   (int32)(gSevDrv.sev_obj[axis].prec.prm.abs_lim_rat) << 12;
    	gSevDrv.sev_obj[axis].prec.prm.po_ulim                          	=   ltmp;
    	gSevDrv.sev_obj[axis].prec.prm.po_llim                          	=   -ltmp;

    	gSevDrv.sev_obj[axis].prec.prm.pi_ulim                          	=   ((int64)(gSevDrv.sev_obj[axis].prec.prm.po_ulim) << 24);
    	gSevDrv.sev_obj[axis].prec.prm.pi_llim                          	=   ((int64)(gSevDrv.sev_obj[axis].prec.prm.po_llim) << 24);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	pdata[1]					=	gSevDrv.sev_obj[axis].prec.prm.abs_lim_rat;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
//----------------------------------------------------------------------------------------------------------
  	return;
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////
void	VpiPreRefRmpTfSet(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	insel, ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].prec.prm.tf_rmp							=	IQSatLimit(ltmp, 0x200000, 1);

    	ltmp                                        					=   gSevDrv.sev_obj[axis].prec.prm.tf_rmp << 3;
    	gSevDrv.sev_obj[axis].prec.prm.delt_rmp                         =   (int32)(16777216) / ltmp;

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))										=	gSevDrv.sev_obj[axis].prec.prm.tf_rmp;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
//----------------------------------------------------------------------------------------------------------
  	return;
}




//---------------------------------------------------------------------------------------------------------
void	MpiPcmdElecGearC(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp;
	Uint32	xx[2];
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].pos.gear.prm.c		=	IQSatLimit(ltmp, 0x40000000, 1);

        gSevDrv.sev_obj[axis].pos.gear.prm.f1		=	gSevDrv.sev_obj[axis].pos.gear.prm.d / gSevDrv.sev_obj[axis].pos.gear.prm.c;
        gSevDrv.sev_obj[axis].pos.gear.prm.f2	    =	IQasmDIVUA((gSevDrv.sev_obj[axis].pos.gear.prm.d%gSevDrv.sev_obj[axis].pos.gear.prm.c), gSevDrv.sev_obj[axis].pos.gear.prm.c, 31);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].pos.gear.prm.c;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}


//---------------------------------------------------------------------------------------------------------
void	MpiPcmdElecGearD(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	tmp;
	int32	ltmp;
	Uint32	xx[2];
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].pos.gear.prm.d		=	IQSatLimit(ltmp, 0x40000000, 1);

        gSevDrv.sev_obj[axis].pos.gear.prm.f1		=	gSevDrv.sev_obj[axis].pos.gear.prm.d / gSevDrv.sev_obj[axis].pos.gear.prm.c;
        gSevDrv.sev_obj[axis].pos.gear.prm.f2	    =	IQasmDIVUA((gSevDrv.sev_obj[axis].pos.gear.prm.d%gSevDrv.sev_obj[axis].pos.gear.prm.c), gSevDrv.sev_obj[axis].pos.gear.prm.c, 31);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					=	gSevDrv.sev_obj[axis].pos.gear.prm.d;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

 //---------------------------------------------------------------------------------------------------------
void	MpiVctlFiltRampTf(void * m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int32	ltmp;
    int64   lltmp;
	Uint32	xx[2];
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
	  	ltmp				=	*((Uint32 *)(pdata + 1));

		gSevDrv.sev_obj[axis].vel.vrf.prm.tf_rmp		=	IQSatLimit(ltmp, 0x40000000, 1);

 		lltmp					                        =	(int64)(gSevDrv.sev_obj[axis].vel.vrf.prm.tf_rmp) * (int64)(1000);
		lltmp					                        =	((int64)(gSevDrv.sev_obj[axis].vel.vrf.prm.ts) << 24) / lltmp;
		gSevDrv.sev_obj[axis].vel.vrf.prm.delt_rmp		=	IQSatLimit(lltmp, 0x01000000,0);

	  	rt_state	=	OK_MPRS;
	}
	else
	{
	  	*((Uint32 *)(pdata + 1))					    =	gSevDrv.sev_obj[axis].vel.vrf.prm.tf_rmp;

		rt_state	=	OK_MPRS;
	}
	pdata[0]		=	rt_state;
}

//----------------------------------------------------------------------------------------------------------

void    MpiPosLimPreWr(void *m_data)
{
    Uint16	rt_state;
  	Uint16 	* pdata;
	Uint16	axis, wr_flag;

	int16	ltmp;
 //---------------------------------------------------------------------------------------------------------
	pdata 	= 	m_data;
	axis  	=	gTungComm.id_pack.bit.AXIS;
	wr_flag	=	gTungComm.info_pack.bit.WR;
//---------------------------------------------------------------------------------------------------------
	if (WRITE_TUN_COMM == wr_flag)
	{
            ltmp				=	pdata[1];
            gSevDrv.sev_obj[axis].cur.pro.prm.pre_ulim = IQSatLimit(ltmp, 32767, 0);
            gSevDrv.sev_obj[axis].cur.pro.prm.pre_llim = -gSevDrv.sev_obj[axis].cur.pro.prm.pre_ulim;

            rt_state	=	OK_MPRS;
        }
        else
        {
            pdata[1]  =	gSevDrv.sev_obj[axis].cur.pro.prm.pre_ulim;
            rt_state	=	OK_MPRS;
        }

        pdata[0]		=	rt_state;
}


///////////////////////////////////////////////// no more ///////////////////////////////////////////////////
