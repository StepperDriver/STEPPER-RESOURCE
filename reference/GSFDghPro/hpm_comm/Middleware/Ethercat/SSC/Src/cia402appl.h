/*
* This source file is part of the EtherCAT Slave Stack Code licensed by Beckhoff Automation GmbH & Co KG, 33415 Verl, Germany.
* The corresponding license agreement applies. This hint shall not be removed.
* https://www.beckhoff.com/media/downloads/slave-stack-code/ethercat_ssc_license.pdf
*/

/**
 * \addtogroup CiA402appl CiA402 Sample Application
 * @{
 */

/**
\file cia402appl.h

\author EthercatSSC@beckhoff.com
\brief CiA402 specific defines; objects; Axes structure

\version 5.13

<br>Changes to version V5.12:<br>
V5.13 CIA402 1: update names and pdo mapping flags according ETG.6010<br>
<br>Changes to version V5.11:<br>
V5.12 CIA402 1: change define value STATUSWORD_STATE_SWITCHEDONDISABLED<br>
V5.12 CIA402 2: update control word mask for transition 3 (Ready to switch on  to Switched on)<br>
V5.12 CiA402 3: add 16bit padding to process data of csv and csp mode<br>
<br>Changes to version V5.01:<br>
V5.11 CiA402 1: "append padding byte to ""csv/csp"" process data (basic process data has odd word length), add pack directive"<br>
V5.11 COE1: update invalid end entry in the object dictionaries (error with some compilers)<br>
<br>Changes to version - :<br>
V5.01 : Start file change log
 */


/*-----------------------------------------------------------------------------------------
------
------    Includes
------
-----------------------------------------------------------------------------------------*/
#include "objdef.h"

/* BEGIN additive content from cia402appl_old.h */
#include "ecat_def.h"

#include "sdoserv.h"

#include "EcatObjTrans.h"
/* END additive content from cia402appl_old.h */

#include "d_shm_struct.h"

#ifndef _CIA402_H_
#define _CIA402_H_

/*-----------------------------------------------------------------------------------------
------
------    Defines and Types
------
-----------------------------------------------------------------------------------------*/
/*---------------------------------------------
-    ControlWord Commands Mask (IEC61800_184e)
-----------------------------------------------*/
#define CONTROLWORD_COMMAND_SHUTDOWN_MASK                    0x0087 /**< \brief Shutdown command mask*/
#define CONTROLWORD_COMMAND_SWITCHON_MASK                    0x008F /**< \brief Switch on command mask*/
#define CONTROLWORD_COMMAND_SWITCHON_ENABLEOPERATION_MASK    0x008F /**< \brief Switch on & Enable command mask*/
#define CONTROLWORD_COMMAND_DISABLEVOLTAGE_MASK              0x0082 /**< \brief Disable voltage command mask*/
#define CONTROLWORD_COMMAND_QUICKSTOP_MASK                   0x0086 /**< \brief Quickstop command mask*/
#define CONTROLWORD_COMMAND_DISABLEOPERATION_MASK            0x008F /**< \brief Disable operation command mask*/
#define CONTROLWORD_COMMAND_ENABLEOPERATION_MASK             0x008F /**< \brief Enable operation command mask*/
#define CONTROLWORD_COMMAND_FAULTRESET_MASK                  0x0080 /**< \brief Fault reset command mask*/


/*---------------------------------------------
-    ControlWord Commands (IEC61800_184e)
-----------------------------------------------*/
#define CONTROLWORD_COMMAND_SHUTDOWN                         0x0006 /**< \brief Shutdown command*/
#define CONTROLWORD_COMMAND_SWITCHON                         0x0007 /**< \brief Switch on command*/
#define CONTROLWORD_COMMAND_SWITCHON_ENABLEOPERATION         0x000F /**< \brief Switch on & Enable command*/
#define CONTROLWORD_COMMAND_DISABLEVOLTAGE                   0x0000 /**< \brief Disable voltage command*/
#define CONTROLWORD_COMMAND_QUICKSTOP                        0x0002 /**< \brief Quickstop command*/
#define CONTROLWORD_COMMAND_DISABLEOPERATION                 0x0007 /**< \brief Disable operation command*/
#define CONTROLWORD_COMMAND_ENABLEOPERATION                  0x000F /**< \brief Enable operation command*/
#define CONTROLWORD_COMMAND_FAULTRESET                       0x0080 /**< \brief Fault reset command*/


/*---------------------------------------------
-    StatusWord Masks and Flags
-----------------------------------------------*/
#define STATUSWORD_STATE_MASK                                0x006F /**< \brief State mask*/
#define STATUSWORD_VOLTAGE_ENABLED                           0x0010 /**< \brief Indicate high voltage enabled*/
#define STATUSWORD_WARNING                                   0x0080 /**< \brief Warning active*/
#define STATUSWORD_MANUFACTORSPECIFIC                        0x0100 /**< \brief Manufacturer specific*/
#define STATUSWORD_INTERNAL_LIMIT                            0x0800 /**< \brief Internal limit*/
#define STATUSWORD_REMOTE                                    0x0200 /**< \brief Set if the control word is processed*/
#define STATUSWORD_TARGET_REACHED                            0x0400 /**< \brief Target reached*/
#define STATUSWORD_INTERNALLIMITACTIVE                       0x0800 /**< \brief Internal limit active*/
#define STATUSWORD_DRIVE_FOLLOWS_COMMAND                     0x1000 /**< \brief Drive follows command (used in cyclic synchronous modes)*/


/*---------------------------------------------
-    StatusWord
-----------------------------------------------*/
#define STATUSWORD_STATE_NOTREADYTOSWITCHON                  0x0000 /**< \brief Not ready to switch on*/
#define STATUSWORD_STATE_SWITCHEDONDISABLED                  0x0040 /**< \brief Switched on but disabled*/
#define STATUSWORD_STATE_READYTOSWITCHON                     0x0021 /**< \brief Ready to switch on*/
#define STATUSWORD_STATE_SWITCHEDON                          0x0023 /**< \brief Switched on*/
#define STATUSWORD_STATE_OPERATIONENABLED                    0x0027 /**< \brief Operation enabled*/
#define STATUSWORD_STATE_QUICKSTOPACTIVE                     0x0007 /**< \brief Quickstop active*/
#define STATUSWORD_STATE_FAULTREACTIONACTIVE                 0x000F /**< \brief Fault reaction active*/
#define STATUSWORD_STATE_FAULT                               0x0008 /**< \brief Fault state*/


/*---------------------------------------------
-    CiA402 State machine
-----------------------------------------------*/
#define STATE_NOT_READY_TO_SWITCH_ON        0x0001 /**< \brief Not ready to switch on (optional)*/
#define STATE_SWITCH_ON_DISABLED            0x0002 /**< \brief Switch on but disabled (optional)*/
#define STATE_READY_TO_SWITCH_ON            0x0004 /**< \brief Ready to switch on (mandatory)*/
#define STATE_SWITCHED_ON                   0x0008 /**< \brief Switch on (mandatory)*/
#define STATE_OPERATION_ENABLED             0x0010 /**< \brief Operation enabled (mandatory)*/
#define STATE_QUICK_STOP_ACTIVE             0x0020 /**< \brief Quick stop active (optional)*/
#define STATE_FAULT_REACTION_ACTIVE         0x0040 /**< \brief Fault reaction active (mandatory)*/
#define STATE_FAULT                         0x0080 /**< \brief Fault state (mandatory)*/


/*---------------------------------------------
-    CiA402 Modes of Operation (object 0x6060) (IEC61800_184e)
-----------------------------------------------*/
// -128 to -1 Manufacturer-specific operation modes
#define NO_MODE                     0 /**< \brief No mode*/
#define PROFILE_POSITION_MODE       1 /**< \brief Position Profile mode*/
#define VELOCITY_MODE               2 /**< \brief Velocity mode*/
#define PROFILE_VELOCITY_MOCE       3 /**< \brief Velocity Profile mode*/
#define PROFILE_TORQUE_MODE         4 /**< \brief Torque Profile mode*/
//5 reserved                          
#define HOMING_MODE                 6 /**< \brief Homing mode*/
#define INTERPOLATION_POSITION_MODE 7 /**< \brief Interpolation Position mode*/
#define CYCLIC_SYNC_POSITION_MODE   8 /**< \brief Cyclic Synchronous Position mode*/
#define CYCLIC_SYNC_VELOCITY_MODE   9 /**< \brief Cyclic Synchronous Velocity mode*/
#define CYCLIC_SYNC_TORQUE_MODE     10/**< \brief Cyclic Synchronous Torque mode*/
//+11 to +127 reserved


/***************************************
 CiA402 Error Codes (object 0x603F) (IEC61800_184e)
 ***************************************/
