/*
* This source file is part of the EtherCAT Slave Stack Code licensed by Beckhoff Automation GmbH & Co KG, 33415 Verl, Germany.
* The corresponding license agreement applies. This hint shall not be removed.
*/

/**
 * \addtogroup SampleAppl Sample Application
 * @{
 */

/**
\file sampleappl.h
\author EthercatSSC@beckhoff.com
\brief Sample application specific objects

\version 5.12

<br>Changes to version V5.11:<br>
V5.12 EOE4: handle 16bit only acceess, move ethernet protocol defines and structures to application header files<br>
<br>Changes to version V5.01:<br>
V5.11 COE1: update invalid end entry in the object dictionaries (error with some compilers)<br>
V5.11 ECAT4: enhance SM/Sync monitoring for input/output only slaves<br>
<br>Changes to version - :<br>
V5.01 : Start file change log
 */
#ifndef _CIA402_H_
#define _CIA402_H_

/*-----------------------------------------------------------------------------------------
------
------    Includes
------
-----------------------------------------------------------------------------------------*/
#include "ecat_def.h"

#include "sdoserv.h"

#include "EcatObjTrans.h"

#include "d_shm_struct.h"

#include "objdef.h"
/*-----------------------------------------------------------------------------------------
------
------    Defines and Types
------
-----------------------------------------------------------------------------------------*/
/*ECATCHANGE_START(V5.12) EOE4*/


/*---------------------------------------------
-    CiA402 generic error option code values
        Note: Not all values are valid for each error option code.
        A detailed description of the option code values are listed in the specification IEC 61800-7-200
        0x605B    : action in state transition 8
        0x605C    : action in state transition 5
-----------------------------------------------*/
#define DISABLE_DRIVE                    0 /**< \brief Disable drive (options: 0x605B; 0x605C; 0x605E)*/
#define SLOW_DOWN_RAMP                   1 /**< \brief Slow down ramp (options: 0x605B; 0x605C; 0x605E)*/
#define QUICKSTOP_RAMP                   2 /**< \brief Quick stop ramp (options: 0x605E)*/
#define STOP_ON_CURRENT_LIMIT            3 /**< \brief Stop on current limit (options: 0x605E)*/
#define STOP_ON_VOLTAGE_LIMIT            4 /**< \brief Stop on voltage limit (options: 0x605E)*/

#define ENTRIES_1600					10
#define ENTRIES_1601					10
#define ENTRIES_1602					10
#define ENTRIES_1603					10
#define ENTRIES_1604					10   
#define ENTRIES_1A00					10
#define ENTRIES_1A01					10
#define ENTRIES_1A02					10
#define ENTRIES_1A03					10
#define ENTRIES_1A04					10

#define         OBJ1010_CMD_SAVE_PARAMETERS_TO_ROM              0x65766173
#define COMM_OBJECT_SUM 64




/** \brief 0x1600 data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   aEntries[ENTRIES_1600]; /**< \brief Entry buffer*/
} OBJ_STRUCT_PACKED_END
TOBJ1600;

/**
 * \addtogroup PdoMappingObjects PDO Mapping Objects
 * Input Counter PDO mapping : 0x1A00<br>
 * Ouput Counter PDO mapping : 0x1601
 * @{
 */
/** \brief 0x1601 (RxPDO) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   aEntries[ENTRIES_1601]; /**< \brief Entry buffer*/
} OBJ_STRUCT_PACKED_END
TOBJ1601;

/** \brief 0x1602 data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   aEntries[ENTRIES_1602]; /**< \brief Entry buffer*/
} OBJ_STRUCT_PACKED_END
TOBJ1602;


/** \brief 0x1603 data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   aEntries[ENTRIES_1603]; /**< \brief Entry buffer*/
} OBJ_STRUCT_PACKED_END
TOBJ1603;
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   aEntries[ENTRIES_1604]; /**< \brief Entry buffer*/
} OBJ_STRUCT_PACKED_END
TOBJ1604;
/** \brief 0x1A00 (TxPDO) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   aEntries[ENTRIES_1A00]; /**< \brief Entry buffer*/
} OBJ_STRUCT_PACKED_END
TOBJ1A00;
/** \brief 0x1A01 data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   aEntries[ENTRIES_1A01]; /**< \brief Entry buffer*/
} OBJ_STRUCT_PACKED_END
TOBJ1A01;


/** \brief 0x1A02 data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   aEntries[ENTRIES_1A02]; /**< \brief Entry buffer*/
} OBJ_STRUCT_PACKED_END
TOBJ1A02;


/** \brief 0x1A03 data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   aEntries[ENTRIES_1A03]; /**< \brief Entry buffer*/
} OBJ_STRUCT_PACKED_END
TOBJ1A03;
/** @}*/

typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   aEntries[ENTRIES_1A04]; /**< \brief Entry buffer*/
} OBJ_STRUCT_PACKED_END
TOBJ1A04;
/** @}*/


/**
 * \addtogroup SmAssignObjects SyncManager Assignment Objects
 * SyncManager 2 : 0x1C12 
 * <br>SyncManager 3 : 0x1C13
 * @{
 */
/** \brief 0x1C12 (SyncManager 2 assignment) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT16   aEntries[MAX_DYN_PDOOBJ]; /**< \brief Entry buffer (number of entries depends on the supported axis, each axis requires one entry)*/
} OBJ_STRUCT_PACKED_END
TOBJ1C12;

/** \brief 0x5FFF (Comm Object) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT16   aEntries[COMM_OBJECT_SUM]; /**< \brief Entry buffer (number of entries depends on the supported axis, each axis requires one entry)*/
} OBJ_STRUCT_PACKED_END
TOB5FFF;

/** \brief 0x1C13 (SyncManager 3 assignment) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT16   aEntries[MAX_DYN_PDOOBJ]; /**< \brief Entry buffer (number of entries depends on the supported axis, each axis requires one entry)*/
} OBJ_STRUCT_PACKED_END
TOBJ1C13;

/** @}*/

/**
 * \addtogroup CiA402Objects CiA402 Axis Objects
 * @{
 */
/** \brief 0x607D (Software Position Limit) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   INT32    i32MinLimit; /**< \brief Minimum limit*/
   INT32    i32MaxLimit; /**< \brief Maximum limit*/
} OBJ_STRUCT_PACKED_END
TOBJ607D;


/** \brief 0x6091 (Gear ratio) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   u32MotorRevolutions; /**< \brief MotorRevolutions*/
   UINT32   u32ShaftRevolutions; /**< \brief ShaftRevolutions*/
} OBJ_STRUCT_PACKED_END
TOBJ6091;
/** @}*/


/** \brief 0x6093 (position_factor) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   numerator; /**< \brief numerator*/
   UINT32   feed_constant; /**< \brief feed_constant*/
} OBJ_STRUCT_PACKED_END
TOBJ6093;
/** @}*/

/** \brief 0x6094 (velocity_encoder_factor) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   numerator; /**< \brief numerator*/
   UINT32   divisor; /**< \brief divisor*/
} OBJ_STRUCT_PACKED_END
TOBJ6094;
/** @}*/

/** \brief 0x6099 (Homing speeds) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   u32SpeedDuringSearchForSwitch; /**< \brief Speed during search for switch*/
   UINT32   u32SpeedDuringSearchForZero; /**< \brief Speed during search for zero*/
} OBJ_STRUCT_PACKED_END
TOBJ6099;

/** \brief 0x60FE (Physical outputs) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   OutPutIo; /**< \brief Speed during search for switch*/
   UINT32   BitMask; /**< \brief Speed during search for zero*/
} OBJ_STRUCT_PACKED_END
TOBJ60FE;

/** \brief 0x60C2 (Interpolation Time Period) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT8    u8InterpolationPeriod; /**< \brief Interpolation period*/
   INT8     i8InterpolationIndex; /**< \brief Interpolation index*/
} OBJ_STRUCT_PACKED_END
TOBJ60C2;
/** @}*/


typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   u32VSaveAllParameters; /**< \brief EtherCAT vendor ID */
} OBJ_STRUCT_PACKED_END
TOBJ1010;


/**
* \addtogroup DeviceParaObjects Device Parameter Objects
* Modular Device Profile: 0xF000
* @{
*/
/** \brief 0xF000 (Modular Device Profile) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
    UINT16   u16SubIndex0; /**< \brief SubIndex0*/
    UINT16   u16Moduleindexdistance; /**< \brief Module Index distance
                                     *
                                     * Index distance between two modules (maximum number of objects per module and area)<br>
                                     * Default: 0x10*/
    UINT16   u16Maximumnumberofmodules; /**< \brief Maximum number of modules*/
} OBJ_STRUCT_PACKED_END
TOBJF000;


/** \brief 0xF010 (Module Profile List) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
    UINT16   u16SubIndex0; /**< \brief SubIndex0*/
    UINT32   aEntries[MAX_AXES]; /**< \brief Module profile information buffer
                          *
                          * Bit 0..15: Profile number of the module on position 1<br>
                          * Bit 16..31: Profile specific*/
} OBJ_STRUCT_PACKED_END
TOBJF010;
/** @}*/

/** \brief 0xF030 (Configured Modules Ident List) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex0*/
   UINT32   aEntries[MAX_AXES];/**< \brief Module Ident List buffer
                                  * The number of entries depends on the number of supported axes.
                                  */
} OBJ_STRUCT_PACKED_END
TOBJF030;


/** \brief 0xF050 (Detected Modules Ident List) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex0*/
   UINT32   aEntries[MAX_AXES];/**< \brief Module Ident List buffer
                                  * The number of entries depends on the number of supported axes.
                                  */
} OBJ_STRUCT_PACKED_END
TOBJF050;
/** @}*/

#define OBJ_POINT_POS_SUM       256
#define OBJ_POINT_POS_ONEGROUP      64

typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   INT32   aEntries[OBJ_POINT_POS_SUM];
} OBJ_STRUCT_PACKED_END
TOBJE000;

/*---------------------------------------------
-    Generic Axis structure
-----------------------------------------------*/
/**
 * \addtogroup PDO Process Data Objects
 * @{
 */
/** \brief Data structure to handle the process data transmitted via 0x1600 (pp RxPDO)*/
#pragma pack(1) // REL_CiA402_140617
typedef struct STRUCT_PACKED_START
{
    UINT16 ObjControlWord;                      /**< \brief (0x6040) Controlword */

    INT32  ObjTargetPosition;                   /**< \brief (0x607A) Target Position */
    UINT32 ObjProfileVelocity;                  /**< \brief (0x6081) Profile Velocity */
    UINT32 ObjProfileAcceleration;              /**< \brief (0x6083) Profile Acceleration */
    UINT32 ObjProfileDeceleration;              /**< \brief (0x6084) Profile Deceleration */
}STRUCT_PACKED_END
TCiA402PDO1600;
#pragma pack()  // REL_CiA402_140617


/** \brief Data structure to handle the process data transmitted via 0x1601 (hm RxPDO)*/
#pragma pack(1) // REL_CiA402_140617
typedef struct STRUCT_PACKED_START
{
    UINT16 ObjControlWord;                      /**< \brief (0x6040) Controlword */

    INT32  ObjHomeOffset;                       /**< \brief (0x607C) Home Offset */
    INT8   ObjHomingMethod;                     /**< \brief (0x6098) Homing Method */
    UINT32 ObjHomingSpeedForSwitch;             /**< \brief (0x6099:1) Homing Speed during search for Switch */
    UINT32 ObjHomingSpeedForZero;               /**< \brief (0x6099:2) Homing Speed during search for Zero */
    UINT32 ObjHomingAcceleration;               /**< \brief (0x609A) Homing Acceleration */
}STRUCT_PACKED_END
TCiA402PDO1601;
#pragma pack()  // REL_CiA402_140617


/** \brief Data structure to handle the process data transmitted via 0x1602 (csp RxPDO)*/
#pragma pack(1) // REL_CiA402_140617
typedef struct STRUCT_PACKED_START
{
    UINT16 ObjControlWord;                      /**< \brief (0x6040) Controlword */

    INT32  ObjTargetPosition;                   /**< \brief (0x607A) Target Position */
}STRUCT_PACKED_END
TCiA402PDO1602;
#pragma pack()  // REL_CiA402_140617


/** \brief Data structure to handle the process data transmitted via 0x1603 (csv RxPDO)*/
#pragma pack(1) // REL_CiA402_140617
typedef struct STRUCT_PACKED_START
{
    UINT16 ObjControlWord;                      /**< \brief (0x6040) Controlword */
        INT32  ObjTargetPosition;
    INT32  ObjTargetVelocity;                   /**< \brief (0x60FF) Target Velocity */
}STRUCT_PACKED_END
TCiA402PDO1603;
#pragma pack()  // REL_CiA402_140617


#pragma pack(1) // REL_CiA402_140617
typedef struct STRUCT_PACKED_START
{
    UINT16 ObjControlWord;                      /**< \brief (0x6040) Controlword */

    INT16  Torque_offset;                   /**< \brief (0x60B2) Target Velocity */

        INT16  Target_torque;
}STRUCT_PACKED_END
TCiA402PDO1604;
#pragma pack()  // REL_CiA402_140617

/** \brief Data structure to handle the process data transmitted via 0x1A00 (pp TxPDO)*/
#pragma pack(1) // REL_CiA402_140617
typedef struct STRUCT_PACKED_START
{
    UINT16 ObjErrorCode;                        /**< \brief (0x603F) Error Code */
    UINT16 ObjStatusWord;                       /**< \brief (0x6041) Statusword */
    INT8   ObjModesOfOperationDisplay;          /**< \brief (0x6061) Modes of Operation Display */

    INT32  ObjPositionActualValue;              /**< \brief (0x6064) Position Actual Value */
    INT32  ObjVelocityActualValue;              /**< \brief (0x606C) Velocity Actual Value */
}STRUCT_PACKED_END
TCiA402PDO1A00;
#pragma pack()  // REL_CiA402_140617


/** \brief Data structure to handle the process data transmitted via 0x1A01 (hm TxPDO)*/
#pragma pack(1) // REL_CiA402_140617
typedef struct STRUCT_PACKED_START
{
    UINT16 ObjErrorCode;                        /**< \brief (0x603F) Error Code */
    UINT16 ObjStatusWord;                       /**< \brief (0x6041) Statusword */
    INT8   ObjModesOfOperationDisplay;          /**< \brief (0x6061) Modes of Operation Display */

    INT32  ObjPositionActualValue;              /**< \brief (0x6064) Position Actual Value */
    INT32  ObjVelocityActualValue;              /**< \brief (0x606C) Velocity Actual Value */
}STRUCT_PACKED_END
TCiA402PDO1A01;
#pragma pack()  // REL_CiA402_140617


/** \brief Data structure to handle the process data transmitted via 0x1A02 (csp TxPDO)*/
#pragma pack(1) // REL_CiA402_140617
typedef struct STRUCT_PACKED_START
{
    UINT16 ObjErrorCode;                        /**< \brief (0x603F) Error Code */
    UINT16 ObjStatusWord;                       /**< \brief (0x6041) Statusword */
    INT8   ObjModesOfOperationDisplay;          /**< \brief (0x6061) Modes of Operation Display */

    INT32  ObjPositionActualValue;              /**< \brief (0x6064) Position Actual Value */
    INT32  ObjVelocityActualValue;              /**< \brief (0x606C) Velocity Actual Value */
}STRUCT_PACKED_END
TCiA402PDO1A02;
#pragma pack()  // REL_CiA402_140617


