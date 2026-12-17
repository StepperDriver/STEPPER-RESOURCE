/*
* This source file is part of the EtherCAT Slave Stack Code licensed by Beckhoff Automation GmbH & Co KG, 33415 Verl, Germany.
* The corresponding license agreement applies. This hint shall not be removed.
*/

/**
\addtogroup SampleAppl Sample Application
@{
*/

/**
\file Sampleappl.c
\author EthercatSSC@beckhoff.com
\brief Implementation

\version 5.12

<br>Changes to version V5.11:<br>
V5.12 ECAT1: update SM Parameter measurement (based on the system time), enhancement for input only devices and no mailbox support, use only 16Bit pointer in process data length caluclation<br>
V5.12 ECAT2: big endian changes<br>
V5.12 EOE1: move icmp sample to the sampleappl,add EoE application interface functions<br>
V5.12 EOE2: prevent static ethernet buffer to be freed<br>
V5.12 EOE3: fix memory leaks in sample ICMP application<br>
V5.12 FOE1: update new interface,move the FoE sample to sampleappl,add FoE application callback functions<br>
<br>Changes to version V5.10:<br>
V5.11 ECAT11: create application interface function pointer, add eeprom emulation interface functions<br>
V5.11 ECAT4: enhance SM/Sync monitoring for input/output only slaves<br>
<br>Changes to version V5.01:<br>
V5.10 ECAT10: Add missing include 'objdef.h'<br>
              Add process data size calculation to sampleappl<br>
V5.10 ECAT6: Add "USE_DEFAULT_MAIN" to enable or disable the main function<br>
V5.10 FC1100: Stop stack if hardware init failed<br>
<br>Changes to version V5.0:<br>
V5.01 APPL2: Update Sample Application Output mapping<br>
V5.0: file created
*/


/*-----------------------------------------------------------------------------------------
------
------    Includes
------
-----------------------------------------------------------------------------------------*/
#include "ecat_def.h"

#include "cia402Interface.h"


#define _CiA402_
#include "cia402appl.h"
#undef _CiA402_

//#include "d_shm_api.h"
//#include "d_var_def.h"
#include "common_data.h"

#include "coeappl.h"

#include "ph_res.h"


TCiA402Axis       LocalAxes[MAX_AXES];

// BOARD_RZT2_RSK
extern UINT16 bsp_get_dipsw(void);
extern void bsp_set_led(UINT16 value);

//#define      User_ObjMem                            (*((volatile ST_ECAT_PDO *)(0x301F3800)))
/*--------------------------------------------------------------------------------------
------
------    local types and defines
------
--------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------------------
------
------    local variables and constants
------
-----------------------------------------------------------------------------------------*/


static            uint32_t rsv_remote_var[256]={0};
/*-----------------------------------------------------------------------------------------
------
------    application specific functions
------
-----------------------------------------------------------------------------------------*/

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return    0               Init CiA402 device successful
            ALSTATUSCODE_XX Init CiA402 device failed

 \brief    This function initializes the Axes structures