#define ERROR_SHORT_CIRCUIT_EARTH_LEAKAGE_INPUT             0x2110 /**< \brief Short circuit/earth leakage (input)*/
#define ERROR_EARTH_LEAKAGE_INPUT                           0x2120 /**< \brief Earth leakage (input)*/
#define ERROR_EARTH_LEAKAGE_PHASE_L1                        0x2121 /**< \brief Earth leakage phase L1*/
#define ERROR_EARTH_LEAKAGE_PHASE_L2                        0x2122 /**< \brief Earth leakage phase L2*/
#define ERROR_EARTH_LEAKAGE_PHASE_L3                        0x2123 /**< \brief Earth leakage phase L3*/
#define ERROR_SHORT_CIRCUIT_INPUT                           0x2130 /**< \brief Short circuit (input)*/
#define ERROR_SHORT_CIRCUIT_PHASES_L1_L2                    0x2131 /**< \brief Short circuit phases L1-L2*/
#define ERROR_SHORT_CIRCUIT_PHASES_L2_L3                    0x2132 /**< \brief Short circuit phases L2-L3*/
#define ERROR_SHORT_CIRCUIT_PHASES_L3_L1                    0x2133 /**< \brief Short circuit phases L3-L1*/
#define ERROR_INTERNAL_CURRENT_NO1                          0x2211 /**< \brief Internal current no 1*/
#define ERROR_INTERNAL_CURRENT_NO2                          0x2212 /**< \brief Internal current no 2*/
#define ERROR_OVER_CURRENT_IN_RAMP_FUNCTION                 0x2213 /**< \brief Over-current in ramp function*/
#define ERROR_OVER_CURRENT_IN_THE_SEQUENCE                  0x2214 /**< \brief Over-current in the sequence*/
#define ERROR_CONTINUOUS_OVER_CURRENT_DEVICE_INTERNAL       0x2220 /**< \brief Continuous over current (device internal)*/
#define ERROR_CONTINUOUS_OVER_CURRENT_DEVICE_INTERNAL_NO1   0x2221 /**< \brief Continuous over current no 1*/
#define ERROR_CONTINUOUS_OVER_CURRENT_DEVICE_INTERNAL_NO2   0x2222 /**< \brief Continuous over current no 2*/
#define ERROR_SHORT_CIRCUIT_EARTH_LEAKAGE_DEVICE_INTERNAL   0x2230 /**< \brief Short circuit/earth leakage (device internal)*/
#define ERROR_EARTH_LEAKAGE_DEVICE_INTERNAL                 0x2240 /**< \brief Earth leakage (device internal)*/
#define ERROR_SHORT_CIRCUIT_DEVICE_INTERNAL                 0x2250 /**< \brief Short circuit (device internal)*/
#define ERROR_CONTINUOUS_OVER_CURRENT                       0x2310 /**< \brief Continuous over current*/
#define ERROR_CONTINUOUS_OVER_CURRENT_NO1                   0x2311 /**< \brief Continuous over current no 1*/
#define ERROR_CONTINUOUS_OVER_CURRENT_NO2                   0x2312 /**< \brief Continuous over current no 2*/
#define ERROR_SHORT_CIRCUIT_EARTH_LEAKAGE_MOTOR_SIDE        0x2320 /**< \brief Short circuit/earth leakage (motor-side)*/
#define ERROR_EARTH_LEAKAGE_MOTOR_SIDE                      0x2330 /**< \brief Earth leakage (motor-side)*/
#define ERROR_EARTH_LEAKAGE_PHASE_U                         0x2331 /**< \brief Earth leakage phase U*/
#define ERROR_EARTH_LEAKAGE_PHASE_V                         0x2332 /**< \brief Earth leakage phase V*/
#define ERROR_EARTH_LEAKAGE_PHASE_W                         0x2333 /**< \brief Earth leakage phase W*/
#define ERROR_SHORT_CIRCUIT_MOTOR_SIDE                      0x2340 /**< \brief Short circuit (motor-side)*/
#define ERROR_SHORT_CIRCUIT_PHASES_U_V                      0x2341 /**< \brief Short circuit phases U-V*/
#define ERROR_EARTH_LEAKAGE_PHASE_V_W                       0x2342 /**< \brief Earth leakage phase V-W*/
#define ERROR_EARTH_LEAKAGE_PHASE_W_U                       0x2343 /**< \brief Earth leakage phase W-U*/
#define ERROR_LOAD_LEVEL_FAULT_I2T_THERMAL_STATE            0x2350 /**< \brief Load level fault (I2t, thermal state)*/
#define ERROR_LOAD_LEVEL_WARNING_I2T_THERMAL_STATE          0x2351 /**< \brief Load level warning (I2t, thermal state)*/
#define ERROR_MAINS_OVER_VOLTAGE                            0x3110 /**< \brief Mains over-voltage*/
#define ERROR_MAINS_OVER_VOLTAGE_PHASE_L1                   0x3111 /**< \brief Mains over-voltage phase L1*/
#define ERROR_MAINS_OVER_VOLTAGE_PHASE_L2                   0x3112 /**< \brief Mains over-voltage phase L2 */
#define ERROR_MAINS_OVER_VOLTAGE_PHASE_L3                   0x3113 /**< \brief Mains over-voltage phase L3*/
#define ERROR_MAINS_UNDER_VOLTAGE                           0x3120 /**< \brief Mains under-voltage*/
#define ERROR_MAINS_UNDER_VOLTAGE_PHASE_L1                  0x3121 /**< \brief Mains under-voltage phase L1*/
#define ERROR_MAINS_UNDER_VOLTAGE_PHASE_L2                  0x3122 /**< \brief Mains under-voltage phase L2*/
#define ERROR_MAINS_UNDER_VOLTAGE_PHASE_L3                  0x3123 /**< \brief Mains under-voltage phase L3*/
#define ERROR_PHASE_FAILURE                                 0x3130 /**< \brief Phase failure*/
#define ERROR_PHASE_FAILURE_L1                              0x3131 /**< \brief Phase failure L1*/
#define ERROR_PHASE_FAILURE_L2                              0x3132 /**< \brief Phase failure L2*/
#define ERROR_PHASE_FAILURE_L3                              0x3133 /**< \brief Phase failure L3*/
#define ERROR_PHASE_SEQUENCE                                0x3134 /**< \brief Phase sequence*/
#define ERROR_MAINS_FREQUENCY                               0x3140 /**< \brief Mains frequency*/
#define ERROR_MAINS_FREQUENCY_TOO_GREAT                     0x3141 /**< \brief Mains frequency too great*/
#define ERROR_MAINS_FREQUENCY_TOO_SMALL                     0x3142 /**< \brief Mains frequency too small*/
#define ERROR_DC_LINK_OVER_VOLTAGE                          0x3210 /**< \brief DC link over-voltage*/
#define ERROR_OVER_VOLTAGE_NO_1                             0x3211 /**< \brief Over-voltage no  1*/
#define ERROR_OVER_VOLTAGE_NO_2                             0x3212 /**< \brief Over voltage no  2 */
#define ERROR_DC_LINK_UNDER_VOLTAGE                         0x3220 /**< \brief DC link under-voltage*/
#define ERROR_UNDER_VOLTAGE_NO_1                            0x3221 /**< \brief Under-voltage no  1*/
#define ERROR_UNDER_VOLTAGE_NO_2                            0x3222 /**< \brief Under-voltage no  2*/
#define ERROR_LOAD_ERROR                                    0x3230 /**< \brief Load error*/
#define ERROR_OUTPUT_OVER_VOLTAGE                           0x3310 /**< \brief Output over-voltage*/
#define ERROR_OUTPUT_OVER_VOLTAGE_PHASE_U                   0x3311 /**< \brief Output over-voltage phase U*/
#define ERROR_OUTPUT_OVER_VOLTAGE_PHASE_V                   0x3312 /**< \brief Output over-voltage phase V*/
#define ERROR_OUTPUT_OVER_VOLTAGE_PHASE_W                   0x3313 /**< \brief Output over-voltage phase W*/
#define ERROR_ARMATURE_CIRCUIT                              0x3320 /**< \brief Armature circuit*/
#define ERROR_ARMATURE_CIRCUIT_INTERRUPTED                  0x3321 /**< \brief Armature circuit interrupted*/
#define ERROR_FIELD_CIRCUIT                                 0x3330 /**< \brief Field circuit error */
#define ERROR_FIELD_CIRCUIT_INTERRUPTED                     0x3331 /**< \brief Field circuit interrupted*/
#define ERROR_EXCESS_AMBIENT_TEMPERATURE                    0x4110 /**< \brief Excess ambient temperature*/
#define ERROR_TOO_LOW_AMBIENT_TEMPERATURE                   0x4120 /**< \brief Too low ambient temperature*/
#define ERROR_TEMPERATURE_SUPPLY_AIR                        0x4130 /**< \brief Temperature supply air*/
#define ERROR_TEMPERATURE_AIR_OUTLET                        0x4140 /**< \brief Temperature air outlet*/
#define ERROR_EXCESS_TEMPERATURE_DEVICE                     0x4210 /**< \brief Excess temperature device*/
#define ERROR_TOO_LOW_TEMPERATURE_DEVICE                    0x4220 /**< \brief Too low temperature device*/
#define ERROR_TEMPERATURE_DRIVE                             0x4300 /**< \brief Temperature drive error*/
#define ERROR_EXCESS_TEMPERATURE_DRIVE                      0x4310 /**< \brief Excess temperature drive error*/
#define ERROR_TOO_LOW_TEMPERATURE_DRIVE                     0x4320 /**< \brief Too low temperature drive error*/
#define ERROR_TEMPERATURE_SUPPLY                            0x4400 /**< \brief Temperature supply error*/
#define ERROR_EXCESS_TEMPERATURE_SUPPLY                     0x4410 /**< \brief Excess temperature supply*/
#define ERROR_TOO_LOW_TEMPERATURE_SUPPLY                    0x4420 /**< \brief Too low temperature supply*/
#define ERROR_SUPPLY_ERROR                                  0x5100 /**< \brief Supply error*/
#define ERROR_SUPPLY_LOW_VOLTAGE                            0x5110 /**< \brief Supply low voltage*/
#define ERROR_U1_SUPPLY_15V                                 0x5111 /**< \brief U1 = supply +15V/-15V*/
#define ERROR_U2_SUPPLY_24_V                                0x5112 /**< \brief U2 = supply +24 V*/
#define ERROR_U3_SUPPLY_5_V                                 0x5113 /**< \brief U3 = supply +5 V*/
#define ERROR_U4_MANUFACTURER_SPECIFIC                      0x5114 /**< \brief U4 = manufacturer-specific error*/
#define ERROR_U5_MANUFACTURER_SPECIFIC                      0x5115 /**< \brief U5 = manufacturer-specific error*/
#define ERROR_U6_MANUFACTURER_SPECIFIC                      0x5116 /**< \brief U6 = manufacturer-specific error*/
#define ERROR_U7_MANUFACTURER_SPECIFIC                      0x5117 /**< \brief U7 = manufacturer-specific error*/
#define ERROR_U8_MANUFACTURER_SPECIFIC                      0x5118 /**< \brief U8 = manufacturer-specific error*/
#define ERROR_U9_MANUFACTURER_SPECIFIC                      0x5119 /**< \brief U9 = manufacturer-specific error*/
#define ERROR_SUPPLY_INTERMEDIATE_CIRCUIT                   0x5120 /**< \brief Supply intermediate circuit*/
//#define ERROR_CONTROL                                     0x5200
#define ERROR_CONTROL_MEASUREMENT_CIRCUIT                   0x5210 /**< \brief Measurement circuit*/
#define ERROR_CONTROL_COMPUTING_CIRCUIT                     0x5220 /**< \brief Computing circuit*/
#define ERROR_OPERATING_UNIT                                0x5300 /**< \brief Operating unit error*/
#define ERROR_POWER_SECTION                                 0x5400 /**< \brief Power section error*/
#define ERROR_OUTPUT_STAGES                                 0x5410 /**< \brief Output stages error*/
#define ERROR_CHOPPER                                       0x5420 /**< \brief Chopper error*/
#define ERROR_INPUT_STAGES                                  0x5430 /**< \brief Input stages error*/
#define ERROR_CONTACTS_ERROR                                0x5440 /**< \brief Contacts error*/
#define ERROR_CONTACT_1_MANUFACTURER_SPECIFIC               0x5441 /**< \brief Contact 1 = manufacturer-specific error*/
#define ERROR_CONTACT_2_MANUFACTURER_SPECIFIC               0x5442 /**< \brief Contact 2 = manufacturer-specific error*/
#define ERROR_CONTACT_3_MANUFACTURER_SPECIFIC               0x5443 /**< \brief Contact 3 = manufacturer-specific error*/
#define ERROR_CONTACT_4_MANUFACTURER_SPECIFIC               0x5444 /**< \brief Contact 4 = manufacturer-specific error*/
#define ERROR_CONTACT_5_MANUFACTURER_SPECIFIC               0x5445 /**< \brief Contact 5 = manufacturer-specific error*/
#define ERROR_FUSES_ERROR                                   0x5450 /**< \brief Fuses error*/
#define ERROR_S1_L1                                         0x5451 /**< \brief S1 = l1 error*/
#define ERROR_S2_L2                                         0x5452 /**< \brief S2 = l2 error*/
#define ERROR_S3_L3                                         0x5453 /**< \brief S3 = l3 error*/
#define ERROR_S4_MANUFACTURER_SPECIFIC                      0x5454 /**< \brief S4 = manufacturer-specific error*/
#define ERROR_S5_MANUFACTURER_SPECIFIC                      0x5455 /**< \brief S5 = manufacturer-specific error*/
#define ERROR_S6_MANUFACTURER_SPECIFIC                      0x5456 /**< \brief S6 = manufacturer-specific error*/
#define ERROR_S7_MANUFACTURER_SPECIFIC                      0x5457 /**< \brief S7 = manufacturer-specific error*/
#define ERROR_S8_MANUFACTURER_SPECIFIC                      0x5458 /**< \brief S8 = manufacturer-specific error*/
#define ERROR_S9_MANUFACTURER_SPECIFIC                      0x5459 /**< \brief S9 = manufacturer-specific error*/
#define ERROR_HARDWARE_MEMORY                               0x5500 /**< \brief Hardware memory error*/
#define ERROR_RAM                                           0x5510 /**< \brief RAM error*/
#define ERROR_ROM_EPROM                                     0x5520 /**< \brief ROM/EPROM error*/
#define ERROR_EEPROM                                        0x5530 /**< \brief EEPROM error*/
#define ERROR_SOFTWARE_RESET_WATCHDOG                       0x6010 /**< \brief Software reset (watchdog)*/
//0x6301_TO_0x630F        ERROR_DATA_RECORD_NO_1_TO_NO_15          
#define ERROR_LOSS_OF_PARAMETERS                            0x6310 /**< \brief Loss of parameters*/
#define ERROR_PARAMETER_ERROR                               0x6320 /**< \brief Parameter error*/
#define ERROR_POWER_ERROR                                   0x7100 /**< \brief Power error*/
#define ERROR_BRAKE_CHOPPER                                 0x7110 /**< \brief Brake chopper*/
#define ERROR_FAILURE_BRAKE_CHOPPER                         0x7111 /**< \brief Failure brake chopper*/
#define ERROR_OVER_CURRENT_BRAKE_CHOPPER                    0x7112 /**< \brief Over current brake chopper*/
#define ERROR_PROTECTIVE_CIRCUIT_BRAKE_CHOPPER              0x7113 /**< \brief Protective circuit brake chopper error*/
#define ERROR_MOTOR_ERROR                                   0x7120 /**< \brief Motor error*/
#define ERROR_MOTOR_BLOCKED                                 0x7121 /**< \brief Motor blocked error*/
#define ERROR_MOTOR_ERROR_OR_COMMUTATION_MALFUNC            0x7122 /**< \brief Motor error or commutation malfunc */
#define ERROR_MOTOR_TILTED                                  0x7123 /**< \brief Motor tilted*/
#define ERROR_MEASUREMENT_CIRCUIT                           0x7200 /**< \brief Measurement circuit*/
#define ERROR_SENSOR_ERROR                                  0x7300 /**< \brief Sensor error*/
#define ERROR_TACHO_FAULT                                   0x7301 /**< \brief Tacho fault*/
#define ERROR_TACHO_WRONG_POLARITY                          0x7302 /**< \brief Tacho wrong polarity*/
#define ERROR_RESOLVER_1_FAULT                              0x7303 /**< \brief Resolver 1 fault*/
#define ERROR_RESOLVER_2_FAULT                              0x7304 /**< \brief Resolver 2 fault*/
#define ERROR_INCREMENTAL_SENSOR_1_FAULT                    0x7305 /**< \brief Incremental sensor 1 fault*/
#define ERROR_INCREMENTAL_SENSOR_2_FAULT                    0x7306 /**< \brief Incremental sensor 2 fault*/
#define ERROR_INCREMENTAL_SENSOR_3_FAULT                    0x7307 /**< \brief Incremental sensor 3 fault*/
#define ERROR_SPEED                                         0x7310 /**< \brief Speed error*/
#define ERROR_POSITION                                      0x7320 /**< \brief Position error*/
#define ERROR_COMPUTATION_CIRCUIT                           0x7400 /**< \brief Computation circuit*/
#define ERROR_COMMUNICATION                                 0x7500 /**< \brief Communication error*/
#define ERROR_SERIAL_INTERFACE_NO_1                         0x7510 /**< \brief Serial interface no  1 error*/
#define ERROR_SERIAL_INTERFACE_NO_2                         0x7520 /**< \brief Serial interface no  2 error*/
#define ERROR_DATA_STORAGE_EXTERNAL                         0x7600 /**< \brief Data storage (external) error*/
#define ERROR_TORQUE_CONTROL                                0x8300 /**< \brief Torque control error*/
#define ERROR_EXCESS_TORQUE                                 0x8311 /**< \brief Excess torque error*/
#define ERROR_DIFFICULT_START_UP                            0x8312 /**< \brief Difficult start up error*/
#define ERROR_STANDSTILL_TORQUE                             0x8313 /**< \brief Standstill torque error*/
#define ERROR_INSUFFICIENT_TORQUE                           0x8321 /**< \brief Insufficient torque error*/
#define ERROR_TORQUE_FAULT                                  0x8331 /**< \brief Torque fault*/
#define ERROR_VELOCITY_SPEED_CONTROLLER                     0x8400 /**< \brief Velocity speed controller*/
#define ERROR_POSITION_CONTROLLER                           0x8500 /**< \brief Position controller*/
#define ERROR_POSITIONING_CONTROLLER                        0x8600 /**< \brief Positioning controller*/
#define ERROR_FOLLOWING_ERROR                               0x8611 /**< \brief Following error*/
#define ERROR_REFERENCE_LIMIT                               0x8612 /**< \brief Reference limit*/
#define ERROR_SYNC_CONTROLLER                               0x8700 /**< \brief Sync controller*/
#define ERROR_WINDING_CONTROLLER                            0x8800 /**< \brief Winding controller*/
#define ERROR_PROCESS_DATA_MONITORING                       0x8900 /**< \brief Process data monitoring*/
//#define ERROR_CONTROL                                     0x8A00
#define ERROR_DECELERATION                                  0xF001 /**< \brief Deceleration error*/
#define ERROR_SUB_SYNCHRONOUS_RUN                           0xF002 /**< \brief Sub-synchronous run error*/
#define ERROR_STROKE_OPERATION                              0xF003 /**< \brief Stroke operation error*/
//#define ERROR_CONTROL                                     0xF004
//0xFF00_TO_0xFFFF        MANUFACTURER_SPECIFIC                   