/** \brief Data structure to handle the process data transmitted via 0x1A03 (csv TxPDO)*/
#pragma pack(1) // REL_CiA402_140617
typedef struct STRUCT_PACKED_START
{
    UINT16 ObjErrorCode;                        /**< \brief (0x603F) Error Code */
    UINT16 ObjStatusWord;                       /**< \brief (0x6041) Statusword */
    INT8   ObjModesOfOperationDisplay;          /**< \brief (0x6061) Modes of Operation Display */

    INT32  ObjPositionActualValue;              /**< \brief (0x6064) Position Actual Value */
    INT32  ObjVelocityActualValue;              /**< \brief (0x606C) Velocity Actual Value */
}STRUCT_PACKED_END
TCiA402PDO1A03;
#pragma pack()  // REL_CiA402_140617

/** @}*/
#pragma pack(1) // REL_CiA402_140617
typedef struct STRUCT_PACKED_START
{
    UINT16 ObjErrorCode;                        /**< \brief (0x603F) Error Code */
    UINT16 ObjStatusWord;                       /**< \brief (0x6041) Statusword */
    INT16   ObjTorqueActualValue;           /**< \brief (0x6077) Modes of Operation Display */

    INT32  ObjPositionActualValue;              /**< \brief (0x6064) Position Actual Value */
    INT32  ObjVelocityActualValue;              /**< \brief (0x606C) Velocity Actual Value */
}STRUCT_PACKED_END
TCiA402PDO1A04;
#pragma pack()  // REL_CiA402_140617

/*ECATCHANGE_START(V5.11) CiA402 1*/
/*ECATCHANGE_END(V5.11) CiA402 1*/

/**
 * \addtogroup CiA402Objects CiA402 Axis Objects
 * @{
 */
/** \brief Data structure to handle the axis specific object data*/
typedef struct OBJ_STRUCT_PACKED_START
{
    TOBJ1600 sRxPDOMap0; /**< \brief pp  RxPDO (0x1600)*/
    TOBJ1601 sRxPDOMap1; /**< \brief hm  RxPDO (0x1601)*/
    TOBJ1602 sRxPDOMap2; /**< \brief csp RxPDO (0x1602)*/
    TOBJ1603 sRxPDOMap3; /**< \brief csv RxPDO (0x1603)*/
    TOBJ1604 sRxPDOMap4; /**< \brief cst RxPDO (0x1604)*/
    TOBJ1A00 sTxPDOMap0; /**< \brief pp  TxPDO (0x1A00)*/
    TOBJ1A01 sTxPDOMap1; /**< \brief hm  TxPDO (0x1A01)*/
    TOBJ1A02 sTxPDOMap2; /**< \brief csp TxPDO (0x1A02)*/
    TOBJ1A03 sTxPDOMap3; /**< \brief csv TxPDO (0x1A03)*/
    TOBJ1A04 sTxPDOMap4; /**< \brief cst TxPDO (0x1A04)*/

    TOBJ1010 sStoreParameters;

    //2000多圈值
    UINT8  objResetEncAlarm;//2001-1
    INT16  objsetCurPosHomePoint;//2002-2
    UINT16 objsetPosCompensateSw;//2003-3
    UINT8  objResetEncMul;//2004-4
    UINT16 objIoChangeCurrentLimit;//2005-5
    UINT16 objForwardCurrentLimit;//2007-6
    UINT16 objNegativeCurrentLimit;//2008-7
    INT32  objFastForwardPos;//2009-8
    INT32  objFallBackPos;//200A-9
    INT32  objVelSwcPos;//200B-10
    INT32  objMaxStrokeLim;//200C-11
    INT16  objTorqueCtlErrTim;//200D-12

    INT32  objOneCmdVel;//200E-13
    INT32  objTwoCmdVel;//200F-14
    INT32  objFBbackwardVel;//2010-15
    INT32  objStopVelThreshold;//2011-16
    INT32  objFBbackwardAcc;//20012-17
    INT32  objFBbackwardDec;//20013-18
    INT16  objTorqueKeepTime;//2014-19
    INT16  objJudgeStopTime;//2015-20

    UINT16 objTcPositiveCurrentLimit;//2017-21
    UINT16 objTcNegativeCurrentLimit;//2018-22
    INT32  objTriggerPos;//2019-23

    INT32  objPressFed;//201C

    INT16  objPositionAccelerationFF;//201d-24

    UINT16 objPressureFollowingWindowTime;//201F
    INT32  objPressureFollowingErrorLimit;//201F
    INT32  objFallBackPositionErrorLimit;//2020


    UINT16  objTcCurThresholdJudgment;//2021-25

    INT16  objPositionVelocityFF;//2023-25

    INT32  objP2pAcceleration;//2025-26
    INT32  objP2pDeceleration;//2026-27
    INT32  objP2pVelocity;//2027-27

    UINT16  objCmdList;//2028-28

    UINT16 objCrashCurrentLimit;//2029
    UINT16 objCrashCurrentHoldTime;//202A
    INT32  objCrashCurrentVelocityLimit;//202B

    INT32 objCloseLoopPressCmd;//202F

    UINT16 objPhaseState;//0x20A9
    INT16  objDipSwitch;//0x20AC
    INT16  objMotorTemperature;//20c7

    float objPosCtlGain;//20C8
    float objVelCtlGain;//20C9
    float objVelCtlIntegralT;//20Ca

    UINT16 objErrorCode; /**< \brief Error Code (0x603F)*/
    ecat_ctl_word objControlWord; /**< \brief Controlword (0x6040)*/
    ecat_sts_word objStatusWord; /**< \brief Statusword (0x6041)*/
    INT16 objQuickStopOptionCode; /**< \brief Quick Stop Option Code (0x605A)*/
    INT16 objShutdownOptionCode; /**< \brief Shutdown Option Code (0x605B)*/
    INT16 objDisableOperationOptionCode; /**< \brief Disable Operation Option Code (0x605C)*/
    //INT16 objHaltOptionCode; /**< \brief Halt Option Code (0x605D)*/
    INT16 objFaultReactionCode; /**< \brief Fault Reaction Code (0x605E)*/
    INT8 objModesOfOperation; /**< \brief Modes of Operation (0x6060)*/
    INT8 objModesOfOperationDisplay; /**< \brief Modes of Operation Display (0x6061)*/
    INT32 objPositionDemandValue; /**< \brief Position Demand Value (0x6062)*/
    INT32 objPositionActualInternalValue; /**< \brief Position Actual Internal Value (0x6063)*/
    INT32 objPositionActualValue; /**< \brief Position Actual Value (0x6064)*/
    UINT32 objFollowingErrorWindow; /**< \brief Following Error Window(0x6065)*/
    UINT16 objfollowing_error_time_out; /**< \brief following_error_time_out(0x6066)*/
    UINT32 objPositionWindow; /**< \brief Position Window(0x6067)*/
    UINT16 objposition_window_time; /**< \brief position_window_time(0x6068)*/
    INT32 objVelocityActualValue; /**< \brief Velocity Actual Value (0x606C)*/

    UINT16 objVelocityWindow; /**< \brief Velocity Window(0x606)*/
    UINT16 objvelocity_window_time; /**< \brief Velocity_window_time(0x606E)*/

    UINT16 objVelocityThresholdWindow; /**< \brief VelocityThreshold(0x606F)*/
    UINT16 objvelocity_threshold_time; /**< \brief velocity_threshold_time(0x60670)*/

    INT16 objTargetTorque; /**< \brief Target torque (0x6071)*/
    UINT16 objMaxTorque; /**< \brief Max Torque (0x6072)*/
    UINT16 ObjMaxCurrentLimit;
    UINT32 ObjMotorRatedCurrent;
    INT16 objTorqueActualValue; /**< \brief Torque Actual Value (0x6077)*/
    INT32 objTargetPosition; /**< \brief Target Position (0x607A)*/
    INT32 objHomeOffset; /**< \brief Home Offset (0x607C)*/
    TOBJ607D objSoftwarePositionLimit; /**< \brief Software Position limit (0x607D)*/
    UINT32 objMaxProfileVelocity; /**< \brief Max Profile Velocity (0x607F)*/
    UINT32 objMaxMotorSpeed; /**< \brief Max Motor Speed (0x6080)*/
    //UINT32 objProfileVelocity; /**< \brief Profile Velocity (0x6081)*/
    //UINT32 objProfileAcceleration; /**< \brief Profile Acceleration (0x6083)*/
    //UINT32 objProfileDeceleration; /**< \brief Profile Deceleration (0x6084)*/
    UINT32 objQuickStopDeclaration; /**< \brief Quick Stop Declaration (0x6085)*/
    TOBJ6091 objGearRatio; /**< \brief Gear Ratio (0x6091)*/
    TOBJ6093 objposition_factor; //0x6093
    TOBJ6094 objvelocity_encoder_factor; //0x6094
    INT8 objHomingMethod; /**< \brief Homing Method (0x6098)*/
    TOBJ6099 objHomingSpeeds; /**< \brief Homing Speeds (0x6099)*/
    UINT32 objHomingAcceleration; /**< \brief Homing Acceleration (0x609A)*/
    INT32 objPositionOffset; /**< \brief Position Offset (0x60B0)*/
    INT32 objVelocityOffset; /**< \brief Velocity Offset (0x60B1)*/
    INT16 objTorqueOffset; /**< \brief Torque Offset (0x60B2)*/
    UINT16 objTouchProbeFunction; /**< \brief Touch Probe Function (0x60B8)*/
    UINT16 objTouchProbeStatus; /**< \brief Touch Probe Status (0x60B9)*/
    INT32 objTouchProbePos1PosValue; /**< \brief Touch Probe Pos 1 Pos Value (0x60BA)*/
    INT32 objTouchProbeFallPos1PosValue; /**< \brief Touch Probe Pos 1 Pos Value (0x60BB)*/
    INT32 objTouchProbePos2PosValue; /**< \brief Touch probe Pos 2 Pos Value (0x60BC)*/
    INT32 objTouchProbeFallPos2PosValue; /**< \brief Touch probe Pos 2 Pos Value (0x60BD)*/
/* END additive content from cia402appl_old.h */
    TOBJ60C2 objInterpolationTimePeriod; /**< \brief Interpolation Time Period (0x60C2)*/

    //INT32 objFollowingErrorActualValue; /**< \brief Following Error Actual Value (0x60F4)*/
    //UINT32 objDigitalInputs; /**< \brief Digital Inputs (0x60FD)*/
    //TOBJ60FE objDigitalOutputs; /**< \brief Digital Outputs (0x60FE)*/
    INT32 objTargetVelocity; /**< \brief Target Velocity (0x60FF)*/
    
    INT32  ObjPositionActualValueSec;
    
    INT16 objMotorType; /**< \brief Motor Type (0x6402)*/
    UINT32 objSupportedDriveModes; /**< \brief Supported Drive Modes (0x6502)*/

    
    
    TOBJE000 objPointPos; /**< \brief Homing Speeds (0xE000)*/

    //TOB5FFF sCommObjectassign;

}OBJ_STRUCT_PACKED_END
CiA402Objects;



#define CIA402_OBJECTS_SIZE     SIZEOF(CiA402Objects) /**< \brief Size of CiA402 object structure*/


/** \brief Data structure to handle an Cia402 axis*/
typedef struct
{
    BOOL        bAxisIsActive; /**< \brief Indicates if active is active*/
//    BOOL        bBrakeApplied; /**< \brief Motor break is applied*/
//    BOOL        bLowLevelPowerApplied; /**< \brief Low Level Power applied*/
//    BOOL        bHighLevelPowerApplied; /**< \brief High Level Power applied*/
//    BOOL        bAxisFunctionEnabled; /**< \brief Axis functions enabled*/
    //BOOL        bConfigurationAllowed; /**< \brief Configuration allowed*/

    UINT16      u16AxisNum; /**< \brief Axis Number*/
    //UINT16      i16State; /**< \brief Axis state*/
    //UINT16      u16PendingOptionCode; /**< \brief Pending operation code*/
    //double      fCurPosition; /**< \brief Current position within control loop*/
    UINT32      u32CycleTime; /**< \brief Motion controller cycletime in us*/


    CiA402Objects        Objects; /**< \brief CiA402 Axis object variable*/
    TOBJECT OBJMEM        * ObjDic; /**< \brief Pointer to Axis specific object dictionary*/
}
TCiA402Axis, *pTCiA402Axis;
/** @}*/

#endif //_CIA402_H_
//////////////////////////////////////////////////////////////////////////////////头文件结束，以下都是变量定义或者全局变量声明

#ifdef _CiA402_
    #define PROTO
#else
    #define PROTO extern
#endif


#ifdef _CiA402_
/**
 * \addtogroup SmAssignObjects SyncManager Assignment Objects
 * @{
 */
/**
 * \brief Entry descriptions of SyncManager assign objects
 *
 * SubIndex0<br>
 * SubIndex1 (for all other entries the same description will be used (because the object code is ARRAY))
 */
#ifdef _CIA402_GS_OBJXML_SLOTS_
OBJCONST TSDOINFOENTRYDESC    OBJMEM asPDOAssignEntryDesc[] = {
   {DEFTYPE_UNSIGNED8, 0x08, (ACCESS_READ|ACCESS_WRITE_PREOP)},
   {DEFTYPE_UNSIGNED16, 0x10, (ACCESS_READ|ACCESS_WRITE_PREOP)}};
#else
OBJCONST TSDOINFOENTRYDESC    OBJMEM asPDOAssignEntryDesc[] = {
  {DEFTYPE_UNSIGNED8, 0x08, (ACCESS_READ|ACCESS_WRITE_PREOP)},
  {DEFTYPE_UNSIGNED16, 0x10, (ACCESS_READ|ACCESS_WRITE_PREOP)},
  {DEFTYPE_UNSIGNED16, 0x10, (ACCESS_READ|ACCESS_WRITE_PREOP)},
  {DEFTYPE_UNSIGNED16, 0x10, (ACCESS_READ|ACCESS_WRITE_PREOP)},
  {DEFTYPE_UNSIGNED16, 0x10, (ACCESS_READ|ACCESS_WRITE_PREOP)}};
#endif
/** @}*/
#endif //_CiA402_


/**
* \addtogroup PdoMappingObjects PDO Mapping Objects
* @{
*/
#ifdef _CiA402_


/**
* \addtogroup PdoMappingObjects PDO Mapping Objects
* @{
*/
/**
 * \brief Object 0x1600 (RxPDO) entry descriptions
 */
OBJCONST TSDOINFOENTRYDESC  OBJMEM asEntryDesc0x1600[] = {
  {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READWRITE }, /* Subindex 000 */
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 001*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 002*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 003*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 004*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 005*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 006*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 007*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 008*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 009*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}}; /* SubIndex 010*/

/**
 * \brief Object 0x1600 (RxPDO) object and entry names
 *
 * In this example no specific entry name is defined ("SubIndex xxx" is used)
 */
OBJCONST UCHAR OBJMEM aName0x1600[] = "RxPDO_0\000\377";

/**
 * \brief Object 0x1601 (RxPDO) entry descriptions
 *
 * SubIndex 0 <br>
 * SubIndex 1
*/
OBJCONST TSDOINFOENTRYDESC  OBJMEM asEntryDesc0x1601[] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READWRITE }, /* Subindex 000 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 001*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 002*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 003*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 004*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 005*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 006*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 007*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 008*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 009*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}}; /* SubIndex 010*/


/**
 * \brief Object 0x1601 (RxPDO) object and entry names
 *
 * In this example no specific entry name is defined ("SubIndex xxx" is used)
 */
OBJCONST UCHAR OBJMEM aName0x1601[] = "RxPDO_1\000\377";

/**
 * \brief Object 0x1602 (RxPDO) entry descriptions
 */
