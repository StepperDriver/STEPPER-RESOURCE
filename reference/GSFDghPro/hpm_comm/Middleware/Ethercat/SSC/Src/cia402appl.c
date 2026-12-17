/*
* This source file is part of the EtherCAT Slave Stack Code licensed by Beckhoff Automation GmbH & Co KG, 33415 Verl, Germany.
* The corresponding license agreement applies. This hint shall not be removed.
* https://www.beckhoff.com/media/downloads/slave-stack-code/ethercat_ssc_license.pdf
*/


/**
\file cia402appl.c

\author EthercatSSC@beckhoff.com
\brief Implementation
This file contains all ciA402 specific functions

\version 5.13

<br>Changes to version V5.12:<br>
V5.13 CIA402 2: write profile info to 0xF010.x bit15-0 (was bit16-31 before)<br>
V5.13 CIA402 3: change define "CIA402_DEVICE" to "CiA402_SAMPLE_APPLICATION"<br>
<br>Changes to version V5.11:<br>
V5.12 COE3: update entry access right handling<br>
<br>Changes to version V5.10:<br>
V5.11 ECAT11: create application interface function pointer, add eeprom emulation interface functions<br>
<br>Changes to version V5.01:<br>
V5.10 CIA402 1: Update complete access handling for 0xF030<br>
V5.10 ECAT6: Add "USE_DEFAULT_MAIN" to enable or disable the main function<br>
<br>Changes to version V5.0:<br>
V5.01 ESC2: Add missed value swapping<br>
<br>Changes to version V4.40:<br>
V5.0 CIA402 1: Syntax bugfix in dummy motion controller<br>
V5.0 CIA402 2: Handle 0xF030/0xF050 in correlation do PDO assign/mapping objects<br>
V5.0 CIA402 3: Trigger dummy motion controller if valid mode of operation is set.<br>
V5.0 CIA402 4: Change Axes structure handling and resources allocation.<br>
V5.0 ECAT2: Create generic application interface functions. Documentation in Application Note ET9300.<br>
<br>Changes to version V4.30:<br>
V4.40 CoE 6: add AL Status code to Init functions<br>
V4.40 CIA402 2: set motion control trigger depending on "Synchronisation", "mode of operation" and "cycle time"<br>
V4.40 CIA402 1: change behaviour and name of bit12 of the status word (0x6041) (WG CIA402 24.02.2010)<br>
V4.30 : create file (state machine; handling state transition options; input feedback)
*/

/*-----------------------------------------------------------------------------------------
------
------    Includes
------
-----------------------------------------------------------------------------------------*/
#include "ecat_def.h"

/*ECATCHANGE_START(V5.13) CIA402 3*/
/*ECATCHANGE_END(V5.13) CIA402 3*/

#include "cia402Interface.h"


#include "coeappl.h"

#define _CiA402_
#include "cia402appl.h"
#undef _CiA402_

#if defined(CONFIG_CIA402_USING_ACTUAL_MOTOR) && CONFIG_CIA402_USING_ACTUAL_MOTOR
#include "bldc_foc.h"
extern mcl_user_value_t motor_speed;
extern mcl_user_value_t motor_position;
#endif



#include"inter_master.h"
#include"hal_interface.h"


#include "ph_res.h"

#include "cia402_port.h"
#include "ecat_cmd_est.h"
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
TCiA402Axis       LocalAxes[MAX_AXES];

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


/* BEGIN additive content from cia402appl_old.c */
    uint64_t u64Val;
    //SHM.RX_SDO.ObjAdr=(UINT32)ObjDicList;
//    for(UINT8 i=0;i<MAX_AXES;i++)
//      SHM.ECAT_RXSDO.ObjAdr[i]=&LocalAxes[i].Objects;
    
    uint16_t u16ValA,u16ValB,u16ValC;