/* BEGIN additive content from cia402appl_old.h */
/*ECATCHANGE_START(V5.12) EOE4*/
/* END additive content from cia402appl_old.h */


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


/*---------------------------------------------
-    Specific values for Quick stop option code (object 0x605A) (IEC61800_184e)
        indicated the quick stop function
-----------------------------------------------*/
//-32768 to -1        MANUFACTURER_SPECIFIC
#define SLOWDOWN_RAMP_NO_TRANSIT                5 /**< \brief Slow down on slow down ramp and stay in Quick Stop Active*/
#define QUICKSTOP_RAMP_NO_TRANSIT               6 /**< \brief Slow down on quick stop ramp and stay in Quick Stop Active*/
#define CURRENT_LIMIT_NO_TRANSIT                7 /**< \brief Slow down on current limit and stay in Quick Stop Active*/
#define VOLTAGE_LIMIT_NO_TRANSIT                8 /**< \brief Slow down on voltage limit and stay in Quick Stop Active*/
//9 to 32767        RESERVED


#define MAX_AXES    1 /**< \brief Number of supported axes*/

#define MAX_DYN_PDOOBJ 4

#define DYNMAPPING_MAXSIZE 10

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


/*---------------------------------------------
-    Module Identifications (each supported operation mode has a module)
-----------------------------------------------*/
#define CSV_CSP_MODULE_ID       0x00119800 /**< \brief Module Id for cyclic synchronous position/velocity mode (dynamic switching supported)*/
#define CSP_MODULE_ID           0x00219800 /**< \brief Module Id for cyclic synchronous position mode*/
#define CSV_MODULE_ID           0x00319800 /**< \brief Module Id for cyclic synchronous velocity mode*/

/* BEGIN additive content from cia402appl_old.h */
#define         OBJ1010_CMD_SAVE_PARAMETERS_TO_ROM              0x65766173
#define COMM_OBJECT_SUM 64
/* END additive content from cia402appl_old.h */


/**
 * \addtogroup PdoMappingObjects PDO Mapping Objects
 * csp/csv mode RxPDO mapping : 0x1600<br>
 * csp     mode RxPDO mapping : 0x1601<br>
 * csv     mode RxPDO mapping : 0x1602<br>
 * csp/csv mode TxPDO mapping : 0x1A00<br>
 * csp     mode TxPDO mapping : 0x1A01<br>
 * csv     mode TxPDO mapping : 0x1A02
 * @{
 */
/** \brief 0x1600 (csp/csv RxPDO) data structure*/

/* BEGIN additive content from cia402appl_old.h */


/** \brief 0x1600 data structure*/
/* END additive content from cia402appl_old.h */
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   aEntries[ENTRIES_1600]; /**< \brief Entry buffer*/
} OBJ_STRUCT_PACKED_END
TOBJ1600;


/** \brief 0x1601 (csp RxPDO) data structure*/

/* BEGIN additive content from cia402appl_old.h */
/**
 * \addtogroup PdoMappingObjects PDO Mapping Objects
 * Input Counter PDO mapping : 0x1A00<br>
 * Ouput Counter PDO mapping : 0x1601
 * @{
 */
/** \brief 0x1601 (RxPDO) data structure*/
/* END additive content from cia402appl_old.h */
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT32   aEntries[ENTRIES_1601]; /**< \brief Entry buffer*/
} OBJ_STRUCT_PACKED_END
TOBJ1601;


/** \brief 0x1602 (csv RxPDO) data structure*/

/* BEGIN additive content from cia402appl_old.h */
/** \brief 0x1602 data structure*/
/* END additive content from cia402appl_old.h */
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


/** \brief 0x1A00 data structure*/

/* BEGIN additive content from cia402appl_old.h */
/** \brief 0x1A00 (TxPDO) data structure*/
/* END additive content from cia402appl_old.h */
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


/**
 * \addtogroup SmAssignObjects SyncManager Assignment Objects
 * SyncManager 2 : 0x1C12<br>
 * SyncManager 3 : 0x1C13

/* BEGIN additive content from cia402appl_old.h */

/* END additive content from cia402appl_old.h */

/** \brief 0x1C12 (SyncManager 2 assignment) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT16   aEntries[MAX_DYN_PDOOBJ]; /**< \brief Entry buffer (number of entries depends on the supported axis, each axis requires one entry)*/
} OBJ_STRUCT_PACKED_END
TOBJ1C12;


/* BEGIN additive content from cia402appl_old.h */
/** \brief 0x5FFF (Comm Object) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   UINT16   aEntries[COMM_OBJECT_SUM]; /**< \brief Entry buffer (number of entries depends on the supported axis, each axis requires one entry)*/
} OBJ_STRUCT_PACKED_END
TOB5FFF;
/* END additive content from cia402appl_old.h */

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
/* END additive content from cia402appl_old.h */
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


/* BEGIN additive content from cia402appl_old.h */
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

/* END additive content from cia402appl_old.h */

/**
 * \addtogroup DeviceParaObjects Device Parameter Objects
 * Modular Device Profile : 0xF000<br>
 * Module Profile List : 0xF010<br>
 * Configured Modules Ident List : 0xF030<br>
 * Detected Modules Ident List : 0xF050<br>
 * @{
 */

/* BEGIN additive content from cia402appl_old.h */

/* END additive content from cia402appl_old.h */
/** \brief 0xF000 (Modular Device Profile) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {


/* BEGIN additive content from cia402appl_old.h */
    UINT16   u16SubIndex0; /**< \brief SubIndex0*/
    UINT16   u16Moduleindexdistance; /**< \brief Module Index distance
                                     *
                                     * Index distance between two modules (maximum number of objects per module and area)<br>
                                     * Default: 0x10*/
    UINT16   u16Maximumnumberofmodules; /**< \brief Maximum number of modules*/
/* END additive content from cia402appl_old.h */
} OBJ_STRUCT_PACKED_END
TOBJF000;


/** \brief 0xF010 (Module Profile List) data structure*/
typedef struct OBJ_STRUCT_PACKED_START {


/* BEGIN additive content from cia402appl_old.h */
    UINT16   u16SubIndex0; /**< \brief SubIndex0*/
    UINT32   aEntries[MAX_AXES]; /**< \brief Module profile information buffer
                          *
                          * Bit 0..15: Profile number of the module on position 1<br>
                          * Bit 16..31: Profile specific*/
/* END additive content from cia402appl_old.h */
} OBJ_STRUCT_PACKED_END
TOBJF010;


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


/* BEGIN additive content from cia402appl_old.h */
#define OBJ_POINT_POS_SUM       256
#define OBJ_POINT_POS_ONEGROUP      64

typedef struct OBJ_STRUCT_PACKED_START {
   UINT16   u16SubIndex0; /**< \brief SubIndex 0*/
   INT32   aEntries[OBJ_POINT_POS_SUM];
} OBJ_STRUCT_PACKED_END
TOBJE000;

/* EtherCAT point arrays: all 64 remote position-compare points (1..0x40).
 * The low byte of SubIndex0 reports the highest supported subindex (0x40).
 */
#define ECAT_POS_CMP_POINT_COUNT  64U
typedef struct OBJ_STRUCT_PACKED_START {
    UINT16 u16SubIndex0; /* low byte: highest subindex (64) */
    INT32 aEntries[ECAT_POS_CMP_POINT_COUNT];
} OBJ_STRUCT_PACKED_END TOBJPOSCMP64;
/* END additive content from cia402appl_old.h */

/*---------------------------------------------
-    Generic Axis structure
-----------------------------------------------*/
/**
 * \addtogroup PDO Process Data Objects
 * @{
 */
/** \brief Data structure to handle the process data transmitted via 0x1A00 (csp/csv TxPDO)*/

/* BEGIN additive content from cia402appl_old.h */
/** \brief Data structure to handle the process data transmitted via 0x1600 (pp RxPDO)*/
#pragma pack(1) // REL_CiA402_140617
/* END additive content from cia402appl_old.h */
typedef struct STRUCT_PACKED_START
{


/* BEGIN additive content from cia402appl_old.h */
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
/* END additive content from cia402appl_old.h */
}STRUCT_PACKED_END
TCiA402PDO1A00;

/* BEGIN additive content from cia402appl_old.h */
#pragma pack()  // REL_CiA402_140617
/* END additive content from cia402appl_old.h */


/** \brief Data structure to handle the process data transmitted via 0x1A01 (csp TxPDO)*/

/* BEGIN additive content from cia402appl_old.h */
/** \brief Data structure to handle the process data transmitted via 0x1A01 (hm TxPDO)*/
#pragma pack(1) // REL_CiA402_140617
/* END additive content from cia402appl_old.h */
typedef struct STRUCT_PACKED_START
{

/* BEGIN additive content from cia402appl_old.h */
    UINT16 ObjErrorCode;                        /**< \brief (0x603F) Error Code */
    UINT16 ObjStatusWord;                       /**< \brief (0x6041) Statusword */
    INT8   ObjModesOfOperationDisplay;          /**< \brief (0x6061) Modes of Operation Display */

    INT32  ObjPositionActualValue;              /**< \brief (0x6064) Position Actual Value */
    INT32  ObjVelocityActualValue;              /**< \brief (0x606C) Velocity Actual Value */
/* END additive content from cia402appl_old.h */
}STRUCT_PACKED_END
TCiA402PDO1A01;

/* BEGIN additive content from cia402appl_old.h */
#pragma pack()  // REL_CiA402_140617
/* END additive content from cia402appl_old.h */


/** \brief Data structure to handle the process data transmitted via 0x1A02 (csv TxPDO)*/

/* BEGIN additive content from cia402appl_old.h */
/** \brief Data structure to handle the process data transmitted via 0x1A02 (csp TxPDO)*/
#pragma pack(1) // REL_CiA402_140617
/* END additive content from cia402appl_old.h */
typedef struct STRUCT_PACKED_START
{


/* BEGIN additive content from cia402appl_old.h */
    UINT16 ObjErrorCode;                        /**< \brief (0x603F) Error Code */
    UINT16 ObjStatusWord;                       /**< \brief (0x6041) Statusword */
    INT8   ObjModesOfOperationDisplay;          /**< \brief (0x6061) Modes of Operation Display */

    INT32  ObjPositionActualValue;              /**< \brief (0x6064) Position Actual Value */
    INT32  ObjVelocityActualValue;              /**< \brief (0x606C) Velocity Actual Value */
/* END additive content from cia402appl_old.h */
}STRUCT_PACKED_END
TCiA402PDO1A02;

/* BEGIN additive content from cia402appl_old.h */
#pragma pack()  // REL_CiA402_140617
/* END additive content from cia402appl_old.h */


/** \brief Data structure to handle the process data transmitted via 0x1600 (csp/csv RxPDO)*/

/* BEGIN additive content from cia402appl_old.h */
/** \brief Data structure to handle the process data transmitted via 0x1A03 (csv TxPDO)*/
#pragma pack(1) // REL_CiA402_140617
/* END additive content from cia402appl_old.h */
typedef struct STRUCT_PACKED_START
{


/* BEGIN additive content from cia402appl_old.h */
    UINT16 ObjErrorCode;                        /**< \brief (0x603F) Error Code */
    UINT16 ObjStatusWord;                       /**< \brief (0x6041) Statusword */
    INT8   ObjModesOfOperationDisplay;          /**< \brief (0x6061) Modes of Operation Display */

    INT32  ObjPositionActualValue;              /**< \brief (0x6064) Position Actual Value */
    INT32  ObjVelocityActualValue;              /**< \brief (0x606C) Velocity Actual Value */
/* END additive content from cia402appl_old.h */
}STRUCT_PACKED_END
/* BEGIN additive content from cia402appl_old.h */
TCiA402PDO1A03;
#pragma pack()  // REL_CiA402_140617
/* END additive content from cia402appl_old.h */


/** \brief Data structure to handle the process data transmitted via 0x1601 (csp RxPDO)*/

/* BEGIN additive content from cia402appl_old.h */
/** @}*/
#pragma pack(1) // REL_CiA402_140617
/* END additive content from cia402appl_old.h */
typedef struct STRUCT_PACKED_START
{

/* BEGIN additive content from cia402appl_old.h */
    UINT16 ObjErrorCode;                        /**< \brief (0x603F) Error Code */
    UINT16 ObjStatusWord;                       /**< \brief (0x6041) Statusword */
    INT16   ObjTorqueActualValue;           /**< \brief (0x6077) Modes of Operation Display */

    INT32  ObjPositionActualValue;              /**< \brief (0x6064) Position Actual Value */
    INT32  ObjVelocityActualValue;              /**< \brief (0x606C) Velocity Actual Value */
/* END additive content from cia402appl_old.h */
}STRUCT_PACKED_END

/* BEGIN additive content from cia402appl_old.h */
TCiA402PDO1A04;
#pragma pack()  // REL_CiA402_140617
/* END additive content from cia402appl_old.h */




/* BEGIN additive content from cia402appl_old.h */
/*ECATCHANGE_START(V5.11) CiA402 1*/
/*ECATCHANGE_END(V5.11) CiA402 1*/
/* END additive content from cia402appl_old.h */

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


/* BEGIN additive content from cia402appl_old.h */
    TOBJ1010 sStoreParameters;

    //2000
    UINT8  objResetEncAlarm;//2001-1// no need
    INT16  objsetCurPosHomePoint;//2002-2
    UINT16 objsetPosCompensateSw;//2003-3
    UINT8  objResetEncMul;//2004-4
    UINT16 objIoChangeCurrentLimit;//2005-5// no need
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

    INT32  ObjInnPressFed;//201B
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

    


    UINT16 objPhaseState;//0x20A9//no need

    UINT16 ObjExCtlhome; //20AA
    UINT16 ObjExStshome; //20AB

    INT16  objDipSwitch;//0x20AC
    UINT16 objPosCmpCtl;//0x20AD
    UINT16 objPosCmpSts;//0x20AE

    /* 0x20B1 / 0x20B2: UINT16 end-to-end (0x2212:01 and 0x2212:02). */
    UINT16 objPosCmp1Count;
    UINT16 objPosCmp2Count;

    INT16  objMotorTemperature;//20c7

    float objPosCtlGain;//20C8
    float objVelCtlGain;//20C9
    float objVelCtlIntegralT;//20Ca