OBJCONST TSDOINFOENTRYDESC  OBJMEM asEntryDesc0x1602[] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READWRITE }, /* Subindex 000 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 001*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 002*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 003*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 004*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 005*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 006*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 007*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 008*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 009*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}}; /* SubIndex 010*/

/**
 * \brief Object 0x1602 (RxPDO) object and entry names
 *
 * In this example no specific entry name is defined ("SubIndex xxx" is used)
 */
OBJCONST UCHAR OBJMEM aName0x1602[] = "RxPDO_2\000\377";


/**
 * \brief Object 0x1603 (RxPDO) entry descriptions
 */
OBJCONST TSDOINFOENTRYDESC  OBJMEM asEntryDesc0x1603[] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READWRITE }, /* Subindex 000 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 001*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 002*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 003*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 004*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 005*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 006*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 007*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 008*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 009*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}}; /* SubIndex 010*/

/**
 * \brief Object 0x1603 (RxPDO) object and entry names
 *
 * In this example no specific entry name is defined ("SubIndex xxx" is used)
 */
OBJCONST UCHAR OBJMEM aName0x1603[] = "RxPDO_3\000\377";

OBJCONST TSDOINFOENTRYDESC  OBJMEM asEntryDesc0x1604[] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READWRITE }, /* Subindex 000 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 001*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 002*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 003*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 004*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 005*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 006*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 007*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 008*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 009*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}}; /* SubIndex 010*/


/**
 * \brief Object 0x1604 (RxPDO) object and entry names
 *
 * In this example no specific entry name is defined ("SubIndex xxx" is used)
 */
OBJCONST UCHAR OBJMEM aName0x1604[] = "RxPDO_4\000\377";

#endif //#ifdef _CiA402_




#ifdef _CiA402_
/**
 * \brief Object 0x1A00 (TxPDO) entry descriptions
 */
OBJCONST TSDOINFOENTRYDESC  OBJMEM asEntryDesc0x1A00[] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READWRITE }, /* Subindex 000 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 001*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 002*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 003*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 004*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 005*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 006*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 007*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 008*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 009*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}}; /* SubIndex 010*/

/**
 * \brief Object 0x1A00 (TxPDO) object and entry names
 *
 * In this example no specific entry name is defined ("SubIndex xxx" is used)
 */
OBJCONST UCHAR OBJMEM aName0x1A00[] = "TxPDO_0\000\377";


/**
 * \brief Object 0x1A01 (TxPDO) entry descriptions
 */
OBJCONST TSDOINFOENTRYDESC  OBJMEM asEntryDesc0x1A01[] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READWRITE }, /* Subindex 000 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 001*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 002*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 003*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 004*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 005*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 006*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 007*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 008*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 009*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}}; /* SubIndex 010*/

/**
 * \brief Object 0x1A01 (TxPDO) object and entry names
 *
 * In this example no specific entry name is defined ("SubIndex xxx" is used)
 */
OBJCONST UCHAR OBJMEM aName0x1A01[] = "TxPDO_1\000\377";


/**
 * \brief Object 0x1A02 (TxPDO) entry descriptions
 */
OBJCONST TSDOINFOENTRYDESC  OBJMEM asEntryDesc0x1A02[] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READWRITE }, /* Subindex 000 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 001*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 002*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 003*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 004*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 005*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 006*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 007*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 008*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 009*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}}; /* SubIndex 010*/

/**
 * \brief Object 0x1A02 (TxPDO) object and entry names
 *
 * In this example no specific entry name is defined ("SubIndex xxx" is used)
 */
OBJCONST UCHAR OBJMEM aName0x1A02[] = "TxPDO_2\000\377";


/**
 * \brief Object 0x1A03 (TxPDO) entry descriptions
 */
OBJCONST TSDOINFOENTRYDESC  OBJMEM asEntryDesc0x1A03[] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READWRITE }, /* Subindex 000 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 001*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 002*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 003*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 004*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 005*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 006*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 007*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 008*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 009*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}}; /* SubIndex 010*/

/**
 * \brief Object 0x1A03 (TxPDO) object and entry names
 *
 * In this example no specific entry name is defined ("SubIndex xxx" is used)
 */
OBJCONST UCHAR OBJMEM aName0x1A03[] = "TxPDO_3\000\377";
/** @}*/

OBJCONST TSDOINFOENTRYDESC  OBJMEM asEntryDesc0x1A04[] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READWRITE }, /* Subindex 000 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 001*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 002*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 003*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 004*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 005*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 006*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 007*/
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 008*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}, /* SubIndex 009*/
  {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}}; /* SubIndex 010*/


/**
 * \brief Object 0x1A04 (TxPDO) object and entry names
 *
 * In this example no specific entry name is defined ("SubIndex xxx" is used)
 */
OBJCONST UCHAR OBJMEM aName0x1A04[] = "TxPDO_4\000\377";


//zhang,dechong add object
/*  0x2100  */
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x2100[] = {
    {DEFTYPE_UNSIGNED8,  0x08, ACCESS_READ},      /* SubIndex 000: Highest SubIndex */
    {DEFTYPE_INTEGER32,  0x20, ACCESS_READWRITE,0x20210320}, /* SubIndex 001: Pressure_loop_kp */
    {DEFTYPE_INTEGER32,  0x20, ACCESS_READWRITE,0x20210420}, /* SubIndex 002: Pressure_loop_ki */
    {DEFTYPE_INTEGER32,  0x20, ACCESS_READWRITE,0x20210520}, /* SubIndex 003: Pressure_loop_kd */
    {DEFTYPE_INTEGER32,  0x20, ACCESS_READWRITE,0x20210620}, /* SubIndex 004: Pressure_loop_kd_fil */
    {DEFTYPE_INTEGER16,  0x10, ACCESS_READWRITE,0x20210210}, /* SubIndex 005: Pressure_loop_out_lim */
    {DEFTYPE_INTEGER32,  0x20, ACCESS_READWRITE,0x20011720}, /* SubIndex 006: Pressure_loop_fb_fil */
    {DEFTYPE_INTEGER32,  0x20, ACCESS_READWRITE,0x20210A20}, /* SubIndex 007: Pressure_loop_err_lim_A */
    {DEFTYPE_INTEGER32,  0x20, ACCESS_READWRITE,0x20210B20}, /* SubIndex 008: Pressure_loop_err_lim_B */
    {DEFTYPE_UNSIGNED16, 0x10, ACCESS_READWRITE,0x20210110}, /* SubIndex 009: Pressure_loop_mask */
    {DEFTYPE_INTEGER32,  0x20, ACCESS_READWRITE,0x20210920}, /* SubIndex 010: Pressure_loop_cmd_rmp_tf */
    {DEFTYPE_INTEGER32,  0x20, ACCESS_READWRITE,0x20210820}, /* SubIndex 011: Pressure_loop_cmd_lpf_tf */
    {DEFTYPE_INTEGER32,  0x20, ACCESS_READWRITE,0x20210C20}, /* SubIndex 012: Pressure_loop_acc_lpf_tf */
    {DEFTYPE_INTEGER32,  0x20, ACCESS_READWRITE,0x20210D20}  /* SubIndex 013: Pressure_loop_vel_lpf_tf */
};

OBJCONST UCHAR OBJMEM aName0x2100[] = "Pressure close loop";

/** @}*/
#endif //#ifdef _CiA402_

#ifdef _CiA402_
/**
 * \addtogroup CiA402Objects CiA402 Axis Objects
 * @{
 */

OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x1010[] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READ },
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}};

/**
 * \brief 0x1010 (Store Parameters) object and entry names
 */
OBJCONST UCHAR OBJMEM aName0x1010[] = "Store Parameters";

OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2000 = {
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READ,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x20240220,
};

/** \brief Object 0x2000 */
OBJCONST UCHAR OBJMEM aName0x2000[] = "Encoder Multiturn Value";


OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2001 = {
    .DataType=DEFTYPE_UNSIGNED8, 
    .BitLength=0x08, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x20240710,
};

/** \brief Object 0x2000 */
OBJCONST UCHAR OBJMEM aName0x2001[] = "Reset Encoder Alarm";



OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2002 = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x2002 */
OBJCONST UCHAR OBJMEM aName0x2002[] = "Set Compensate Home";


OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2003 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x2003*/
OBJCONST UCHAR OBJMEM aName0x2003[] = "Pos Compensate Switch";


OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2004 = {
    .DataType=DEFTYPE_UNSIGNED8, 
    .BitLength=0x08, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x2004 */
OBJCONST UCHAR OBJMEM aName0x2004[] = "Reset Encoder Multiturn";


/** \brief Object 0x2005 */
OBJCONST UCHAR OBJMEM aName0x2005[] = "Current Limit Value(io change)";

/** \brief Object 0x2005 (current limit) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2005 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

//0x2006
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2006 = {
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READ,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x20240120,
};

/** \brief Object 0x2006 */
OBJCONST UCHAR OBJMEM aName0x2006[] = "Encoder Singleturn Value";

OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x201D = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};
/** \brief Object 0x201D */
OBJCONST UCHAR OBJMEM aName0x201D[] = "Position Acceleration FF";

OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x201E = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31030B10,
};
/** \brief Object 0x201E */
OBJCONST UCHAR OBJMEM aName0x201E[] = "Pressure Following Window Time(torque control)";

OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x201F = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31030A20,
};
/** \brief Object 0x201F */
OBJCONST UCHAR OBJMEM aName0x201F[] = "Pressure Following Error Limit(torque control)";


OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2020 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};
/** \brief Object 0x201F */
OBJCONST UCHAR OBJMEM aName0x2020[] = "FallBack Position Error Limit(torque control)";


OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2021 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31011110,
};
/** \brief Object 0x201F */
OBJCONST UCHAR OBJMEM aName0x2021[] = "Current threshold judgment(torque control)";


OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x2022[] =
{
    /* SubIndex 0 */
    {
        .DataType=DEFTYPE_UNSIGNED8,
        .BitLength=8,
        .ObjAccess=ACCESS_READ,

        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },

    /* 0x01 编码器1 单圈偏置 */
    {
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=32,
        .ObjAccess=ACCESS_READWRITE,

        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x20200120
    },

    /* 0x02 编码器1 多圈偏置 */
    {
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=32,
        .ObjAccess=ACCESS_READWRITE,

        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
          .gl_obj_map=0x20200220
    },

    /* 0x03 编码器2 单圈偏置 */
    {
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=32,
        .ObjAccess=ACCESS_READWRITE,

        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
          .gl_obj_map=0x20200320
    },

    /* 0x04 编码器2 多圈偏置 */
    {
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=32,
        .ObjAccess=ACCESS_READWRITE,

        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
          .gl_obj_map=0x20200420
    },
};

OBJCONST UCHAR OBJMEM aName0x2022[] = "Encoder Parameter";


OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2023 = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};
/** \brief Object 0x2023*/
OBJCONST UCHAR OBJMEM aName0x2023[] = "Position Velocity FF";


OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x20A9 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READ,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x20A9 */
OBJCONST UCHAR OBJMEM aName0x20A9[] = "Phase Find Status";


OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x20AA = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x20AA */
OBJCONST UCHAR OBJMEM aName0x20AA[] = "External Start Home";


OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x20AB = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE|OBJACCESS_TXPDOMAPPING,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x20AB */
OBJCONST UCHAR OBJMEM aName0x20AB[] = "External Home Status";


OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x20AC = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x20AC */
OBJCONST UCHAR OBJMEM aName0x20AC[] = "dip switch";


/**< \brief Object 0x20AD (PCOMCNTRL1) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x20AD = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/**< \brief Object 0x20AD (PCOMCNTRL1) object name*/
OBJCONST UCHAR OBJMEM aName0x20AD[] = "Configures the Position Compare IO Output";

/**< \brief Object 0x20AE (PCOMSTS) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x20AE = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/**< \brief Object 0x20AE (PCOMSTS) object name*/
OBJCONST UCHAR OBJMEM aName0x20AE[] = "the Position Compare Status";

/** \brief Object 0x603F (Error Code) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x603F = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READ,

    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};
/** \brief Object 0x603F (Error Code) object name*/
OBJCONST UCHAR OBJMEM aName0x603F[] = "Error Code";



/* BEGIN additive content from cia402appl_old.h */

OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x20C7 = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READ,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};
/** \brief Object 0x2110*/
OBJCONST UCHAR OBJMEM aName0x20C7[] = "Motor Temperature";


OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2110 = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x21100110
};

/** \brief Object 0x2110*/
OBJCONST UCHAR OBJMEM aName0x2110[] = "usr mode";


/** \brief Object 0x2007 */
OBJCONST UCHAR OBJMEM aName0x2007[] = "Forward Current Limit Value";

/** \brief Object 0x2007 (current limit) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2007 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};


/** \brief Object 0x2008 */
OBJCONST UCHAR OBJMEM aName0x2008[] = "Negative Current Limit Value";

/** \brief Object 0x2008 (current limit) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2008 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x2009 */
OBJCONST UCHAR OBJMEM aName0x2009[] = "FallBack Position(torque control)";

/** \brief Object 0x2009 (FallBack Position) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2009 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31010420,
};

/** \brief Object 0x200A */
OBJCONST UCHAR OBJMEM aName0x200A[] = "Fast Forward Position(torque control)";

/** \brief Object 0x200A (Fast Forward Position) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x200A = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31010320,
};

/** \brief Object 0x200B */
OBJCONST UCHAR OBJMEM aName0x200B[] = "Speed Switching Position(torque control)";

/** \brief Object 0x200B (Speed Switching Position) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x200B = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31010220,
};

/** \brief Object 0x200C */
OBJCONST UCHAR OBJMEM aName0x200C[] = "Maximum Stroke Limit(torque control)";

/** \brief Object 0x200C (Maximum stroke limit) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x200C = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31010120,
};

/** \brief Object 0x200D */
OBJCONST UCHAR OBJMEM aName0x200D[] = "Fast forward/back into place window time(torque control)";

/** \brief Object 0x200D (Fast forward/back into place error limits) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x200D = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x200E */
OBJCONST UCHAR OBJMEM aName0x200E[] = "One Instruction Speed(torque control)";

/** \brief Object 0x200E (One Instruction Speed) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x200E = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31010620,
};

/** \brief Object 0x200F */
OBJCONST UCHAR OBJMEM aName0x200F[] = "Two Instruction Speed(torque control)";

/** \brief Object 0x200F (Two Instruction Speed) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x200F = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31010720,
};

/** \brief Object 0x2010 */
OBJCONST UCHAR OBJMEM aName0x2010[] = "Fast forward/rewind speed(torque control)";

/** \brief Object 0x2010 (Fast forward/rewind speed) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2010 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31010520,
};

/** \brief Object 0x2011 */
OBJCONST UCHAR OBJMEM aName0x2011[] = "Stop speed threshold(torque control)";

/** \brief Object 0x2011 (Stop speed threshold) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2011 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31010820,
};

/** \brief Object 0x2012 */
OBJCONST UCHAR OBJMEM aName0x2012[] = "Fast forward/rewind Acceleration(torque control)";

/** \brief Object 0x2012 (Fast forward/rewind Acceleration) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2012 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31010920,
};

/** \brief Object 0x2013 */
OBJCONST UCHAR OBJMEM aName0x2013[] = "Fast forward/rewind Deceleration(torque control)";

/** \brief Object 0x2013 (Fast forward/rewind Deceleration) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2013 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31010A20,
};

/** \brief Object 0x2014 */
OBJCONST UCHAR OBJMEM aName0x2014[] = "Torque Retention Time(torque control)";

