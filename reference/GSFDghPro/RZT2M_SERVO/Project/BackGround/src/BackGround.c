//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	background task 			                                //
//	file				:	BackGround.c												//
//	Description			:	use for background tasks  allocation					    //
//	lib					:	none														//
//
//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		wang.bin(1420)		|	2016/9/22	|	googoltech		|		2015 - 2020		//
//      change by wang.bin : add alarm code log and write fram
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////
/**************************************************************************************/
//#include <platform.h>
#include <stdio.h>
//#include "adi_initialize.h"
#include "DspCpu.h"
#include "SevObjMang.h"
#include "SevTaskSched.h"
#include "TuningCmd.h"
#include "BackGround.h"
#include "ServoApp.h"
#include "rn_com.h"
#include "string.h"
#include "hal_interface.h"

#include "inter_slave.h"

//#include "SystemDriver.h"
/**************************************************************************************/

BG_MANAGER gBgMang;
//-------------------------------------------------------------------------------
/**************************************************************************************/
// init background handler
/**************************************************************************************/
void InitBackGroundHandler(BG_MANAGER* bg)
{
  Uint16 utmp;
  //init prm
  if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
  {
      SclFramInit_Read16(0, PRM_BGMASKFLAG_ALL, &utmp);
      bg->bgMaskFlag.all	 =	utmp;
  }
  else
  {
      bg->bgMaskFlag.all	 = 0;
  }
      //if rst func enable

  InitRstSysTask(&(bg->rstSys));
  InitRnPlotWaveTask(&(bg->rnPw));
//   InitRnTuningCmdTask(&(bg->rnTuncmd));

  bg->pfInitBackGroundHandler   = InitBackGroundHandler;
  bg->pfBackGroundHandler       = BackGroundHandler;
}
/**************************************************************************************/
// background handler
/**************************************************************************************/
void BackGroundHandler(BG_MANAGER* bg)
{
    //pcdebug com
    // gTungComm.pfTuningMessageProcessing(&gTungComm,(int16)PC_DEBUG_COM);
    //ring net com
    // bg->rnTuncmd.pfRnTuningCmdTask(&(bg->rnTuncmd),(int16)RN_NET_COM);
    RnCmdHandler();
    //rn plot wave
    if(bg->bgMaskFlag.bit.wave == 0)
    {
        bg->rnPw.pfRnPlotWaveTask(&(bg->rnPw));
    }
    //servo background task
//    gSevDrv.pfServoBackGroundTask(&gSevDrv);								// put in quick period background task

    //SDO slaves
    inter_slaves_sdo_process(&ginter_slave_core,0);
    //PDO slaves
    inter_slaves_pdo_process(&ginter_slave_core,0);
}
/**************************************************************************************/
// init reset system task
/**************************************************************************************/
void InitRstSysTask(RST_SYS_TASK* rst)
{
    rst->rst_sys_flag         = 0;
    rst->pfInitRstSysTask     = InitRstSysTask;
    rst->pfRstSysTask         = RstSystemTask;
}
/**************************************************************************************/
// reset system  task
/**************************************************************************************/
void RstSystemTask(RST_SYS_TASK* rst)
{
    if(rst->rst_sys_flag == 1)
    {
 //-------------------------------------------------------------------------------
// disable  power PWM output
// disable  high edge power PWM output
      *pFPGA_POWER_CTL_AXIS0		&=	~(FPGA_PWM_DRV_EN_BIT | FPGA_PWM_HIGH_DRV_EN_BIT);
      *pFPGA_POWER_CTL_AXIS1		&=	~(FPGA_PWM_DRV_EN_BIT | FPGA_PWM_HIGH_DRV_EN_BIT);

            //reset handler
      hal_sysctl_reset(gdev_group.p_stsctrl,0);
    }

}
/**************************************************************************************/
// init rn plot wave task it send automaticly
/**************************************************************************************/
void InitRnPlotWaveTask(RN_PLOT_SEND_TASK* pw)
{
    int16 i;

    pw->Idx_w       = 0;
    pw->Idx_r       = 0;
    pw->Can_r       = 0;
    pw->Can_w       = ((int16)RN_PW_BUF_MAX);
    pw->Sync_flg    = FALSE;
    pw->Idx_tr      = 0;
    pw->sum         = 0;
    pw->Tr_flg      = FALSE;

    for(i = 0;i<(RN_PW_BUF_MAX);++i)
    {
      pw->buf[i]    = 0;
    }
    for(i = 0;i<(RN_PW_PKT_NUM);++i)
    {
      pw->SdBuf[i]   = 0;
    }
    pw->pfInitRnPlotWaveTask     = InitRnPlotWaveTask;
    pw->pfRnPlotWaveTask         = RnPlotWaveTask;

}

