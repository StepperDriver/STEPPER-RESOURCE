#ifndef CIA402_PORT_CFG_H
#define CIA402_PORT_CFG_H

#include "cia402Interface.h"
#include "cia402appl.h"
/*
 * CiA402 PDS Port - Project Mapping Config
 *
 * This header is OPTIONAL.
 *
 * - If you define the CIA402_PORT_* mapping macros below, the port layer becomes
 *   truly "plug-and-run" for your project variables.
 * - If you do NOT define them, a safe STUB mapping is used (it will compile,
 *   but it won't touch your real PDO/drive variables).
 *
 * Recommended workflow:
 *   1) Copy this file into your project include path.
 *   2) In the "EXAMPLE MAPPING" block, map each macro to your real variables.
 *   3) Rebuild.
 */

/* =============================
 * REQUIRED MAPPING MACROS
 * =============================
 *
 * Getter-style macros should evaluate to an expression.
 * Setter-style macros should be statement-like.
 *
 * You only need to map what you actually use. Unmapped ones fall back to STUB.
 */

/* ---- Inputs ---- */
/* uint16_t */
/* #define CIA402_PORT_GET_CONTROLWORD(axis)              ( ... ) */

/* uint8_t (0/1) */
/* #define CIA402_PORT_GET_DRV_FALT(axis)                 ( ... ) */
/* #define CIA402_PORT_GET_DRV_RTSO(axis)                 ( ... ) */
/* #define CIA402_PORT_GET_DRV_RSS(axis)                  ( ... ) */

/* uint16_t (0x605A quick stop option code or your mirror field) */
/* #define CIA402_PORT_GET_QS_OPTION_CODE(axis)           ( ... ) */

/* uint8_t (0/1) */
/* #define CIA402_PORT_GET_POS_LOOP_ALLOW(axis)           ( ... ) */

/* uint8_t (EtherCAT AL state; if unused return 0) */
/* #define CIA402_PORT_GET_AL_STATUS(axis)                ( ... ) */

/* Optional legacy reset behavior (if unused return 0) */
/* #define CIA402_PORT_GET_GANTRY_MASTER(axis)            ( ... ) */
/* #define CIA402_PORT_GET_RESET_ALM_TIME_LIMIT(axis)     ( ... ) */
/* #define CIA402_PORT_GET_ALM_PULSE_OUT_TIME(axis)       ( ... ) */

/* ---- Outputs ---- */
/* #define CIA402_PORT_SET_STATUSWORD(axis, sw)           do { ... } while(0) */
/* #define CIA402_PORT_SET_ACT_CMD(axis, act_cmd)         do { ... } while(0) */
/* #define CIA402_PORT_SET_RESET_OUT(axis, reset_out)     do { ... } while(0) */
/* #define CIA402_PORT_SET_MODE_REQ(axis, mode_req)       do { ... } while(0) */

/* Side effects previously embedded in the big PDS switch-case */
/* #define CIA402_PORT_APPLY_ACTION_FLAGS(axis, flags)    do { ... } while(0) */

/* Optional: keep legacy variable synced for debug/compat */
/* #define CIA402_PORT_SET_STATE_MIRROR(axis, cia_state)  do { ... } while(0) */


/* =============================
 * EXAMPLE MAPPING (adjust names)
 * =============================
 *
 * NOTE: The block is disabled by default.
 *       Uncomment and edit it to match your project.
 */
#if 1

/* Example: PDO mirror */
#define CIA402_PORT_GET_CONTROLWORD(axis)          LocalAxes[axis].Objects.objControlWord.ALL
#define CIA402_PORT_SET_STATUSWORD(axis, sw)       LocalAxes[axis].Objects.objStatusWord.ALL=sw
   
#define CIA402_PORT_GET_STATUSWORD(axis)           LocalAxes[axis].Objects.objStatusWord.ALL
   
#define CIA402_PORT_GET_MODEOPER(axis)             LocalAxes[axis].Objects.objModesOfOperation
#define CIA402_PORT_GET_MODEPLAY(axis)             LocalAxes[axis].Objects.objModesOfOperationDisplay
   
#define CIA402_PORT_GET_POS_ACT(axis)              LocalAxes[axis].Objects.objPositionActualValue
#define CIA402_PORT_GET_POS2_ACT(axis)              LocalAxes[axis].Objects.ObjPositionActualValueSec   