/** \brief Object 0x2014 (Torque Retention Time entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2014 = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x2015 */
OBJCONST UCHAR OBJMEM aName0x2015[] = "Judgment Stop Time(torque control)";

/** \brief Object 0x2015 (Torque Retention Time entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2015 = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31010E10,
};

/** \brief Object 0x2016 (torque control) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2016 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x2016 (torque control) object name*/
OBJCONST UCHAR OBJMEM aName0x2016[] = "Craft ControlWord(torque control)";

/** \brief Object 0x2017 (torque control torque positive limit) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2017 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31010F10,
};

/** \brief Object 0x2017 (torque control) object name*/
OBJCONST UCHAR OBJMEM aName0x2017[] = "Torque Positive Limit(torque control)";

/** \brief Object 0x2018 (torque control torque negative limit) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2018 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31011010,
};

/** \brief Object 0x2018 (torque control) object name*/
OBJCONST UCHAR OBJMEM aName0x2018[] = "Torque Negative Limit(torque control)";

/** \brief Object 0x2019 */
OBJCONST UCHAR OBJMEM aName0x2019[] = "Position Trigger(torque control)";

/** \brief Object 0x2019 (FallBack Position) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2019 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x201A (craft work mode) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x201A = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x201A (craft work mode) object name*/
OBJCONST UCHAR OBJMEM aName0x201A[] = "Craft Work Mode(torque control)";


/** \brief Object 0x201B (Internal Pressure Feedback) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x201B = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x201B (Internal Pressure Feedback) object name*/
OBJCONST UCHAR OBJMEM aName0x201B[] = "Internal Pressure Feedback(torque control)";

/** \brief Object 0x201C (pressure feedback) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x201C = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31030920,
};

/** \brief Object 0x201C (pressure feedback) object name*/
OBJCONST UCHAR OBJMEM aName0x201C[] = "Closed-loop Pressure Feedback(torque control)";


/** \brief Object 0x2024 (Position Velocity FF(PDO)) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2024 = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x2024 (Position Velocity FF(PDO) object name*/
OBJCONST UCHAR OBJMEM aName0x2024[] = "Position Velocity FF(PDO)";

/** \brief Object 0x2025 */
OBJCONST UCHAR OBJMEM aName0x2025[] = "Acceleration(P2P)";

/** \brief Object 0x2025 (Acceleration(P2P)) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2025 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x2026 */
OBJCONST UCHAR OBJMEM aName0x2026[] = "Deceleration(P2P)";

/** \brief Object 0x2026 (Deceleration(P2P)) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2026 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x2027 */
OBJCONST UCHAR OBJMEM aName0x2027[] = "Velocity(P2P)";

/** \brief Object 0x2027 (Velocity(P2P)) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2027 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x2028 */
OBJCONST UCHAR OBJMEM aName0x2028[] = "Cmd List";

/** \brief Object 0x2028 (Cmd ListP2P)) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2028 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x2029 */
OBJCONST UCHAR OBJMEM aName0x2029[] = "Locked-rotor current limit (home)";

/** \brief Object 0x2029 (Crash current limit (home))*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2029 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x202A */
OBJCONST UCHAR OBJMEM aName0x202A[] = "Locked-rotor velocity stop hold time (home)";

/** \brief Object 0x202A (Crash current hold time)*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x202A = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x202B */
OBJCONST UCHAR OBJMEM aName0x202B[] = "Locked-rotor stop speed (home)";

/** \brief Object 0x202B (Crash velocity limit)*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x202B = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};


/** \brief Object 0x202C */
OBJCONST UCHAR OBJMEM aName0x202C[] = "RX Error Counter-IN";

/** \brief Object 0x202C (RX Error Counter-IN)*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x202C = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READ,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x202D */
OBJCONST UCHAR OBJMEM aName0x202D[] = "RX Error Counter-OUT";

/** \brief Object 0x202D (RX Error Counter-OUT)*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x202D = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READ,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x202E */
OBJCONST UCHAR OBJMEM aName0x202E[] = "Lost Link Counter";

/** \brief Object 0x202E (Lost Link Counter)*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x202E = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READ,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x202F */
OBJCONST UCHAR OBJMEM aName0x202F[] = "Closed-loop Pressure Cmd";

/** \brief Object 0x202F (press cmd)*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x202F = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31030320,
};

/** \brief Object 0x2036 */
OBJCONST UCHAR OBJMEM aName0x2036[] = "Closed-loop Pressure Max Pressure(torque control)";

/** \brief Object 0x2036*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2036 = {

    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31030110,
};


/** \brief Object 0x2037 */
OBJCONST UCHAR OBJMEM aName0x2037[] = "Closed-loop Pressure 1V-T-mg(torque control)";

/** \brief Object 0x2037*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2037 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31030220,

};


/** \brief Object 0x2038 */
OBJCONST UCHAR OBJMEM aName0x2038[] = "Closed-loop Pressure FeedBack k(torque control)";

/** \brief Object 0x2038 ()*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2038 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31050220,
};


/** \brief Object 0x2039 */
OBJCONST UCHAR OBJMEM aName0x2039[] = "Closed-loop Pressure Error limit in place (torque control)";

/** \brief Object 0x2039 ()*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2039 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31040220,

};

/** \brief Object 0x203A */
OBJCONST UCHAR OBJMEM aName0x203A[] = "Torque Retention Long Time(torque control)";

/** \brief Object 0x203A ()*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x203A = {
.DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31010D20,
};

/** \brief Object 0x203D */
OBJCONST UCHAR OBJMEM aName0x203D[] = "Openloop Compensation Pressure Control Cmd Offset(torque control)";
/** \brief Object 0x203D ()*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x203D = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31030620,
};

/** \brief Object 0x2042 */
OBJCONST UCHAR OBJMEM aName0x2042[] = "Judge stop pressure(torque control)";
/** \brief Object 0x2042 ()*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2042 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31030C10,
};


/** \brief Object 0x204D */
OBJCONST UCHAR OBJMEM aName0x204D[] = "Number of open-loop compensation table points(torque control)";
/** \brief Object 0x204D ()*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x204D = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x24030110,
};

/** \brief Object 0x204E */
OBJCONST UCHAR OBJMEM aName0x204E[] = "Open-loop force control compensates for position offset(torque control)";
/** \brief Object 0x204E ()*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x204E = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x24030220,
};

OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x3000 = {
  .DataType=DEFTYPE_INTEGER32,//DEFTYPE_REAL32, 
  .BitLength=0x20, 
  .ObjAccess=ACCESS_READWRITE,
  
  .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
  .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
  .operaton_method=OBJECT_OPERATION_METHOD_A,
  .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
  .gl_obj_map=0x20620110
};


/** \brief Object 0x20C8 */
OBJCONST UCHAR OBJMEM aName0x3000[] = "The Position Controller Gain";


OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x3001 = {
  .DataType=DEFTYPE_INTEGER32,//DEFTYPE_REAL32,
  .BitLength=0x20, 
  .ObjAccess=ACCESS_READWRITE,
  
  .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
  .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
  .operaton_method=OBJECT_OPERATION_METHOD_A,
  .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
  .gl_obj_map=0x20600110 
};


/** \brief Object 0x3001 */
OBJCONST UCHAR OBJMEM aName0x3001[] = "The Velocity Controller Gain";


OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x3002 = {
  .DataType=DEFTYPE_INTEGER32,//DEFTYPE_REAL32, 
  .BitLength=0x20, 
  .ObjAccess=ACCESS_READWRITE,
  
  .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
  .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
  .operaton_method=OBJECT_OPERATION_METHOD_A,
  .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
  .gl_obj_map=0x20600210 
};

/** \brief Object 0x3002 */
OBJCONST UCHAR OBJMEM aName0x3002[] = "The Velocity Controller Integral Time";


OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x3003 = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};
/** \brief Object 0x3003 */
OBJCONST UCHAR OBJMEM aName0x3003[] = "Gain Control";

/** \brief Object 0x3004 (Open-loop force control compensation table) object and entry names*/
OBJCONST UCHAR OBJMEM aName0x3004[] = "Open-loop force control compensation table";

#define ENTRY_0x3004(subidx)                                      \
    {                                                             \
      .DataType=DEFTYPE_INTEGER16,                                \
      .BitLength=0x10,                                            \
      .ObjAccess=(ACCESS_READWRITE),                              \
                                                                  \
      .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,             \
      .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,                 \
      .operaton_method=OBJECT_OPERATION_METHOD_A,                 \
      .memory_method.all=OBJECT_MEMORY_METHOD_RAM,                \
      .local_pdo=OBJECT_PDO_MAP_REMOTE,                           \
      .gl_obj_map=(0x24040010u + ((subidx) << 8)),                \
    }

OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x3004[] = {
    {DEFTYPE_UNSIGNED8, 0x08, ACCESS_READ},

    ENTRY_0x3004(0x01),   // 1
    ENTRY_0x3004(0x02),   // 2
    ENTRY_0x3004(0x03),   // 3
    ENTRY_0x3004(0x04),   // 4
    ENTRY_0x3004(0x05),   // 5
    ENTRY_0x3004(0x06),   // 6
    ENTRY_0x3004(0x07),   // 7
    ENTRY_0x3004(0x08),   // 8
    ENTRY_0x3004(0x09),   // 9
    ENTRY_0x3004(0x0A),   // 10
    ENTRY_0x3004(0x0B),   // 11
    ENTRY_0x3004(0x0C),   // 12
    ENTRY_0x3004(0x0D),   // 13
    ENTRY_0x3004(0x0E),   // 14
    ENTRY_0x3004(0x0F),   // 15
    ENTRY_0x3004(0x10),   // 16

    ENTRY_0x3004(0x11),   // 17
    ENTRY_0x3004(0x12),   // 18
    ENTRY_0x3004(0x13),   // 19
    ENTRY_0x3004(0x14),   // 20
    ENTRY_0x3004(0x15),   // 21
    ENTRY_0x3004(0x16),   // 22
    ENTRY_0x3004(0x17),   // 23
    ENTRY_0x3004(0x18),   // 24
    ENTRY_0x3004(0x19),   // 25
    ENTRY_0x3004(0x1A),   // 26
    ENTRY_0x3004(0x1B),   // 27
    ENTRY_0x3004(0x1C),   // 28
    ENTRY_0x3004(0x1D),   // 29
    ENTRY_0x3004(0x1E),   // 30
    ENTRY_0x3004(0x1F),   // 31
    ENTRY_0x3004(0x20),   // 32

    ENTRY_0x3004(0x21),   // 33
    ENTRY_0x3004(0x22),   // 34
    ENTRY_0x3004(0x23),   // 35
    ENTRY_0x3004(0x24),   // 36
    ENTRY_0x3004(0x25),   // 37
    ENTRY_0x3004(0x26),   // 38
    ENTRY_0x3004(0x27),   // 39
    ENTRY_0x3004(0x28),   // 40
    ENTRY_0x3004(0x29),   // 41
    ENTRY_0x3004(0x2A),   // 42
    ENTRY_0x3004(0x2B),   // 43
    ENTRY_0x3004(0x2C),   // 44
    ENTRY_0x3004(0x2D),   // 45
    ENTRY_0x3004(0x2E),   // 46
    ENTRY_0x3004(0x2F),   // 47
    ENTRY_0x3004(0x30),   // 48

    ENTRY_0x3004(0x31),   // 49
    ENTRY_0x3004(0x32),   // 50
    ENTRY_0x3004(0x33),   // 51
    ENTRY_0x3004(0x34),   // 52
    ENTRY_0x3004(0x35),   // 53
    ENTRY_0x3004(0x36),   // 54
    ENTRY_0x3004(0x37),   // 55
    ENTRY_0x3004(0x38),   // 56
    ENTRY_0x3004(0x39),   // 57
    ENTRY_0x3004(0x3A),   // 58
    ENTRY_0x3004(0x3B),   // 59
    ENTRY_0x3004(0x3C),   // 60
    ENTRY_0x3004(0x3D),   // 61
    ENTRY_0x3004(0x3E),   // 62
    ENTRY_0x3004(0x3F),   // 63
    ENTRY_0x3004(0x40),   // 64

    ENTRY_0x3004(0x41),   // 65
    ENTRY_0x3004(0x42),   // 66
    ENTRY_0x3004(0x43),   // 67
    ENTRY_0x3004(0x44),   // 68
    ENTRY_0x3004(0x45),   // 69
    ENTRY_0x3004(0x46),   // 70
    ENTRY_0x3004(0x47),   // 71
    ENTRY_0x3004(0x48),   // 72
    ENTRY_0x3004(0x49),   // 73
    ENTRY_0x3004(0x4A),   // 74
    ENTRY_0x3004(0x4B),   // 75
    ENTRY_0x3004(0x4C),   // 76
    ENTRY_0x3004(0x4D),   // 77
    ENTRY_0x3004(0x4E),   // 78
    ENTRY_0x3004(0x4F),   // 79
    ENTRY_0x3004(0x50),   // 80

    ENTRY_0x3004(0x51),   // 81
    ENTRY_0x3004(0x52),   // 82
    ENTRY_0x3004(0x53),   // 83
    ENTRY_0x3004(0x54),   // 84
    ENTRY_0x3004(0x55),   // 85
    ENTRY_0x3004(0x56),   // 86
    ENTRY_0x3004(0x57),   // 87
    ENTRY_0x3004(0x58),   // 88
    ENTRY_0x3004(0x59),   // 89
    ENTRY_0x3004(0x5A),   // 90
    ENTRY_0x3004(0x5B),   // 91
    ENTRY_0x3004(0x5C),   // 92
    ENTRY_0x3004(0x5D),   // 93
    ENTRY_0x3004(0x5E),   // 94
    ENTRY_0x3004(0x5F),   // 95
    ENTRY_0x3004(0x60),   // 96

    ENTRY_0x3004(0x61),   // 97
    ENTRY_0x3004(0x62),   // 98
    ENTRY_0x3004(0x63),   // 99
    ENTRY_0x3004(0x64),   // 100
    ENTRY_0x3004(0x65),   // 101
    ENTRY_0x3004(0x66),   // 102
    ENTRY_0x3004(0x67),   // 103
    ENTRY_0x3004(0x68),   // 104
    ENTRY_0x3004(0x69),   // 105
    ENTRY_0x3004(0x6A),   // 106
    ENTRY_0x3004(0x6B),   // 107
    ENTRY_0x3004(0x6C),   // 108
    ENTRY_0x3004(0x6D),   // 109
    ENTRY_0x3004(0x6E),   // 110
    ENTRY_0x3004(0x6F),   // 111
    ENTRY_0x3004(0x70),   // 112

    ENTRY_0x3004(0x71),   // 113
    ENTRY_0x3004(0x72),   // 114
    ENTRY_0x3004(0x73),   // 115
    ENTRY_0x3004(0x74),   // 116
    ENTRY_0x3004(0x75),   // 117
    ENTRY_0x3004(0x76),   // 118
    ENTRY_0x3004(0x77),   // 119
    ENTRY_0x3004(0x78),   // 120
    ENTRY_0x3004(0x79),   // 121
    ENTRY_0x3004(0x7A),   // 122
    ENTRY_0x3004(0x7B),   // 123
    ENTRY_0x3004(0x7C),   // 124
    ENTRY_0x3004(0x7D),   // 125
    ENTRY_0x3004(0x7E),   // 126
    ENTRY_0x3004(0x7F),   // 127
    ENTRY_0x3004(0x80),   // 128
};


OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x3020 = {
  .DataType=DEFTYPE_INTEGER32,//DEFTYPE_REAL32, 
  .BitLength=0x20, 
  .ObjAccess=ACCESS_READWRITE,
  
  .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
  .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
  .operaton_method=OBJECT_OPERATION_METHOD_A,
  .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
  .gl_obj_map=0x31030720,
};
/** \brief Object 0x3020 */
OBJCONST UCHAR OBJMEM aName0x3020[] = "Closed-loop Pressure kp(torque control)";


OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x5000[] = {
    //0x00
    {
      .DataType=DEFTYPE_UNSIGNED8, 
      .BitLength=0x08, 
      .ObjAccess=ACCESS_READ
    },
   
    {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,
    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_FLASH,
    .gl_obj_map=0x50000110,
    },
    {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,
    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_FLASH,
    .gl_obj_map=0x50000210,
    },
};



/** \brief Object 0x5450 */
OBJCONST UCHAR OBJMEM aName0x5450[] = "Current Loop Parameters";

OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x5450[] =
{
   {DEFTYPE_UNSIGNED8,  0x08, ACCESS_READ},       /* SubIndex0 */

   {DEFTYPE_UNSIGNED16, 0x10, ACCESS_READWRITE},  /* 0x01 电流环滤波器开关 */
   {DEFTYPE_INTEGER16,  0x10, ACCESS_READWRITE},  /* 0x02 一阶低通滤波时间常数 */
   {DEFTYPE_INTEGER16,  0x10, ACCESS_READWRITE},  /* 0x03 电流环增益 */
   {DEFTYPE_INTEGER16,  0x10, ACCESS_READWRITE},  /* 0x04 电流环积分时间常数 */
   {DEFTYPE_UNSIGNED16, 0x10, ACCESS_READWRITE},  /* 0x05 弱磁使能 */
   {DEFTYPE_INTEGER16,  0x10, ACCESS_READWRITE},  /* 0x06 弱磁增益 */
   {DEFTYPE_INTEGER16,  0x10, ACCESS_READWRITE},  /* 0x07 弱磁积分时间常数 */
   {DEFTYPE_INTEGER16,  0x10, ACCESS_READWRITE},  /* 0x08 弱磁输出上限 */
   {DEFTYPE_INTEGER16,  0x10, ACCESS_READWRITE},  /* 0x09 弱磁输出下限 */
   {DEFTYPE_INTEGER16,  0x10, ACCESS_READWRITE},  /* 0x0A 电流环指令方向 */
   {DEFTYPE_UNSIGNED16, 0x10, ACCESS_READWRITE},  /* 0x0B 电流误差限制 */
   {DEFTYPE_INTEGER16,  0x10, ACCESS_READWRITE},  /* 0x0C 电流误差限制时间 */
   {
     .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READ,
    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_FLASH,
    .gl_obj_map=0x24030310,
   }   /* 0x0D 电流控制内部值 */
};



OBJCONST UCHAR OBJMEM aName0x5000[] = "HardWare Resource Region";

/** \brief Object 0x6040 (Controlword) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6040 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    
};

/** \brief Object 0x6040 (Controlword) object name*/
OBJCONST UCHAR OBJMEM aName0x6040[] = "Controlword";

/** \brief Object 0x6041 (Statusword) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6041 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    
};

/** \brief Object 0x6041 (Statusword) object name*/
OBJCONST UCHAR OBJMEM aName0x6041[] = "Statusword";

/** \brief Object 0x605A (Quickstop Option Code) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x605A = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x605A (Quickstop Option Code) object name*/
OBJCONST UCHAR OBJMEM aName0x605A[] = "Quickstop Option Code";

/** \brief Object 0x605B (Shutdown Option Code) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x605B = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x605B (Shutdown Option Code) object name*/
OBJCONST UCHAR OBJMEM aName0x605B[] = "Shutdown Option Code";

/** \brief Object 0x605C (Disable Operation Option Code) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x605C = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x605C (Disable Operation Option Code) object name*/
OBJCONST UCHAR OBJMEM aName0x605C[] = "Disable Operation Option Code";

/** \brief Object 0x605D (Halt Option Code) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x605D = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x605D (Halt Option Code) object name*/
OBJCONST UCHAR OBJMEM aName0x605D[] = "Halt Option Code";

/** \brief Object 0x605E (Fault Reaction Code) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x605E = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x605E (Fault Reaction Code) object name*/
OBJCONST UCHAR OBJMEM aName0x605E[] = "Fault Reaction Code";

/** \brief Object 0x6060 (Modes of Operation) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6060 = {
    .DataType=DEFTYPE_INTEGER8, 
    .BitLength=0x08, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    
};

/** \brief Object 0x6060 (Modes of Operation) object name*/
OBJCONST UCHAR OBJMEM aName0x6060[] = "Modes of Operation";

/** \brief Object 0x6061 (Modes of Operation Display) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6061 = {
    .DataType=DEFTYPE_INTEGER8, 
    .BitLength=0x08, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    
};

/** \brief Object 0x6061 (Modes of Operation Display) object name*/
OBJCONST UCHAR OBJMEM aName0x6061[] = "Modes of Operation Display";

/** \brief Object 0x6062 (Position Demand Value) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6062 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READ,

    
};

/** \brief Object 0x6062 (Position Demand Value) object name*/
OBJCONST UCHAR OBJMEM aName0x6062[] = "Position Demand Value";

/** \brief Object 0x6063 (Position Actual Internal Value) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6063 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READ,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x6063 (Position Actual Internal Value) object name*/
OBJCONST UCHAR OBJMEM aName0x6063[] = "Position Actual Internal Value";

/** \brief Object 0x6064 (Position Actual Value) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6064 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    
};

/** \brief Object 0x6064 (Position Actual Value) object name*/
OBJCONST UCHAR OBJMEM aName0x6064[] = "Position Actual Value";

/** \brief Object 0x6864 (Position Actual Value2) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6864 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    
};

/** \brief Object 0x6864 (Position Actual Value2) object name*/
OBJCONST UCHAR OBJMEM aName0x6864[] = "Position Actual Value 2";

/** \brief Object 0x6065 (Following error window) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6065 = {
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE),

    
};

/** \brief Object 0x6065 (Following error window) object name*/
OBJCONST UCHAR OBJMEM aName0x6065[] = "Following Error Window";

/** \brief Object 0x6066 (following_error_time_out) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6066 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x6066 (following_error_time_out) object name*/
OBJCONST UCHAR OBJMEM aName0x6066[] = "following_error_time_out";

/** \brief Object 0x6067 (Position Window) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6067 = {
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x6067 (Position Window) object name*/
OBJCONST UCHAR OBJMEM aName0x6067[] = "Position window";


/** \brief Object 0x6068 (position_window_time) object name*/
OBJCONST UCHAR OBJMEM aName0x6068[] = "position_window_time";

/** \brief Object 0x6068 (position_window_time) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6068 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x606C (Velocity Actual Value) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x606C = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    
};

/** \brief Object 0x606C (Velocity Actual Value) object name*/
OBJCONST UCHAR OBJMEM aName0x606C[] = "Velocity Actual Value";

/** \brief Object 0x606D (Velocity window) object name*/
OBJCONST UCHAR OBJMEM aName0x606D[] = "velocity window";

/** \brief Object 0x606d (Velocity window) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x606D = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x606E (Velocity window time) object name*/
OBJCONST UCHAR OBJMEM aName0x606E[] = "Velocity window time";

/** \brief Object 0x606E (Velocity window time) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x606E = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x606F (Velocity threshold) object name*/
OBJCONST UCHAR OBJMEM aName0x606F[] = "velocity threshold";

/** \brief Object 0x606F (Velocity threshold) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x606F = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x6070 (Velocity threshold time) object name*/
OBJCONST UCHAR OBJMEM aName0x6070[] = "Velocity threshold time";

/** \brief Object 0x6070 (Velocity threshold time) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6070 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x6071 (Target torque) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6071 = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING,

    
};

/** \brief Object 0x6071 (Target torque) object name*/
OBJCONST UCHAR OBJMEM aName0x6071[] = "Target torque";

/**< \brief Object 0x6072 (Max Torque) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6072 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE),

    
};

/**< \brief Object 0x6072 (Max Torque) object name*/
OBJCONST UCHAR OBJMEM aName0x6072[] = "Max Torque";


/**< \brief Object 0x6073 (Max Current) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6073 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/**< \brief Object 0x6073 (Max Current) object name*/
OBJCONST UCHAR OBJMEM aName0x6073[] = "Max Current";


/**< \brief Object 0x6075 (Motor rated current) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6075 = {
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/**< \brief Object 0x6075 (Motor rated current) object name*/
OBJCONST UCHAR OBJMEM aName0x6075[] = "Motor rated current";

/** \brief Object 0x6077 (Torque Actual Value) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6077 = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READ,

    
};

/** \brief Object 0x6077 (Torque Actual Value) object name*/
OBJCONST UCHAR OBJMEM aName0x6077[] = "Torque Actual Value";

/** \brief Object 0x607A (Target Position) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x607A = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    
};

/** \brief Object 0x607A (Target Position) object name*/
OBJCONST UCHAR OBJMEM aName0x607A[] = "Target Position";

/** \brief Object 0x607C (Home Offset) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x607C = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_FLASH,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x607C (Home Offset) object name*/
OBJCONST UCHAR OBJMEM aName0x607C[] = "Home Offset";

/**
 * \brief Object 0x607D (Software Position Limit) entry description
 *
 * Subindex 0<br>
 * Subindex 1 : Min Position range limit<br>
 * Subindex 2 : Max Position range limit
 */
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x607D[] = {
    {
        .DataType=DEFTYPE_UNSIGNED8, 
        .BitLength=0x08, 
        .ObjAccess=ACCESS_READ,
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=ACCESS_READWRITE,
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {DEFTYPE_INTEGER32, 0x20, ACCESS_READWRITE}};

/** \brief Object 0x607D (Software Position Limit) object and entry names*/
OBJCONST UCHAR OBJMEM aName0x607D[] = "Software Position Limit\000Min position limit\000Max position limit\000\377";

/** \brief Object 0x607F (Max profile velocity) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x607F = {
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x607F (Max Motor Speed) object name*/
OBJCONST UCHAR OBJMEM aName0x607F[] = "Max Profile Velocity";

/** \brief Object 0x6080 (Max Motor Speed) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6080 = {
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x6080 (Max Motor Speed) object name*/
OBJCONST UCHAR OBJMEM aName0x6080[] = "Max Motor Speed";

/** \brief Object 0x6081 (profile_velocity) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6081 = 
{
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),
    
    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x6081 (profile_velocity) object name*/
OBJCONST UCHAR OBJMEM aName0x6081[] = "profile_velocity";

/** \brief Object 0x6083 (Profile Acceleration) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6083 = {
  .DataType=DEFTYPE_UNSIGNED32, 
  .BitLength=0x20, 
  .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),
  .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
  .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
  .operaton_method=OBJECT_OPERATION_METHOD_A,
  .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
  .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x6083 (Profile Acceleration) object name*/
OBJCONST UCHAR OBJMEM aName0x6083[] = "Profile Acceleration";

/** \brief Object 0x6084 (Profile Deceleration) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6084 = {
  .DataType=DEFTYPE_UNSIGNED32, 
  .BitLength=0x20, 
  .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),
  
  .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
  .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
  .operaton_method=OBJECT_OPERATION_METHOD_A,
  .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
  .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x6084 (Profile Deceleration) object name*/
OBJCONST UCHAR OBJMEM aName0x6084[] = "Profile Deceleration";

/** \brief Object 0x6085 (Quickstop Declaration) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6085 = {
  .DataType=DEFTYPE_INTEGER32, 
  .BitLength=0x20,
  .ObjAccess=ACCESS_READWRITE
  
};

/** \brief Object 0x6085 (Quickstop Declaration) object name*/
OBJCONST UCHAR OBJMEM aName0x6085[] = "Quickstop Declaration";

/**
 * \brief Object 0x6091 (Gear ratio) entry description
 *
 * Subindex 0<br>
 * Subindex 1 : Motor revolutions<br>
 * Subindex 2 : Shaft revolutions
 */
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x6091[] = {
    {
        .DataType=DEFTYPE_UNSIGNED8, 
        .BitLength=0x08, 
        .ObjAccess=ACCESS_READ,
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_UNSIGNED32, 
        .BitLength=0x20, 
        .ObjAccess=ACCESS_READWRITE,
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}};

/** \brief Object 0x6091 (Gear ratio) object and entry names*/
OBJCONST UCHAR OBJMEM aName0x6091[] = "Gear ratio\000Motor revolutions\000Shaft revolutions\000\377";

/** \brief Object 0x6098 (Homing Method) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6098 = {
    .DataType=DEFTYPE_INTEGER8, 
    .BitLength=0x08, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_FLASH,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x6098 (Homing Method) object name*/
OBJCONST UCHAR OBJMEM aName0x6098[] = "Homing Method";



//6093

OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x6093[] = {
    {
        .DataType=DEFTYPE_UNSIGNED8, 
        .BitLength=0x08, 
        .ObjAccess=ACCESS_READ,
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_UNSIGNED32, 
        .BitLength=0x20, 
        .ObjAccess=ACCESS_READWRITE,
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}};

/** \brief Object 0x6093 (position_factor) object and entry names*/
OBJCONST UCHAR OBJMEM aName0x6093[] = "position_factor";


// 6094

OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x6094[] = {
    {
        .DataType=DEFTYPE_UNSIGNED8, 
        .BitLength=0x08, 
        .ObjAccess=ACCESS_READ,
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_UNSIGNED32, 
        .BitLength=0x20, 
        .ObjAccess=ACCESS_READWRITE,
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READWRITE}};

/** \brief Object 0x6094 (velocity_encoder_factor) object and entry names*/
OBJCONST UCHAR OBJMEM aName0x6094[] = "velocity_encoder_factor";



/**
 * \brief Object 0x6099 (Homing speeds) entry description
 * 
 * Subindex 0<br>
 * Subindex 1 : Speed during search for switch<br>
 * Subindex 2 : Speed during search for zero<br>
 */
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x6099[] = {
    {
      .DataType=DEFTYPE_UNSIGNED8, 
      .BitLength=0x08, 
      .ObjAccess=ACCESS_READ
    },
    {
      .DataType=DEFTYPE_UNSIGNED32, 
      .BitLength=0x20, 
      .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),
      
      .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_FLASH,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
        
    },
    {
      .DataType=DEFTYPE_UNSIGNED32, 
      .BitLength=0x20, 
      .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),
      
      .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_FLASH,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
    }

};

/** \brief Object 0x6099 (Homing speeds) object and entry names*/
OBJCONST UCHAR OBJMEM aName0x6099[] = "Homing speeds\001Speed during search for switch\002Speed during search for zero";

/** \brief Object 0x609A (Homing Acceleration) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x609A = {
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_FLASH,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x609A (Homing Acceleration) object name*/
OBJCONST UCHAR OBJMEM aName0x609A[] = "Homing Acceleration";

/**< \brief Object 0x60B0 (Position Offset) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60B0 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/**< \brief Object 0x60B0 (Position Offset) object name*/
OBJCONST UCHAR OBJMEM aName0x60B0[] = "Position Offset";

/**< \brief Object 0x60B1(Velocity Offset) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60B1 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/**< \brief Object 0x60B1(Velocity Offset) object name*/
OBJCONST UCHAR OBJMEM aName0x60B1[] = "Velocity Offset";

/**< \brief Object 0x60B2 (Torque Offset) entry description */
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60B2 = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/**< \brief Object 0x60B2 (Torque Offset) object name */
OBJCONST UCHAR OBJMEM aName0x60B2[] = "Torque Offset";

/**< \brief Object 0x60B8 (Touch Probe Function) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60B8 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/**< \brief Object 0x60B8 (Touch Probe Function) object name*/
OBJCONST UCHAR OBJMEM aName0x60B8[] = "Touch Probe Function";