/**************************************************************************************/
// rn plot wave task:use for send plot wave data to pc using rn pdu ,it send data automatic according to the data number
/**************************************************************************************/
void RnPlotWaveTask(RN_PLOT_SEND_TASK* pw)
{
   int16 len,left;
   int16 rtn = 0;

   if (gWaveBuf.prm.cmd.bit.ENP	==	TRUE)
   {
      //calc how many number can be read
     if(pw->Idx_w > pw->Idx_r)
     {
        pw->Can_r = (pw->Idx_w - pw->Idx_r-((Uint16)RN_PW_BUF_LFT));
        if(pw->Can_r < 0)
        {
            pw->Can_r = 0;
        }
     }
     else if(pw->Idx_w < pw->Idx_r)
     {
        pw->Can_r = ((Uint16)RN_PW_BUF_MAX - pw->Idx_r + pw->Idx_w-(Uint16)RN_PW_BUF_LFT);
        if(pw->Can_r < 0)
        {
            pw->Can_r = 0;
        }
     }
     else
     {
        pw->Can_r = 0;
     }

     //if can read number bigger than one packet and more 16 int16
     if(pw->Can_r > ((int16)RN_PW_PKT_NUM+(int16)RN_PW_BUF_LFT))//当可读取空间大于256个字节时
     {
       len = (pw->Idx_r +(Uint16)RN_PW_PKT_NUM);

       //exceed and return back
       if(len >=(int16)(RN_PW_BUF_MAX))
       {
         left = ((int16)(RN_PW_BUF_MAX)-pw->Idx_r);
         memcpy(((int16*)(&(pw->SdBuf[0]))),(int16*)(&(pw->buf[pw->Idx_r])),left*sizeof(int16));
         memcpy(((int16*)(&(pw->SdBuf[left]))),(int16*)(&(pw->buf[0])),((Uint16)RN_PW_PKT_NUM-left)*sizeof(int16));
         //send data
        //  rtn = RnPduSendWaveData(g_log_RnId,g_log_RnChannel,RN_PW_PKT_NUM,(int16*)(&(pw->SdBuf[0])));
         rtn = RnPduSendWaveData(RN_PW_PKT_NUM,(int16*)(&(pw->SdBuf[0])));
       }
       else
       {
         memcpy(((int16*)(&(pw->SdBuf[0]))),(int16*)(&(pw->buf[pw->Idx_r])),RN_PW_PKT_NUM*sizeof(int16));
         //send data
        //  rtn = RnPduSendWaveData(g_log_RnId,g_log_RnChannel,RN_PW_PKT_NUM,(int16*)(&(pw->SdBuf[0])));
         rtn = RnPduSendWaveData(RN_PW_PKT_NUM,(int16*)(&(pw->SdBuf[0])));
       }
       if(rtn == 0)
       {
          pw->Idx_r += (Uint16)RN_PW_PKT_NUM;

          if(pw->Idx_r >= (int16)(RN_PW_BUF_MAX))
          {
              pw->Idx_r = (pw->Idx_r - (int16)(RN_PW_BUF_MAX));
          }
       }
     }
   }

}
// /**************************************************************************************/
// // init rn tuning cmd task
// /**************************************************************************************/
// void InitRnTuningCmdTask(RN_TUNING_CMD_TASK* cmd)
// {
//     cmd->mailCmdSts              = MAIL_RECEIVE_AND_REQ;
//     cmd->mailChkTimes           = 0;                                            //check authority times
//     cmd->pfInitRnTuningCmdTask  = InitRnTuningCmdTask;
//     cmd->pfRnTuningCmdTask      = RnTuningCmdTask;
// }
// /**************************************************************************************/
// // rn tuning cmd task
// /**************************************************************************************/
// void RnTuningCmdTask(RN_TUNING_CMD_TASK* cmd,int16 comtype)
// {
//     int16 rtn,rtn1,rtn2,i;
//     switch(cmd->mailCmdSts)
//     {
//       //-----------------------------------------------------
//     case MAIL_RECEIVE_AND_REQ:
//       //receive mail cmd and run cmd and get feedback(not send) and req send authority
//       rtn = gTungComm.pfTuningMessageProcessing(&gTungComm,(int16)comtype);
//       //has cmd come go to check
//       if(rtn == 1)
//       {
//         //check req
//         for(i = 0;i<5;++i)
//         {
//           rtn1 = RnMailCheckCmdSendAuthority();
//           if(rtn1 == 0)
//           {
//              break;
//           }
//         }
//         //if not get authority
//         if(i >= 5)
//         {
//            //go to check req
//            cmd->mailCmdSts      = MAIL_CHECK_REQ;
//         }
//         else
//         {
//            //send rn cmd back
//            rtn2 = RnMailboxCmdSend();
//            if(rtn2 != 0)
//            {
//              //test
//              cmd->mailChkTimes    = 0; //reset log value
//            }