/* END additive content from cia402appl_old.h */
    UINT16 objErrorCode; /**< \brief Error Code (0x603F)*/
    ecat_ctl_word objControlWord; /**< \brief Control Word (0x6040)*/
    ecat_sts_word objStatusWord; /**< \brief Status Word (0x6041)*/


    INT16 objQuickStopOptionCode; /**< \brief Quick Stop Option Code (0x605A)*/
    INT16 objShutdownOptionCode; /**< \brief Shutdown Option Code (0x605B)*/
    INT16 objDisableOperationOptionCode; /**< \brief Disable Operation Option Code (0x605C)*/

/* BEGIN additive content from cia402appl_old.h */
    //INT16 objHaltOptionCode; /**< \brief Halt Option Code (0x605D)*/
/* END additive content from cia402appl_old.h */
    INT16 objFaultReactionCode; /**< \brief Fault Reaction Code (0x605E)*/
    INT8 objModesOfOperation; /**< \brief Modes of Operation (0x6060)*/
    INT8 objModesOfOperationDisplay; /**< \brief Mode of Operation Display (0x6061)*/

/* BEGIN additive content from cia402appl_old.h */
    
    INT32 objPositionDemandValue; /**< \brief Position Demand Value (0x6062)*/
    INT32 objPositionActualInternalValue; /**< \brief Position Actual Internal Value (0x6063)*/
/* END additive content from cia402appl_old.h */
    INT32 objPositionActualValue; /**< \brief Position Actual Value (0x6064)*/

/* BEGIN additive content from cia402appl_old.h */
    UINT32 objFollowingErrorWindow; /**< \brief Following Error Window(0x6065)*/
    UINT16 objfollowing_error_time_out; /**< \brief following_error_time_out(0x6066)*/
/* END additive content from cia402appl_old.h */
    UINT32 objPositionWindow; /**< \brief Position Window(0x6067)*/
    UINT16 objposition_window_time; /**< \brief position_window_time(0x6068)*/
    INT32 objVelocityActualValue; /**< \brief Actual Velocity Value (0x606C)*/

    UINT16 objVelocityWindow; /**< \brief Velocity Window(0x606)*/
    UINT16 objvelocity_window_time; /**< \brief Velocity_window_time(0x606E)*/

    UINT16 objVelocityThresholdWindow; /**< \brief VelocityThreshold(0x606F)*/
    UINT16 objvelocity_threshold_time; /**< \brief velocity_threshold_time(0x60670)*/

    INT16 objTargetTorque; /**< \brief Target torque (0x6071)*/
    UINT16 objMaxTorque; /**< \brief Max Torque (0x6072)*/
    UINT16 ObjMaxCurrentLimit;// no need
    UINT32 ObjMotorRatedCurrent;
/* END additive content from cia402appl_old.h */
    INT16 objTorqueActualValue; /**< \brief Torque Actual Value (0x6077)*/
    INT32 objTargetPosition; /**< \brief Target Position (0x607A)*/
    INT32 objTargetPositionOffset;
    INT32 objHomeOffset; /**< \brief Home Offset (0x607C)*/
    TOBJ607D objSoftwarePositionLimit; /**< \brief Software Position limit (0x607D)*/
//    UINT32 objProfileVelocity; /**< \brief Profile Velocity (0x6081)*/
//    UINT32 objProfileAcceleration; /**< \brief Profile Acceleration (0x6083)*/
//    UINT32 objProfileDeceleration; /**< \brief Profile Deceleration (0x6084)*/

/* BEGIN additive content from cia402appl_old.h */
    UINT32 objMaxProfileVelocity; /**< \brief Max Profile Velocity (0x607F)*/
    UINT32 objMaxMotorSpeed; /**< \brief Max Motor Speed (0x6080)*/
    //UINT32 objProfileVelocity; /**< \brief Profile Velocity (0x6081)*/
    //UINT32 objProfileAcceleration; /**< \brief Profile Acceleration (0x6083)*/
    //UINT32 objProfileDeceleration; /**< \brief Profile Deceleration (0x6084)*/
/* END additive content from cia402appl_old.h */
    UINT32 objQuickStopDeclaration; /**< \brief Quick Stop Declaration (0x6085)*/

/* BEGIN additive content from cia402appl_old.h */
    TOBJ6091 objGearRatio; /**< \brief Gear Ratio (0x6091)*/
    TOBJ6093 objposition_factor; //0x6093
    TOBJ6094 objvelocity_encoder_factor; //0x6094
/* END additive content from cia402appl_old.h */
    INT8 objHomingMethod; /**< \brief Homing Method (0x6098)*/
    TOBJ6099 objHomingSpeeds; /**< \brief Homing Speeds (0x6099)*/
    UINT32 objHomingAcceleration; /**< \brief Homing Acceleration (0x609A)*/

/* BEGIN additive content from cia402appl_old.h */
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
    INT32 ObjPosErr;           //0x60F4                                                 ///0x60F4
//    UINT32 objDigitalInputs; /**< \brief Digital Inputs (0x60FD)*/
//    TOBJ60FE objDigitalOutputs; /**< \brief Digital Outputs (0x60FE)*/


/* BEGIN additive content from cia402appl_old.h */
    //INT32 objFollowingErrorActualValue; /**< \brief Following Error Actual Value (0x60F4)*/
    //UINT32 objDigitalInputs; /**< \brief Digital Inputs (0x60FD)*/
    //TOBJ60FE objDigitalOutputs; /**< \brief Digital Outputs (0x60FE)*/
/* END additive content from cia402appl_old.h */
    INT32 objTargetVelocity; /**< \brief Target Velocity (0x60FF)*/
    
    INT32  ObjPositionActualValueSec;//61F2
    
    INT16 objMotorType; /**< \brief Motor Type (0x6402)*/
/* END additive content from cia402appl_old.h */
    UINT32 objSupportedDriveModes; /**< \brief Supported Drive Modes (0x6502)*/

/* BEGIN additive content from cia402appl_old.h */

    TOBJE000 objPointPos; /**< \brief Homing Speeds (0xE000)*/
    TOBJPOSCMP64 objPosCmp1Points; /* 0xE001, map to 0x2213 */
    TOBJPOSCMP64 objPosCmp2Points; /* 0xE002, map to 0x2214 */

    //TOB5FFF sCommObjectassign;

/* END additive content from cia402appl_old.h */
}OBJ_STRUCT_PACKED_END
CiA402Objects;



#define CIA402_OBJECTS_SIZE     SIZEOF(CiA402Objects) /**< \brief Size of CiA402 object structure*/


/** \brief Data structure to handle an Cia402 axis*/
typedef struct
{
    BOOL        bAxisIsActive; /**< \brief Indicates if active is active*/
    BOOL        bBrakeApplied; /**< \brief Motor break is applied*/
    BOOL        bLowLevelPowerApplied; /**< \brief Low Level Power applied*/
    BOOL        bHighLevelPowerApplied; /**< \brief High Level Power applied*/
    BOOL        bAxisFunctionEnabled; /**< \brief Axis functions enabled*/
    BOOL        bConfigurationAllowed; /**< \brief Configuration allowed*/

/* BEGIN additive content from cia402appl_old.h */
//    BOOL        bBrakeApplied; /**< \brief Motor break is applied*/
//    BOOL        bLowLevelPowerApplied; /**< \brief Low Level Power applied*/
//    BOOL        bHighLevelPowerApplied; /**< \brief High Level Power applied*/
//    BOOL        bAxisFunctionEnabled; /**< \brief Axis functions enabled*/
    //BOOL        bConfigurationAllowed; /**< \brief Configuration allowed*/
/* END additive content from cia402appl_old.h */

    UINT16      i16State; /**< \brief Axis state*/
    UINT16      u16PendingOptionCode; /**< \brief Pending operation code*/
    double      fCurPosition; /**< \brief Current position within control loop*/

/* BEGIN additive content from cia402appl_old.h */
    UINT16      u16AxisNum; /**< \brief Axis Number*/
    //UINT16      i16State; /**< \brief Axis state*/
    //UINT16      u16PendingOptionCode; /**< \brief Pending operation code*/
    //double      fCurPosition; /**< \brief Current position within control loop*/
/* END additive content from cia402appl_old.h */
    UINT32      u32CycleTime; /**< \brief Motion controller cycletime in us*/

    UINT8       cspPosSyncState; /**< \brief CSP enable position-sync runtime state */

    CiA402Objects        Objects; /**< \brief CiA402 Axis object variable*/
    TOBJECT OBJMEM        * ObjDic; /**< \brief Pointer to Axis specific object dictionary*/
}TCiA402Axis;

/** @}*/

#endif //_CIA402_H_

//#define _CiA402_


/* BEGIN additive content from cia402appl_old.h */
//////////////////////////////////////////////////////////////////////////////////
/* END additive content from cia402appl_old.h */

#ifdef _CiA402_
    #define PROTO
#else
    #define PROTO extern
#endif


/*---------------------------------------------
-    Entry Descriptions and object names
-----------------------------------------------*/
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

/* BEGIN additive content from cia402appl_old.h */
#ifdef _CIA402_GS_OBJXML_SLOTS_
/* END additive content from cia402appl_old.h */
OBJCONST TSDOINFOENTRYDESC    OBJMEM asPDOAssignEntryDesc[] = {
   {DEFTYPE_UNSIGNED8, 0x08, (ACCESS_READ|ACCESS_WRITE_PREOP)},

/* BEGIN additive content from cia402appl_old.h */
   {DEFTYPE_UNSIGNED16, 0x10, (ACCESS_READ|ACCESS_WRITE_PREOP)}};
#else
OBJCONST TSDOINFOENTRYDESC    OBJMEM asPDOAssignEntryDesc[] = {
  {DEFTYPE_UNSIGNED8, 0x08, (ACCESS_READ|ACCESS_WRITE_PREOP)},
/* END additive content from cia402appl_old.h */
  {DEFTYPE_UNSIGNED16, 0x10, (ACCESS_READ|ACCESS_WRITE_PREOP)},
  {DEFTYPE_UNSIGNED16, 0x10, (ACCESS_READ|ACCESS_WRITE_PREOP)},
  {DEFTYPE_UNSIGNED16, 0x10, (ACCESS_READ|ACCESS_WRITE_PREOP)},
  {DEFTYPE_UNSIGNED16, 0x10, (ACCESS_READ|ACCESS_WRITE_PREOP)}};

/* BEGIN additive content from cia402appl_old.h */
#endif
/** @}*/
#endif //_CiA402_
/* END additive content from cia402appl_old.h */



#ifdef _CiA402_
/* END additive content from cia402appl_old.h */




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

 
OBJCONST UCHAR OBJMEM aName0x1600[] = "RxPDO0";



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


 
OBJCONST UCHAR OBJMEM aName0x1601[] = "RxPDO1";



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
/* END additive content from cia402appl_old.h */


/* BEGIN additive content from cia402appl_old.h */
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
/* END additive content from cia402appl_old.h */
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


/* BEGIN additive content from cia402appl_old.h */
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
/* END additive content from cia402appl_old.h */


#ifdef _CiA402_


/**
 * \addtogroup CiA402Objects CiA402 Axis Objects
 * @{
 */
 /*ECATCHANGE_START(V5.13) CIA402 1*/

/* BEGIN additive content from cia402appl_old.h */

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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x20240510,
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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x22100110,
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
    .gl_obj_map=0x24130B10,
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
    .gl_obj_map=0x24130A10,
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

    /* 0x01 1  */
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

    /* 0x02 1  */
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

    /* 0x03 2  */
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

    /* 0x04 2  */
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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x20200910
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
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};

/**< \brief Object 0x20AD (PCOMCNTRL1) object name*/
OBJCONST UCHAR OBJMEM aName0x20AD[] = "Configures the Position Compare IO Output";

/** Position Compare 0x20B1 Position Compare 1 point count, maps to 0x2212:01. */
OBJCONST TSDOINFOENTRYDESC OBJMEM sEntryDesc0x20B1 = {
    .DataType=DEFTYPE_UNSIGNED16,
    .BitLength=0x10,
    .ObjAccess=ACCESS_READWRITE,
    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x22120110, /* 0x2212:01, 16-bit remote transfer */
};
OBJCONST UCHAR OBJMEM aName0x20B1[] = "the Position Compare1 Pos Number";

/** Position Compare 0x20B2 Position Compare 2 point count, maps to 0x2212:02. */
OBJCONST TSDOINFOENTRYDESC OBJMEM sEntryDesc0x20B2 = {
    .DataType=DEFTYPE_UNSIGNED16,
    .BitLength=0x10,
    .ObjAccess=ACCESS_READWRITE,
    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x22120210, /* 0x2212:02, 16-bit remote transfer */
};
OBJCONST UCHAR OBJMEM aName0x20B2[] = "the Position Compare2 Pos Number";

/**< \brief Object 0x20AE (PCOMSTS) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x20AE = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};

/**< \brief Object 0x20AE (PCOMSTS) object name*/
OBJCONST UCHAR OBJMEM aName0x20AE[] = "the Position Compare Status";
/* END additive content from cia402appl_old.h */


/* BEGIN additive content from cia402appl_old.h */
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x603F = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READ,
/* END additive content from cia402appl_old.h */


/* BEGIN additive content from cia402appl_old.h */
    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};
/* END additive content from cia402appl_old.h */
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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x20420110,
};
/** \brief Object 0x20C7*/
OBJCONST UCHAR OBJMEM aName0x20C7[] = "Motor Temperature";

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
    .gl_obj_map=0x24110820,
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
    .gl_obj_map=0x24110920,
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
    .gl_obj_map=0x24110A20,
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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31010D20,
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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x24000110,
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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x24000210,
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

/** \brief Object 0x2032 */
OBJCONST UCHAR OBJMEM aName0x2032[] = "Closed-loop Pressure FeedBack Offset(torque control)";