/**< \brief Object 0x60B9 (Touch Probe Status) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60B9 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/**< \brief Object 0x60B9 (Touch Probe Status) object name*/
OBJCONST UCHAR OBJMEM aName0x60B9[] = "Touch Probe Status";

/**< \brief Object 0x60BA (Touch Probe Pos 1 Pos Value) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60BA = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/**< \brief Object 0x60BA (Touch Probe Pos 1 Pos Value) object name*/
OBJCONST UCHAR OBJMEM aName0x60BA[] = "Touch Probe1 RaisePos Value";

/**< \brief Object 0x60BB (Touch Probe NPos 1 Pos Value) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60BB = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/**< \brief Object 0x60BB (Touch Probe NPos 1 Pos Value) object name*/
OBJCONST UCHAR OBJMEM aName0x60BB[] = "Touch Probe1 FallPos Value";


/**< \brief Object 0x60BC (Touch Probe Pos 2 Pos Value) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60BC = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/**< \brief Object 0x60BC (Touch Probe Pos 2 Pos Value) object name*/
OBJCONST UCHAR OBJMEM aName0x60BC[] = "Touch Probe2 RaisePos Value";

/**< \brief Object 0x60BD (Touch Probe Pos 2 Pos Value) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60BD = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/**< \brief Object 0x60BD (Touch Probe Pos 2 Pos Value) object name*/
OBJCONST UCHAR OBJMEM aName0x60BD[] = "Touch Probe2 FallPos Value";

/**
 * \brief Object 0x60C2 (Interpolation Time Period) entry description
 *
 * Subindex 0<br>
 * Subindex 1 : Interpolation time period value<br>
 * Subindex 2 : Interpolation time index
 */
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x60C2[] = {
    {
        .DataType=DEFTYPE_UNSIGNED8, 
        .BitLength=0x08, 
        .ObjAccess=ACCESS_READ,
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_UNSIGNED8, 
        .BitLength=0x08, 
        .ObjAccess=ACCESS_READWRITE,
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {DEFTYPE_INTEGER8, 0x08, ACCESS_READWRITE}};

/** \brief Object 0x60C2 (Interpolation Time Period) object and entry names*/
OBJCONST UCHAR OBJMEM aName0x60C2[] = "Interpolation Time Period\000Interpolation period \000Interpolation Index\000\377";

/**< \brief Object 0x60E0 (Positive Torque Limit Value) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60E0 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/**< \brief Object 0x60E0 (Positive Torque Limit Value) object name*/
OBJCONST UCHAR OBJMEM aName0x60E0[] = "Positive Torque Limit Value";

/**< \brief Object 0x60E1 (Negative Torque Limit Value ) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60E1 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/**< \brief Object 0x60E1 (Negative Torque Limit Value ) object name*/
OBJCONST UCHAR OBJMEM aName0x60E1[] = "Negative Torque Limit Value";

/**< \brief Object 0x60F4 (Following Error Actual Value) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60F4 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_TXPDOMAPPING),

    
};

/**< \brief Object 0x60F4 (Following Error Actual Value) object name*/
OBJCONST UCHAR OBJMEM aName0x60F4[] = "Following Error Actual Value";

/**< \brief Object 0x60FD (Digital Inputs) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60FD = {
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    
};

/**< \brief Object 0x60FD (Digital Inputs) object name*/
OBJCONST UCHAR OBJMEM aName0x60FD[] = "Digital Inputs";



///0x60FE
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x60FE[] = {
    {
        .DataType=DEFTYPE_UNSIGNED8, 
        .BitLength=0x08, 
        .ObjAccess=ACCESS_READ,
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_UNSIGNED32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {DEFTYPE_UNSIGNED32, 0x20, (ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING)}};

OBJCONST UCHAR OBJMEM aName0x60FE[] = "OUT_IO\000Physical outputs\000Bit mask\000\377";

/** \brief Object 0x60FF (Target Velocity) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60FF = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    
};

/** \brief Object 0x61F2 (Position Actual Value2) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x61F2 = {DEFTYPE_INTEGER32, 0x20, (ACCESS_READ|OBJACCESS_TXPDOMAPPING)};

/** \brief Object 0x61F2 (Position Actual Value2) object name*/
OBJCONST UCHAR OBJMEM aName0x61F2[] = "Position Actual Value 2";


/** \brief Object 0x60FF (Target Velocity) object name*/
OBJCONST UCHAR OBJMEM aName0x60FF[] = "Target Velocity";

/** \brief Object 0x6402 (Motor type) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6402 = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x6402 (Motor type) object name*/
OBJCONST UCHAR OBJMEM aName0x6402[] = "Motor Type";

/** \brief Object 0x6502 (Supported Drive Modes) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6502 = {
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READ,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/** \brief Object 0x6502 (Supported Drive Modes) object name*/
OBJCONST UCHAR OBJMEM aName0x6502[] = "Supported Drive Modes";
/** @}*/

OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0xE000[] = {
    {
        .DataType=DEFTYPE_UNSIGNED8, 
        .BitLength=0x08, 
        .ObjAccess=ACCESS_READ,
    
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },      //0
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },      //16
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },      //16
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },      //16
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    },
    {
        .DataType=DEFTYPE_INTEGER32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE
    }
};

/** \brief Object 0xE000 (IO Points) object and entry names*/
OBJCONST UCHAR OBJMEM aName0xE000[] = "io point pos";

#endif //_CiA402_

/**
 * \addtogroup SmAssignObjects SyncManager Assignment Objects
 * @{
 */

#ifdef _CiA402_
/**
 * \brief 0x1C12 (SyncManager 2 assignment) object name 
 * 
 * No entry names defined because the object code is ARRAY and all entry names are "SubIndex 000"
 */
OBJCONST UCHAR OBJMEM aName0x1C12[] = "RxPDO assign";
#endif

/**
 * \brief 0x1C12 (SyncManager 2 assignment) variable to handle object data
 * 
 * SubIndex 0 : 1<br>
 * SubIndex 1 : 0x1601
 */
PROTO TOBJ1C12 sRxPDOassign
#ifdef _CiA402_
= {4,{0x1600,0x1601,0x1602,0x1603}}
#endif
;

#ifdef _CiA402_
/**
 * \brief 0x1C13 (SyncManager 3 assignment) object name 
 * 
 * No entry names defined because the object code is ARRAY and all entry names are "SubIndex 000"
 */
OBJCONST UCHAR OBJMEM aName0x1C13[] = "TxPDO assign";
#endif //#ifdef _CiA402_


/**
 * \brief 0x1C13 (SyncManager 3 assignment) variable to handle object data
 * 
 * SubIndex 0 : 1<br>
 * SubIndex 1 : 0x1A00
 */
PROTO TOBJ1C13 sTxPDOassign
#ifdef _CiA402_
= {4,{0x1A00,0x1A01,0x1A02,0x1A03}}
#endif
;
/** @}*/


/**
 * \addtogroup ProcessDataObjects Process data objects
 * 
 * Including the following objects:<br>
 * 0x6000 : 32bit input counter (unsigned)<br>
 * 0x7010 : 32bit output counter (unsigned)
 * @{
 */

#ifdef _CiA402_
/**
 * \brief Object 0x6000 (input counter) entry description
 *
 * This object is a variable so only one entry is defined
 */
OBJCONST TSDOINFOENTRYDESC    OBJMEM EntryDesc0x6000 = {
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READ | OBJACCESS_TXPDOMAPPING,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};


/** \brief Object 0x6000 (input counter) name*/
OBJCONST UCHAR OBJMEM aName0x6000[] = "InputCounter";
#endif //#ifdef _OBJD_


/** \brief Object 0x6000 (input counter) variable*/
PROTO UINT32 InputCounter
#ifdef _CiA402_
= 0x0
#endif
;


#ifdef _CiA402_
/**
 * \brief Object 0x7010 (output counter) entry description
 *
 * This object is a variable so only one entry is defined
 */
OBJCONST TSDOINFOENTRYDESC    OBJMEM EntryDesc0x7010 = {
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};


/** \brief Object 0x7010 (output counter) name*/
OBJCONST UCHAR OBJMEM aName0x7010[] = "OutputCounter";



 /** \brief Object 0x7010 (output counter) variable*/
PROTO UINT32 OutputCounter
#ifdef _CiA402_
= 0x0
#endif
;
/** @}*/



/**
* \brief 0xF000 (Modular Device Profile) variable to handle the object data
*
* SubIndex 0
* SubIndex 1 (Module Index distance) : 0x800
* SubIndex 2 (Maximum number of Modules) : 0
*/
/******************************************************************************
*                    Object 0xF000
******************************************************************************/
PROTO TOBJF000 sModulardeviceprofile
#ifdef _CiA402_
= {2, 0x800, MAX_AXES}
#endif
;


/**
*\brief 0xF010 (Module profile list) variable to handle object data
*
* SubIndex 0 : 0
*/
PROTO TOBJF010 sModulelist
#ifdef _CiA402_
= {1,{DEVICE_PROFILE_TYPE}}
#endif
;
/** @}*/

/**
 * \brief Object 0xF030 (Configured Module List) variable to handle object data
 *
 * SubIndex 0 : 1<br>
 * SubIndex 1 : CSP Module is set by default<br>
 * SubIndex 2 : 0
 */
PROTO TOBJF030 sConfiguredModuleIdentList
#ifdef _CiA402_
= {0x01,{0x219800}}
#endif
;

/**
 * \brief Object 0xF050 (Detected Module List) variable to handle object data
 *
 * SubIndex 0 : 1<br>
 * SubIndex 1 : csp Module is set by default<br>
 * SubIndex 2 : 0
 */
PROTO TOBJF050 sDetectedModuleIdentList
#ifdef _CiA402_
 = {0x01,{0x219800}}
#endif
;
/** @}*/
#endif //#ifdef _CiA402_

/**
 * \addtogroup CiA402Objects CiA402 Axis Objects
 * @{
 */
/**
 * \brief Axis objects default values
 *
 */
PROTO CiA402Objects DefCiA402ObjectValues
#ifdef _CiA402_
= {
#ifdef  _CIA402_GS_OBJXML_SLOTS_
/*TOBJ1600*/{ENTRIES_1600, {0x60400010, 0x607A0020,0x60FF0020,0x60830020,0x60840020,0x60FE0120}},
/*TOBJ1601*/{ENTRIES_1601, {0x60400010, 0x607A0020,0x607C0020,0x60980008,0x60990120,0x60990220,0x609A0020,0x60FE0120}},
/*TOBJ1602*/{ENTRIES_1602, {0x60400010, 0x607A0020,0x60FE0120}},
/*TOBJ1603*/{ENTRIES_1603, {0x60400010, 0x607A0020,0x60FF0020,0x60FE0120}},
/*TOBJ1604*/{ENTRIES_1604, {0x60400010, 0x60B20010,0x60710010,0x607A0020,0x60600008,0x60FE0120}},

/*TOBJ1A00*/{ENTRIES_1A00, {0x603F0010,0x60410010,0x60610008, 0x60640020,0x606C0020,0x60FD0020}},
/*TOBJ1A01*/{ENTRIES_1A01, {0x603F0010,0x60410010,0x60610008, 0x60640020,0x606C0020,0x60FD0020}},
/*TOBJ1A02*/{ENTRIES_1A02, {0x603F0010,0x60410010,0x60610008, 0x60640020,0x606C0020,0x60FD0020}},
/*TOBJ1A03*/{ENTRIES_1A03, {0x603F0010,0x60410010,0x60610008, 0x60640020,0x606C0020,0x60FD0020}},
/*TOBJ1A04*/{ENTRIES_1A04, {0x603F0010,0x60410010,0x60770010, 0x60640020,0x606C0020,0x60610008,0x60FD0020}},
#else
  /*TOBJ1600*/{ENTRIES_1600, {0x60400010, 0x607A0020}},
/*TOBJ1601*/{ENTRIES_1601, {0x60FF0020, 0x60600008}},
/*TOBJ1602*/{ENTRIES_1602, {0x60B20010, 0x60710010}},
/*TOBJ1603*/{ENTRIES_1603, {0x60FE0120}},
/*TOBJ1604*/{ENTRIES_1604, {0}},

/*TOBJ1A00*/{ENTRIES_1A00, {0x60410010,0x60640020}},
/*TOBJ1A01*/{ENTRIES_1A01, {0x606C0020,0x60770010}},
/*TOBJ1A02*/{ENTRIES_1A02, {0x603F0010,0x60610008}},
/*TOBJ1A03*/{ENTRIES_1A03, {0x60FD0020}},
/*TOBJ1A04*/{ENTRIES_1A04, {0}},
#endif

{2,{0}},
//0x0,/*0x2000*/
0x0,/*2001*/
0x0,/*2002*/
0x0,/*2003*/
0x0,/*2004*/
0x0,/*2005*/
0x0,/*2007*/
0x0,/*2008*/
0x0,/*2009*/
0x0,/*200A*/
0x0,/*200B*/
0x0,/*200C*/
0x0,/*200D*/
0x0,/*200E*/
0x0,/*200F*/
0x0,/*2010*/
0x0,/*2011*/
0x0,/*2012*/
0x0,/*2013*/
0x0,/*2014*/
0x0,/*2015*/
0x0,/*2017*/
0x0,/*2018*/
0x0,/*2019*/
0x0,/*201C*/
0x64,//201D
0x0,//201E
0x0,//201F
0x0,//2020
0x0,//2021
0x64,//2023
0x0,//2025
0x0,//2026
0x0,//2027
0x0,//2028
0x0,//2029
0x0,//202A
0x0,//202B
0x0,//202F
0x0,/*20A9*/
0xF0,/*20AC*/
0x0,/*20C7*/
0x0,//20C8
0x0,//20C9
0x0,//20CA
0x0,/*(UINT16) Error Code 0x603F*/
0x0,/*(UINT16) Controlword 0x6040*/
0x0,/*(UINT16) Statusword 0x6041*/
0x2,/*(INT16) Quickstop Option Code 0x605A*/
DISABLE_DRIVE,/*(INT16) Shutdown Option Code 0x605B*/
SLOW_DOWN_RAMP,/*(INT16) Disable Operation Option Code 0x605C*/
//0x0,/*(INT16) Halt Option Code 0x605D*/
QUICKSTOP_RAMP,/*(INT16) Fault Reaction Code 0x605E*/
0x0,/*(INT8) Modes of Operation 0x6060*/
0x0,/*(INT8) Modes of Operation Display 0x6061*/
0x0,/*(INT32) Position Demand Value 0x6062*/
0x0,/*(INT32) Position Actual Internal Value 0x6063*/
0x0,/*(INT32) Position Actual Value 0x6064*/
0x0,/*(UINT32) Following Error Window 0x6065*/
0xa,/*(UINT16) following_error_time_out 0x6066*/
0x0,/*(UINT32) Position Window 0x6067*/
0xa,/*(UINT16) position_window_time 0x6068*/
0x0,/*(INT32) Velocity Actual Value 0x606C*/
0x0,//0x6071
0x0,/*606D*/
0x0,/*606E*/
0x0,/*606F*/
0x0,/*6070*/
0x0,/*(UINT16) Max Torque 0x6072*/
0x64,/*6073*/
0x0,/*6075*/
0x0,/*(INT16) Torque Actual Value 0x6077*/
0x0,/*(INT32) Target Position 0x607A*/
0x0,/*(INT32) Home Offset 0x607C*/
{2,0x88CA6C00,0x77359400},/*TOBJ607D Software Position Limit (minLimit: -2000000000 / maxLimit: 2000000000)*/
0x0,/*(UINT32) Max Profile Velocity 0x607F*/
2000,/*(UINT32) Max Motor Speed 0x6080*/
//0x0,/*(UINT32) Profile Velocity 0x6081*/
//0x0,/*(UINT32) Profile Acceleration 0x6083*/
//0x0,/*(UINT32) Profile Deceleration 0x6084*/
0x0,/*(UINT32) Quick Stop Declaration 0x6085*/
{2,0x1,0x1},/*TOBJ6091 Gear Ratio (Motor revolutions: 0 / Shaft revolutions: 0)*/
{2,0x1,0x1},/*0x6093*/
{2,0x1,0x1},/*0x6094*/
0x0,/*(Int8) Homing Method (0x6098)*/
{2,0x0,0x0},/*TOBJ6099 Homing Speeds (Speed during search for switch: 0 / Speed during search for zero: 0)*/
0x0,/*(Uint32) Homing Acceleration 0x609A*/
0x0,/*(INT32) Position Offset 0x60B0*/
0x0,/*(INT32) Velocity Offset 0x60B1*/
0x0,/*(INT32) Torque Offset 0x60B2*/
0x0,/*(UINT16) Touch Probe Function 0x60B8*/
0x0,/*(UINT16) Touch Probe Status 0x60B9*/
0x0,/*(INT32) Touch Probe RaisePos 1 Pos Value 0x60BA*/
0x0,/*(INT32) Touch Probe FallPos 1 Pos Value 0x60BB*/
0x0,/*(INT32) Touch Probe RaisePos 2 Pos Value 0x60BC*/
0x0,/*(INT32) Touch Probe FallPos 2 Pos Value 0x60BD*/
{2,1,-3},/*TOBJ60C2 Interpolation Time Period*/
//0x0,/*(UINT16) Positive Torque Limit Value 0x60E0*/
//0x0,/*(UINT16) Negative Torque Limit Value 0x60E1*/
//0x0,/*(INT32) Following Error Actual Value 0x60F4*/
//0x0,/*(UINT32) Digital Inputs 0x60FD*/
//{2,0x0,0x0},/*TOBJ60FE*/
0x0,/*(INT32) Target Velocity 0x60FF*/
0x0,//0x61F2
0x0,/*(INT16) Motor Type 0x6402*/
0x1dd,/*(UINT32) Supported Drive Modes 0x6502*/
//{COMM_OBJECT_SUM,0x0,0x0}///0x5FFF
{OBJ_POINT_POS_SUM-1,0x0,0x0},//0xE000  //这里小心了，由于初始化的变量没列全，所以没有完全初始化完，如果在这后面添加其它变量的初始化的话，得列全了。
}
#endif
;
/** @}*/