//            cmd->mailChkTimes    = 0; //reset log value
//            cmd->mailCmdSts      = MAIL_RECEIVE_AND_REQ;
//         }
//       }
//       //no cmd come ，next go back to self
//       else if(rtn == -1)
//       {
//            cmd->mailCmdSts      = MAIL_RECEIVE_AND_REQ;
//       }
//       else
//       {
//           //error
//           cmd->mailCmdSts       = MAIL_UNKNOWN_STS;
//       }
//       break;
//       //------------------------------------------------------------
//     case MAIL_CHECK_REQ:
//       //check req
//       for(i = 0;i<5;++i)
//       {
//         rtn = RnMailCheckCmdSendAuthority();
//         //log times
//         cmd->mailChkTimes++;

//         if(rtn == 0)
//         {
//            break;
//         }
//       }

//       //if check times is not exceed the limit times
//       if(cmd->mailChkTimes <= MAIL_CHK_TM_LIM)
//       {
//         //req has authority
//         if(rtn == 0)
//         {
//            //send rn cmd back
//            rtn2 = RnMailboxCmdSend();
//           if(rtn2 != 0)
//           {
//             //test
//             cmd->mailChkTimes    = 0; //reset log value
//           }
//           cmd->mailChkTimes      = 0; //reset log value
//           cmd->mailCmdSts        = MAIL_RECEIVE_AND_REQ;
//         }
//         //no authority
//         else
//         {
//           cmd->mailCmdSts        = MAIL_CHECK_REQ;
//         }
//       }
//       //if exceed ，then go to 0,discard current cmd
//       else
//       {
//          cmd->mailChkTimes       = 0; //reset log value
//          cmd->mailCmdSts         = MAIL_RECEIVE_AND_REQ;
//       }
//       break;
//       //--------------------------------------------------------
//     case MAIL_UNKNOWN_STS:
//       cmd->mailChkTimes          = 0; //reset log value
//       break;
//      //--------------------------------------------------------
//     default:
//       cmd->mailChkTimes          = 0; //reset log value
//       break;
//     }
// }