/** \brief Object 0x2032 (Pressure Offset)*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2032 = {
  .DataType=DEFTYPE_INTEGER32, 
  .BitLength=0x20, 
  .ObjAccess=ACCESS_READWRITE,
  
  .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
  .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
  .operaton_method=OBJECT_OPERATION_METHOD_A,
  .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
  .local_pdo=OBJECT_PDO_MAP_LOCAL,
  .gl_obj_map=0x20320020,
};


/** \brief Object 0x2033 */
OBJCONST UCHAR OBJMEM aName0x2033[] = "Pressure Control-Flow(torque control)";

/** \brief Object 0x2033*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2033 = {DEFTYPE_UNSIGNED16, 0x10, ACCESS_READ};


/** \brief Object 0x2034 */
OBJCONST UCHAR OBJMEM aName0x2034[] = "Pressure Control-Speed Stop Flag(torque control)";

/** \brief Object 0x2034*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2034 = {DEFTYPE_UNSIGNED16, 0x10, ACCESS_READ};

/** \brief Object 0x2035 */
OBJCONST UCHAR OBJMEM aName0x2035[] = "Pressure Control-Closed Loop Pressure Reach flag(torque control)";

/** \brief Object 0x2035*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2035 = {DEFTYPE_UNSIGNED16, 0x10, ACCESS_READ};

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
    .gl_obj_map=0x31030120,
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
    .gl_obj_map=0x31030520,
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

/** \brief Object 0x203B */
OBJCONST UCHAR OBJMEM aName0x203B[] = "Openloop Compensation Pressure Control Feedback(torque control)";
/** \brief Object 0x203B ()*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x203B = {

.DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31020320,

};

/** \brief Object 0x203C */
OBJCONST UCHAR OBJMEM aName0x203C[] = "Openloop Compensation Pressure Control Cmd(torque control)";
/** \brief Object 0x203C ()*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x203C = {
.DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31020120,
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


/** \brief Object 0x203F */
OBJCONST UCHAR OBJMEM aName0x203F[] = "Openloop Compensation Pressure Control Feedback(torque control)";
/** \brief Object 0x203F ()*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x203F = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31020320,
};

/** \brief Object 0x2040 */
OBJCONST UCHAR OBJMEM aName0x2040[] = "Switch between open loop force control and closed loop force control";

/** \brief Object 0x2040 */
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2040 = {
   .DataType=DEFTYPE_UNSIGNED16, 
   .BitLength=0x10, 
   .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31000710,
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
    .gl_obj_map=0x31031020,
};


/** \brief Object 0x2043 */
OBJCONST UCHAR OBJMEM aName0x2043[] = "Over Pressure Threshold(torque control)";
/** \brief Object 0x2043 ()*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x2043 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x31030E20,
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

OBJCONST UCHAR OBJMEM aName0x5000[] = "HardWare Resource Region";

/** \brief Object 0x6040 (Controlword) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6040 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

     /* BEGIN additive content from cia402appl_old.h */
    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};

/** \brief Object 0x6040 (Controlword) object name*/
OBJCONST UCHAR OBJMEM aName0x6040[] = "Controlword";

/** \brief Object 0x6041 (Statusword) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6041 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

     /* BEGIN additive content from cia402appl_old.h */
    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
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
/* END additive content from cia402appl_old.h */

/** \brief Object 0x605A (Quickstop Option Code) object name*/
OBJCONST UCHAR OBJMEM aName0x605A[] = "Quick stop option code";



/* BEGIN additive content from cia402appl_old.h */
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
/* END additive content from cia402appl_old.h */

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



/* BEGIN additive content from cia402appl_old.h */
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

/* END additive content from cia402appl_old.h */

/* BEGIN additive content from cia402appl_old.h */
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
/* END additive content from cia402appl_old.h */

/** \brief Object 0x605E (Fault Reaction Code) object name*/
OBJCONST UCHAR OBJMEM aName0x605E[] = "Fault Reaction Code";

/** \brief Object 0x6060 (Modes of Operation) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6060 = {
    .DataType=DEFTYPE_INTEGER8, 
    .BitLength=0x08, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

     /* BEGIN additive content from cia402appl_old.h */
    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};

/** \brief Object 0x6060 (Modes of Operation) object name*/
OBJCONST UCHAR OBJMEM aName0x6060[] = "Modes of Operation";

/** \brief Object 0x6061 (Modes of Operation Display) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6061 = {
    .DataType=DEFTYPE_INTEGER8, 
    .BitLength=0x08, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

     /* BEGIN additive content from cia402appl_old.h */
    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};

/** \brief Object 0x6061 (Modes of Operation Display) object name*/
OBJCONST UCHAR OBJMEM aName0x6061[] = "Modes of Operation Display";


/* BEGIN additive content from cia402appl_old.h */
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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x20240920,
};

/** \brief Object 0x6063 (Position Actual Internal Value) object name*/
OBJCONST UCHAR OBJMEM aName0x6063[] = "Position Actual Internal Value";

/** \brief Object 0x6064 (Position Actual Value) entry description*/

OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6064 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    /* BEGIN additive content from cia402appl_old.h */
    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};
/* END additive content from cia402appl_old.h */

/** \brief Object 0x6064 (Position Actual Value) object name*/
OBJCONST UCHAR OBJMEM aName0x6064[] = "Position Actual Value";


/* BEGIN additive content from cia402appl_old.h */
/** \brief Object 0x6864 (Position Actual Value2) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6864 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    /* BEGIN additive content from cia402appl_old.h */
    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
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
/* END additive content from cia402appl_old.h */


/* BEGIN additive content from cia402appl_old.h */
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
/* END additive content from cia402appl_old.h */

/** \brief Object 0x6067 (Position Window) object name*/
OBJCONST UCHAR OBJMEM aName0x6067[] = "Position window";


/** \brief Object 0x6068 (position_window_time) object name*/
OBJCONST UCHAR OBJMEM aName0x6068[] = "position_window_time";


/* BEGIN additive content from cia402appl_old.h */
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
/* END additive content from cia402appl_old.h */


/* BEGIN additive content from cia402appl_old.h */
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x606C = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    /* BEGIN additive content from cia402appl_old.h */
    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};
/* END additive content from cia402appl_old.h */

/** \brief Object 0x606C (Velocity Actual Value) object name*/
OBJCONST UCHAR OBJMEM aName0x606C[] = "Velocity Actual Value";


/* BEGIN additive content from cia402appl_old.h */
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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x606D0010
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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x606E0010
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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x606F0010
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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x60700010
};

/** \brief Object 0x6071 (Target torque) entry description*/

OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6071 = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING,

     /* BEGIN additive content from cia402appl_old.h */
    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};
/* END additive content from cia402appl_old.h */

/** \brief Object 0x6071 (Target torque) object name*/
OBJCONST UCHAR OBJMEM aName0x6071[] = "Target torque";


/* BEGIN additive content from cia402appl_old.h */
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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x60730010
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

/* END additive content from cia402appl_old.h */

/* BEGIN additive content from cia402appl_old.h */
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6077 = {
    .DataType=DEFTYPE_INTEGER16, 
    .BitLength=0x10, 
    .ObjAccess=ACCESS_READ,

    /* BEGIN additive content from cia402appl_old.h */
    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};
/* END additive content from cia402appl_old.h */

/** \brief Object 0x6077 (Torque Actual Value) object name*/
OBJCONST UCHAR OBJMEM aName0x6077[] = "Torque Actual Value";


/* BEGIN additive content from cia402appl_old.h */
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x607A = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    /* BEGIN additive content from cia402appl_old.h */
    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};
/* END additive content from cia402appl_old.h */

/** \brief Object 0x607A (Target Position) object name*/
OBJCONST UCHAR OBJMEM aName0x607A[] = "Target Position";


/* BEGIN additive content from cia402appl_old.h */
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x607C = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_FLASH,
    .local_pdo=OBJECT_PDO_MAP_LOCAL,
    .gl_obj_map=0x607C0020
};
/* END additive content from cia402appl_old.h */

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

/* BEGIN additive content from cia402appl_old.h */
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
/* END additive content from cia402appl_old.h */

/** \brief Object 0x607D (Software Position Limit) object and entry names*/
OBJCONST UCHAR OBJMEM aName0x607D[] = "Software Position Limit\000Min position limit\000Max position limit\000\377";


/* BEGIN additive content from cia402appl_old.h */
/** \brief Object 0x607F (Max profile velocity) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x607F = {
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,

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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x60800020
};

/** \brief Object 0x6080 (Max Motor Speed) object name*/
OBJCONST UCHAR OBJMEM aName0x6080[] = "Max Motor Speed";
/* END additive content from cia402appl_old.h */


/* BEGIN additive content from cia402appl_old.h */
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6081 = 
{
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),
    
    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x60810020

};
/* END additive content from cia402appl_old.h */

/** \brief Object 0x6081 (profile_velocity) object name*/
OBJCONST UCHAR OBJMEM aName0x6081[] = "profile_velocity";


/* BEGIN additive content from cia402appl_old.h */
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6083 = {
  .DataType=DEFTYPE_UNSIGNED32, 
  .BitLength=0x20, 
  .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),
  .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
  .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
  .operaton_method=OBJECT_OPERATION_METHOD_A,
  .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
  .local_pdo=OBJECT_PDO_MAP_REMOTE,
  .gl_obj_map=0x60830020
};
/* END additive content from cia402appl_old.h */

/** \brief Object 0x6083 (Profile Acceleration) object name*/
OBJCONST UCHAR OBJMEM aName0x6083[] = "Profile Acceleration";


/* BEGIN additive content from cia402appl_old.h */
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6084 = {
  .DataType=DEFTYPE_UNSIGNED32, 
  .BitLength=0x20, 
  .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),
  
  .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
  .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
  .operaton_method=OBJECT_OPERATION_METHOD_A,
  .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
  .local_pdo=OBJECT_PDO_MAP_REMOTE,
  .gl_obj_map=0x60840020
};
/* END additive content from cia402appl_old.h */

/** \brief Object 0x6084 (Profile Deceleration) object name*/
OBJCONST UCHAR OBJMEM aName0x6084[] = "Profile Deceleration";


/* BEGIN additive content from cia402appl_old.h */
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6085 = {
  .DataType=DEFTYPE_INTEGER32, 
  .BitLength=0x20,
  .ObjAccess=ACCESS_READWRITE
  
};
/* END additive content from cia402appl_old.h */

/** \brief Object 0x6085 (Quickstop Declaration) object name*/
OBJCONST UCHAR OBJMEM aName0x6085[] = "Quickstop Declaration";

//brief Object 0x6091 (Gear ratio) entry description

/* BEGIN additive content from cia402appl_old.h */
/**
 * \brief Object 0x6091 (Gear ratio) entry description
 *
 * Subindex 0<br>
 * Subindex 1 : Motor revolutions<br>
 * Subindex 2 : Shaft revolutions
 */
/* END additive content from cia402appl_old.h */
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x6091[] = {


/* BEGIN additive content from cia402appl_old.h */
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
/* END additive content from cia402appl_old.h */

/** \brief Object 0x6091 (Gear ratio) object and entry names*/
OBJCONST UCHAR OBJMEM aName0x6091[] = "Gear ratio\000Motor revolutions\000Shaft revolutions\000\377";


/* BEGIN additive content from cia402appl_old.h */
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
/* END additive content from cia402appl_old.h */

/** \brief Object 0x6098 (Homing Method) object name*/
OBJCONST UCHAR OBJMEM aName0x6098[] = "Homing Method";

/** 

/* BEGIN additive content from cia402appl_old.h */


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
/* END additive content from cia402appl_old.h */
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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x60990120

        
    },
    {
      .DataType=DEFTYPE_UNSIGNED32, 
      .BitLength=0x20, 
      .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),
      
      .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_FLASH,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x60990220
    }

};
/* END additive content from cia402appl_old.h */

/** \brief Object 0x6099 (Homing speeds) object and entry names*/
OBJCONST UCHAR OBJMEM aName0x6099[] = "Homing speeds\001Speed during search for switch\002Speed during search for zero";


/* BEGIN additive content from cia402appl_old.h */
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x609A = {
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING,

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_FLASH,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x609A0020
};
/* END additive content from cia402appl_old.h */

/** \brief Object 0x609A (Homing Acceleration) object name*/
OBJCONST UCHAR OBJMEM aName0x609A[] = "Homing Acceleration";

/** 

/* BEGIN additive content from cia402appl_old.h */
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

     /* BEGIN additive content from cia402appl_old.h */
    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};

/**< \brief Object 0x60B2 (Torque Offset) object name */
OBJCONST UCHAR OBJMEM aName0x60B2[] = "Torque Offset";

/**< \brief Object 0x60B8 (Touch Probe Function) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60B8 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};

/**< \brief Object 0x60B8 (Touch Probe Function) object name*/
OBJCONST UCHAR OBJMEM aName0x60B8[] = "Touch Probe Function";

/**< \brief Object 0x60B9 (Touch Probe Status) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60B9 = {
    .DataType=DEFTYPE_UNSIGNED16, 
    .BitLength=0x10, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};

/**< \brief Object 0x60B9 (Touch Probe Status) object name*/
OBJCONST UCHAR OBJMEM aName0x60B9[] = "Touch Probe Status";

/**< \brief Object 0x60BA (Touch Probe Pos 1 Pos Value) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60BA = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};

/**< \brief Object 0x60BA (Touch Probe Pos 1 Pos Value) object name*/
OBJCONST UCHAR OBJMEM aName0x60BA[] = "Touch Probe1 RaisePos Value";

/**< \brief Object 0x60BB (Touch Probe NPos 1 Pos Value) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60BB = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};

/**< \brief Object 0x60BB (Touch Probe NPos 1 Pos Value) object name*/
OBJCONST UCHAR OBJMEM aName0x60BB[] = "Touch Probe1 FallPos Value";


/**< \brief Object 0x60BC (Touch Probe Pos 2 Pos Value) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60BC = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};

/**< \brief Object 0x60BC (Touch Probe Pos 2 Pos Value) object name*/
OBJCONST UCHAR OBJMEM aName0x60BC[] = "Touch Probe2 RaisePos Value";

/**< \brief Object 0x60BD (Touch Probe Pos 2 Pos Value) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60BD = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};

/**< \brief Object 0x60BD (Touch Probe Pos 2 Pos Value) object name*/
OBJCONST UCHAR OBJMEM aName0x60BD[] = "Touch Probe2 FallPos Value";