*////////////////////////////////////////////////////////////////////////////////////////
UINT16 CiA402_Init(void)
{
    UINT16 result = 0;
    UINT16 AxisCnt = 0;
    UINT16 j = 0;
    UINT32 ObjectOffset = 0x800;
    UINT8 PDOOffset = 0x10;

    uint64_t u64Val;
    //SHM.RX_SDO.ObjAdr=(UINT32)ObjDicList;
//    for(UINT8 i=0;i<MAX_AXES;i++)
//      SHM.ECAT_RXSDO.ObjAdr[i]=&LocalAxes[i].Objects;
    
    uint16_t u16ValA,u16ValB,u16ValC;
    for(AxisCnt = 0; AxisCnt < MAX_AXES ; AxisCnt++)
    {
      
//      if(pGS_SHMDATA->cpu_ctl.ctl1.fb_sel.bit.cmdEsi==1)
//      {
//         d_mge_instance.m_ecat.m_catapi[AxisCnt].ecatCmdesi=ecatCmdEstiMate;
//         d_mge_instance.m_ecat.m_catapi[AxisCnt].ecatCmdComp=ecatCmdCompensate;
//         sErrorSettings.u16SyncErrorCounterLimit=32;//16
//      }
//      else
//      {
//          d_mge_instance.m_ecat.m_catapi[AxisCnt].ecatCmdesi=ecatIdle;
//          d_mge_instance.m_ecat.m_catapi[AxisCnt].ecatCmdComp=ecatIdle;
//      }
      
      
//      ST_ECATTORN_SDO volatile *pinnSdoObj;
//      pinnSdoObj=&pGS_SHMDATA->EcatSdoData.SdoData[AxisCnt];
//        
//      u64Val=pinnSdoObj->RxSdoData.v_HomeNorFactor;
//      u64Val=u64Val/50;
      
      
    
      g_ec_pro_sta_instance.TXPDO[AxisCnt].Obj_Sum=0;
      g_ec_pro_sta_instance.RXPDO[AxisCnt].Obj_Sum=0;
      for(UINT8 pdo_size=0;pdo_size<DYNMAPPING_MAXSIZE;pdo_size++)
      {
        g_ec_pro_sta_instance.RXPDO[AxisCnt].map_local_obj[pdo_size]=NULL;
        g_ec_pro_sta_instance.RXPDO[AxisCnt].Obj_Size[pdo_size]=0;
        g_ec_pro_sta_instance.RXPDO[AxisCnt].map_shm_addr[pdo_size]=0;
        g_ec_pro_sta_instance.TXPDO[AxisCnt].map_local_obj[pdo_size]=NULL;
        g_ec_pro_sta_instance.TXPDO[AxisCnt].Obj_Size[pdo_size]=0;
        g_ec_pro_sta_instance.TXPDO[AxisCnt].map_shm_addr[pdo_size]=0;
      }
      
       
//        u16ValA=User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.objPositiveTorqueLimitValue;
//        u16ValB=User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.objNegativeTorqueLimitValue;
//        u16ValC=User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.objPosCmpCtl.ALL;
//        
//        HMEMSET((ST_ECATTORN_PDO *)&User_ObjMem.Obj_MemMap[AxisCnt],0,SIZEOF(ST_ECATTORN_PDO));
//        
//        User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.objPositiveTorqueLimitValue=u16ValA;
//        User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.objNegativeTorqueLimitValue=u16ValB;
//        User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.objPosCmpCtl.ALL=u16ValC;
//        
//        
//        User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.ObjDigitalOutputs.u16SubIndex0=2;
//        //User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.ObjHomingSpeed.u16SubIndex0=2;
//        User_ObjMem.Obj_MemMap[AxisCnt].Ecat_TxPdo.ObjModesOfOperationDisplay=8;//
        LocalAxes[AxisCnt].Objects.objHomingSpeeds.u16SubIndex0=2;
          /*Reset Axis buffer*/
        HMEMSET(&LocalAxes[AxisCnt],0,SIZEOF(TCiA402Axis));

        LocalAxes[AxisCnt].bAxisIsActive = FALSE;
//        LocalAxes[AxisCnt].bBrakeApplied = TRUE;
//        LocalAxes[AxisCnt].bLowLevelPowerApplied = TRUE;
//        LocalAxes[AxisCnt].bHighLevelPowerApplied = FALSE;
//        LocalAxes[AxisCnt].bAxisFunctionEnabled = FALSE;
        //LocalAxes[AxisCnt].bConfigurationAllowed = TRUE;
        LocalAxes[AxisCnt].u16AxisNum = AxisCnt+1;
        //LocalAxes[AxisCnt].i16State = STATE_NOT_READY_TO_SWITCH_ON;
        //LocalAxes[AxisCnt].u16PendingOptionCode = 0x00;
        //LocalAxes[AxisCnt].fCurPosition = 0;
        LocalAxes[AxisCnt].u32CycleTime = 0;


        /***********************************
            init objects
        *************************************/

        /*set default values*/
        HMEMCPY(&LocalAxes[AxisCnt].Objects,&DefCiA402ObjectValues,SIZEOF(DefCiA402ObjectValues));
        
        /***set Object offset to PDO entries***/

        /* RxPDO map 0 */
        for(j =0; j < LocalAxes[AxisCnt].Objects.sRxPDOMap0.u16SubIndex0;j++)
            LocalAxes[AxisCnt].Objects.sRxPDOMap0.aEntries[j] += AxisCnt* (ObjectOffset<<16);

        /* RxPDO map 1 */
        for(j =0; j < LocalAxes[AxisCnt].Objects.sRxPDOMap1.u16SubIndex0;j++)
            LocalAxes[AxisCnt].Objects.sRxPDOMap1.aEntries[j] += AxisCnt* (ObjectOffset<<16);

        /* RxPDO map 2 */
        for(j =0; j < LocalAxes[AxisCnt].Objects.sRxPDOMap2.u16SubIndex0;j++)
            LocalAxes[AxisCnt].Objects.sRxPDOMap2.aEntries[j] += AxisCnt* (ObjectOffset<<16);

        /* RxPDO map 3 */
        for(j =0; j < LocalAxes[AxisCnt].Objects.sRxPDOMap3.u16SubIndex0;j++)
            LocalAxes[AxisCnt].Objects.sRxPDOMap3.aEntries[j] += AxisCnt* (ObjectOffset<<16);
        
        /* RxPDO map 4 */
        for(j =0; j < LocalAxes[AxisCnt].Objects.sRxPDOMap4.u16SubIndex0;j++)
            LocalAxes[AxisCnt].Objects.sRxPDOMap4.aEntries[j] += AxisCnt* (ObjectOffset<<16);
        
        /* TxPDO map 0 */
        for(j =0; j < LocalAxes[AxisCnt].Objects.sTxPDOMap0.u16SubIndex0;j++)
            LocalAxes[AxisCnt].Objects.sTxPDOMap0.aEntries[j] += AxisCnt* (ObjectOffset<<16);

        /* TxPDO map 1 */
        for(j =0; j < LocalAxes[AxisCnt].Objects.sTxPDOMap1.u16SubIndex0;j++)
            LocalAxes[AxisCnt].Objects.sTxPDOMap1.aEntries[j] += AxisCnt* (ObjectOffset<<16);

        /* TxPDO map 2 */
        for(j =0; j < LocalAxes[AxisCnt].Objects.sTxPDOMap2.u16SubIndex0;j++)
            LocalAxes[AxisCnt].Objects.sTxPDOMap2.aEntries[j] += AxisCnt* (ObjectOffset<<16);

        /* TxPDO map 3 */
        for(j =0; j < LocalAxes[AxisCnt].Objects.sTxPDOMap3.u16SubIndex0;j++)
            LocalAxes[AxisCnt].Objects.sTxPDOMap3.aEntries[j] += AxisCnt* (ObjectOffset<<16);

        /* TxPDO map 4 */
        for(j =0; j < LocalAxes[AxisCnt].Objects.sTxPDOMap4.u16SubIndex0;j++)
            LocalAxes[AxisCnt].Objects.sTxPDOMap4.aEntries[j] += AxisCnt* (ObjectOffset<<16);
        
        /***********************************
            init objects dictionary entries
        *************************************/
        LocalAxes[AxisCnt].ObjDic = (TOBJECT *) ALLOCMEM(SIZEOF(DefCiA402AxisObjDic));
        
        HMEMCPY(LocalAxes[AxisCnt].ObjDic,&DefCiA402AxisObjDic,SIZEOF(DefCiA402AxisObjDic));
        {
          
        if(ph_get_ecat_ctl()->ctl.comm_ctl.all_save_flash_flag)
        {
          LocalAxes[AxisCnt].Objects.sStoreParameters.u32VSaveAllParameters=OBJ1010_CMD_SAVE_PARAMETERS_TO_ROM;
        }
        TOBJECT OBJMEM *pDiCEntry = LocalAxes[AxisCnt].ObjDic;

        /*adapt Object index and assign Var pointer*/
        while(pDiCEntry->Index != 0xFFFF)
        {
            //BOOL bObjectFound = TRUE;

            switch(pDiCEntry->Index)
            {
//            case 0x5FFF:
//                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.sCommObjectassign;
//                for(int i=1;i<COMM_OBJECT_SUM;i++)
//                {
//                  asEntryDesc0x5FFF[i].DataType=DEFTYPE_UNSIGNED16;
//                  asEntryDesc0x5FFF[i].BitLength= 0x10;
//                  asEntryDesc0x5FFF[i].ObjAccess=ACCESS_READWRITE;
//                }
//                break;
            case 0x1600:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.sRxPDOMap0;
                break;
            case 0x1601:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.sRxPDOMap1;
                break;
            case 0x1602:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.sRxPDOMap2;
                break;
            case 0x1603:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.sRxPDOMap3;
                break;
            case 0x1604:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.sRxPDOMap4;
                break;
            case 0x1A00:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.sTxPDOMap0;
                break;
            case 0x1A01:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.sTxPDOMap1;
                break;
            case 0x1A02:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.sTxPDOMap2;
                break;
            case 0x1A03:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.sTxPDOMap3;
                break;
            case 0x1A04:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.sTxPDOMap4;
                break;
            case 0x1010:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.sStoreParameters;
                break;
//            case 0x2000:
//                 pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_TxPdo.ObjEncMultiVal;
//                 break;
            case 0x2001:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objResetEncAlarm;
                 break;
            case 0x2002:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objsetCurPosHomePoint;
                 break;
            case 0x2003:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objsetPosCompensateSw;
                 break;
            case 0x2004:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objResetEncMul;
                 break;
            case 0x2005:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objIoChangeCurrentLimit;
                 break;
//            case 0x2006:
//                 pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_TxPdo.ObjEncSingleVal;
//                 break;
            case 0x2007:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objForwardCurrentLimit;
                 break;
            case 0x2008:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objNegativeCurrentLimit;
                 break;
            case 0x2009:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objFallBackPos;
                 break;
            case 0x200A:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objFastForwardPos;
                 break;
            case 0x200B:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objVelSwcPos;
                 break;
            case 0x200C:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objMaxStrokeLim;
                 break;
            case 0x200D:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTorqueCtlErrTim;
                 break;
            case 0x200E:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objOneCmdVel;
                 break;
            case 0x200F:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTwoCmdVel;
                 break;
            case 0x2010:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objFBbackwardVel;
                 break;
            case 0x2011:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objStopVelThreshold;
                 break;
            case 0x2012:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objFBbackwardAcc;
                 break;
            case 0x2013:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objFBbackwardDec;
                 break;
            case 0x2014:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTorqueKeepTime;
                 break;
            case 0x2015:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objJudgeStopTime;
                 break;
//            case 0x2016:
//                 pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.ObjCraftControlWord;
//                 break;
            case 0x2017:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTcPositiveCurrentLimit;
                 break;
            case 0x2018:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTcNegativeCurrentLimit;
                 break;
            case 0x2019:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTriggerPos;
                 break;
//            case 0x201A:
//                 pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_TxPdo.ObjCraftWordkMode;
//                 break;
//            case 0x201B:
//                 pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_TxPdo.ObjInnPressFed;
//                 break;
            case 0x201C:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPressFed;
                 break;
            case 0x201D:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPositionAccelerationFF;
                 break;
            case 0x201E:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPressureFollowingWindowTime;
                 break;
            case 0x201F:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPressureFollowingErrorLimit;
                 break;
            case 0x2020:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objFallBackPositionErrorLimit;
                 break;
            case 0x2021:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTcCurThresholdJudgment;
                 break;
            case 0x2023:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPositionVelocityFF;
                 break;
//            case 0x2024:
//                 pDiCEntry->pVarPtr = (int16_t *)pGS_SHMDATA->EcatSdoData.SdoData[AxisCnt].RxSdoData.adrPositionVelocityFF;
//                 break;
            case 0x2025:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objP2pAcceleration;
                 break;
            case 0x2026:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objP2pDeceleration;
                 break;
            case 0x2027:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objP2pVelocity;
                 break;
            case 0x2028:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objCmdList;
                 break;
            case 0x2029:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objCrashCurrentLimit;
                 break;
            case 0x202A:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objCrashCurrentHoldTime;
                 break;
            case 0x202B:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objCrashCurrentVelocityLimit;
                 break;
//            case 0x202C:
//                 pDiCEntry->pVarPtr = (void volatile *)&g_ethercat_ssc_port0_ctrl.p_reg->RX_ERR_COUNT[0];
//                 break;
            case 0x202D:
                 pDiCEntry->pVarPtr = (void volatile *)&R_ESC->RX_ERR_COUNT[1];
                 break;
            case 0x202E:
                 pDiCEntry->pVarPtr = (void volatile *)&R_ESC->LOST_LINK_COUNT[0];
                 break;
            case 0x202F:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objCloseLoopPressCmd;
                 break;
            case 0x2036:
            case 0x2037:
            case 0x2038:
            case 0x203D:
            case 0x203A:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x204D:
                  pDiCEntry->pVarPtr = &rsv_remote_var[0];
                  break;
            case 0x204E:
                  pDiCEntry->pVarPtr = &rsv_remote_var[0];
                  break;
            case 0x20A9:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPhaseState;
                 break;
//            case 0x20AA:
//                 pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.ObjExCtlhome;
//                 break;
//            case 0x20AB:
//                 pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_TxPdo.ObjExStshome;
//                 break;
            case 0x20AC:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objDipSwitch;
                 break;
//            case 0x20AD:
//                 pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.objPosCmpCtl.ALL;
//                 break;
//            case 0x20AE:
//                 pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_TxPdo.objPosCmpSts.ALL;
//                 break;
            case 0x20C7:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objMotorTemperature;
                 break;
            case 0x2110:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x3000:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPosCtlGain;
                 break;
            case 0x3001:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objVelCtlGain;
                 break;
            case 0x3002:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objVelCtlIntegralT;
                 break;
//            case 0x3003:
//                pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.ObjGainCtl;
//                break;
             case 0x3004:
                pDiCEntry->pVarPtr = &rsv_remote_var[0];
                break;
           case 0x5450:
                pDiCEntry->pVarPtr = &rsv_remote_var[0];
                break;
		   case 0x5000:
                pDiCEntry->pVarPtr=  &rsv_remote_var[0];
                break;
            case 0x603F:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objErrorCode;
                break;
            case 0x6040:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objControlWord;
                break;
            case 0x6041:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objStatusWord;
                break;
            case 0x605A:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objQuickStopOptionCode;
                break;
            case 0x605B:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objShutdownOptionCode;
                break;
            case 0x605C:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objDisableOperationOptionCode;
                break;
            case 0x605D:
                //pDiCEntry->pVarPtr = &pGS_SHMDATA->EcatSdoData.SdoData[AxisCnt].RxSdoData.objHaltOptionCode;
                break;
            case 0x605E:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objFaultReactionCode;
                break;
            case 0x6060:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objModesOfOperation;
                break;
            case 0x6061:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objModesOfOperationDisplay;
                break;
            case 0x6062:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPositionDemandValue;
                break;
            case 0x6063:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPositionActualInternalValue;
                break;
            case 0x6064:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPositionActualValue;
                break;
            case 0x6065:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objFollowingErrorWindow;
                break;
            case 0x6066:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objfollowing_error_time_out;
                break;
            case 0x6067:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPositionWindow;
                break;
            case 0x6068:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objposition_window_time;
                break;
            case 0x606C:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objVelocityActualValue;
                break;
            case 0x606D:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objVelocityWindow;
                break;
            case 0x606E:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objvelocity_window_time;
                break;
            case 0x606F:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objVelocityThresholdWindow;
                break;
            case 0x6070:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objvelocity_threshold_time;
                break;
            case 0x6071:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTargetTorque;
                break;
            case 0x6072:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objMaxTorque;
                break;
            case 0x6073:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.ObjMaxCurrentLimit;
                break;
            case 0x6075:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.ObjMotorRatedCurrent;
                break;
            case 0x6077:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTorqueActualValue;
                break;
            case 0x607A:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTargetPosition;
                break;
            case 0x607C:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objHomeOffset;
                break;
            case 0x607D:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objSoftwarePositionLimit;
                break;
            case 0x607F:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objMaxProfileVelocity;
                break;
            case 0x6080:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objMaxMotorSpeed;
                break;
//            case 0x6081:
//                pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.ObjProfileVelocity;
//                break;
//            case 0x6083:
//                pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.ObjProfileAcceleration;
//                break;
//            case 0x6084:
//                pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.ObjProfileDeceleration;
//                break;
            case 0x6085:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objQuickStopDeclaration;
                break;
            case 0x6091:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objGearRatio;
                break;
            case 0x6093:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objposition_factor;
                break;
            case 0x6094:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objvelocity_encoder_factor;
                break;    
            case 0x6098:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objHomingMethod;
                break;
            case 0x6099:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objHomingSpeeds;
                break;
            case 0x609A:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objHomingAcceleration;
                break;
            case 0x60B0:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPositionOffset;
                break;
            case 0x60B1:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objVelocityOffset;
                break;
            case 0x60B2:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTorqueOffset;
                break;
            case 0x60B8:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTouchProbeFunction;
                break;
            case 0x60B9:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTouchProbeStatus;
                break;
            case 0x60BA:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTouchProbePos1PosValue;
                break;
            case 0x60BB:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTouchProbeFallPos1PosValue;
                break;
            case 0x60BC:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTouchProbePos2PosValue;
                break;
            case 0x60BD:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTouchProbeFallPos2PosValue;
                break;
/* END additive content from cia402appl_old.c */
            case 0x60C2:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objInterpolationTimePeriod;
                break;
//            case 0x60E0:
//                pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.objPositiveTorqueLimitValue;
//                break;
//            case 0x60E1:
//                pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.objNegativeTorqueLimitValue;
//                break;
//            case 0x60F4:
//                pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_TxPdo.ObjPosErr;
//                break;
//            case 0x60FD:
//                pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_TxPdo.ObjDigitalInputs;
//                break;
//            case 0x60FE:
//                pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.ObjDigitalOutputs;
//                break;
            case 0x60FF:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTargetVelocity;
                break;
            case 0x6402:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objMotorType;
                break;
            case 0x6502:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objSupportedDriveModes;
                break;
            case 0x61F2:
            case 0x6864:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.ObjPositionActualValueSec;
                break;
            case 0xE000:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPointPos;
                break;
            default :
                //bObjectFound = FALSE;
            break;
            }//switch(pDiCEntry->Index)

            /*increment object index*/
            if(pDiCEntry->Index >= 0x1400 && pDiCEntry->Index <= 0x1BFF)    //PDO region
                pDiCEntry->Index += AxisCnt* PDOOffset;
            else
                pDiCEntry->Index += AxisCnt* (UINT16)ObjectOffset;

            pDiCEntry++;
        }//while(pDiCEntry->Index != 0xFFFF)

        }
    }// for "all active axes"

    return result;
}
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    CiA402_DeallocateAxis
 \brief    Remove all allocated axes resources