#define CIA402_PORT_GET_TOUCH_POS_ACT(axis)          pGS_SHMDATA->region[axis].rd_region.touch_pos

#define CIA402_PORT_REFRESH_LOCAL_POS_FED(axis)        LocalAxes[axis].Objects.objPositionActualValue=pGS_SHMDATA->region[axis].rd_region.enc_fed_pos
#define CIA402_PORT_REFRESH_LOCAL_POS_FED_2(axis)      LocalAxes[axis].Objects.ObjPositionActualValueSec=pGS_SHMDATA->region[axis].rd_region.enc_fed_pos_2
#define CIA402_PORT_REFRESH_LOCAL_VEL_FED(axis)        LocalAxes[axis].Objects.objVelocityActualValue=pGS_SHMDATA->region[axis].rd_region.csv_fed_vel
#define CIA402_PORT_REFRESH_LOCAL_TQR_FED(axis)        LocalAxes[axis].Objects.objTorqueActualValue=pGS_SHMDATA->region[axis].rd_region.cst_fed_tqr
   
#define CIA402_PORT_REFRESH_LOCAL_POS_ERR_FED(axis)        LocalAxes[axis].Objects.ObjPosErr=pGS_SHMDATA->region[axis].rd_region.pos_err

#define CIA402_PORT_GET_TAR_POS(axis)              LocalAxes[axis].Objects.objTargetPosition
#define CIA402_PORT_GET_TAR_POS_OFFSET(axis)       LocalAxes[axis].Objects.objTargetPositionOffset
#define CIA402_PORT_SET_TAR_POS_OFFSET(axis, value) do { LocalAxes[(axis)].Objects.objTargetPositionOffset = (value); } while(0)

#define CIA402_PORT_GET_CSP_POS_SYNC_STATE(axis)      (LocalAxes[(axis)].cspPosSyncState)
#define CIA402_PORT_SET_CSP_POS_SYNC_STATE(axis, value) \
    do { LocalAxes[(axis)].cspPosSyncState = (UINT8)(value); } while(0)
#define CIA402_PORT_GET_TAR_VEL(axis)              LocalAxes[axis].Objects.objTargetVelocity
#define CIA402_PORT_GET_TAR_TOR(axis)              LocalAxes[axis].Objects.objTargetTorque
 

#define CIA402_PORT_GET_ACT_VEL(axis)             LocalAxes[axis].Objects.objVelocityActualValue

#define CIA402_PORT_GET_PP_CMD(axis)               pGS_SHMDATA->region[axis].wd_region.pp_cmd

#define CIA402_PORT_SET_ERR_CODE(axis, code)       LocalAxes[axis].Objects.objErrorCode=pGS_SHMDATA->region[axis].rd_region.ObjErrorCode
/* Example: drive machine status bits */
#define CIA402_PORT_GET_DRV_FALT(axis)             
#define CIA402_PORT_GET_DRV_RTSO(axis)             
#define CIA402_PORT_GET_DRV_RSS(axis)              

/* Example: option code mirror (0x605A) */
#define CIA402_PORT_GET_QS_OPTION_CODE(axis)       

/* Example: gating */
#define CIA402_PORT_GET_POS_LOOP_ALLOW(axis)       
#define CIA402_PORT_GET_AL_STATUS(axis)            
/* Example: outputs */
#define CIA402_PORT_SET_ACT_CMD(axis, act_cmd)     
#define CIA402_PORT_SET_RESET_OUT(axis, reset_out) 
#define CIA402_PORT_SET_MODE_REQ(axis, mode_req)   

/* Example: side effects */
#define CIA402_PORT_APPLY_ACTION_FLAGS(axis, flags)

#define CIA402_PORT_SET_STATE_MIRROR(axis, cia_state) 

#define CIA402_PORT_GET_SETMODEDISPLAY(axis)            LocalAxes[axis].Objects.objModesOfOperation
#define CIA402_PORT_SET_MODEDISPLAY(axis, md)           LocalAxes[axis].Objects.objModesOfOperationDisplay=md
#endif /* EXAMPLE */

#endif /* CIA402_PDS_PORT_CFG_H */