/**
/* END additive content from cia402appl_old.h */

OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x60C2[] = {


/* BEGIN additive content from cia402appl_old.h */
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
/* END additive content from cia402appl_old.h */


/* BEGIN additive content from cia402appl_old.h */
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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x60E00010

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
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x60E10010
};

/**< \brief Object 0x60E1 (Negative Torque Limit Value ) object name*/
OBJCONST UCHAR OBJMEM aName0x60E1[] = "Negative Torque Limit Value";

/**< \brief Object 0x60F4 (Following Error Actual Value) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60F4 = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_TXPDOMAPPING),

     /* BEGIN additive content from cia402appl_old.h */
    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL

};

/**< \brief Object 0x60F4 (Following Error Actual Value) object name*/
OBJCONST UCHAR OBJMEM aName0x60F4[] = "Following Error Actual Value";

/**< \brief Object 0x60FD (Digital Inputs) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60FD = {
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE,
    .gl_obj_map=0x60FD0020
};
/* END additive content from cia402appl_old.h */

/**< \brief Object 0x60FD (Digital Inputs) object name*/
OBJCONST UCHAR OBJMEM aName0x60FD[] = "Digital Inputs";



///0x60FE
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x60FE[] = {

/* BEGIN additive content from cia402appl_old.h */
    {
        .DataType=DEFTYPE_UNSIGNED8, 
        .BitLength=0x08, 
        .ObjAccess=ACCESS_READ,
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        
    },
    {
        .DataType=DEFTYPE_UNSIGNED32, 
        .BitLength=0x20, 
        .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),
    
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x60FE0120
    },
    {DEFTYPE_UNSIGNED32, 0x20, (ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING)}};
/* END additive content from cia402appl_old.h */

OBJCONST UCHAR OBJMEM aName0x60FE[] = "OUT_IO\000Physical outputs\000Bit mask\000\377";


/* BEGIN additive content from cia402appl_old.h */
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x60FF = {
    .DataType=DEFTYPE_INTEGER32, 
    .BitLength=0x20, 
    .ObjAccess=(ACCESS_READWRITE|OBJACCESS_RXPDOMAPPING),
  
     /* BEGIN additive content from cia402appl_old.h */
    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL
};

/** \brief Object 0x61F2 (Position Actual Value2) entry description*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x61F2 = {

.DataType=DEFTYPE_INTEGER32, 
.BitLength=0x20, 
.ObjAccess=(ACCESS_READ|OBJACCESS_TXPDOMAPPING),

 /* BEGIN additive content from cia402appl_old.h */
    .core_share_method.all=VALUE_PTR_LOCAL_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_LOCAL

};

/** \brief Object 0x61F2 (Position Actual Value2) object name*/
OBJCONST UCHAR OBJMEM aName0x61F2[] = "Position Actual Value 2";

/** \brief Object 0x60FF (Target Velocity) object name*/
OBJCONST UCHAR OBJMEM aName0x60FF[] = "Target Velocity";


/* BEGIN additive content from cia402appl_old.h */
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
/* END additive content from cia402appl_old.h */


/* BEGIN additive content from cia402appl_old.h */
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x6502 = {
    .DataType=DEFTYPE_UNSIGNED32, 
    .BitLength=0x20, 
    .ObjAccess=ACCESS_READ,
/* END additive content from cia402appl_old.h */

/*ECATCHANGE_END(V5.13) CIA402 1*/

/* BEGIN additive content from cia402appl_old.h */
    .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
    .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
    .operaton_method=OBJECT_OPERATION_METHOD_A,
    .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
    .local_pdo=OBJECT_PDO_MAP_REMOTE
};

/* END additive content from cia402appl_old.h */
/** \brief Object 0x6502 (Supported Drive Modes) object name*/
OBJCONST UCHAR OBJMEM aName0x6502[] = "Supported Drive Modes";
/** @}*/


/* BEGIN additive content from cia402appl_old.h */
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
/* END additive content from cia402appl_old.h */