PROTO UINT8 Write0xF030( UINT16 index, UINT8 subindex, UINT32 dataSize, UINT16 MBXMEM * pData, UINT8 bCompleteAccess );

#ifdef _CiA402_
/**
 * \addtogroup DeviceParaObjects Device Parameter Objects
 * @{
 */
/**
 * \brief Object 0xF000 (Modular Device Profile) entry description
 *
 * Subindex 000 <br>
 * SubIndex 001: Module index distance<br>
 * SubIndex 002: Maximum number of modules
 */
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0xF000[3] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READ },
   {DEFTYPE_UNSIGNED16, 0x10, ACCESS_READ},
   {DEFTYPE_UNSIGNED16, 0x10, ACCESS_READ}};

/** \brief Object 0xF000 (Modular Device Profile) object and entry names*/
OBJCONST UCHAR OBJMEM aName0xF000[] = "Modular device profile\000Module index distance\000Maximum number of modules\000\377";

/**
 * \brief 0xF010 (Module profile list) entry descriptions
 *
 * Subindex 0<br>
 * SubIndex x
 * (x > 0)
 */
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0xF010[3] = {
   {DEFTYPE_UNSIGNED8, 0x08, ACCESS_READ},
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ},
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}};

/**
 * \brief 0xF010 (Module profile list) object name
 *
 * no entry names defined because the object is an array (for every entry > 0 "SubIndex xxx" is returned)
 */
OBJCONST UCHAR OBJMEM aName0xF010[] = "Module profile list";

/**
 * \brief 0xF030 (Configured Modules Ident) entry descriptions
 *
 * Subindex 0<br>
 * SubIndex x
 * (x > 0)
 */
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0xF030[3] = {
   {DEFTYPE_UNSIGNED8, 0x08, (ACCESS_READ|ACCESS_WRITE_PREOP)},
   {DEFTYPE_UNSIGNED32, 0x20, (ACCESS_READ|ACCESS_WRITE_PREOP)},
   {DEFTYPE_UNSIGNED32, 0x20, (ACCESS_READ|ACCESS_WRITE_PREOP)}};

/**
 * \brief 0xF030 (Configured Modules Ident) object name
 *
 * no entry names defined because the object is an array (for every entry > 0 "SubIndex xxx" is returned)
 */
OBJCONST UCHAR OBJMEM aName0xF030[] = "Configured module Ident list";


/**
 * \brief 0xF050 (Module detected list) entry descriptions
 *
 * Subindex 0<br>
 * SubIndex x
 * (x > 0)
 */
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0xF050[] = {
   {DEFTYPE_UNSIGNED8, 0x08, ACCESS_READ},
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ},
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}};


/**
 * \brief 0xF050 (Module detected list) object name
 *
 * no entry names defined because the object is an array (for every entry > 0 "SubIndex xxx" is returned)
 */
OBJCONST UCHAR OBJMEM aName0xF050[] = "Module detected list";
/** @}*/

#endif




/**
 * \brief Object dictionary related to the Sample Application
 *
 * For every application related object an object description is added to the dictionary
 */
/*if _PIC18 is enabled the object dictionary is fixed defined in coeappl.c*/
PROTO TOBJECT    OBJMEM ApplicationObjDic[]
#ifdef _CiA402_
={
   /* Object 0x1C12 */
   {NULL,NULL, 0x1C12, {DEFTYPE_UNSIGNED16, MAX_DYN_PDOOBJ | (OBJCODE_ARR << 8)}, asPDOAssignEntryDesc, aName0x1C12, &sRxPDOassign, NULL, NULL, 0x0000 },
    /* Object 0x1C13 */
   {NULL,NULL, 0x1C13, {DEFTYPE_UNSIGNED16, MAX_DYN_PDOOBJ | (OBJCODE_ARR << 8)}, asPDOAssignEntryDesc, aName0x1C13, &sTxPDOassign, NULL, NULL, 0x0000 },
   /* Object 0x6000 */
   {NULL,NULL, 0x6000, {DEFTYPE_UNSIGNED32, 0 | (OBJCODE_VAR << 8)}, &EntryDesc0x6000, aName0x6000, &InputCounter, NULL, NULL, 0x0000 },
   /* Object 0x7010 */
   {NULL,NULL, 0x7010, {DEFTYPE_UNSIGNED32, 0 | (OBJCODE_VAR << 8)}, &EntryDesc0x7010, aName0x7010, &OutputCounter, NULL, NULL, 0x0000 },
   /* Object 0xF000 */
   { NULL,NULL,   0xF000,{ DEFTYPE_RECORD, 2 | (OBJCODE_REC << 8) }, asEntryDesc0xF000, aName0xF000, &sModulardeviceprofile, NULL, NULL, 0x0000 },
   /* Object 0xF010 */
   { NULL,NULL,   0xF010,{ DEFTYPE_UNSIGNED32, MAX_AXES | (OBJCODE_ARR << 8) }, asEntryDesc0xF010, aName0xF010, &sModulelist, NULL, NULL, 0x0000 },
   /* Object 0xF030 */
   {NULL,NULL, 0xF030, {DEFTYPE_UNSIGNED32, MAX_AXES | (OBJCODE_ARR << 8)}, asEntryDesc0xF030, aName0xF030, &sConfiguredModuleIdentList, NULL, Write0xF030, 0x0000 },
   /* Object 0xF050 */
   {NULL,NULL, 0xF050, {DEFTYPE_UNSIGNED32, MAX_AXES | (OBJCODE_ARR << 8)}, asEntryDesc0xF050, aName0xF050, &sDetectedModuleIdentList, NULL, NULL, 0x0000 },
   {NULL,NULL, 0xFFFF, {0, 0}, NULL, NULL, NULL, NULL, NULL, 0x000}}
   #endif //_OBJD_
   ;


/**
 *\brief Object dictionary related to on CiA402 Axis
 */