/* END additive content from cia402appl_old.c */
    for(AxisCnt = 0; AxisCnt < MAX_AXES ; AxisCnt++)
    {
        /*Reset Axis buffer*/

/* BEGIN additive content from cia402appl_old.c */
      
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
/* END additive content from cia402appl_old.c */
        HMEMSET(&LocalAxes[AxisCnt],0,SIZEOF(TCiA402Axis));

        LocalAxes[AxisCnt].bAxisIsActive = FALSE;
        LocalAxes[AxisCnt].bBrakeApplied = TRUE;
        LocalAxes[AxisCnt].bLowLevelPowerApplied = TRUE;
        LocalAxes[AxisCnt].bHighLevelPowerApplied = FALSE;
        LocalAxes[AxisCnt].bAxisFunctionEnabled = FALSE;
        LocalAxes[AxisCnt].bConfigurationAllowed = TRUE;

        LocalAxes[AxisCnt].i16State = STATE_NOT_READY_TO_SWITCH_ON;
        LocalAxes[AxisCnt].u16PendingOptionCode = 0x00;

        LocalAxes[AxisCnt].fCurPosition = 0;

/* BEGIN additive content from cia402appl_old.c */
//        LocalAxes[AxisCnt].bBrakeApplied = TRUE;
//        LocalAxes[AxisCnt].bLowLevelPowerApplied = TRUE;
//        LocalAxes[AxisCnt].bHighLevelPowerApplied = FALSE;
//        LocalAxes[AxisCnt].bAxisFunctionEnabled = FALSE;
        //LocalAxes[AxisCnt].bConfigurationAllowed = TRUE;
        LocalAxes[AxisCnt].u16AxisNum = AxisCnt+1;
        //LocalAxes[AxisCnt].i16State = STATE_NOT_READY_TO_SWITCH_ON;
        //LocalAxes[AxisCnt].u16PendingOptionCode = 0x00;
        //LocalAxes[AxisCnt].fCurPosition = 0;
/* END additive content from cia402appl_old.c */
        LocalAxes[AxisCnt].u32CycleTime = 0;
        LocalAxes[AxisCnt].cspPosSyncState = 0u;


        /***********************************
            init objects
        *************************************/

        /*set default values*/
        /* Default values include 0x20B1/0x20B2 and 0xE001/0xE002. */
        HMEMCPY(&LocalAxes[AxisCnt].Objects,&DefCiA402ObjectValues,SIZEOF(DefCiA402ObjectValues));



        /***set Object offset to PDO entries***/

        /*csv/csp RxPDO*/
        for (j = 0; j < LocalAxes[AxisCnt].Objects.sRxPDOMap0.u16SubIndex0; j++)
        {
            LocalAxes[AxisCnt].Objects.sRxPDOMap0.aEntries[j] += AxisCnt* (ObjectOffset << 16);
        }



        /*csp RxPDO*/
        for (j = 0; j < LocalAxes[AxisCnt].Objects.sRxPDOMap1.u16SubIndex0; j++)
        {
            LocalAxes[AxisCnt].Objects.sRxPDOMap1.aEntries[j] += AxisCnt* (ObjectOffset << 16);
        }


        /*csv RxPDO*/
        for (j = 0; j < LocalAxes[AxisCnt].Objects.sRxPDOMap2.u16SubIndex0; j++)
        {
            LocalAxes[AxisCnt].Objects.sRxPDOMap2.aEntries[j] += AxisCnt* (ObjectOffset << 16);
        }




/* BEGIN additive content from cia402appl_old.c */
        /* RxPDO map 3 */
/* END additive content from cia402appl_old.c */
        for(j =0; j < LocalAxes[AxisCnt].Objects.sRxPDOMap3.u16SubIndex0;j++)
            LocalAxes[AxisCnt].Objects.sRxPDOMap3.aEntries[j] += AxisCnt* (ObjectOffset<<16);
        
        /* RxPDO map 4 */
        for(j =0; j < LocalAxes[AxisCnt].Objects.sRxPDOMap4.u16SubIndex0;j++)
            LocalAxes[AxisCnt].Objects.sRxPDOMap4.aEntries[j] += AxisCnt* (ObjectOffset<<16);



        /*csv/csp TxPDO*/
        for (j = 0; j < LocalAxes[AxisCnt].Objects.sTxPDOMap0.u16SubIndex0; j++)
        {
            LocalAxes[AxisCnt].Objects.sTxPDOMap0.aEntries[j] += AxisCnt* (ObjectOffset << 16);
        }



        /*csp TxPDO*/
        for (j = 0; j < LocalAxes[AxisCnt].Objects.sTxPDOMap1.u16SubIndex0; j++)
        {
            LocalAxes[AxisCnt].Objects.sTxPDOMap1.aEntries[j] += AxisCnt* (ObjectOffset << 16);
        }



        /*csv TxPDO*/
        for (j = 0; j < LocalAxes[AxisCnt].Objects.sTxPDOMap2.u16SubIndex0; j++)
        {
            LocalAxes[AxisCnt].Objects.sTxPDOMap2.aEntries[j] += AxisCnt* (ObjectOffset << 16);
        }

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

/* BEGIN additive content from cia402appl_old.c */
          
        if(fieldbus_get_save_flash_flag())
        {
          LocalAxes[AxisCnt].Objects.sStoreParameters.u32VSaveAllParameters=OBJ1010_CMD_SAVE_PARAMETERS_TO_ROM;
        }
/* END additive content from cia402appl_old.c */
        TOBJECT OBJMEM *pDiCEntry = LocalAxes[AxisCnt].ObjDic;

        /*adapt Object index and assign Var pointer*/
        while(pDiCEntry->Index != 0xFFFF)
        {
            BOOL bObjectFound = TRUE;

/* BEGIN additive content from cia402appl_old.c */
            //BOOL bObjectFound = TRUE;
/* END additive content from cia402appl_old.c */

            switch(pDiCEntry->Index)
            {

/* BEGIN additive content from cia402appl_old.c */
//            case 0x5FFF:
//                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.sCommObjectassign;
//                for(int i=1;i<COMM_OBJECT_SUM;i++)
//                {
//                  asEntryDesc0x5FFF[i].DataType=DEFTYPE_UNSIGNED16;
//                  asEntryDesc0x5FFF[i].BitLength= 0x10;
//                  asEntryDesc0x5FFF[i].ObjAccess=ACCESS_READWRITE;
//                }
//                break;
/* END additive content from cia402appl_old.c */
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

/* BEGIN additive content from cia402appl_old.c */
            case 0x1010:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.sStoreParameters;
                break;
            case 0x2000:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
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
            case 0x2006:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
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
            case 0x2016:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x2017:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTcPositiveCurrentLimit;
                 break;
            case 0x2018:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTcNegativeCurrentLimit;
                 break;
            case 0x2019:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTriggerPos;
                 break;
            case 0x201A:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x201B:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.ObjInnPressFed;
                 break;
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
                 pDiCEntry->pVarPtr = NULL;//(void volatile *)&R_ESC->RX_ERR_COUNT[1];
                 break;
            case 0x202E:
                 pDiCEntry->pVarPtr = NULL;//(void volatile *)&R_ESC->LOST_LINK_COUNT[0];
                 break;
            case 0x202F:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objCloseLoopPressCmd;
                 break;
            case 0x2032:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x2033:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x2034:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x2035:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x2036:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x2037:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x2038:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x203B:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x203C:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x203D:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x203A:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x203F:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x2040:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x2042:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x2043:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x20A9:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPhaseState;
                 break;
            case 0x20AA:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.ObjExCtlhome;
                 break;
            case 0x20AB:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.ObjExStshome;
                 break;
            case 0x20AC:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objDipSwitch;
                 break;
            case 0x20AD:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPosCmpCtl;
                 break;
            case 0x20AE:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPosCmpSts;
                 break;
            case 0x20B1:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPosCmp1Count;
                 break;
            case 0x20B2:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPosCmp2Count;
                 break;
            case 0x20C7:
                 pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objMotorTemperature;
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
/* END additive content from cia402appl_old.c */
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
            
/* BEGIN additive content from cia402appl_old.c */
            case 0x605D:
                //pDiCEntry->pVarPtr = &pGS_SHMDATA->EcatSdoData.SdoData[AxisCnt].RxSdoData.objHaltOptionCode;
                break;
/* END additive content from cia402appl_old.c */
            case 0x605E:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objFaultReactionCode;
                break;
            case 0x6060:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objModesOfOperation;
                break;
            case 0x6061:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objModesOfOperationDisplay;
                break;

/* BEGIN additive content from cia402appl_old.c */
            case 0x6062:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPositionDemandValue;
                break;
            case 0x6063:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPositionActualInternalValue;
                break;
/* END additive content from cia402appl_old.c */
            case 0x6064:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPositionActualValue;
                break;
/* BEGIN additive content from cia402appl_old.c */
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

/* BEGIN additive content from cia402appl_old.c */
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
/* END additive content from cia402appl_old.c */
            case 0x6071:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTargetTorque;
/* BEGIN additive content from cia402appl_old.c */
                break;
            case 0x6072:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objMaxTorque;
                break;
            case 0x6073:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.ObjMaxCurrentLimit;
                break;
            case 0x6075:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.ObjMotorRatedCurrent;
/* END additive content from cia402appl_old.c */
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
/* BEGIN additive content from cia402appl_old.c */
            case 0x607F:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objMaxProfileVelocity;
/* END additive content from cia402appl_old.c */
                break;
/* BEGIN additive content from cia402appl_old.c */
            case 0x6080:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objMaxMotorSpeed;
/* END additive content from cia402appl_old.c */
                break;
/* BEGIN additive content from cia402appl_old.c */
            case 0x6081:
                pDiCEntry->pVarPtr = &rsv_remote_var[0];
                break;
            case 0x6083:
                pDiCEntry->pVarPtr = &rsv_remote_var[0];
                break;
            case 0x6084:
                pDiCEntry->pVarPtr = &rsv_remote_var[0];
                break;
/* END additive content from cia402appl_old.c */
            case 0x6085:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objQuickStopDeclaration;
                break;
/* BEGIN additive content from cia402appl_old.c */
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
/* END additive content from cia402appl_old.c */
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objHomingMethod;
                break;
            case 0x6099:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objHomingSpeeds;
                break;
            case 0x609A:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objHomingAcceleration;
                break;

/* BEGIN additive content from cia402appl_old.c */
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
            case 0x60F4:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.ObjPosErr;
                break;
            case 0x60FD:
                pDiCEntry->pVarPtr = &rsv_remote_var[0];
                break;
            case 0x60FE:
                pDiCEntry->pVarPtr = &rsv_remote_var[0];
                break;

/* BEGIN additive content from cia402appl_old.c */
            case 0x60E0:
                pDiCEntry->pVarPtr = &rsv_remote_var[0];
                break;
            case 0x60E1:
                pDiCEntry->pVarPtr = &rsv_remote_var[0];
                break;
//            case 0x60F4:
//                pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_TxPdo.ObjPosErr;
//                break;
//            case 0x60FD:
//                pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_TxPdo.ObjDigitalInputs;
//                break;
//            case 0x60FE:
//                pDiCEntry->pVarPtr = &User_ObjMem.Obj_MemMap[AxisCnt].Ecat_RxPdo.ObjDigitalOutputs;
//                break;
/* END additive content from cia402appl_old.c */
            case 0x60FF:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objTargetVelocity;

/* BEGIN additive content from cia402appl_old.c */
                break;
            case 0x6402:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objMotorType;
/* END additive content from cia402appl_old.c */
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
            case 0xE001:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPosCmp1Points;
                break;
            case 0xE002:
                pDiCEntry->pVarPtr = &LocalAxes[AxisCnt].Objects.objPosCmp2Points;
                break;
/* END additive content from cia402appl_old.c */
            default :
                bObjectFound = FALSE;

/* BEGIN additive content from cia402appl_old.c */
                //bObjectFound = FALSE;
/* END additive content from cia402appl_old.c */
            break;
            }//switch(pDiCEntry->Index)

            /*increment object index*/
            if (pDiCEntry->Index >= 0x1400 && pDiCEntry->Index <= 0x1BFF)    //PDO region
            {

/* BEGIN additive content from cia402appl_old.c */
            if(pDiCEntry->Index >= 0x1400 && pDiCEntry->Index <= 0x1BFF)    //PDO region
/* END additive content from cia402appl_old.c */
                pDiCEntry->Index += AxisCnt* PDOOffset;
            }
            else
            {
                pDiCEntry->Index += AxisCnt* (UINT16)ObjectOffset;
            }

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
 \brief    CiA402-Statemachine
        This function handles the state machine for devices using the CiA402 profile.
        called cyclic from MainLoop()
        All described transition numbers are referring to the document
        "ETG Implementation Guideline for the CiA402 Axis Profile" located on the EtherCAT.org download section

*////////////////////////////////////////////////////////////////////////////////////////
void CiA402_StateMachine(void)
{
    TCiA402Axis *pCiA402Axis;
    UINT16 StatusWord = 0;
    UINT16 ControlWord6040 = 0;
    UINT16 counter = 0;

    for(counter = 0; counter < MAX_AXES;counter++)
    {
        if(!LocalAxes[counter].bAxisIsActive)
        {
            continue;
        }

        pCiA402Axis = &LocalAxes[counter];
        StatusWord = pCiA402Axis->Objects.objStatusWord.ALL;
        ControlWord6040 = pCiA402Axis->Objects.objControlWord.ALL;

        /*clear statusword state and controlword processed complete bits*/
        StatusWord &= ~(STATUSWORD_STATE_MASK | STATUSWORD_REMOTE);

        /*skip state state transition if the previous transition is pending*/
        if(pCiA402Axis->u16PendingOptionCode!= 0x0)
        {
            return;
        }
        /*skip transition 1 and 2*/
        if (pCiA402Axis->i16State < STATE_READY_TO_SWITCH_ON && nAlStatus == STATE_OP)
        {
            pCiA402Axis->i16State = STATE_READY_TO_SWITCH_ON;
        }

        switch(pCiA402Axis->i16State)
        {
        case STATE_NOT_READY_TO_SWITCH_ON:
            StatusWord |= (STATUSWORD_STATE_NOTREADYTOSWITCHON);
            if(nAlStatus == STATE_OP)
            {
                // Automatic transition -> Communication shall be activated
                pCiA402Axis->i16State = STATE_SWITCH_ON_DISABLED; // Transition 1
            }
            else
            {
                /*
                CiA402 statemachine shall stay in "STATE_NOT_READY_TO_SWITCH_ON" if EtherCAT state is not OP.
                */
                pCiA402Axis->i16State = STATE_NOT_READY_TO_SWITCH_ON; // stay in current state
            }

            break;
        case STATE_SWITCH_ON_DISABLED:
            StatusWord |= (STATUSWORD_STATE_SWITCHEDONDISABLED);
            if ((ControlWord6040 & CONTROLWORD_COMMAND_SHUTDOWN_MASK) == CONTROLWORD_COMMAND_SHUTDOWN)
            {
                pCiA402Axis->i16State = STATE_READY_TO_SWITCH_ON; // Transition 2
            }
            break;
        case STATE_READY_TO_SWITCH_ON:
            StatusWord |= (STATUSWORD_STATE_READYTOSWITCHON);
            if (((ControlWord6040 & CONTROLWORD_COMMAND_QUICKSTOP_MASK) == CONTROLWORD_COMMAND_QUICKSTOP)
                || ((ControlWord6040 & CONTROLWORD_COMMAND_DISABLEVOLTAGE_MASK) == CONTROLWORD_COMMAND_DISABLEVOLTAGE))
            {
                pCiA402Axis->i16State = STATE_SWITCH_ON_DISABLED; // Transition 7
            } 
            else if (((ControlWord6040 & CONTROLWORD_COMMAND_SWITCHON_MASK) == CONTROLWORD_COMMAND_SWITCHON) ||
                    ((ControlWord6040 & CONTROLWORD_COMMAND_SWITCHON_ENABLEOPERATION_MASK) == CONTROLWORD_COMMAND_SWITCHON_ENABLEOPERATION))
                {
                    #if defined(CONFIG_CIA402_USING_ACTUAL_MOTOR) && CONFIG_CIA402_USING_ACTUAL_MOTOR
                    motor_enable();
                    #endif
                    pCiA402Axis->i16State = STATE_SWITCHED_ON;           // Transition 3
                }
                break;
        case STATE_SWITCHED_ON:
            StatusWord |= (STATUSWORD_STATE_SWITCHEDON);

            if ((ControlWord6040 & CONTROLWORD_COMMAND_SHUTDOWN_MASK) == CONTROLWORD_COMMAND_SHUTDOWN)
            {
                #if defined(CONFIG_CIA402_USING_ACTUAL_MOTOR) && CONFIG_CIA402_USING_ACTUAL_MOTOR
                motor_disable();
                #endif
                pCiA402Axis->i16State = STATE_READY_TO_SWITCH_ON; // Transition 6

            } 
            else if (((ControlWord6040 & CONTROLWORD_COMMAND_QUICKSTOP_MASK) == CONTROLWORD_COMMAND_QUICKSTOP
                    || (ControlWord6040 & CONTROLWORD_COMMAND_DISABLEVOLTAGE_MASK) == CONTROLWORD_COMMAND_DISABLEVOLTAGE))
                {
                    #if defined(CONFIG_CIA402_USING_ACTUAL_MOTOR) && CONFIG_CIA402_USING_ACTUAL_MOTOR
                    motor_disable();
                    #endif
                    pCiA402Axis->i16State = STATE_SWITCH_ON_DISABLED; // Transition 10

                } 
            else if ((ControlWord6040 & CONTROLWORD_COMMAND_ENABLEOPERATION_MASK) == CONTROLWORD_COMMAND_ENABLEOPERATION)
                    {
                        #if defined(CONFIG_CIA402_USING_ACTUAL_MOTOR) && CONFIG_CIA402_USING_ACTUAL_MOTOR
                        motor_enable();
                        #endif
                        pCiA402Axis->i16State = STATE_OPERATION_ENABLED;  // Transition 4
                        //The Axis function shall be enabled and all internal set-points cleared.
                    }
                    break;
        case STATE_OPERATION_ENABLED:
            StatusWord |= (STATUSWORD_STATE_OPERATIONENABLED);

            if ((ControlWord6040 & CONTROLWORD_COMMAND_DISABLEOPERATION_MASK) == CONTROLWORD_COMMAND_DISABLEOPERATION)
            {
                if(pCiA402Axis->Objects.objDisableOperationOptionCode!= DISABLE_DRIVE)
                {
                    /*disable operation pending*/
                    pCiA402Axis->u16PendingOptionCode = 0x605C; //STATE_TRANSITION (STATE_OPERATION_ENABLED,STATE_SWITCHED_ON);
                    return;
                }
                pCiA402Axis->i16State = STATE_SWITCHED_ON;           // Transition 5
            } else
                if ((ControlWord6040 & CONTROLWORD_COMMAND_QUICKSTOP_MASK) == CONTROLWORD_COMMAND_QUICKSTOP)
                {
                    pCiA402Axis->i16State = STATE_QUICK_STOP_ACTIVE;  // Transition 11
                } else
                    if ((ControlWord6040 & CONTROLWORD_COMMAND_SHUTDOWN_MASK) == CONTROLWORD_COMMAND_SHUTDOWN)
                    {
                        if(pCiA402Axis->Objects.objShutdownOptionCode != DISABLE_DRIVE)
                        {
                            /*shutdown operation required*/
                            pCiA402Axis->u16PendingOptionCode = 0x605B; //STATE_TRANSITION (STATE_OPERATION_ENABLED,STATE_READY_TO_SWITCH_ON);
                            return;
                        }
                        #if defined(CONFIG_CIA402_USING_ACTUAL_MOTOR) && CONFIG_CIA402_USING_ACTUAL_MOTOR
                        motor_disable();
                        #endif
                        pCiA402Axis->i16State = STATE_READY_TO_SWITCH_ON; // Transition 8

                    } else
                        if ((ControlWord6040 & CONTROLWORD_COMMAND_DISABLEVOLTAGE_MASK) == CONTROLWORD_COMMAND_DISABLEVOLTAGE)
                        {
                            #if defined(CONFIG_CIA402_USING_ACTUAL_MOTOR) && CONFIG_CIA402_USING_ACTUAL_MOTOR
                            motor_disable();
                            #endif
                            pCiA402Axis->i16State = STATE_SWITCH_ON_DISABLED; // Transition 9
                        }
                        break;
        case STATE_QUICK_STOP_ACTIVE:
            StatusWord |= STATUSWORD_STATE_QUICKSTOPACTIVE;

            if((pCiA402Axis->Objects.objQuickStopOptionCode != DISABLE_DRIVE) &&
                ((pCiA402Axis->Objects.objStatusWord.ALL & STATUSWORD_STATE_MASK)!= STATUSWORD_STATE_QUICKSTOPACTIVE))
            {
                /*Only execute quick stop action in state transition 11*/
                pCiA402Axis->u16PendingOptionCode = 0x605A;//STATE_TRANSITION (STATE_OPERATION_ENABLED,STATE_QUICK_STOP_ACTIVE);
                return;
            }

            if ((ControlWord6040 & CONTROLWORD_COMMAND_DISABLEVOLTAGE_MASK) == CONTROLWORD_COMMAND_DISABLEVOLTAGE)
            {
                #if defined(CONFIG_CIA402_USING_ACTUAL_MOTOR) && CONFIG_CIA402_USING_ACTUAL_MOTOR
                motor_disable();
                #endif
                pCiA402Axis->i16State = STATE_SWITCH_ON_DISABLED; // Transition 12
            }

            /*NOTE: it is not recommend to support transition 16 */
            break;
        case STATE_FAULT_REACTION_ACTIVE:
            StatusWord |= (STATUSWORD_STATE_FAULTREACTIONACTIVE);
            if(pCiA402Axis->Objects.objFaultReactionCode!= DISABLE_DRIVE)
            {
                /*fault reaction pending*/
                pCiA402Axis->u16PendingOptionCode = 0x605E;
                return;
            }

            // Automatic transition
            pCiA402Axis->i16State = STATE_FAULT;// Transition 14
            break;
        case STATE_FAULT:
            StatusWord |= (STATUSWORD_STATE_FAULT);

            if ((ControlWord6040 & CONTROLWORD_COMMAND_FAULTRESET_MASK) == CONTROLWORD_COMMAND_FAULTRESET)
            {
                #if defined(CONFIG_CIA402_USING_ACTUAL_MOTOR) && CONFIG_CIA402_USING_ACTUAL_MOTOR
                motor_disable();
                #endif
                pCiA402Axis->i16State = STATE_SWITCH_ON_DISABLED;// Transition 15
            }
            break;

        default:    //the sate variable is set to in invalid value => rest Axis
            StatusWord = (STATUSWORD_STATE_NOTREADYTOSWITCHON);
            pCiA402Axis->i16State = STATE_NOT_READY_TO_SWITCH_ON;
            break;

        }// switch(current state)



        /*Update operational functions (the low level power supply is always TRUE*/
        switch(pCiA402Axis->i16State)
        {
        case STATE_NOT_READY_TO_SWITCH_ON:
        case STATE_SWITCH_ON_DISABLED:
        case STATE_READY_TO_SWITCH_ON:
            pCiA402Axis->bBrakeApplied = TRUE;
            pCiA402Axis->bHighLevelPowerApplied =  FALSE;
            pCiA402Axis->bAxisFunctionEnabled = FALSE;
            pCiA402Axis->bConfigurationAllowed = TRUE;
            break;
        case STATE_SWITCHED_ON:
            pCiA402Axis->bBrakeApplied = TRUE;
            pCiA402Axis->bHighLevelPowerApplied =  TRUE;
            pCiA402Axis->bAxisFunctionEnabled = FALSE;
            pCiA402Axis->bConfigurationAllowed = TRUE;
            break;
        case STATE_OPERATION_ENABLED:
        case STATE_QUICK_STOP_ACTIVE:
        case STATE_FAULT_REACTION_ACTIVE:
            pCiA402Axis->bBrakeApplied = FALSE;
            pCiA402Axis->bHighLevelPowerApplied =  TRUE;
            pCiA402Axis->bAxisFunctionEnabled = TRUE;
            pCiA402Axis->bConfigurationAllowed = FALSE;
            break;
        case STATE_FAULT:
            pCiA402Axis->bBrakeApplied = TRUE;
            pCiA402Axis->bHighLevelPowerApplied =  FALSE;
            pCiA402Axis->bAxisFunctionEnabled = FALSE;
            pCiA402Axis->bConfigurationAllowed = TRUE;
            break;
        default:
            pCiA402Axis->bBrakeApplied = TRUE;
            pCiA402Axis->bHighLevelPowerApplied =  FALSE;
            pCiA402Axis->bAxisFunctionEnabled = FALSE;
            pCiA402Axis->bConfigurationAllowed = TRUE;
            break;
        }

        if (pCiA402Axis->bHighLevelPowerApplied == TRUE)
        {
            StatusWord |= STATUSWORD_VOLTAGE_ENABLED;
        }
        else
        {
            StatusWord &= ~STATUSWORD_VOLTAGE_ENABLED;
        }

        /*state transition finished set controlword complete bit and update status object 0x6041*/
        pCiA402Axis->Objects.objStatusWord.ALL = (StatusWord | STATUSWORD_REMOTE);
    }
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param ErrorCode

 \brief    CiA402_LocalError
 \brief this function is called if an error was detected
*////////////////////////////////////////////////////////////////////////////////////////
void CiA402_LocalError(UINT16 ErrorCode)
{
    UINT16 counter = 0;
    for(counter = 0; counter < MAX_AXES; counter++)
    {
        if(LocalAxes[counter].bAxisIsActive)
        {
            LocalAxes[counter].i16State = STATE_FAULT_REACTION_ACTIVE;
            LocalAxes[counter].Objects.objErrorCode = ErrorCode;
        }
    }

    if(ErrorCode!=0)
    {
      hal_core_notice_fault(gdev_group.p_core);
    }
    else {
      hal_core_clear_fault(gdev_group.p_core);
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
void CiA402_Application(TCiA402Axis *pCiA402Axis)
{
    /*clear "Drive follows the command value" flag if the target values from the master overwritten by the local application*/
    if(pCiA402Axis->u16PendingOptionCode != 0 &&
        (pCiA402Axis->Objects.objModesOfOperationDisplay == CYCLIC_SYNC_POSITION_MODE ||
        pCiA402Axis->Objects.objModesOfOperationDisplay == CYCLIC_SYNC_VELOCITY_MODE))
    {
        pCiA402Axis->Objects.objStatusWord.ALL &= ~ STATUSWORD_DRIVE_FOLLOWS_COMMAND;
    }
    else
    {
        pCiA402Axis->Objects.objStatusWord.ALL |= STATUSWORD_DRIVE_FOLLOWS_COMMAND;
    }


    switch(pCiA402Axis->u16PendingOptionCode)
    {
    case 0x605A:
        /*state transition 11 is pending analyse shutdown option code (0x605A)*/
        {
            UINT16 ramp = pCiA402Axis->Objects.objQuickStopOptionCode;


            /*masked and execute specified quick stop ramp characteristic */
            if(pCiA402Axis->Objects.objQuickStopOptionCode > 4 && pCiA402Axis->Objects.objQuickStopOptionCode <9)
            {
                    if (pCiA402Axis->Objects.objQuickStopOptionCode == 5)
                    {
                        ramp = 1;
                    }
                if (pCiA402Axis->Objects.objQuickStopOptionCode == 6)
                {
                    ramp = 2;
                }
                if (pCiA402Axis->Objects.objQuickStopOptionCode == 7)
                {
                    ramp = 3;
                }
                if (pCiA402Axis->Objects.objQuickStopOptionCode == 8)
                {
                    ramp = 4;
                }
            }

            if(CiA402_TransitionAction(ramp,pCiA402Axis))
            {
                /*quick stop ramp is finished complete state transition*/
                pCiA402Axis->u16PendingOptionCode = 0x0;
                if(pCiA402Axis->Objects.objQuickStopOptionCode > 0 && pCiA402Axis->Objects.objQuickStopOptionCode < 5)
                {
                    pCiA402Axis->i16State = STATE_SWITCH_ON_DISABLED;    //continue state transition 12
                }
                else if (pCiA402Axis->Objects.objQuickStopOptionCode > 4 && pCiA402Axis->Objects.objQuickStopOptionCode < 9)
                {
                    pCiA402Axis->Objects.objStatusWord.ALL |= STATUSWORD_TARGET_REACHED;
                }
            }
        }
        break;
    case 0x605B:
        /*state transition 8 is pending analyse shutdown option code (0x605B)*/
        {
            if(CiA402_TransitionAction(pCiA402Axis->Objects.objShutdownOptionCode,pCiA402Axis))
            {
                /*shutdown ramp is finished complete state transition*/
                pCiA402Axis->u16PendingOptionCode = 0x0;
                pCiA402Axis->i16State = STATE_READY_TO_SWITCH_ON;    //continue state transition 8
            }
        }
        break;
    case 0x605C:
        /*state transition 5 is pending analyse Disable operation option code (0x605C)*/
        {
            if(CiA402_TransitionAction(pCiA402Axis->Objects.objDisableOperationOptionCode,pCiA402Axis))
            {
                /*disable operation ramp is finished complete state transition*/
                pCiA402Axis->u16PendingOptionCode = 0x0;
                pCiA402Axis->i16State = STATE_SWITCHED_ON;    //continue state transition 5
            }
        }
        break;

    case 0x605E:
        /*state transition 14 is pending analyse Fault reaction option code (0x605E)*/
        {
            if(CiA402_TransitionAction(pCiA402Axis->Objects.objFaultReactionCode,pCiA402Axis))
            {
                /*fault reaction ramp is finished complete state transition*/
                pCiA402Axis->u16PendingOptionCode = 0x0;
                pCiA402Axis->i16State = STATE_FAULT;    //continue state transition 14
            }
        }
        break;
    default:
        //pending transition code is invalid => values from the master are used
        pCiA402Axis->Objects.objStatusWord.ALL |= STATUSWORD_DRIVE_FOLLOWS_COMMAND;
        break;
    }
    if(bDcSyncActive
        && (pCiA402Axis->u32CycleTime != 0)
        && ((pCiA402Axis->Objects.objSupportedDriveModes >> (pCiA402Axis->Objects.objModesOfOperation - 1)) & 0x1)) //Mode of Operation (0x6060) - 1 specifies the Bit within Supported Drive Modes (0x6502)
    {
        //CiA402_DummyMotionControl(pCiA402Axis);
    }



}


/* BEGIN additive content from cia402appl_old.c */
//void CiA402_Application(TCiA402Axis *pCiA402Axis, UINT16 i)
//{
//    /*clear "Drive follows the command value" flag if the target values from the master overwritten by the local application*/
//	if ( ( CYCLIC_SYNC_POSITION_MODE == pCiA402Axis->Objects.objModesOfOperationDisplay )
//	  || ( CYCLIC_SYNC_VELOCITY_MODE == pCiA402Axis->Objects.objModesOfOperationDisplay ))
//	{/// u16PendingOptionCode
//		if ( 0 != pCiA402Axis->u16PendingOptionCode )///0follow error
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
//    case 0x605A: ///Op605A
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
/* END additive content from cia402appl_old.c */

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


/* BEGIN additive content from cia402appl_old.c */
#ifdef _CIA402_GS_OBJXML_SLOTS_
/* END additive content from cia402appl_old.c */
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
        if (subindex > maxSubindex)
        {
            /* the maximum subindex is reached */
            return ABORTIDX_SUBINDEX_NOT_EXISTING;
        }

/* BEGIN additive content from cia402appl_old.c */
    if ( subindex > maxSubindex )
        /* the maximum subindex is reached */
        return ABORTIDX_SUBINDEX_NOT_EXISTING;
/* END additive content from cia402appl_old.c */
    else
    {
        /* we check the write access for single accesses here, a complete write access
           is allowed if at least one entry is writable (in this case the values for the
            read only entries shall be ignored) */
        /* we get the corresponding entry description */
        pEntry = &asEntryDesc0xF030[subindex];

        /* check if we have write access (bits 3-5 (PREOP, SAFEOP, OP) of ObjAccess)
           by comparing with the actual state (bits 1-3 (PREOP, SAFEOP, OP) of AL Status) */
        if (0 == (((UINT8) ((pEntry->ObjAccess & ACCESS_WRITE) >> 2)) & (nAlStatus & STATE_MASK) ))

/* BEGIN additive content from cia402appl_old.c */
        if ( ((UINT8) ((pEntry->ObjAccess & ACCESS_WRITE) >> 2)) < (nAlStatus & STATE_MASK) )
/* END additive content from cia402appl_old.c */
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
                if((sConfiguredModuleIdentList.aEntries[(i-1)] != (UINT32)CSV_CSP_MODULE_ID)

/* BEGIN additive content from cia402appl_old.c */
                if((sConfiguredModuleIdentList.aEntries[(i-1)] != (UINT32)PP_MODULE_ID)
                && (sConfiguredModuleIdentList.aEntries[(i-1)] != (UINT32)HM_MODULE_ID)
/* END additive content from cia402appl_old.c */
                && (sConfiguredModuleIdentList.aEntries[(i-1)] != (UINT32)CSP_MODULE_ID)
                && (sConfiguredModuleIdentList.aEntries[(i-1)] != (UINT32)CSV_MODULE_ID)

/* BEGIN additive content from cia402appl_old.c */
                && (sConfiguredModuleIdentList.aEntries[(i-1)] != (UINT32)CSV_CSP_MODULE_ID)
                && (sConfiguredModuleIdentList.aEntries[(i-1)] != (UINT32)CST_MODULE_ID)
/* END additive content from cia402appl_old.c */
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
/*ECATCHANGE_START(V5.13) CIA402 2*/
            sModuleProfileInfo.aEntries[cnt] = (DEVICE_PROFILE_TYPE >> 16);
/*ECATCHANGE_END(V5.13) CIA402 2*/

/* BEGIN additive content from cia402appl_old.c */
            sModuleProfileInfo.aEntries[cnt] = DEVICE_PROFILE_TYPE;
/* END additive content from cia402appl_old.c */

            switch(sConfiguredModuleIdentList.aEntries[cnt])
            {
                case CSV_CSP_MODULE_ID:

/* BEGIN additive content from cia402appl_old.c */
                case PP_MODULE_ID:
/* END additive content from cia402appl_old.c */
                    sRxPDOassign.aEntries[cnt] = (0x1600 +(0x10*cnt));
                    sTxPDOassign.aEntries[cnt] = (0x1A00 +(0x10*cnt));
                break;
                case CSP_MODULE_ID:

/* BEGIN additive content from cia402appl_old.c */
                case HM_MODULE_ID:
/* END additive content from cia402appl_old.c */
                    sRxPDOassign.aEntries[cnt] = (0x1601 +(0x10*cnt));
                    sTxPDOassign.aEntries[cnt] = (0x1A01 +(0x10*cnt));
                break;
                case CSV_MODULE_ID:
                    sRxPDOassign.aEntries[cnt] = (0x1602 +(0x10*cnt));
                    sTxPDOassign.aEntries[cnt] = (0x1A02 +(0x10*cnt));

/* BEGIN additive content from cia402appl_old.c */
                break;
                case CSV_MODULE_ID:
                    sRxPDOassign.aEntries[cnt] = (0x1603 +(0x10*cnt));
                    sTxPDOassign.aEntries[cnt] = (0x1A03 +(0x10*cnt));
                break;
                case CST_MODULE_ID:
                    sRxPDOassign.aEntries[cnt] = (0x1604 +(0x10*cnt));
                    sTxPDOassign.aEntries[cnt] = (0x1A04 +(0x10*cnt));
/* END additive content from cia402appl_old.c */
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


/* BEGIN additive content from cia402appl_old.c */
#else
UINT8 Write0xF030( UINT16 index, UINT8 subindex, UINT32 dataSize, UINT16 MBXMEM * pData, UINT8 bCompleteAccess )
{
  return 0;
}
#endif
/* END additive content from cia402appl_old.c */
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
           the state transition immediately, in that case the application need to be complete 
           the transition by calling ECAT_StateChange.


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


/* BEGIN additive content from cia402appl_old.c */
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
/* END additive content from cia402appl_old.c */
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
                if (LocalAxes[i].bAxisIsActive)
                {
                    LocalAxes[i].u32CycleTime = Sync0CycleTime;
                }

/* BEGIN additive content from cia402appl_old.c */
            if(LocalAxes[i].bAxisIsActive)
                LocalAxes[i].u32CycleTime = Sync0CycleTime;
/* END additive content from cia402appl_old.c */
        }

/* BEGIN additive content from cia402appl_old.c */
        
//        pGS_SHMDATA->cpu_sts.sts1.ecatCycleMulti=Sync0CycleTime/125;
//        
//        pGS_SHMDATA->cpu_sts.sts1.ecatCycleOrder=get_order(pGS_SHMDATA->cpu_sts.sts1.ecatCycleMulti);
//        
//        if(Sync0CycleTime>0&&Sync0CycleTime<125)
//            pGS_SHMDATA->cpu_sts.sts1.ecatCycleMulti=1;
        
       
/* END additive content from cia402appl_old.c */
    }

/* BEGIN additive content from cia402appl_old.c */
    
    //pGS_SHMDATA->cpu_sts.sts1.pdoMapReady=1;//freeRunSM
/* END additive content from cia402appl_old.c */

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
  DynObj_Create(0x6060);
  for(UINT8 Axis=0;Axis<MAX_AXES;Axis++)
  {
    ec_config_pdo_entry(Axis);
    inter_master_pdo_start(&ginter_master,Axis);
  }

  /* CSP command estimation (was in CiA402_Init on Cortex-M3) */
  if (ecat_cmd_est_start() != 0u)
  {
      sErrorSettings.u16SyncErrorCounterLimit = ECAT_CMD_EST_SYNC_ERR_LIMIT;
  }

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
  for(UINT8 Axis=0;Axis<MAX_AXES;Axis++)
  {
    inter_master_pdo_stop(&ginter_master,Axis);
  }

  ecat_cmd_est_stop();
  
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

/* BEGIN additive content from cia402appl_old.c */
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

/* END additive content from cia402appl_old.c */
UINT16 APPL_GenerateMapping(UINT16* pInputSize,UINT16* pOutputSize)
{
    UINT16 result = ALSTATUSCODE_NOERROR;
    UINT16 PDOAssignEntryCnt = 0;
    UINT8 AxisIndex = 0;

/* BEGIN additive content from cia402appl_old.c */
    //UINT8 AxisIndex = 0;
/* END additive content from cia402appl_old.c */
    UINT16 u16cnt = 0;
    UINT16 InputSize = 0;
    UINT16 OutputSize = 0;
    TOBJECT OBJMEM *pDiCEntry = NULL;


    if (sRxPDOassign.u16SubIndex0 > MAX_DYN_PDOOBJ)
    {

/* BEGIN additive content from cia402appl_old.c */
    if(sRxPDOassign.u16SubIndex0 > MAX_DYN_PDOOBJ)
/* END additive content from cia402appl_old.c */
        return ALSTATUSCODE_NOVALIDOUTPUTS;
    }

    /*Update object dictionary according to activated axis
    which axes are activated is calculated by object 0x1C12*/
    for(PDOAssignEntryCnt = 0; PDOAssignEntryCnt < MAX_AXES; PDOAssignEntryCnt++)
    {
        /*The PDO mapping objects are specified with an 0x10 offset => get the axis index*/
        AxisIndex = (sRxPDOassign.aEntries[PDOAssignEntryCnt] & 0xF0) >> 4;

/* BEGIN additive content from cia402appl_old.c */
        //AxisIndex = (sRxPDOassign.aEntries[PDOAssignEntryCnt] & 0xF0) >> 4; ///
/* END additive content from cia402appl_old.c */

       if(PDOAssignEntryCnt < MAX_AXES)

/* BEGIN additive content from cia402appl_old.c */
        if(PDOAssignEntryCnt < MAX_AXES)
/* END additive content from cia402appl_old.c */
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

/* BEGIN additive content from cia402appl_old.c */
//void APPL_InputMapping(UINT16* pData)
//{
//    MEMCPY(pData,&InputCounter,SIZEOF(InputCounter));
//}
//
/* END additive content from cia402appl_old.c */

static uint16_t test_u16_val=0;

void APPL_InputMapping(UINT16* pData)
{
   //inter_master_txpdo(&ginter_master,(uint8_t *)pData,nPdInputSize,0);

for(int16_t axis=0;axis<MAX_AXES;axis++)
{
 cia402_port_update_rx_cmd(axis);
 }

/* BEGIN additive content from cia402appl_old.c */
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

            test_u16_val=*((UINT16*)shm_adr_tmp);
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
/* END additive content from cia402appl_old.c */


}


/* BEGIN additive content from cia402appl_old.c */
void CiA402_GetTXPDODynObj(ST_PDO_FASTMAPPING *pDyn,UINT8 *pTmpData)
{
  UINT8 ObjSize=0;
  volatile void *ObjData=NULL;
  UINT32 shm_adr_tmp;
  for(UINT8 i=0;i<pDyn->Obj_Sum;i++)
  {
    ObjSize=pDyn->Obj_Size[i];
    ObjData=pDyn->map_local_obj[i];
    shm_adr_tmp=pDyn->map_shm_addr[i];
    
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
/* END additive content from cia402appl_old.c */
/////////////////////////////////////////////////////////////////////////////////////////
/**
\param      pData  pointer to output process data

\brief    This function will copies the outputs from the ESC memory to the local memory
            to the hardware
*////////////////////////////////////////////////////////////////////////////////////////

/* BEGIN additive content from cia402appl_old.c */
//void APPL_OutputMapping(UINT16* pData)
//{
//    MEMCPY(&OutputCounter,pData,SIZEOF(OutputCounter));
//}
/* END additive content from cia402appl_old.c */
void APPL_OutputMapping(UINT16* pData)
{
  //inter_master_rxpdo(&ginter_master,(uint8_t *)pData,nPdOutputSize,0);

/* BEGIN additive content from cia402appl_old.c */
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
      shm_adr_tmp=g_ec_pro_sta_instance.RXPDO[j].map_shm_addr[i];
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
/* END additive content from cia402appl_old.c */

for(int16_t axis=0;axis<MAX_AXES;axis++)
{
 cia402_port_update_tx_cmd(axis);
 }
}

/* BEGIN additive content from cia402appl_old.c */

void CiA402_GetRXPDODynObj(ST_PDO_FASTMAPPING *pDyn,UINT8 *pTmpData)
{
  UINT8 ObjSize=0;
  volatile void *ObjData=NULL;
  UINT32 shm_adr_tmp;
  
  for(UINT8 i=0;i<pDyn->Obj_Sum;i++)
  {
    ObjSize=pDyn->Obj_Size[i];
    ObjData=pDyn->map_local_obj[i];
    shm_adr_tmp=pDyn->map_shm_addr[i];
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

/* END additive content from cia402appl_old.c */
/////////////////////////////////////////////////////////////////////////////////////////
/**
\brief    This function will called from the synchronisation ISR 
            or from the mainloop if no synchronisation is supported
*////////////////////////////////////////////////////////////////////////////////////////
void APPL_Application(void)
{
    UINT16 i;

    for(i = 0; i < MAX_AXES;i++)
    {
            if (LocalAxes[i].bAxisIsActive)
            {
                //CiA402_Application(&LocalAxes[i]);
            }
    }
}


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return    The Explicit Device ID of the EtherCAT slave

 \brief     Calculate the Explicit Device ID
*////////////////////////////////////////////////////////////////////////////////////////
UINT16 APPL_GetDeviceID(void)
{
    return 0x0005;
}




/** @} */