/* BEGIN additive content from cia402appl_old.h */
/** \brief 0xE001 PSO1 point: 64 signed 32-bit compare positions. */
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0xE001[] = {
    { /* SubIndex 0: local fixed highest subindex */
        .DataType=DEFTYPE_UNSIGNED8,
        .BitLength=0x08,
        .ObjAccess=ACCESS_READ,
    },
    { /* SubIndex 0x01 -> 0x2213:01 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22130120,
    },
    { /* SubIndex 0x02 -> 0x2213:02 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22130220,
    },
    { /* SubIndex 0x03 -> 0x2213:03 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22130320,
    },
    { /* SubIndex 0x04 -> 0x2213:04 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22130420,
    },
    { /* SubIndex 0x05 -> 0x2213:05 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22130520,
    },
    { /* SubIndex 0x06 -> 0x2213:06 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22130620,
    },
    { /* SubIndex 0x07 -> 0x2213:07 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22130720,
    },
    { /* SubIndex 0x08 -> 0x2213:08 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22130820,
    },
    { /* SubIndex 0x09 -> 0x2213:09 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22130920,
    },
    { /* SubIndex 0x0A -> 0x2213:0A */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22130A20,
    },
    { /* SubIndex 0x0B -> 0x2213:0B */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22130B20,
    },
    { /* SubIndex 0x0C -> 0x2213:0C */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22130C20,
    },
    { /* SubIndex 0x0D -> 0x2213:0D */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22130D20,
    },
    { /* SubIndex 0x0E -> 0x2213:0E */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22130E20,
    },
    { /* SubIndex 0x0F -> 0x2213:0F */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22130F20,
    },
    { /* SubIndex 0x10 -> 0x2213:10 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22131020,
    },
    { /* SubIndex 0x11 -> 0x2213:11 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22131120,
    },
    { /* SubIndex 0x12 -> 0x2213:12 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22131220,
    },
    { /* SubIndex 0x13 -> 0x2213:13 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22131320,
    },
    { /* SubIndex 0x14 -> 0x2213:14 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22131420,
    },
    { /* SubIndex 0x15 -> 0x2213:15 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22131520,
    },
    { /* SubIndex 0x16 -> 0x2213:16 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22131620,
    },
    { /* SubIndex 0x17 -> 0x2213:17 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22131720,
    },
    { /* SubIndex 0x18 -> 0x2213:18 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22131820,
    },
    { /* SubIndex 0x19 -> 0x2213:19 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22131920,
    },
    { /* SubIndex 0x1A -> 0x2213:1A */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22131A20,
    },
    { /* SubIndex 0x1B -> 0x2213:1B */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22131B20,
    },
    { /* SubIndex 0x1C -> 0x2213:1C */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22131C20,
    },
    { /* SubIndex 0x1D -> 0x2213:1D */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22131D20,
    },
    { /* SubIndex 0x1E -> 0x2213:1E */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22131E20,
    },
    { /* SubIndex 0x1F -> 0x2213:1F */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22131F20,
    },
    { /* SubIndex 0x20 -> 0x2213:20 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22132020,
    },
    { /* SubIndex 0x21 -> 0x2213:21 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22132120,
    },
    { /* SubIndex 0x22 -> 0x2213:22 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22132220,
    },
    { /* SubIndex 0x23 -> 0x2213:23 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22132320,
    },
    { /* SubIndex 0x24 -> 0x2213:24 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22132420,
    },
    { /* SubIndex 0x25 -> 0x2213:25 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22132520,
    },
    { /* SubIndex 0x26 -> 0x2213:26 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22132620,
    },
    { /* SubIndex 0x27 -> 0x2213:27 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22132720,
    },
    { /* SubIndex 0x28 -> 0x2213:28 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22132820,
    },
    { /* SubIndex 0x29 -> 0x2213:29 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22132920,
    },
    { /* SubIndex 0x2A -> 0x2213:2A */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22132A20,
    },
    { /* SubIndex 0x2B -> 0x2213:2B */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22132B20,
    },
    { /* SubIndex 0x2C -> 0x2213:2C */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22132C20,
    },
    { /* SubIndex 0x2D -> 0x2213:2D */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22132D20,
    },
    { /* SubIndex 0x2E -> 0x2213:2E */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22132E20,
    },
    { /* SubIndex 0x2F -> 0x2213:2F */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22132F20,
    },
    { /* SubIndex 0x30 -> 0x2213:30 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22133020,
    },
    { /* SubIndex 0x31 -> 0x2213:31 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22133120,
    },
    { /* SubIndex 0x32 -> 0x2213:32 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22133220,
    },
    { /* SubIndex 0x33 -> 0x2213:33 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22133320,
    },
    { /* SubIndex 0x34 -> 0x2213:34 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22133420,
    },
    { /* SubIndex 0x35 -> 0x2213:35 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22133520,
    },
    { /* SubIndex 0x36 -> 0x2213:36 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22133620,
    },
    { /* SubIndex 0x37 -> 0x2213:37 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22133720,
    },
    { /* SubIndex 0x38 -> 0x2213:38 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22133820,
    },
    { /* SubIndex 0x39 -> 0x2213:39 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22133920,
    },
    { /* SubIndex 0x3A -> 0x2213:3A */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22133A20,
    },
    { /* SubIndex 0x3B -> 0x2213:3B */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22133B20,
    },
    { /* SubIndex 0x3C -> 0x2213:3C */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22133C20,
    },
    { /* SubIndex 0x3D -> 0x2213:3D */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22133D20,
    },
    { /* SubIndex 0x3E -> 0x2213:3E */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22133E20,
    },
    { /* SubIndex 0x3F -> 0x2213:3F */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22133F20,
    },
    { /* SubIndex 0x40 -> 0x2213:40 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22134020,
    },
};
OBJCONST UCHAR OBJMEM aName0xE001[] = "PSO1 point";

/** \brief 0xE002 PSO2 point: 64 signed 32-bit compare positions. */
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0xE002[] = {
    { /* SubIndex 0: local fixed highest subindex */
        .DataType=DEFTYPE_UNSIGNED8,
        .BitLength=0x08,
        .ObjAccess=ACCESS_READ,
    },
    { /* SubIndex 0x01 -> 0x2214:01 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22140120,
    },
    { /* SubIndex 0x02 -> 0x2214:02 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22140220,
    },
    { /* SubIndex 0x03 -> 0x2214:03 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22140320,
    },
    { /* SubIndex 0x04 -> 0x2214:04 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22140420,
    },
    { /* SubIndex 0x05 -> 0x2214:05 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22140520,
    },
    { /* SubIndex 0x06 -> 0x2214:06 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22140620,
    },
    { /* SubIndex 0x07 -> 0x2214:07 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22140720,
    },
    { /* SubIndex 0x08 -> 0x2214:08 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22140820,
    },
    { /* SubIndex 0x09 -> 0x2214:09 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22140920,
    },
    { /* SubIndex 0x0A -> 0x2214:0A */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22140A20,
    },
    { /* SubIndex 0x0B -> 0x2214:0B */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22140B20,
    },
    { /* SubIndex 0x0C -> 0x2214:0C */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22140C20,
    },
    { /* SubIndex 0x0D -> 0x2214:0D */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22140D20,
    },
    { /* SubIndex 0x0E -> 0x2214:0E */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22140E20,
    },
    { /* SubIndex 0x0F -> 0x2214:0F */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22140F20,
    },
    { /* SubIndex 0x10 -> 0x2214:10 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22141020,
    },
    { /* SubIndex 0x11 -> 0x2214:11 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22141120,
    },
    { /* SubIndex 0x12 -> 0x2214:12 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22141220,
    },
    { /* SubIndex 0x13 -> 0x2214:13 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22141320,
    },
    { /* SubIndex 0x14 -> 0x2214:14 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22141420,
    },
    { /* SubIndex 0x15 -> 0x2214:15 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22141520,
    },
    { /* SubIndex 0x16 -> 0x2214:16 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22141620,
    },
    { /* SubIndex 0x17 -> 0x2214:17 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22141720,
    },
    { /* SubIndex 0x18 -> 0x2214:18 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22141820,
    },
    { /* SubIndex 0x19 -> 0x2214:19 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22141920,
    },
    { /* SubIndex 0x1A -> 0x2214:1A */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22141A20,
    },
    { /* SubIndex 0x1B -> 0x2214:1B */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22141B20,
    },
    { /* SubIndex 0x1C -> 0x2214:1C */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22141C20,
    },
    { /* SubIndex 0x1D -> 0x2214:1D */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22141D20,
    },
    { /* SubIndex 0x1E -> 0x2214:1E */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22141E20,
    },
    { /* SubIndex 0x1F -> 0x2214:1F */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22141F20,
    },
    { /* SubIndex 0x20 -> 0x2214:20 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22142020,
    },
    { /* SubIndex 0x21 -> 0x2214:21 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22142120,
    },
    { /* SubIndex 0x22 -> 0x2214:22 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22142220,
    },
    { /* SubIndex 0x23 -> 0x2214:23 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22142320,
    },
    { /* SubIndex 0x24 -> 0x2214:24 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22142420,
    },
    { /* SubIndex 0x25 -> 0x2214:25 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22142520,
    },
    { /* SubIndex 0x26 -> 0x2214:26 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22142620,
    },
    { /* SubIndex 0x27 -> 0x2214:27 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22142720,
    },
    { /* SubIndex 0x28 -> 0x2214:28 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22142820,
    },
    { /* SubIndex 0x29 -> 0x2214:29 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22142920,
    },
    { /* SubIndex 0x2A -> 0x2214:2A */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22142A20,
    },
    { /* SubIndex 0x2B -> 0x2214:2B */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22142B20,
    },
    { /* SubIndex 0x2C -> 0x2214:2C */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22142C20,
    },
    { /* SubIndex 0x2D -> 0x2214:2D */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22142D20,
    },
    { /* SubIndex 0x2E -> 0x2214:2E */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22142E20,
    },
    { /* SubIndex 0x2F -> 0x2214:2F */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22142F20,
    },
    { /* SubIndex 0x30 -> 0x2214:30 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22143020,
    },
    { /* SubIndex 0x31 -> 0x2214:31 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22143120,
    },
    { /* SubIndex 0x32 -> 0x2214:32 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22143220,
    },
    { /* SubIndex 0x33 -> 0x2214:33 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22143320,
    },
    { /* SubIndex 0x34 -> 0x2214:34 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22143420,
    },
    { /* SubIndex 0x35 -> 0x2214:35 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22143520,
    },
    { /* SubIndex 0x36 -> 0x2214:36 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22143620,
    },
    { /* SubIndex 0x37 -> 0x2214:37 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22143720,
    },
    { /* SubIndex 0x38 -> 0x2214:38 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22143820,
    },
    { /* SubIndex 0x39 -> 0x2214:39 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22143920,
    },
    { /* SubIndex 0x3A -> 0x2214:3A */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22143A20,
    },
    { /* SubIndex 0x3B -> 0x2214:3B */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22143B20,
    },
    { /* SubIndex 0x3C -> 0x2214:3C */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22143C20,
    },
    { /* SubIndex 0x3D -> 0x2214:3D */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22143D20,
    },
    { /* SubIndex 0x3E -> 0x2214:3E */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22143E20,
    },
    { /* SubIndex 0x3F -> 0x2214:3F */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22143F20,
    },
    { /* SubIndex 0x40 -> 0x2214:40 */
        .DataType=DEFTYPE_INTEGER32,
        .BitLength=0x20,
        .ObjAccess=ACCESS_READWRITE,
        .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
        .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
        .operaton_method=OBJECT_OPERATION_METHOD_A,
        .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
        .local_pdo=OBJECT_PDO_MAP_REMOTE,
        .gl_obj_map=0x22144020,
    },
};
OBJCONST UCHAR OBJMEM aName0xE002[] = "PSO2 point";


/** \brief Object 0xE000 (IO Points) object and entry names*/
OBJCONST UCHAR OBJMEM aName0xE000[] = "io point pos";

#endif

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
0x0,/*201B*/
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
0x0,//20AA
0x0,//20AB
0xF0,/*20AC*/
0x0,//20AD
0x0,//20AE
0x0,/*(UINT16) 0x20B1 Position Compare 1 point count, default 0*/
0x0,/*(UINT16) 0x20B2 Position Compare 2 point count, default 0*/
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
0x0,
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
0x0,/*(INT32) Following Error Actual Value 0x60F4*/
//0x0,/*(UINT32) Digital Inputs 0x60FD*/
//{2,0x0,0x0},/*TOBJ60FE*/
0x0,/*(INT32) Target Velocity 0x60FF*/
0x0,//0x61F2
0x0,/*(INT16) Motor Type 0x6402*/
0x1dd,/*(UINT32) Supported Drive Modes 0x6502*/
//{COMM_OBJECT_SUM,0x0,0x0}///0x5FFF
{OBJ_POINT_POS_SUM-1,0x0,0x0},//0xE000  //
{ECAT_POS_CMP_POINT_COUNT, {0}},/*0xE001: SubIndex0=64, all 64 INT32 positions=0*/
{ECAT_POS_CMP_POINT_COUNT, {0}},/*0xE002: SubIndex0=64, all 64 INT32 positions=0*/
}
#endif
;
/** @}*/



PROTO UINT8 Write0xF030( UINT16 index, UINT8 subindex, UINT32 dataSize, UINT16 MBXMEM * pData, UINT8 bCompleteAccess );

#ifdef _CiA402_
/* END additive content from cia402appl_old.h */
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


/* BEGIN additive content from cia402appl_old.h */
OBJCONST UCHAR OBJMEM aName0xF000[] = "Modular device profile\000Module index distance\000Maximum number of modules\000\377";
/* END additive content from cia402appl_old.h */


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

/* BEGIN additive content from cia402appl_old.h */
OBJCONST UCHAR OBJMEM aName0xF010[] = "Module profile list";
/* END additive content from cia402appl_old.h */


/** 
 * \brief 0xF030 (Configured Modules Ident) entry descriptions
 *
 * Subindex 0<br>
 * SubIndex x
 * (x > 0)
 */

/* BEGIN additive content from cia402appl_old.h */
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0xF030[3] = {
/* END additive content from cia402appl_old.h */
   {DEFTYPE_UNSIGNED8, 0x08, (ACCESS_READ|ACCESS_WRITE_PREOP)},
   {DEFTYPE_UNSIGNED32, 0x20, (ACCESS_READ|ACCESS_WRITE_PREOP)},
   {DEFTYPE_UNSIGNED32, 0x20, (ACCESS_READ|ACCESS_WRITE_PREOP)}};

/**
 * \brief 0xF030 (Configured Modules Ident) object name
 *
 * no entry names defined because the object is an array (for every entry > 0 "SubIndex xxx" is returned)
 */    

/* BEGIN additive content from cia402appl_old.h */

OBJCONST UCHAR OBJMEM aName0xF030[] = "Configured module Ident list";
/* END additive content from cia402appl_old.h */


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
 *\brief Base CiA402 device object dictionary
 */

/* BEGIN additive content from cia402appl_old.h */
/*if _PIC18 is enabled the object dictionary is fixed defined in coeappl.c*/
/* END additive content from cia402appl_old.h */
PROTO TOBJECT    OBJMEM ApplicationObjDic[]
#ifdef _CiA402_
/* BEGIN additive content from cia402appl_old.h */
={
   /* Object 0x1C12 */
/* END additive content from cia402appl_old.h */
   {NULL,NULL, 0x1C12, {DEFTYPE_UNSIGNED16, MAX_DYN_PDOOBJ | (OBJCODE_ARR << 8)}, asPDOAssignEntryDesc, aName0x1C12, &sRxPDOassign, NULL, NULL, 0x0000 },
   /* Object 0x1C13 */

/* BEGIN additive content from cia402appl_old.h */
    /* Object 0x1C13 */
/* END additive content from cia402appl_old.h */
   {NULL,NULL, 0x1C13, {DEFTYPE_UNSIGNED16, MAX_DYN_PDOOBJ | (OBJCODE_ARR << 8)}, asPDOAssignEntryDesc, aName0x1C13, &sTxPDOassign, NULL, NULL, 0x0000 },


/* BEGIN additive content from cia402appl_old.h */
   /* Object 0x6000 */
   {NULL,NULL, 0x6000, {DEFTYPE_UNSIGNED32, 0 | (OBJCODE_VAR << 8)}, &EntryDesc0x6000, aName0x6000, &InputCounter, NULL, NULL, 0x0000 },
   /* Object 0x7010 */
   {NULL,NULL, 0x7010, {DEFTYPE_UNSIGNED32, 0 | (OBJCODE_VAR << 8)}, &EntryDesc0x7010, aName0x7010, &OutputCounter, NULL, NULL, 0x0000 },
	    /* Object 0xF000 */
   {NULL,NULL,   0xF000, {DEFTYPE_RECORD, 2 | (OBJCODE_REC << 8)}, asEntryDesc0xF000, aName0xF000, &sModulardeviceprofile, NULL, NULL, 0x0000 },
    /* Object 0xF010 */
   {NULL,NULL,   0xF010, {DEFTYPE_UNSIGNED32, MAX_AXES | (OBJCODE_ARR << 8)}, asEntryDesc0xF010, aName0xF010, &sModulelist, NULL, NULL, 0x0000 },
    /* Object 0xF030 */
   {NULL,NULL,   0xF030, {DEFTYPE_UNSIGNED32, MAX_AXES | (OBJCODE_ARR << 8)}, asEntryDesc0xF030, aName0xF030, &sConfiguredModuleIdentList, NULL, Write0xF030, 0x0000 },
   /* Object 0xF050 */
   {NULL,NULL, 0xF050, {DEFTYPE_UNSIGNED32, MAX_AXES | (OBJCODE_ARR << 8)}, asEntryDesc0xF050, aName0xF050, &sDetectedModuleIdentList, NULL, NULL, 0x0000 },
   {NULL,NULL, 0xFFFF, {0, 0}, NULL, NULL, NULL, NULL, NULL, 0x000}}
#endif
;




/**
 *\brief Object dictionary related to on CiA402 Axis
 */
PROTO TOBJECT    OBJMEM DefCiA402AxisObjDic[]
#ifdef _CiA402_
= {


/* BEGIN additive content from cia402appl_old.h */
   /* Object 0x1600 */
   {NULL,NULL, 0x1600, {DEFTYPE_PDOMAPPING, ENTRIES_1600 | (OBJCODE_REC << 8)}, asEntryDesc0x1600, aName0x1600, NULL, NULL,NULL, 0x0000 },
   /* Object 0x1601 */
/* END additive content from cia402appl_old.h */
   {NULL,NULL, 0x1601, {DEFTYPE_PDOMAPPING, ENTRIES_1601 | (OBJCODE_REC << 8)}, asEntryDesc0x1601, aName0x1601,NULL, NULL,NULL, 0x0000 },
    /* Object 0x1602 */
   {NULL,NULL, 0x1602, {DEFTYPE_PDOMAPPING, ENTRIES_1602 | (OBJCODE_REC << 8)}, asEntryDesc0x1602, aName0x1602, NULL, NULL,NULL, 0x0000 },
   /* Object 0x1603 */
   {NULL,NULL, 0x1603, {DEFTYPE_PDOMAPPING, ENTRIES_1603 | (OBJCODE_REC << 8)}, asEntryDesc0x1603, aName0x1603, NULL, NULL,NULL, 0x0000 },
   /* Object 0x1604 */
   {NULL,NULL, 0x1604, {DEFTYPE_PDOMAPPING, ENTRIES_1604 | (OBJCODE_REC << 8)}, asEntryDesc0x1604, aName0x1604, NULL, NULL,NULL, 0x0000 },
   /* Object 0x1A00 */

/* BEGIN additive content from cia402appl_old.h */
   {NULL,NULL, 0x1A00, {DEFTYPE_PDOMAPPING, ENTRIES_1A00 | (OBJCODE_REC << 8)}, asEntryDesc0x1A00, aName0x1A00, NULL,NULL,NULL, 0x0000 },
/* END additive content from cia402appl_old.h */
   /* Object 0x1A01 */

/* BEGIN additive content from cia402appl_old.h */
   {NULL,NULL, 0x1A01, {DEFTYPE_PDOMAPPING, ENTRIES_1A01 | (OBJCODE_REC << 8)}, asEntryDesc0x1A01, aName0x1A01, NULL, NULL,NULL, 0x0000 },
/* END additive content from cia402appl_old.h */
   /* Object 0x1A02 */

/* BEGIN additive content from cia402appl_old.h */
   {NULL,NULL, 0x1A02, {DEFTYPE_PDOMAPPING, ENTRIES_1A02 | (OBJCODE_REC << 8)}, asEntryDesc0x1A02, aName0x1A02, NULL, NULL,NULL, 0x0000 },
/* END additive content from cia402appl_old.h */
   /* Object 0x1A03 */
   {NULL,NULL, 0x1A03, {DEFTYPE_PDOMAPPING, ENTRIES_1A03 | (OBJCODE_REC << 8)}, asEntryDesc0x1A03, aName0x1A03, NULL, NULL,NULL, 0x0000 },
   /* Object 0x1A04 */
   {NULL,NULL, 0x1A04, {DEFTYPE_PDOMAPPING, ENTRIES_1A04 | (OBJCODE_REC << 8)}, asEntryDesc0x1A04, aName0x1A04, NULL, NULL,NULL, 0x0000 },

/* BEGIN additive content from cia402appl_old.h */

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
   {NULL,NULL, 0x2009, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2009, aName0x2009, NULL, NULL, NULL, 0x0000},
   /* Object 0x200A */
   {NULL,NULL, 0x200A, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x200A, aName0x200A, NULL, NULL, NULL, 0x0000},
   /* Object 0x200B */
   {NULL,NULL, 0x200B, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x200B, aName0x200B, NULL, NULL, NULL, 0x0000},
   /* Object 0x200C */
   {NULL,NULL, 0x200C, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x200C, aName0x200C, NULL, NULL, NULL, 0x0000},
   /* Object 0x200D */
   {NULL,NULL, 0x200D, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x200D, aName0x200D, NULL, NULL, NULL, 0x0000 },

   /* Object 0x200E */
   {NULL,NULL, 0x200E, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x200E, aName0x200E, NULL, NULL, NULL, 0x0000 },
   /* Object 0x200F */
   {NULL,NULL, 0x200F, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x200F, aName0x200F, NULL, NULL, NULL, 0x0000 },
   /* Object 0x2010 */
   {NULL,NULL, 0x2010, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2010, aName0x2010, NULL, NULL, NULL, 0x0000 },
   /* Object 0x2011 */
   {NULL,NULL, 0x2011, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2011, aName0x2011, NULL, NULL, NULL, 0x0000 },

    /* Object 0x2012 */
   {NULL,NULL, 0x2012, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2012, aName0x2012, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2013 */
   {NULL,NULL, 0x2013, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2013, aName0x2013, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2014 */
   {NULL,NULL, 0x2014, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2014, aName0x2014, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2015 */
   {NULL,NULL, 0x2015, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2015, aName0x2015, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2016 */
   {NULL,NULL, 0x2016, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2016, aName0x2016, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2017 */
   {NULL,NULL, 0x2017, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2017, aName0x2017, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2018 */
   {NULL,NULL, 0x2018, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2018, aName0x2018, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2019 */
   {NULL,NULL, 0x2019, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2019, aName0x2019, NULL, NULL, NULL, 0x0000 },

   /* Object 0x201A */
   {NULL,NULL, 0x201A, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x201A, aName0x201A, NULL, NULL, NULL, 0x0000 },

   /* Object 0x201B */
   {NULL,NULL, 0x201B, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x201B, aName0x201B, NULL, NULL, NULL, 0x0000 },

   /* Object 0x201C */
   {NULL,NULL, 0x201C, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x201C, aName0x201C, NULL, NULL, NULL, 0x0000 },

   //201D
   {NULL,NULL, 0x201D, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x201D, aName0x201D, NULL, NULL, NULL, 0x0000 },
   //201E
   {NULL,NULL, 0x201E, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x201E, aName0x201E, NULL, NULL, NULL, 0x0000 },
   /* Object 0x201F */
   {NULL,NULL, 0x201F, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x201F, aName0x201F, NULL, NULL, NULL, 0x0000 },
   /* Object 0x2020 */
   {NULL,NULL, 0x2020, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2020, aName0x2020, NULL, NULL, NULL, 0x0000 },
   /* Object 0x2021 */
   {NULL,NULL, 0x2021, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2021, aName0x2021, NULL, NULL, NULL, 0x0000 },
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
   {NULL,NULL, 0x202F, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x202F, aName0x202F, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2032 */
   {NULL,NULL, 0x2032, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2032, aName0x2032, NULL, NULL, NULL, 0x0000},
   
   /* Object 0x2033 */
   {NULL,NULL, 0x2033, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2033, aName0x2033, NULL, NULL, NULL, 0x0000 },
   
   /* Object 0x2034 */
   {NULL,NULL, 0x2034, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2034, aName0x2034, NULL, NULL, NULL, 0x0000 },
   
   /* Object 0x2035 */
   {NULL,NULL, 0x2035, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2035, aName0x2035, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2036 */
   {NULL,NULL, 0x2036, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2036, aName0x2036, NULL, NULL, NULL, 0x0000 },

  /* Object 0x2037 */
   {NULL,NULL, 0x2037, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2037, aName0x2037, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2038 */
   {NULL,NULL, 0x2038, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2038, aName0x2038, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2039 */
   {NULL,NULL, 0x2039, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2039, aName0x2039, NULL, NULL, NULL, 0x0000 },

   /* Object 0x203A */
   {NULL,NULL, 0x203A, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x203A, aName0x203A, NULL, NULL, NULL, 0x0000 },

    /* Object 0x203b */
   {NULL,NULL, 0x203B, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x203B, aName0x203B, NULL, NULL, NULL, 0x0000 },
   
   /* Object 0x203c */
   {NULL,NULL, 0x203C, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x203C, aName0x203C, NULL, NULL, NULL, 0x0000 },

    /* Object 0x203D */
   {NULL,NULL, 0x203D, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x203D, aName0x203D, NULL, NULL, NULL, 0x0000 },

    /* Object 0x203F */
   {NULL,NULL, 0x203F, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x203F, aName0x203F, NULL, NULL, NULL, 0x0000 },

    /* Object 0x2040 */
   {NULL,NULL, 0x2040, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2040, aName0x2040, NULL, NULL, NULL, 0x0000 },

   /* Object 0x2042 */
   {NULL,NULL, 0x2042, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2042, aName0x2042, NULL, NULL, NULL, 0x0000},

   /* Object 0x2043 */
   {NULL,NULL, 0x2043, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x2043, aName0x2043, NULL, NULL, NULL, 0x0000},

    /* Object 0x20A9 */
   {NULL,NULL, 0x20A9, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x20A9, aName0x20A9, NULL, NULL, NULL, 0x0000},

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

   /* Object 0x20B1 */
   {NULL,NULL, 0x20B1, {DEFTYPE_UNSIGNED16, 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x20B1, aName0x20B1, NULL, NULL, NULL, 0x0000 },
   /* Object 0x20B2 */
   {NULL,NULL, 0x20B2, {DEFTYPE_UNSIGNED16, 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x20B2, aName0x20B2, NULL, NULL, NULL, 0x0000 },

   //20C7
   {NULL,NULL, 0x20C7, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x20C7, aName0x20C7, NULL, NULL, NULL, 0x0000 },

   //3000
   {NULL,NULL, 0x3000, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x3000, aName0x3000, NULL, NULL, NULL, 0x0000},

   //3001
   {NULL,NULL, 0x3001, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x3001, aName0x3001, NULL, NULL, NULL, 0x0000},

   //3002
   {NULL,NULL, 0x3002, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x3002, aName0x3002, NULL, NULL, NULL, 0x0000},

   //3003
   {NULL,NULL, 0x3003, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x3003, aName0x3003, NULL, NULL, NULL, 0x0000 },

   //3020
   {NULL,NULL, 0x3020, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x3020, aName0x3020, NULL, NULL, NULL, 0x0000 },
   
   /* Object 0x5000 */
   {NULL,NULL, 0x5000, {DEFTYPE_RECORD , 2 | (OBJCODE_REC << 8),}, asEntryDesc0x5000, aName0x5000, NULL, NULL, NULL, 0x0000},
  
   
/* END additive content from cia402appl_old.h */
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

/* BEGIN additive content from cia402appl_old.h */
   /* Object 0x605D */
   {NULL,NULL, 0x605D, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x605D, aName0x605D, NULL, NULL, NULL, 0x0000 },
/* END additive content from cia402appl_old.h */
   /* Object 0x605E */
   {NULL,NULL, 0x605E, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x605E, aName0x605E, NULL, NULL, NULL, 0x0000 },

   /* Object 0x6060 */
    {NULL,NULL, 0x6060, {DEFTYPE_INTEGER8 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6060, aName0x6060, NULL,NULL,NULL, 0x0000 },
   /* Object 0x6061 */

/* BEGIN additive content from cia402appl_old.h */
   {NULL,NULL, 0x6061, {DEFTYPE_INTEGER8 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6061, aName0x6061, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6062 */
   {NULL,NULL, 0x6062, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6062, aName0x6062, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6063 */
   {NULL,NULL, 0x6063, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6063, aName0x6063, NULL, NULL, NULL, 0x0000 },
/* END additive content from cia402appl_old.h */


/* BEGIN additive content from cia402appl_old.h */
   {NULL,NULL, 0x6064, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6064, aName0x6064, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6065 */
   {NULL,NULL, 0x6065, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6065, aName0x6065, NULL, NULL, NULL, 0x0000 },
   /*object 0x6066*/
   {NULL,NULL, 0x6066, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6066, aName0x6066, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6067 */
/* END additive content from cia402appl_old.h */
   {NULL,NULL, 0x6067, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6067, aName0x6067, NULL, NULL, NULL, 0x0000 },
   /*object 0x6068*/
   {NULL,NULL, 0x6068, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6068, aName0x6068, NULL, NULL, NULL, 0x0000 },
   /* Object 0x606C */


/* BEGIN additive content from cia402appl_old.h */
    /* Object 0x606C */
/* END additive content from cia402appl_old.h */
   {NULL,NULL, 0x606C, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x606C, aName0x606C, NULL, NULL, NULL, 0x0000 },


/* BEGIN additive content from cia402appl_old.h */
   /*object 0x606D*/
   {NULL,NULL, 0x606D, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x606D, aName0x606D, NULL, NULL, NULL, 0x0000 },
   /*object 0x606E*/
   {NULL,NULL, 0x606E, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x606E, aName0x606E, NULL, NULL, NULL, 0x0000 },
   /*object 0x606F*/
   {NULL,NULL, 0x606F, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x606F, aName0x606F, NULL, NULL, NULL, 0x0000 },
   /*object 0x6070*/
   {NULL,NULL, 0x6070, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6070, aName0x6070, NULL, NULL, NULL, 0x0000 },

   //6071
/* END additive content from cia402appl_old.h */
   {NULL,NULL, 0x6071, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6071, aName0x6071, NULL, NULL, NULL, 0x0000 },

/* BEGIN additive content from cia402appl_old.h */
   /* Object 0x6072 */
   {NULL,NULL, 0x6072, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6072, aName0x6072, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6073 */
   {NULL,NULL, 0x6073, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6073, aName0x6073, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6075 */
   {NULL,NULL, 0x6075, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6075, aName0x6075, NULL, NULL, NULL, 0x0000 },
/* END additive content from cia402appl_old.h */
   /* Object 0x6077 */
   {NULL,NULL, 0x6077, {DEFTYPE_INTEGER16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6077, aName0x6077, NULL, NULL, NULL, 0x0000 },


/* BEGIN additive content from cia402appl_old.h */
    /* Object 0x607A */
/* END additive content from cia402appl_old.h */
   {NULL,NULL, 0x607A, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x607A, aName0x607A, NULL, NULL, NULL, 0x0000 },
   /* Object 0x607C */
   {NULL,NULL, 0x607C, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x607C, aName0x607C, NULL, NULL, NULL, 0x0000 },


/* BEGIN additive content from cia402appl_old.h */
   /* Object 0x607D */
   {NULL,NULL, 0x607D, {DEFTYPE_INTEGER32 , 2 | (OBJCODE_ARR << 8)}, asEntryDesc0x607D, aName0x607D, NULL, NULL, NULL, 0x0000 },
   /* Object 0x607F */
   {NULL,NULL, 0x607F, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x607F, aName0x607F, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6080 */
   {NULL,NULL, 0x6080, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6080, aName0x6080, NULL, NULL, NULL, 0x0000 },
   /* object 0x6081*/
   {NULL,NULL, 0x6081, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6081, aName0x6081, NULL, NULL,NULL, 0x0000},
/* END additive content from cia402appl_old.h */


/* BEGIN additive content from cia402appl_old.h */
   {NULL,NULL, 0x6083, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6083, aName0x6083, NULL, NULL, NULL, 0x0000},
/* END additive content from cia402appl_old.h */


/* BEGIN additive content from cia402appl_old.h */
   {NULL,NULL, 0x6084, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6084, aName0x6084, NULL, NULL, NULL, 0x0000},
/* END additive content from cia402appl_old.h */
   /* Object 0x6085 */
   {NULL,NULL, 0x6085, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6085, aName0x6085, NULL, NULL, NULL, 0x0000 },

/* BEGIN additive content from cia402appl_old.h */
   /* Object 0x6091 */
   {NULL,NULL, 0x6091, {DEFTYPE_UNSIGNED32 , 2 | (OBJCODE_ARR << 8)}, asEntryDesc0x6091, aName0x6091, NULL, NULL, NULL, 0x0000 },
   /* object 0x6093 */
   {NULL,NULL, 0x6093, {DEFTYPE_UNSIGNED32 , 2 | (OBJCODE_ARR << 8)}, asEntryDesc0x6093, aName0x6093, NULL, NULL, NULL, 0x0000 },
   /* object 0x6094 */
   {NULL,NULL, 0x6094, {DEFTYPE_UNSIGNED32 , 2 | (OBJCODE_ARR << 8)}, asEntryDesc0x6094, aName0x6094, NULL, NULL, NULL, 0x0000 },
/* END additive content from cia402appl_old.h */
   /* Object 0x6098 */
   {NULL,NULL, 0x6098, {DEFTYPE_INTEGER8 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6098, aName0x6098, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6099 */
   {NULL,NULL, 0x6099, {DEFTYPE_UNSIGNED32 , 2 | (OBJCODE_ARR << 8)}, asEntryDesc0x6099, aName0x6099, NULL, NULL, NULL, 0x0000 },
   /* Object 0x609A */
   {NULL,NULL, 0x609A, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x609A, aName0x609A, NULL, NULL, NULL, 0x0000 },

/* BEGIN additive content from cia402appl_old.h */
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
/* END additive content from cia402appl_old.h */
   /* Object 0x60C2 */
   {NULL,NULL, 0x60C2, {DEFTYPE_RECORD , 2 | (OBJCODE_REC << 8)}, asEntryDesc0x60C2, aName0x60C2, NULL, NULL, NULL, 0x0000 },

/* BEGIN additive content from cia402appl_old.h */
   /* Object 0x60E0*/
   {NULL,NULL, 0x60E0, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x60E0, aName0x60E0, NULL, NULL, NULL, 0x0000 },
   /* Object 0x60E1 */
   {NULL,NULL, 0x60E1, {DEFTYPE_UNSIGNED16 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x60E1, aName0x60E1, NULL, NULL, NULL, 0x0000 },
/* END additive content from cia402appl_old.h */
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
/* END additive content from cia402appl_old.h */
   /* Object 0x6502 */
   {NULL,NULL, 0x6502, {DEFTYPE_UNSIGNED32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6502, aName0x6502, NULL, NULL, NULL, 0x0000 },
    /* Object 0x2100 */
//   {NULL, NULL, 0x2100,{DEFTYPE_RECORD, 13 | (OBJCODE_REC << 8)}, asEntryDesc0x2100, aName0x2100, NULL, NULL, NULL, 0x0000 },

/* BEGIN additive content from cia402appl_old.h */

    /* Object 0x6864 */
   {NULL,NULL, 0x6864, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x6864, aName0x6864, NULL, NULL, NULL, 0x0000 },
/*ECATCHANGE_START(V5.11) COE1*/

   //{NULL,NULL, 0x5FFF, {DEFTYPE_UNSIGNED16, COMM_OBJECT_SUM | (OBJCODE_ARR << 8)}, asEntryDesc0x5FFF, aName0x5FFF, NULL, NULL, NULL, 0x0000 },
   /* Object 0x6099 */
   {NULL,NULL, 0xE000, {DEFTYPE_INTEGER32 , 64 | (OBJCODE_ARR << 8)}, asEntryDesc0xE000, aName0xE000, NULL, NULL, NULL, 0x0000 },
   /* Position compare point arrays (64 entries per EtherCAT object) */
   {NULL,NULL, 0xE001, {DEFTYPE_INTEGER32, ECAT_POS_CMP_POINT_COUNT | (OBJCODE_ARR << 8)}, asEntryDesc0xE001, aName0xE001, NULL, NULL, NULL, 0x0000 },
   {NULL,NULL, 0xE002, {DEFTYPE_INTEGER32, ECAT_POS_CMP_POINT_COUNT | (OBJCODE_ARR << 8)}, asEntryDesc0xE002, aName0xE002, NULL, NULL, NULL, 0x0000 },

/* END additive content from cia402appl_old.h */

   {NULL,NULL, 0xFFFF, {0, 0}, NULL, NULL, NULL, NULL, NULL, 0x000}}

/* BEGIN additive content from cia402appl_old.h */
/*ECATCHANGE_END(V5.11) COE1*/
/* END additive content from cia402appl_old.h */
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

PROTO void CiA402_LocalError(UINT16 ErrorCode);
PROTO void CiA402_StateMachine(void);

UINT16 CiA402_Init(void);
void CiA402_DeallocateAxis(void);

/* BEGIN additive content from cia402appl_old.h */
PROTO UINT16 CiA402_Init(void);
PROTO void CiA402_DeallocateAxis(void);
/* END additive content from cia402appl_old.h */

#undef PROTO
/** @}*/