PROTO TOBJECT    OBJMEM DefCiA402AxisObjDic[]
#ifdef _CiA402_
= {
   /* Object 0x1600 */
   {NULL,NULL, 0x1600, {DEFTYPE_PDOMAPPING, ENTRIES_1600 | (OBJCODE_REC << 8)}, asEntryDesc0x1600, aName0x1600, NULL, NULL, NULL, 0x0000 },
   /* Object 0x1601 */
   {NULL,NULL, 0x1601, {DEFTYPE_PDOMAPPING, ENTRIES_1601 | (OBJCODE_REC << 8)}, asEntryDesc0x1601, aName0x1601,NULL, NULL, NULL, 0x0000 },
   /* Object 0x1602 */
   {NULL,NULL, 0x1602, {DEFTYPE_PDOMAPPING, ENTRIES_1602 | (OBJCODE_REC << 8)}, asEntryDesc0x1602, aName0x1602, NULL, NULL, NULL, 0x0000 },
   /* Object 0x1603 */
   {NULL,NULL, 0x1603, {DEFTYPE_PDOMAPPING, ENTRIES_1603 | (OBJCODE_REC << 8)}, asEntryDesc0x1603, aName0x1603, NULL, NULL, NULL, 0x0000 },

   {NULL,NULL, 0x1604, {DEFTYPE_PDOMAPPING, ENTRIES_1604 | (OBJCODE_REC << 8)}, asEntryDesc0x1604, aName0x1604, NULL, NULL, NULL, 0x0000 },
   /* Object 0x1A00 */
   {NULL,NULL, 0x1A00, {DEFTYPE_PDOMAPPING, ENTRIES_1A00 | (OBJCODE_REC << 8)}, asEntryDesc0x1A00, aName0x1A00, NULL, NULL, NULL, 0x0000 },
   /* Object 0x1A01 */
   {NULL,NULL, 0x1A01, {DEFTYPE_PDOMAPPING, ENTRIES_1A01 | (OBJCODE_REC << 8)}, asEntryDesc0x1A01, aName0x1A01, NULL, NULL, NULL, 0x0000 },
   /* Object 0x1A02 */
   {NULL,NULL, 0x1A02, {DEFTYPE_PDOMAPPING, ENTRIES_1A02 | (OBJCODE_REC << 8)}, asEntryDesc0x1A02, aName0x1A02, NULL, NULL, NULL, 0x0000 },
   /* Object 0x1A03 */
   {NULL,NULL, 0x1A03, {DEFTYPE_PDOMAPPING, ENTRIES_1A03 | (OBJCODE_REC << 8)}, asEntryDesc0x1A03, aName0x1A03, NULL, NULL, NULL, 0x0000 },

   {NULL,NULL, 0x1A04, {DEFTYPE_PDOMAPPING, ENTRIES_1A04 | (OBJCODE_REC << 8)}, asEntryDesc0x1A04, aName0x1A04, NULL, NULL, NULL, 0x0000 },

   /* Object 0x1010 */
   {NULL,NULL,  0x1010, {DEFTYPE_STORE_PARAMETERS, 1 | (OBJCODE_REC << 8)}, asEntryDesc0x1010, aName0x1010, NULL, NULL, NULL, 0x0000 },

   /*0x2000*/
   {NULL,NULL, 0x2000, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2000, aName0x2000, NULL, NULL, NULL, 0x0000 },
   /*2001*/
   {NULL,NULL, 0x2001, {DEFTYPE_UNSIGNED8 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2001, aName0x2001, NULL, NULL, NULL, 0x0000 },
   /* Object 0x2002 */
   {NULL,NULL, 0x2002, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2002, aName0x2002, NULL, NULL, NULL, 0x0000 },
   /* Object 0x2003 */
   {NULL,NULL, 0x2003, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2003, aName0x2003, NULL, NULL, NULL, 0x0000 },
   /*2004*/
   {NULL,NULL, 0x2004, {DEFTYPE_UNSIGNED8 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2004, aName0x2004, NULL, NULL, NULL, 0x0000 },
    /* Object 0x2005 */
   {NULL,NULL, 0x2005, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2005, aName0x2005, NULL, NULL, NULL, 0x0000 },
   /*0x2006*/
   {NULL,NULL, 0x2006, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2006, aName0x2006, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2007 */
   {NULL,NULL, 0x2007, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2007, aName0x2007, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2008 */
   {NULL,NULL, 0x2008, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2008, aName0x2008, NULL, NULL, NULL, 0x0000 },
   /* Object 0x2009 */
   {NULL,NULL, 0x2009, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2009, aName0x2009, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},
   /* Object 0x200A */
   {NULL,NULL, 0x200A, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x200A, aName0x200A, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},
   /* Object 0x200B */
   {NULL,NULL, 0x200B, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x200B, aName0x200B, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},
   /* Object 0x200C */
   {NULL,NULL, 0x200C, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x200C, aName0x200C, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},
   /* Object 0x200D */
   {NULL,NULL, 0x200D, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x200D, aName0x200D, NULL, NULL, NULL, 0x0000 },

   /* Object 0x200E */
   {NULL,NULL, 0x200E, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x200E, aName0x200E, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},
   /* Object 0x200F */
   {NULL,NULL, 0x200F, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x200F, aName0x200F, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},
   /* Object 0x2010 */
   {NULL,NULL, 0x2010, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2010, aName0x2010, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},
   /* Object 0x2011 */
   {NULL,NULL, 0x2011, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2011, aName0x2011, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},

    /* Object 0x2012 */
   {NULL,NULL, 0x2012, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2012, aName0x2012, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},

   /* Object 0x2013 */
   {NULL,NULL, 0x2013, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2013, aName0x2013, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},

   /* Object 0x2014 */
   {NULL,NULL, 0x2014, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2014, aName0x2014, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2015 */
   {NULL,NULL, 0x2015, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2015, aName0x2015, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},

   /* Object 0x2016 */
   {NULL,NULL, 0x2016, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2016, aName0x2016, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2017 */
   {NULL,NULL, 0x2017, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2017, aName0x2017, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},

   /* Object 0x2018 */
   {NULL,NULL, 0x2018, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2018, aName0x2018, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},

   /* Object 0x2019 */
   {NULL,NULL, 0x2019, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2019, aName0x2019, NULL, NULL, NULL, 0x0000 },

   /* Object 0x201A */
   {NULL,NULL, 0x201A, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x201A, aName0x201A, NULL, NULL, NULL, 0x0000 },

   /* Object 0x201B */
   {NULL,NULL, 0x201B, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x201B, aName0x201B, NULL, NULL, NULL, 0x0000 },

   /* Object 0x201C */
   {NULL,NULL, 0x201C, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x201C, aName0x201C, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},

   //201D
   {NULL,NULL, 0x201D, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x201D, aName0x201D, NULL, NULL, NULL, 0x0000 },
   //201E
   {NULL,NULL, 0x201E, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x201E, aName0x201E, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},
   /* Object 0x201F */
   {NULL,NULL, 0x201F, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x201F, aName0x201F, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},
   /* Object 0x2020 */
   {NULL,NULL, 0x2020, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2020, aName0x2020, NULL, NULL, NULL, 0x0000 },
   /* Object 0x2021 */
   {NULL,NULL, 0x2021, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2021, aName0x2021, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},
   /* Object 0x2022 */
   {NULL,NULL, 0x2022, {DEFTYPE_RECORD , 4 | (OBJCODE_REC << 8)},     asEntryDesc0x2022, aName0x2022, NULL, NULL, NULL, 0x0000 },
   //2023
   {NULL,NULL, 0x2023, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2023, aName0x2023, NULL, NULL, NULL, 0x0000 },
   //2024
   {NULL,NULL, 0x2024, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2024, aName0x2024, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2025 */
   {NULL,NULL, 0x2025, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2025, aName0x2025, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2026 */
   {NULL,NULL, 0x2026, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2026, aName0x2026, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2027 */
   {NULL,NULL, 0x2027, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2027, aName0x2027, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2028 */
   {NULL,NULL, 0x2028, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2028, aName0x2028, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2029 */
   {NULL,NULL, 0x2029, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2029, aName0x2029, NULL, NULL, NULL, 0x0000 },

   /* Object 0x202A */
   {NULL,NULL, 0x202A, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x202A, aName0x202A, NULL, NULL, NULL, 0x0000 },

   /* Object 0x202B */
   {NULL,NULL, 0x202B, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x202B, aName0x202B, NULL, NULL, NULL, 0x0000 },

   /* Object 0x202C */
   {NULL,NULL, 0x202C, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x202C, aName0x202C, NULL, NULL, NULL, 0x0000 },

   /* Object 0x202D */
   {NULL,NULL, 0x202D, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x202D, aName0x202D, NULL, NULL, NULL, 0x0000 },

   /* Object 0x202E */
   {NULL,NULL, 0x202E, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x202E, aName0x202E, NULL, NULL, NULL, 0x0000 },

   /* Object 0x202F */
   {NULL,NULL, 0x202F, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x202F, aName0x202F, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},

   /* Object 0x2036 */
   {NULL,NULL, 0x2036, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2036, aName0x2036, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},

  /* Object 0x2037 */
   {NULL,NULL, 0x2037, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2037, aName0x2037, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},

   /* Object 0x2038 */
   {NULL,NULL, 0x2038, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2038, aName0x2038, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},

   /* Object 0x2039 */
   {NULL,NULL, 0x2039, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2039, aName0x2039, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},

   /* Object 0x203A */
   {NULL,NULL, 0x203A, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x203A, aName0x203A, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},

    /* Object 0x203D */
   {NULL,NULL, 0x203D, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x203D, aName0x203D, NULL, NULL, NULL, 0x0000 ,ecatReadObj,ecatWriteObj},

   /* Object 0x2042 */
   {NULL,NULL, 0x2042, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2042, aName0x2042, NULL, NULL, NULL, 0x0000,ecatReadObj,ecatWriteObj},

   /* Object 0x204D */
   {NULL,NULL, 0x204D, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x204D, aName0x204D, NULL, NULL, NULL, 0x0000,ecatReadObj,ecatWriteObj},
   
   /* Object 0x204E */
   {NULL,NULL, 0x204E, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x204E, aName0x204E, NULL, NULL, NULL, 0x0000,ecatReadObj,ecatWriteObj},
   
    /* Object 0x20A9 */
   {NULL,NULL, 0x20A9, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x20A9, aName0x20A9, NULL, NULL, NULL, 0x0000 },

    /* Object 0x20AA */
   {NULL,NULL, 0x20AA, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x20AA, aName0x20AA, NULL, NULL, NULL, 0x0000 },

    /* Object 0x20AB */
   {NULL,NULL, 0x20AB, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x20AB, aName0x20AB, NULL, NULL, NULL, 0x0000 },

    /* Object 0x20AC */
   {NULL,NULL, 0x20AC, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x20AC, aName0x20AC, NULL, NULL, NULL, 0x0000 },

   /* Object 0x20AD */
   {NULL,NULL, 0x20AD, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x20AD, aName0x20AD, NULL, NULL, NULL, 0x0000 },

   /* Object 0x20AE */
   {NULL,NULL, 0x20AE, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x20AE, aName0x20AE, NULL, NULL, NULL, 0x0000 },

   //20C7
   {NULL,NULL, 0x20C7, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x20C7, aName0x20C7, NULL, NULL, NULL, 0x0000 },

   //2110
   {NULL,NULL, 0x2110, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2110, aName0x2110, NULL, NULL, NULL, 0x0000 },
   
   //3000
   {NULL,NULL, 0x3000, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x3000, aName0x3000, NULL, NULL, NULL, 0x0000},

   //3001
   {NULL,NULL, 0x3001, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x3001, aName0x3001, NULL, NULL, NULL, 0x0000},

   //3002
   {NULL,NULL, 0x3002, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x3002, aName0x3002, NULL, NULL, NULL, 0x0000},

   //3003
   {NULL,NULL, 0x3003, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x3003, aName0x3003, NULL, NULL, NULL, 0x0000 },

   /* Object 0x3004 */
   {NULL,NULL, 0x3004, {DEFTYPE_INTEGER16 , 128 | (OBJCODE_ARR << 8)}, asEntryDesc0x3004, aName0x3004, NULL, NULL, NULL, 0x0000,ecatReadObj,ecatWriteObj},
   
   //3020
   {NULL,NULL, 0x3020, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x3020, aName0x3020, NULL, NULL, NULL, 0x0000 },
   
   /* Object 0x5000 */
   {NULL,NULL, 0x5000, {DEFTYPE_RECORD , 2 | (OBJCODE_REC << 8),}, asEntryDesc0x5000, aName0x5000, NULL, NULL, NULL, 0x0000,ecatReadObj,ecatWriteObj},
  
   /* Object 0x5450*/
   {NULL,NULL, 0x5450, {DEFTYPE_RECORD , 13 | (OBJCODE_REC << 8)}, asEntryDesc0x5450, aName0x5450, NULL, NULL, NULL, 0x0000,ecatReadObj,ecatWriteObj},
   
   /* Object 0x603F */
   {NULL,NULL, 0x603F, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x603F, aName0x603F, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6040 */
   {NULL,NULL, 0x6040, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6040, aName0x6040, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6041 */
   {NULL,NULL, 0x6041, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6041, aName0x6041, NULL, NULL, NULL, 0x0000 },
   /* Object 0x605A */
   {NULL,NULL, 0x605A, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x605A, aName0x605A, NULL, NULL, NULL, 0x0000 },
   /* Object 0x605B */
   {NULL,NULL, 0x605B, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x605B, aName0x605B, NULL, NULL, NULL, 0x0000 },
   /* Object 0x605C */
   {NULL,NULL, 0x605C, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x605C, aName0x605C, NULL, NULL, NULL, 0x0000 },
   /* Object 0x605D */
   {NULL,NULL, 0x605D, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x605D, aName0x605D, NULL, NULL, NULL, 0x0000 },
   /* Object 0x605E */
   {NULL,NULL, 0x605E, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x605E, aName0x605E, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6060 */
   {NULL,NULL, 0x6060, {DEFTYPE_INTEGER8 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6060, aName0x6060, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6061 */
   {NULL,NULL, 0x6061, {DEFTYPE_INTEGER8 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6061, aName0x6061, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6062 */
   {NULL,NULL, 0x6062, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6062, aName0x6062, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6063 */
   {NULL,NULL, 0x6063, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6063, aName0x6063, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6064 */
   {NULL,NULL, 0x6064, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6064, aName0x6064, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6065 */
   {NULL,NULL, 0x6065, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6065, aName0x6065, NULL, NULL, NULL, 0x0000 },
   /*object 0x6066*/
   {NULL,NULL, 0x6066, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6066, aName0x6066, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6067 */
   {NULL,NULL, 0x6067, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6067, aName0x6067, NULL, NULL, NULL, 0x0000 },
   /*object 0x6068*/
   {NULL,NULL, 0x6068, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6068, aName0x6068, NULL, NULL, NULL, 0x0000 },
    /* Object 0x606C */
   {NULL,NULL, 0x606C, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x606C, aName0x606C, NULL, NULL, NULL, 0x0000 },
   /*object 0x606D*/
   {NULL,NULL, 0x606D, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x606D, aName0x606D, NULL, NULL, NULL, 0x0000 },
   /*object 0x606E*/
   {NULL,NULL, 0x606E, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x606E, aName0x606E, NULL, NULL, NULL, 0x0000 },
   /*object 0x606F*/
   {NULL,NULL, 0x606F, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x606F, aName0x606F, NULL, NULL, NULL, 0x0000 },
   /*object 0x6070*/
   {NULL,NULL, 0x6070, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6070, aName0x6070, NULL, NULL, NULL, 0x0000 },

   //6071
   {NULL,NULL, 0x6071, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6071, aName0x6071, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6072 */
   {NULL,NULL, 0x6072, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6072, aName0x6072, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6073 */
   {NULL,NULL, 0x6073, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6073, aName0x6073, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6075 */
   {NULL,NULL, 0x6075, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6075, aName0x6075, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6077 */
   {NULL,NULL, 0x6077, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6077, aName0x6077, NULL, NULL, NULL, 0x0000 },
    /* Object 0x607A */
   {NULL,NULL, 0x607A, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x607A, aName0x607A, NULL, NULL, NULL, 0x0000 },
   /* Object 0x607C */
   {NULL,NULL, 0x607C, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x607C, aName0x607C, NULL, NULL, NULL, 0x0000 },
   /* Object 0x607D */
   {NULL,NULL, 0x607D, {DEFTYPE_INTEGER32 , 2 | (OBJCODE_ARR << 8)}, asEntryDesc0x607D, aName0x607D, NULL, NULL, NULL, 0x0000 },
   /* Object 0x607F */
   {NULL,NULL, 0x607F, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x607F, aName0x607F, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6080 */
   {NULL,NULL, 0x6080, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6080, aName0x6080, NULL, NULL, NULL, 0x0000 },
   /* object 0x6081*/
   {NULL,NULL, 0x6081, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6081, aName0x6081, NULL, ecat_sdo_read_func,ecat_sdo_write_func, 0x0000,ecatReadObj,ecatWriteObj},
   /* Object 0x6083 */
   {NULL,NULL, 0x6083, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6083, aName0x6083, NULL, NULL, NULL, 0x0000,ecatReadObj,ecatWriteObj},
   /* Object 0x6084 */
   {NULL,NULL, 0x6084, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6084, aName0x6084, NULL, NULL, NULL, 0x0000,ecatReadObj,ecatWriteObj},
   /* Object 0x6085 */
   {NULL,NULL, 0x6085, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6085, aName0x6085, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6091 */
   {NULL,NULL, 0x6091, {DEFTYPE_UNSIGNED32 , 2 | (OBJCODE_ARR << 8)}, asEntryDesc0x6091, aName0x6091, NULL, NULL, NULL, 0x0000 },
   /* object 0x6093 */
   {NULL,NULL, 0x6093, {DEFTYPE_UNSIGNED32 , 2 | (OBJCODE_ARR << 8)}, asEntryDesc0x6093, aName0x6093, NULL, NULL, NULL, 0x0000 },
   /* object 0x6094 */
   {NULL,NULL, 0x6094, {DEFTYPE_UNSIGNED32 , 2 | (OBJCODE_ARR << 8)}, asEntryDesc0x6094, aName0x6094, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6098 */
   {NULL,NULL, 0x6098, {DEFTYPE_INTEGER8 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6098, aName0x6098, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6099 */
   {NULL,NULL, 0x6099, {DEFTYPE_UNSIGNED32 , 2 | (OBJCODE_ARR << 8)}, asEntryDesc0x6099, aName0x6099, NULL, NULL, NULL, 0x0000 },
   /* Object 0x609A */
   {NULL,NULL, 0x609A, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x609A, aName0x609A, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60B0 */
   {NULL,NULL, 0x60B0, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x60B0, aName0x60B0, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60B1 */
   {NULL,NULL, 0x60B1, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x60B1, aName0x60B1, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60B2 */
   {NULL,NULL, 0x60B2, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x60B2, aName0x60B2, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60B8 */
   {NULL,NULL, 0x60B8, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x60B8, aName0x60B8, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60B9 */
   {NULL,NULL, 0x60B9, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x60B9, aName0x60B9, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60BA */
   {NULL,NULL, 0x60BA, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x60BA, aName0x60BA, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60BB */
   {NULL,NULL, 0x60BB, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x60BB, aName0x60BB, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60BC */
   {NULL,NULL, 0x60BC, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x60BC, aName0x60BC, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60BD */
   {NULL,NULL, 0x60BD, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x60BD, aName0x60BD, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60C2 */
   {NULL,NULL, 0x60C2, {DEFTYPE_RECORD , 2 | (OBJCODE_REC << 8)}, asEntryDesc0x60C2, aName0x60C2, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60E0*/
   {NULL,NULL, 0x60E0, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x60E0, aName0x60E0, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60E1 */
   {NULL,NULL, 0x60E1, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x60E1, aName0x60E1, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60F4 */
   {NULL,NULL, 0x60F4, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x60F4, aName0x60F4, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60FD */
   {NULL,NULL, 0x60FD, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x60FD, aName0x60FD, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60FE */
   {NULL,NULL, 0x60FE, {DEFTYPE_UNSIGNED32 , 2 | (OBJCODE_ARR << 8)}, asEntryDesc0x60FE, aName0x60FE, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60FF */
   {NULL,NULL, 0x60FF, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x60FF, aName0x60FF, NULL, NULL, NULL, 0x0000 },
   
   /* Object 0x61F2 */
   {NULL,NULL, 0x61F2, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x61F2, aName0x61F2, NULL, NULL, NULL, 0x0000 },
   
   /* Object 0x6402 */
   {NULL,NULL, 0x6402, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6402, aName0x6402, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6502 */
   {NULL,NULL, 0x6502, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6502, aName0x6502, NULL, NULL, NULL, 0x0000 },

    /* Object 0x6864 */
   {NULL,NULL, 0x6864, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6864, aName0x6864, NULL, NULL, NULL, 0x0000 },
/*ECATCHANGE_START(V5.11) COE1*/

   //{NULL,NULL, 0x5FFF, {DEFTYPE_UNSIGNED16, COMM_OBJECT_SUM | (OBJCODE_ARR << 8)}, asEntryDesc0x5FFF, aName0x5FFF, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6099 */
   {NULL,NULL, 0xE000, {DEFTYPE_INTEGER32 , 64 | (OBJCODE_ARR << 8)}, asEntryDesc0xE000, aName0xE000, NULL, NULL, NULL, 0x0000 },


   {NULL,NULL, 0xFFFF, {0, 0}, NULL, NULL, NULL, NULL, NULL, 0x000}}
/*ECATCHANGE_END(V5.11) COE1*/
#endif
;

extern TCiA402Axis       LocalAxes[MAX_AXES];

PROTO void APPL_Application(void);
PROTO UINT16 APPL_GetDeviceID(void);

PROTO void   APPL_AckErrorInd(UINT16 stateTrans);
PROTO UINT16 APPL_StartMailboxHandler(void);
PROTO UINT16 APPL_StopMailboxHandler(void);
PROTO UINT16 APPL_StartInputHandler(UINT16 *pIntMask);
PROTO UINT16 APPL_StopInputHandler(void);
PROTO UINT16 APPL_StartOutputHandler(void);
PROTO UINT16 APPL_StopOutputHandler(void);

PROTO UINT16 APPL_GenerateMapping(UINT16 *pInputSize,UINT16 *pOutputSize);
PROTO void APPL_InputMapping(UINT16* pData);
PROTO void APPL_OutputMapping(UINT16* pData);
PROTO UINT16 CiA402_Init(void);
PROTO void CiA402_DeallocateAxis(void);

#undef PROTO
/** @}*/