*////////////////////////////////////////////////////////////////////////////////////////
void CiA402_DeallocateAxis(void)
{
    UINT8 cnt = 0;

    for(cnt = 0 ; cnt < MAX_AXES ; cnt++)
    {
    /*Remove object dictionary entries*/
    if(LocalAxes[cnt].ObjDic != NULL)
    {
        TOBJECT OBJMEM *pEntry = LocalAxes[cnt].ObjDic;

        while(pEntry->Index != 0xFFFF)
        {
            COE_RemoveDicEntry(pEntry->Index);

            pEntry++;
        }

        FREEMEM(LocalAxes[cnt].ObjDic);
    }

    nPdOutputSize = 0;
    nPdInputSize = 0;

    }

}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return TRUE if moving on predefined ramp is finished

 \brief    CiA402-TransitionAction
 \brief this function shall calculate the desired Axis input values to move on a predefined ramp
 \brief if the ramp is finished return TRUE
*////////////////////////////////////////////////////////////////////////////////////////
BOOL CiA402_TransitionAction(INT16 Characteristic,TCiA402Axis *pCiA402Axis)
{
   switch(Characteristic)
   {

   case SLOW_DOWN_RAMP:
#if _WIN32
      #pragma message ("Warning: Implement slowdown ramp")
#else
      #warning "Implement slowdown ramp"
#endif
      return TRUE;
      break;
   case QUICKSTOP_RAMP:
#if _WIN32
      #pragma message ("Warning: Implement quick stop ramp ramp")
#else
      #warning "Implement quick stop ramp ramp"
#endif
      return TRUE;
      break;
   case STOP_ON_CURRENT_LIMIT:
#if _WIN32
      #pragma message ("Warning: Implement slowdown on current limit ramp")
#else
      #warning "Implement slowdown on current limit ramp"
#endif
      return TRUE;
      break;
   case STOP_ON_VOLTAGE_LIMIT:
#if _WIN32
      #pragma message ("Warning: Implement slowdown on voltage limit ramp")
#else
      #warning "Implement slowdown on voltage limit ramp"
#endif
      return TRUE;
      break;
   default:
      break;
   }
    return FALSE;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    CiA402-Application
 \brief check if a state transition is pending and pass desired ramp-code to CiA402TransitionAction()
 \brief if this functions returns true the state transition is finished.
*////////////////////////////////////////////////////////////////////////////////////////
//void CiA402_Application(TCiA402Axis *pCiA402Axis, UINT16 i)
//{
//    /*clear "Drive follows the command value" flag if the target values from the master overwritten by the local application*/
//	if ( ( CYCLIC_SYNC_POSITION_MODE == pCiA402Axis->Objects.objModesOfOperationDisplay )
//	  || ( CYCLIC_SYNC_VELOCITY_MODE == pCiA402Axis->Objects.objModesOfOperationDisplay ))
//	{/// 我们的意思是：如果显示需要立即急停的时候，看数据对象里设定的是哪个模式，然后把对象设定的值赋值给u16PendingOptionCode
//		if ( 0 != pCiA402Axis->u16PendingOptionCode )///此处显示中途是否急停，或者变成新的模式，然后回0，就显示还是follow error
//		{
//			pCiA402Axis->Objects.objStatusWord &= ~ STATUSWORD_DRIVE_FOLLOWS_COMMAND;
//		} else
//		{
//			pCiA402Axis->Objects.objStatusWord |= STATUSWORD_DRIVE_FOLLOWS_COMMAND;
//		}
//	}
////  if(pCiA402Axis->u16PendingOptionCode != 0 &&
////      (pCiA402Axis->Objects.objModesOfOperationDisplay == CYCLIC_SYNC_POSITION_MODE ||
////      pCiA402Axis->Objects.objModesOfOperationDisplay == CYCLIC_SYNC_VELOCITY_MODE))
////  {
////      pCiA402Axis->Objects.objStatusWord &= ~ STATUSWORD_DRIVE_FOLLOWS_COMMAND;
////  }
////  else
////      pCiA402Axis->Objects.objStatusWord |= STATUSWORD_DRIVE_FOLLOWS_COMMAND;
//
//
//    switch(pCiA402Axis->u16PendingOptionCode)
//    {
//    case 0x605A: ///显示Op模式下，进入急停模式，看数据对象可设定的，然后读对象0x605A里面的值，来决定停止的方式
//        /*state transition 11 is pending analyse shutdown option code (0x605A)*/
//        {
//            UINT16 ramp = pCiA402Axis->Objects.objQuickStopOptionCode;
//            /*masked and execute specified quick stop ramp characteristic */
//            if(pCiA402Axis->Objects.objQuickStopOptionCode > 4 && pCiA402Axis->Objects.objQuickStopOptionCode <9)
//            {
//                if(pCiA402Axis->Objects.objQuickStopOptionCode == 5)
//                    ramp = 1;
//                if(pCiA402Axis->Objects.objQuickStopOptionCode == 6)
//                    ramp = 2;
//                if(pCiA402Axis->Objects.objQuickStopOptionCode == 7)
//                    ramp = 3;
//                if(pCiA402Axis->Objects.objQuickStopOptionCode == 8)
//                    ramp = 4;
//            }
//
//            if(CiA402_TransitionAction(ramp,pCiA402Axis))
//            {
//                /*quick stop ramp is finished complete state transition*/
//                pCiA402Axis->u16PendingOptionCode = 0x0;
//                if(pCiA402Axis->Objects.objQuickStopOptionCode > 0 && pCiA402Axis->Objects.objQuickStopOptionCode < 5)
//                {
//                    if(!CiA402_StateTransition12(pCiA402Axis)){
//                        pCiA402Axis->i16State = STATE_SWITCH_ON_DISABLED;    //continue state transition 12
//                    }
//                }
//                else if(pCiA402Axis->Objects.objQuickStopOptionCode > 4 && pCiA402Axis->Objects.objQuickStopOptionCode < 9)
//                    pCiA402Axis->Objects.objStatusWord |= STATUSWORD_TARGET_REACHED;
//                    pCiA402Axis->Objects.objStatusWord &= ~(STATUSWORD_STATE_SWITCHEDONDISABLED);
//            }
//        }
//        break;
//    case 0x605B:
//        /*state transition 8 is pending analyse shutdown option code (0x605B)*/
//        {
//            if(CiA402_TransitionAction(pCiA402Axis->Objects.objShutdownOptionCode,pCiA402Axis))
//            {
//                /*shutdown ramp is finished complete state transition*/
//                pCiA402Axis->u16PendingOptionCode = 0x0;
//                if(!CiA402_StateTransition8(pCiA402Axis)){
//                    pCiA402Axis->i16State = STATE_READY_TO_SWITCH_ON;    //continue state transition 8
//                }
//            }
//        }
//        break;
//    case 0x605C:
//        /*state transition 5 is pending analyse Disable operation option code (0x605C)*/
//        {
//            if(CiA402_TransitionAction(pCiA402Axis->Objects.objDisableOperationOptionCode,pCiA402Axis))
//            {
//                /*disable operation ramp is finished complete state transition*/
//                pCiA402Axis->u16PendingOptionCode = 0x0;
//                if(!CiA402_StateTransition5(pCiA402Axis)){
//                    pCiA402Axis->i16State = STATE_SWITCHED_ON;    //continue state transition 5
//                }
//            }
//        }
//        break;
//
//    case 0x605E:
//        /*state transition 14 is pending analyse Fault reaction option code (0x605E)*/
//        {
//            if(CiA402_TransitionAction(pCiA402Axis->Objects.objFaultReactionCode,pCiA402Axis))
//            {
//                /*fault reaction ramp is finished complete state transition*/
//                pCiA402Axis->u16PendingOptionCode = 0x0;
//                if(!CiA402_StateTransition14(pCiA402Axis)){
//                    // Automatic transition
//                    pCiA402Axis->i16State = STATE_FAULT;// Transition 14
//                }
//            }
//        }
//        break;
//    default:
//        //pending transition code is invalid => values from the master are used
//		if ( ( CYCLIC_SYNC_POSITION_MODE == pCiA402Axis->Objects.objModesOfOperationDisplay )
//		  || ( CYCLIC_SYNC_VELOCITY_MODE == pCiA402Axis->Objects.objModesOfOperationDisplay )
//                  || (CYCLIC_SYNC_TORQUE_MODE == pCiA402Axis->Objects.objModesOfOperationDisplay))
//		{
//			pCiA402Axis->Objects.objStatusWord |= STATUSWORD_DRIVE_FOLLOWS_COMMAND;
//		}
////      pCiA402Axis->Objects.objStatusWord |= STATUSWORD_DRIVE_FOLLOWS_COMMAND;
//        break;
//    }
//    if(bDcSyncActive
//        && (pCiA402Axis->u32CycleTime != 0)
//        && ((pCiA402Axis->Objects.objSupportedDriveModes >> (pCiA402Axis->Objects.objModesOfOperation - 1)) & 0x1)) //Mode of Operation (0x6060) - 1 specifies the Bit within Supported Drive Modes (0x6502)
//    {
//#if (_DUMMY_ == 1)
//        CiA402_DummyMotionControl(pCiA402Axis);
//#else
//        APPL_MOTOR_MotionControl_Main(pCiA402Axis);
//#endif
//    }
//}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     index                 index of the requested object.
 \param     subindex                subindex of the requested object.
 \param     dataSize                received data size of the SDO Download
 \param     pObjEntry            handle to the dictionary object returned by
                                     OBJ_GetObjectHandle which was called before
 \param    pData                    Pointer to the buffer where the written data can be copied from
 \param    bCompleteAccess    Indicates if a complete write of all subindices of the
                                     object shall be done or not

 \return    result of the write operation (0 (success) or an abort code (ABORTIDX_.... defined in
            sdosrv.h))

 \brief    This function writes "Configured Modules" Object 0xF030
*////////////////////////////////////////////////////////////////////////////////////////
#ifdef _CIA402_GS_OBJXML_SLOTS_
UINT8 Write0xF030( UINT16 index, UINT8 subindex, UINT32 dataSize, UINT16 MBXMEM * pData, UINT8 bCompleteAccess )
{

    UINT16 i = subindex;
    UINT16 maxSubindex = sConfiguredModuleIdentList.u16SubIndex0;
    OBJCONST TSDOINFOENTRYDESC OBJMEM *pEntry;
    /* lastSubindex is used for complete access to make loop over the requested entries
       to be read, we initialize this variable with the requested subindex that only
       one loop will be done for a single access */
    UINT8 lastSubindex = subindex;

    if ( bCompleteAccess )
    {
        if ( subindex == 0 )
        {
            /* we change the subindex 0 */
            maxSubindex = (UINT8) pData[0];
        }

        /* we write until the maximum subindex */
        lastSubindex = (UINT8)maxSubindex;
    }
    else
    if ( subindex > maxSubindex )
        /* the maximum subindex is reached */
        return ABORTIDX_SUBINDEX_NOT_EXISTING;
    else
    {
        /* we check the write access for single accesses here, a complete write access
           is allowed if at least one entry is writable (in this case the values for the
            read only entries shall be ignored) */
        /* we get the corresponding entry description */
        pEntry = &asEntryDesc0xF030[subindex];

        /* check if we have write access (bits 3-5 (PREOP, SAFEOP, OP) of ObjAccess)
           by comparing with the actual state (bits 1-3 (PREOP, SAFEOP, OP) of AL Status) */
        if ( ((UINT8) ((pEntry->ObjAccess & ACCESS_WRITE) >> 2)) < (nAlStatus & STATE_MASK) )
        {
            /* we don't have write access */
            if ( (pEntry->ObjAccess & ACCESS_WRITE) == 0 )
            {
                /* it is a read only entry */
                return ABORTIDX_READ_ONLY_ENTRY;
            }
            else
            {
                /* we don't have write access in this state */
                return ABORTIDX_IN_THIS_STATE_DATA_CANNOT_BE_READ_OR_STORED;
            }
        }
    }

        /* we use the standard write function */
        for (i = subindex; i <= lastSubindex; i++)
        {
            /* we have to copy the entry */
            if (i == 0)
            {
                /*check if the value for subindex0 is valid */
                if(MAX_AXES < (UINT8) pData[0])
                {
                    return ABORTIDX_VALUE_TOO_GREAT;
                }

                sConfiguredModuleIdentList.u16SubIndex0 =  pData[0];

                /* we increment the destination pointer by 2 because the subindex 0 will be
                    transmitted as UINT16 for a complete access */
                pData++;
            }
            else
            {
                UINT32 CurValue = sConfiguredModuleIdentList.aEntries[(i-1)];
                UINT16 MBXMEM *pVarPtr = (UINT16 MBXMEM *) &sConfiguredModuleIdentList.aEntries[(i-1)];

                pVarPtr[0] = pData[0];
                pVarPtr[1] = pData[1];
                pData += 2;

                /*Check if valid value was written*/
                if((sConfiguredModuleIdentList.aEntries[(i-1)] != (UINT32)PP_MODULE_ID)
                && (sConfiguredModuleIdentList.aEntries[(i-1)] != (UINT32)HM_MODULE_ID)
                && (sConfiguredModuleIdentList.aEntries[(i-1)] != (UINT32)CSP_MODULE_ID)
                && (sConfiguredModuleIdentList.aEntries[(i-1)] != (UINT32)CSV_CSP_MODULE_ID)
                && (sConfiguredModuleIdentList.aEntries[(i-1)] != (UINT32)CST_MODULE_ID)
                && (sConfiguredModuleIdentList.aEntries[(i-1)] != 0))
                {
                    /*write previous value*/
                    sConfiguredModuleIdentList.aEntries[(i-1)] = CurValue;

                    /*reset subindex 0 (if required)*/
                    if(sConfiguredModuleIdentList.aEntries[(i-1)] != 0)
                    {
                        sConfiguredModuleIdentList.u16SubIndex0 = i;
                    }
                    else
                    {
                        /*current entry is 0 => set subindex0 value i-1*/
                        sConfiguredModuleIdentList.u16SubIndex0 = (i-1);
                    }


                    return ABORTIDX_VALUE_EXCEEDED;
                }
           }
        }

        /*Update PDO assign objects and 0xF010 (Module Profile List)*/
        {
        UINT8 cnt = 0;

        /*Update 0xF010.0 */
        sModuleProfileInfo.u16SubIndex0 = sConfiguredModuleIdentList.u16SubIndex0;
        
        /*Update PDO assign SI0*/
        sRxPDOassign.u16SubIndex0 = sConfiguredModuleIdentList.u16SubIndex0;
        sTxPDOassign.u16SubIndex0 = sConfiguredModuleIdentList.u16SubIndex0;

        for (cnt = 0 ; cnt < sConfiguredModuleIdentList.u16SubIndex0; cnt++)
        {
            /*all Modules have the same profile number*/
            sModuleProfileInfo.aEntries[cnt] = DEVICE_PROFILE_TYPE;

            switch(sConfiguredModuleIdentList.aEntries[cnt])
            {
                case PP_MODULE_ID:
                    sRxPDOassign.aEntries[cnt] = (0x1600 +(0x10*cnt));
                    sTxPDOassign.aEntries[cnt] = (0x1A00 +(0x10*cnt));
                break;
                case HM_MODULE_ID:
                    sRxPDOassign.aEntries[cnt] = (0x1601 +(0x10*cnt));
                    sTxPDOassign.aEntries[cnt] = (0x1A01 +(0x10*cnt));
                break;
                case CSP_MODULE_ID:
                    sRxPDOassign.aEntries[cnt] = (0x1602 +(0x10*cnt));
                    sTxPDOassign.aEntries[cnt] = (0x1A02 +(0x10*cnt));
                break;
                case CSV_MODULE_ID:
                    sRxPDOassign.aEntries[cnt] = (0x1603 +(0x10*cnt));
                    sTxPDOassign.aEntries[cnt] = (0x1A03 +(0x10*cnt));
                break;
                case CST_MODULE_ID:
                    sRxPDOassign.aEntries[cnt] = (0x1604 +(0x10*cnt));
                    sTxPDOassign.aEntries[cnt] = (0x1A04 +(0x10*cnt));
                break;
                default:
                    sRxPDOassign.aEntries[cnt] = 0;
                    sTxPDOassign.aEntries[cnt] = 0;

                    sModuleProfileInfo.aEntries[cnt] = 0;
                break;
            }
        }
        }

    return 0;
}
#else
UINT8 Write0xF030( UINT16 index, UINT8 subindex, UINT32 dataSize, UINT16 MBXMEM * pData, UINT8 bCompleteAccess )
{
  return 0;
}
#endif
/*-----------------------------------------------------------------------------------------
------
------    generic functions
------
-----------------------------------------------------------------------------------------*/


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    The function is called when an error state was acknowledged by the master

*////////////////////////////////////////////////////////////////////////////////////////

void    APPL_AckErrorInd(UINT16 stateTrans)
{
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return    AL Status Code (see ecatslv.h ALSTATUSCODE_....)

 \brief    The function is called in the state transition from INIT to PREOP when
             all general settings were checked to start the mailbox handler. This function
             informs the application about the state transition, the application can refuse
             the state transition when returning an AL Status error code.
            The return code NOERROR_INWORK can be used, if the application cannot confirm
            the state transition immediately, in that case this function will be called cyclically
            until a value unequal NOERROR_INWORK is returned

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StartMailboxHandler(void)
{
    return ALSTATUSCODE_NOERROR;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return     0, NOERROR_INWORK

 \brief    The function is called in the state transition from PREEOP to INIT
             to stop the mailbox handler. This functions informs the application
             about the state transition, the application cannot refuse
             the state transition.

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StopMailboxHandler(void)
{
    return ALSTATUSCODE_NOERROR;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param    pIntMask    pointer to the AL Event Mask which will be written to the AL event Mask
                        register (0x204) when this function is succeeded. The event mask can be adapted
                        in this function
 \return    AL Status Code (see ecatslv.h ALSTATUSCODE_....)

 \brief    The function is called in the state transition from PREOP to SAFEOP when
           all general settings were checked to start the input handler. This function
           informs the application about the state transition, the application can refuse
           the state transition when returning an AL Status error code.
           The return code NOERROR_INWORK can be used, if the application cannot confirm
           the state transition immediately, in that case the application need to be complete 
           the transition by calling ECAT_StateChange.
*////////////////////////////////////////////////////////////////////////////////////////

UINT16 get_order(UINT16 size)
{
    UINT16 order;
    //size = (size - 1) >> (0);
    order = -1;
    do {
        size >>= 1;
        order++;
    } while (size);
    return order;
}

#ifdef _CIA402_GS_OBJXML_SLOTS_
UINT16 APPL_StartInputHandler(UINT16 *pIntMask)
{
    UINT32 Sync0CycleTime = 0;
    if(sConfiguredModuleIdentList.u16SubIndex0 == 0)
    {
        /* Object 0xF030 was not written before 
        * => update object 0xF010 (Module profile list) and 0xF050 (Detected Module List)*/
    
        UINT8 cnt = 0;

        /*Update 0xF010.0 */
        sModuleProfileInfo.u16SubIndex0 = sRxPDOassign.u16SubIndex0;

        /*Update 0xF050.0*/
        sDetectedModuleIdentList.u16SubIndex0 = sRxPDOassign.u16SubIndex0;
        
        for (cnt = 0 ; cnt < sRxPDOassign.u16SubIndex0; cnt++)
        {
            /*all Modules have the same profile number*/
            sModuleProfileInfo.aEntries[cnt] = DEVICE_PROFILE_TYPE;

            switch((sRxPDOassign.aEntries[cnt] & 0x000F)) //get only identification of the PDO mapping object
            {
                case 0x0:
                    sDetectedModuleIdentList.aEntries[cnt] = PP_MODULE_ID;
                break;
                case 0x1:
                    sDetectedModuleIdentList.aEntries[cnt] = HM_MODULE_ID;
                break;
                case 0x2:
                    sDetectedModuleIdentList.aEntries[cnt] = CSP_MODULE_ID;
                break;
                case 0x3:
                    sDetectedModuleIdentList.aEntries[cnt] = CSV_MODULE_ID;
                break;
                case 0x4:
                    sDetectedModuleIdentList.aEntries[cnt] = CST_MODULE_ID;
                break;
            }
            
        }
    }

    HW_EscReadDWord(Sync0CycleTime, ESC_DC_SYNC0_CYCLETIME_OFFSET);
    Sync0CycleTime = SWAPDWORD(Sync0CycleTime);

    /*Init CiA402 structure if the device is in SM Sync mode
    the CiA402 structure will be Initialized after calculation of the Cycle time*/
    if(bDcSyncActive == TRUE)
    {
        UINT16 i;
        Sync0CycleTime = Sync0CycleTime / 1000; //get cycle time in us
        for(i = 0; i< MAX_AXES;i++)
        {
            if(LocalAxes[i].bAxisIsActive)
                LocalAxes[i].u32CycleTime = Sync0CycleTime;
        }
        
        pGS_SHMDATA->Info_Data.ecatCycleMulti=Sync0CycleTime/125;
        
        pGS_SHMDATA->Info_Data.ecatCycleOrder=get_order(pGS_SHMDATA->Info_Data.ecatCycleMulti);
        
        
        if(Sync0CycleTime>0&&Sync0CycleTime<125)
          pGS_SHMDATA->Info_Data.ecatCycleMulti=1;
        
         pGS_SHMDATA->Info_Data.Info.BIT.Dyn_Comp_Rdy=1;
    }

    return ALSTATUSCODE_NOERROR;
}
#else
UINT16 APPL_StartInputHandler(UINT16 *pIntMask)
{
    UINT32 Sync0CycleTime = 0;

    HW_EscReadDWord(Sync0CycleTime, ESC_DC_SYNC0_CYCLETIME_OFFSET);
    Sync0CycleTime = SWAPDWORD(Sync0CycleTime);

    /*Init CiA402 structure if the device is in SM Sync mode
    the CiA402 structure will be Initialized after calculation of the Cycle time*/
    if(bDcSyncActive == TRUE)
    {
        UINT16 i;
        Sync0CycleTime = Sync0CycleTime / 1000; //get cycle time in us
        for(i = 0; i< MAX_AXES;i++)
        {
            if(LocalAxes[i].bAxisIsActive)
                LocalAxes[i].u32CycleTime = Sync0CycleTime;
        }
        
//        pGS_SHMDATA->cpu_sts.sts1.ecatCycleMulti=Sync0CycleTime/125;
//        
//        pGS_SHMDATA->cpu_sts.sts1.ecatCycleOrder=get_order(pGS_SHMDATA->cpu_sts.sts1.ecatCycleMulti);
//        
//        if(Sync0CycleTime>0&&Sync0CycleTime<125)
//            pGS_SHMDATA->cpu_sts.sts1.ecatCycleMulti=1;
        
       
    }
    
    //pGS_SHMDATA->cpu_sts.sts1.pdoMapReady=1;//支持DC同步模式，兼容freeRun与SM模式

    return ALSTATUSCODE_NOERROR;
}

#endif

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return     0, NOERROR_INWORK

 \brief    The function is called in the state transition from SAFEOP to PREEOP
             to stop the input handler. This functions informs the application
             about the state transition, the application cannot refuse
             the state transition.

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StopInputHandler(void)
{
    return ALSTATUSCODE_NOERROR;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return    AL Status Code (see ecatslv.h ALSTATUSCODE_....)

 \brief    The function is called in the state transition from SAFEOP to OP when
             all general settings were checked to start the output handler. This function
             informs the application about the state transition, the application can refuse
             the state transition when returning an AL Status error code.
           The return code NOERROR_INWORK can be used, if the application cannot confirm
           the state transition immediately, in that case the application need to be complete 
           the transition by calling ECAT_StateChange.
*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StartOutputHandler(void)
{
    return ALSTATUSCODE_NOERROR;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return     0, NOERROR_INWORK

 \brief    The function is called in the state transition from OP to SAFEOP
             to stop the output handler. This functions informs the application
             about the state transition, the application cannot refuse
             the state transition.

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StopOutputHandler(void)
{
    return ALSTATUSCODE_NOERROR;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
\return     0(ALSTATUSCODE_NOERROR), NOERROR_INWORK
\param      pInputSize  pointer to save the input process data length
\param      pOutputSize  pointer to save the output process data length

\brief    This function calculates the process data sizes from the actual SM-PDO-Assign
            and PDO mapping
*////////////////////////////////////////////////////////////////////////////////////////
//UINT16 APPL_GenerateMapping(UINT16 *pInputSize,UINT16 *pOutputSize)
//{
//    UINT16 result = ALSTATUSCODE_NOERROR;
//    UINT16 PDOAssignEntryCnt = 0;
//    OBJCONST TOBJECT OBJMEM * pPDO = NULL;
//    UINT16 PDOSubindex0 = 0;
//    UINT32 *pPDOEntry = NULL;
//    UINT16 PDOEntryCnt = 0;
//    UINT16 InputSize = 0;
//    UINT16 OutputSize = 0;
//
//    /*Scan object 0x1C12 RXPDO assign*/
//    for(PDOAssignEntryCnt = 0; PDOAssignEntryCnt < sRxPDOassign.u16SubIndex0; PDOAssignEntryCnt++)
//    {
//        pPDO = OBJ_GetObjectHandle(sRxPDOassign.aEntries[PDOAssignEntryCnt]);
//        if(pPDO != NULL)
//        {
//            PDOSubindex0 = *((UINT16 *)pPDO->pVarPtr);
//            for(PDOEntryCnt = 0; PDOEntryCnt < PDOSubindex0; PDOEntryCnt++)
//            {
///*ECATCHANGE_START(V5.12) ECAT1*/
//                pPDOEntry = (UINT32 *)((UINT16 *)pPDO->pVarPtr + (OBJ_GetEntryOffset((PDOEntryCnt+1),pPDO)>>3)/2);    //goto PDO entry
///*ECATCHANGE_END(V5.12) ECAT1*/
//                // we increment the expected output size depending on the mapped Entry
//                OutputSize += (UINT16) ((*pPDOEntry) & 0xFF);
//            }
//        }
//        else
//        {
//            /*assigned PDO was not found in object dictionary. return invalid mapping*/
//            OutputSize = 0;
//            result = ALSTATUSCODE_INVALIDOUTPUTMAPPING;
//            break;
//        }
//    }
//
//    OutputSize = (OutputSize + 7) >> 3;
//
//    if(result == 0)
//    {
//        /*Scan Object 0x1C13 TXPDO assign*/
//        for(PDOAssignEntryCnt = 0; PDOAssignEntryCnt < sTxPDOassign.u16SubIndex0; PDOAssignEntryCnt++)
//        {
//            pPDO = OBJ_GetObjectHandle(sTxPDOassign.aEntries[PDOAssignEntryCnt]);
//            if(pPDO != NULL)
//            {
//                PDOSubindex0 = *((UINT16 *)pPDO->pVarPtr);
//                for(PDOEntryCnt = 0; PDOEntryCnt < PDOSubindex0; PDOEntryCnt++)
//                {
///*ECATCHANGE_START(V5.12) ECAT1*/
//                    pPDOEntry = (UINT32 *)((UINT16 *)pPDO->pVarPtr + (OBJ_GetEntryOffset((PDOEntryCnt+1),pPDO)>>3)/2);    //goto PDO entry
///*ECATCHANGE_END(V5.12) ECAT1*/
//                    // we increment the expected output size depending on the mapped Entry
//                    InputSize += (UINT16) ((*pPDOEntry) & 0xFF);
//                }
//            }
//            else
//            {
//                /*assigned PDO was not found in object dictionary. return invalid mapping*/
//                InputSize = 0;
//                result = ALSTATUSCODE_INVALIDINPUTMAPPING;
//                break;
//            }
//        }
//    }
//    InputSize = (InputSize + 7) >> 3;
//
//    *pInputSize = InputSize;
//    *pOutputSize = OutputSize;
//    return result;
//}

UINT16 APPL_GenerateMapping(UINT16* pInputSize,UINT16* pOutputSize)
{
    UINT16 result = ALSTATUSCODE_NOERROR;
    UINT16 PDOAssignEntryCnt = 0;
    //UINT8 AxisIndex = 0;
    UINT16 u16cnt = 0;
    UINT16 InputSize = 0;
    UINT16 OutputSize = 0;
    TOBJECT OBJMEM *pDiCEntry = NULL;

    if(sRxPDOassign.u16SubIndex0 > MAX_DYN_PDOOBJ)
        return ALSTATUSCODE_NOVALIDOUTPUTS;

    /*Update object dictionary according to activated axis
    which axes are activated is calculated by object 0x1C12*/
    for(PDOAssignEntryCnt = 0; PDOAssignEntryCnt < MAX_AXES; PDOAssignEntryCnt++)
    {
        /*The PDO mapping objects are specified with an 0x10 offset => get the axis index*/
        //AxisIndex = (sRxPDOassign.aEntries[PDOAssignEntryCnt] & 0xF0) >> 4; ///

        if(PDOAssignEntryCnt < MAX_AXES)
        {
            /*Axis is mapped to process data check if axis objects need to be added to the object dictionary*/

            if(!LocalAxes[PDOAssignEntryCnt].bAxisIsActive)
            {
                /*add objects to dictionary*/
                pDiCEntry = LocalAxes[PDOAssignEntryCnt].ObjDic;

                while(pDiCEntry->Index != 0xFFFF)
                {
                    result = COE_AddObjectToDic(pDiCEntry);

                    if(result != 0)
                    {
                        return result;
                    }

                    pDiCEntry++;    //get next entry
                }


                LocalAxes[PDOAssignEntryCnt].bAxisIsActive = TRUE;
            }

        }
        else
        {
            /*Axis is not mapped to process data check if axis objects need to be removed from object dictionary*/
            if(LocalAxes[PDOAssignEntryCnt].bAxisIsActive)
            {
                /*add objects to dictionary*/
                pDiCEntry = LocalAxes[PDOAssignEntryCnt].ObjDic;

                while(pDiCEntry->Index != 0xFFFF)
                {
                    COE_RemoveDicEntry(pDiCEntry->Index);

                    pDiCEntry++;    //get next entry
                }


                LocalAxes[PDOAssignEntryCnt].bAxisIsActive = FALSE;
            }
        }

    }

     for(UINT8 Axis_N = 0; Axis_N < MAX_AXES; Axis_N++)
      {
    /*Scan object 0x1C12 RXPDO assign*/
        for(PDOAssignEntryCnt = 0; PDOAssignEntryCnt < sRxPDOassign.u16SubIndex0; PDOAssignEntryCnt++)
        {

          switch ((sRxPDOassign.aEntries[PDOAssignEntryCnt] & 0x000F))    //mask Axis type (supported modes)
          {
              case 0:
                  /*drive mode supported    pp (Profile position mode) : bit 0*/
                  //LocalAxes[PDOAssignEntryCnt].Objects.objSupportedDriveModes= 0x01;
                  for(u16cnt =0 ; u16cnt < LocalAxes[Axis_N].Objects.sRxPDOMap0.u16SubIndex0;u16cnt++)
                  {
                      OutputSize += (UINT16)(LocalAxes[Axis_N].Objects.sRxPDOMap0.aEntries[u16cnt] & 0xFF);
                  }
                  break;
              case 1:
                  /*drive mode supported    hm (Homing mode) : bit 5*/
                  //LocalAxes[PDOAssignEntryCnt].Objects.objSupportedDriveModes= 0x20;
                  for(u16cnt =0 ; u16cnt < LocalAxes[Axis_N].Objects.sRxPDOMap1.u16SubIndex0;u16cnt++)
                  {
                      OutputSize += (UINT16)(LocalAxes[Axis_N].Objects.sRxPDOMap1.aEntries[u16cnt] & 0xFF);
                  }
                  break;
              case 2:
                  /*drive mode supported    csp (cyclic sync position) : bit 7*/
                  //LocalAxes[PDOAssignEntryCnt].Objects.objSupportedDriveModes = 0x80;
                  for(u16cnt =0 ; u16cnt < LocalAxes[Axis_N].Objects.sRxPDOMap2.u16SubIndex0;u16cnt++)
                  {
                      OutputSize += (UINT16)(LocalAxes[Axis_N].Objects.sRxPDOMap2.aEntries[u16cnt] & 0xFF);
                  }
                  break;
              case 3:
                  /*drive mode supported    csv (cyclic sync velocity) : bit 8, csp (cyclic sync position) : bit 7*/
                  //LocalAxes[PDOAssignEntryCnt].Objects.objSupportedDriveModes = 0x180;
                  for(u16cnt =0 ; u16cnt < LocalAxes[Axis_N].Objects.sRxPDOMap3.u16SubIndex0;u16cnt++)
                  {
                      OutputSize += (UINT16)(LocalAxes[Axis_N].Objects.sRxPDOMap3.aEntries[u16cnt] & 0xFF);
                  }
                  break;
              case 4:
                  //LocalAxes[PDOAssignEntryCnt].Objects.objSupportedDriveModes = 0x200;
                  for(u16cnt =0 ; u16cnt < LocalAxes[Axis_N].Objects.sRxPDOMap4.u16SubIndex0;u16cnt++)
                  {
                      OutputSize += (UINT16)(LocalAxes[Axis_N].Objects.sRxPDOMap4.aEntries[u16cnt] & 0xFF);
                  }
                  break;
          }
      }
    }

    OutputSize = OutputSize >> 3;

    if(result == 0)
    {
       for(UINT8 Axis_N = 0; Axis_N < MAX_AXES; Axis_N++)
       {
        /*Scan Object 0x1C13 TXPDO assign*/
        for(PDOAssignEntryCnt = 0; PDOAssignEntryCnt < sTxPDOassign.u16SubIndex0; PDOAssignEntryCnt++)
        {
            switch ((sTxPDOassign.aEntries[PDOAssignEntryCnt] & 0x000F))    //mask Axis type (supported modes)
            {
            case 0:
                for(u16cnt =0 ; u16cnt < LocalAxes[Axis_N].Objects.sTxPDOMap0.u16SubIndex0;u16cnt++)
                {
                    InputSize +=(UINT16)(LocalAxes[Axis_N].Objects.sTxPDOMap0.aEntries[u16cnt] & 0xFF);
                }
                break;
            case 1:
                for(u16cnt =0 ; u16cnt < LocalAxes[Axis_N].Objects.sTxPDOMap1.u16SubIndex0;u16cnt++)
                {
                    InputSize +=(UINT16)(LocalAxes[Axis_N].Objects.sTxPDOMap1.aEntries[u16cnt] & 0xFF);
                }
                break;
            case 2:
                for(u16cnt =0 ; u16cnt < LocalAxes[Axis_N].Objects.sTxPDOMap2.u16SubIndex0;u16cnt++)
                {
                    InputSize +=(UINT16)(LocalAxes[Axis_N].Objects.sTxPDOMap2.aEntries[u16cnt] & 0xFF);
                }
                break;
            case 3:
                for(u16cnt =0 ; u16cnt < LocalAxes[Axis_N].Objects.sTxPDOMap3.u16SubIndex0;u16cnt++)
                {
                    InputSize +=(UINT16)(LocalAxes[Axis_N].Objects.sTxPDOMap3.aEntries[u16cnt] & 0xFF);
                }
                break;
            case 4:
                for(u16cnt =0 ; u16cnt < LocalAxes[Axis_N].Objects.sTxPDOMap4.u16SubIndex0;u16cnt++)
                {
                    InputSize +=(UINT16)(LocalAxes[Axis_N].Objects.sTxPDOMap4.aEntries[u16cnt] & 0xFF);
                }
                break;
            }
          }
        }

        InputSize = InputSize >> 3;
    }

    *pInputSize = InputSize;
    *pOutputSize = OutputSize;
    return result;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
\param      pData  pointer to input process data

\brief      This function will copies the inputs from the local memory to the ESC memory
            to the hardware
*////////////////////////////////////////////////////////////////////////////////////////
//void APPL_InputMapping(UINT16* pData)
//{
//    MEMCPY(pData,&InputCounter,SIZEOF(InputCounter));
//}
//write controller
void APPL_InputMapping(UINT16* pData)
{
  UINT16 j = 0,i=0;
  volatile UINT8 *pTmpData = (UINT8 *)pData;

  UINT8 ObjSize=0;
  volatile void *ObjData=NULL;

  UINT32 shm_adr_tmp;
  
  for (j = 0; j < sTxPDOassign.u16SubIndex0; j++)
  {
    for(i=0;i<g_ec_pro_sta_instance.TXPDO[j].Obj_Sum;i++)
    {
      ObjSize=g_ec_pro_sta_instance.TXPDO[j].Obj_Size[i];
      ObjData=g_ec_pro_sta_instance.TXPDO[j].map_local_obj[i];
      shm_adr_tmp=g_ec_pro_sta_instance.TXPDO[j].map_shm_addr[i];
      
      if(shm_adr_tmp==0)
      {
        if(ObjData==NULL)
          continue;

        switch(ObjSize)
        {
        case 1:
          {
            *pTmpData=*((UINT8*)ObjData);
            pTmpData++;
            break;
          }
        case 2:
          {
            *((UINT16*)pTmpData)=*((UINT16*)ObjData);
            pTmpData+=2;
            break;
          }
        case 4:
          {
            *((UINT32*)pTmpData)=*((UINT32*)ObjData);
            pTmpData+=4;
            break;
          }
        case 8:
          {
            *((uint64_t*)pTmpData)=*((uint64_t*)ObjData);
            pTmpData+=8;
            break;
          }
        default:
            break;
        }
      }
      else
      {
        switch(ObjSize)
        {
        case 1:
          {
            *pTmpData=*((UINT8*)shm_adr_tmp);
            pTmpData++;
            break;
          }
        case 2:
          {
            *((UINT16*)pTmpData)=*((UINT16*)shm_adr_tmp);
            pTmpData+=2;
            break;
          }
        case 4:
          {
            *((UINT32*)pTmpData)=*((UINT32*)shm_adr_tmp);
            pTmpData+=4;
            break;
          }
        case 8:
          {
            *((uint64_t*)pTmpData)=*((uint64_t*)shm_adr_tmp);
            pTmpData+=8;
            break;
          }
        default:
            break;
        }
      }
    }
  }
}

void CiA402_GetTXPDODynObj(ST_PDO_FASTMAPPING *pDyn,UINT8 *pTmpData)
{
  UINT8 ObjSize=0;
  volatile void *ObjData=NULL;
  UINT32 shm_adr_tmp;
  for(UINT8 i=0;i<pDyn->Obj_Sum;i++)
  {
    ObjSize=pDyn->Obj_Size[i];
    ObjData=pDyn->map_local_obj[i];
    shm_adr_tmp=g_ec_pro_sta_instance.TXPDO[i].map_shm_addr[i];
    
      if(shm_adr_tmp==0)
      {
        if(ObjData==NULL)
          continue;

        switch(ObjSize)
        {
        case 1:
          {
            *pTmpData=*((UINT8*)ObjData);
            pTmpData++;
            break;
          }
        case 2:
          {
            *((UINT16*)pTmpData)=*((UINT16*)ObjData);
            pTmpData+=2;
            break;
          }
        case 4:
          {
            *((UINT32*)pTmpData)=*((UINT32*)ObjData);
            pTmpData+=4;
            break;
          }
        case 8:
          {
            *((uint64_t*)pTmpData)=*((uint64_t*)ObjData);
            pTmpData+=8;
            break;
          }
        default:
            break;
        }
      }
      else
      {
         switch(ObjSize)
        {
        case 1:
          {
            *pTmpData=*((UINT8*)shm_adr_tmp);
            pTmpData++;
            break;
          }
        case 2:
          {
            *((UINT16*)pTmpData)=*((UINT16*)shm_adr_tmp);
            pTmpData+=2;
            break;
          }
        case 4:
          {
            *((UINT32*)pTmpData)=*((UINT32*)shm_adr_tmp);
            pTmpData+=4;
            break;
          }
        case 8:
          {
            *((uint64_t*)pTmpData)=*((uint64_t*)shm_adr_tmp);
            pTmpData+=8;
            break;
          }
        default:
            break;
      }
    }
  }
}
/////////////////////////////////////////////////////////////////////////////////////////
/**
\param      pData  pointer to output process data

\brief    This function will copies the outputs from the ESC memory to the local memory
            to the hardware
*////////////////////////////////////////////////////////////////////////////////////////
//void APPL_OutputMapping(UINT16* pData)
//{
//    MEMCPY(&OutputCounter,pData,SIZEOF(OutputCounter));
//}
void APPL_OutputMapping(UINT16* pData)
{
  UINT16 j = 0,i=0;
  volatile UINT8 *pTmpData = (UINT8 *)pData;
  UINT8 ObjSize=0;
  volatile void *ObjData=NULL;
  UINT32 shm_adr_tmp;
  for (j = 0; j < sRxPDOassign.u16SubIndex0; j++)
  {
    for(i=0;i<g_ec_pro_sta_instance.RXPDO[j].Obj_Sum;i++)
    {
      ObjSize=g_ec_pro_sta_instance.RXPDO[j].Obj_Size[i];
      ObjData=g_ec_pro_sta_instance.RXPDO[j].map_local_obj[i];
      shm_adr_tmp=g_ec_pro_sta_instance.TXPDO[j].map_shm_addr[i];
      if(shm_adr_tmp==0)
      {
        if(ObjData==NULL)
          continue;

        switch(ObjSize)
        {
          case 1:
          {
            *((UINT8*)ObjData)=*pTmpData;
            pTmpData++;
            break;
          }
          case 2:
          {
            *((UINT16*)ObjData)=*((UINT16 *)pTmpData);
            pTmpData+=2;
            break;
          }
          case 4:
          {
            *((UINT32*)ObjData)=*((UINT32 *)pTmpData);
            pTmpData+=4;
            break;
          }
          case 8:
          {
            *((uint64_t*)ObjData)=*((uint64_t *)pTmpData);
            pTmpData+=8;
            break;
          }
        default:
          break;
        }
      }
      else
      {
        switch(ObjSize)
        {
          case 1:
          {
            *((UINT8*)shm_adr_tmp)=*pTmpData;
            pTmpData++;
            break;
          }
          case 2:
          {
            *((UINT16*)shm_adr_tmp)=*((UINT16 *)pTmpData);
            pTmpData+=2;
            break;
          }
          case 4:
          {
            *((UINT32*)shm_adr_tmp)=*((UINT32 *)pTmpData);
            pTmpData+=4;
            break;
          }
          case 8:
          {
            *((uint64_t*)shm_adr_tmp)=*((uint64_t *)pTmpData);
            pTmpData+=8;
            break;
          }
        default:
          break;
        }
      }
    }
  }
}

void CiA402_GetRXPDODynObj(ST_PDO_FASTMAPPING *pDyn,UINT8 *pTmpData)
{
  UINT8 ObjSize=0;
  volatile void *ObjData=NULL;
  UINT32 shm_adr_tmp;
  
  for(UINT8 i=0;i<pDyn->Obj_Sum;i++)
  {
    ObjSize=pDyn->Obj_Size[i];
    ObjData=pDyn->map_local_obj[i];
    shm_adr_tmp=g_ec_pro_sta_instance.TXPDO[i].map_shm_addr[i];
    if(shm_adr_tmp==0)
    {
        if(ObjData==NULL)
          continue;

        switch(ObjSize)
        {
          case 1:
          {
            *((UINT8*)ObjData)=*pTmpData;
            pTmpData++;
            break;
          }
          case 2:
          {
            *((UINT16*)ObjData)=*((UINT16 *)pTmpData);
            pTmpData+=2;
            break;
          }
          case 4:
          {
            *((UINT32*)ObjData)=*((UINT32 *)pTmpData);
            pTmpData+=4;
            break;
          }
          case 8:
          {
            *((uint64_t*)ObjData)=*((uint64_t *)pTmpData);
            pTmpData+=8;
            break;
          }
        default:
          break;
        }
      }
      else
      {
        switch(ObjSize)
        {
          case 1:
          {
            *((UINT8*)shm_adr_tmp)=*pTmpData;
            pTmpData++;
            break;
          }
          case 2:
          {
            *((UINT16*)shm_adr_tmp)=*((UINT16 *)pTmpData);
            pTmpData+=2;
            break;
          }
          case 4:
          {
            *((UINT32*)shm_adr_tmp)=*((UINT32 *)pTmpData);
            pTmpData+=4;
            break;
          }
          case 8:
          {
            *((uint64_t*)shm_adr_tmp)=*((uint64_t *)pTmpData);
            pTmpData+=8;
            break;
          }
        default:
          break;
        }
     }
   }
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
\brief    This function will called from the synchronisation ISR 
            or from the mainloop if no synchronisation is supported
*////////////////////////////////////////////////////////////////////////////////////////
void APPL_Application(void)
{
#if 1	// BOARD_RZT2_RSK
    /*Hardware independent sample application*/
	//InputCounter = bsp_get_dipsw() & 0x000f;		// SW3.4-1
	//bsp_set_led((UINT16)OutputCounter);
#else
    if(OutputCounter > 0)
    {
        InputCounter = OutputCounter+1;
    }
    else
    {
        InputCounter++;
    }
#endif
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return    The Explicit Device ID of the EtherCAT slave

 \brief     Calculate the Explicit Device ID
*////////////////////////////////////////////////////////////////////////////////////////
UINT16 APPL_GetDeviceID()
{
#if 1	// BOARD_RZT2_RSK
	//return ((bsp_get_dipsw() >> 4) & 0x000f);			// SW3.8-5
#else
    return 0x5;
#endif
}

/** @} */


