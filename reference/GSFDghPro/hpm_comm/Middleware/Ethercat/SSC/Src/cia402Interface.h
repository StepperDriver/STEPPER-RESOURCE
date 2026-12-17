/*
* This source file is part of the EtherCAT Slave Stack Code licensed by Beckhoff Automation GmbH & Co KG, 33415 Verl, Germany.
* The corresponding license agreement applies. This hint shall not be removed.
*/

/**
\addtogroup EcatAppl EtherCAT application
@{
*/

/**
\file applInterface.h
\author EthercatSSC@beckhoff.com
\brief Definition of the application interface functions

\version 5.12

<br>Changes to version V5.11:<br>
V5.12 APPL1: add optional application function called from the main loop (after mbx and esm are executed)<br>
V5.12 EEPROM3: implement a store EEPROM timeout handler<br>
V5.12 EOE1: move icmp sample to the sampleappl,add EoE application interface functions<br>
V5.12 FOE1: update new interface,move the FoE sample to sampleappl,add FoE application callback functions<br>
<br>Changes to version - :<br>
V5.10.1 : Start file change log
*/

/*-----------------------------------------------------------------------------------------
------
------    Includes
------
-----------------------------------------------------------------------------------------*/


#ifndef _CIA402_APPL_INTERFACE_H_
#define _CIA402_APPL_INTERFACE_H_

#include "ecat_def.h"
#include <stdlib.h>
#include <string.h>
#include "esc.h"
#include "ecatslv.h"
#include "objdef.h"
#include "ecatappl.h"


#define DYNMAPPING_MAXSIZE 10


typedef struct STRUCT_PACKED_START
{
  volatile void *map_local_obj[DYNMAPPING_MAXSIZE];
  UINT8 Obj_Size[DYNMAPPING_MAXSIZE];
  UINT16 Obj_Index[DYNMAPPING_MAXSIZE];
  UINT8 Obj_Subindex[DYNMAPPING_MAXSIZE];
  UINT16 Obj_Sum;
  
  volatile UINT32 map_gl_obj[DYNMAPPING_MAXSIZE];

  volatile UINT32 map_shm_addr[DYNMAPPING_MAXSIZE];
  UINT8 shm_obj_size[DYNMAPPING_MAXSIZE];
  UINT16 shm_obj_Index[DYNMAPPING_MAXSIZE];
  UINT8 shm_obj_Subindex[DYNMAPPING_MAXSIZE];
  UINT16 shm_obj_sum;
  UINT16 shm_idx_map[DYNMAPPING_MAXSIZE];

  
}STRUCT_PACKED_END
ST_PDO_FASTMAPPING;

#ifdef _CIA402_GS_OBJXML_SLOTS_
  typedef struct STRUCT_PACKED_START
  {
    ST_PDO_FASTMAPPING TXPDO[MAX_AXES];
    ST_PDO_FASTMAPPING RXPDO[MAX_AXES];
  }STRUCT_PACKED_END
  st_ec_pro_sta_instance;
#else
  typedef struct STRUCT_PACKED_START
  {
    ST_PDO_FASTMAPPING TXPDO[MAX_DYN_PDOOBJ];
    ST_PDO_FASTMAPPING RXPDO[MAX_DYN_PDOOBJ];
    
  }STRUCT_PACKED_END
  st_ec_pro_sta_instance;
#endif
  
  extern st_ec_pro_sta_instance g_ec_pro_sta_instance;

#endif /*#ifndef _APPL_INTERFACE_H_*/

  
  
  
#if defined(_APPL_INTERFACE_) && (_APPL_INTERFACE_ == 1)
   #define PROTO
#else
    #define PROTO extern
#endif

/*-----------------------------------------------------------------------------------------
------
------    Function pointer which are used to call optional functions from the application
------
-----------------------------------------------------------------------------------------*/


/* ECATCHANGE_START(V5.13) COE4*/
/////////////////////////////////////////////////////////////////////////////////////////
/**
\param     Index            Index of the object to be read
\param     Subindex         Subindex of the object entry to be read
\param     CompleteAccess   Indicates if the object is read with complete access

\brief    The function is called before an object/entry is read
*////////////////////////////////////////////////////////////////////////////////////////
PROTO void(*pAPPL_CoeReadInd)(UINT16 Index, UINT8 Subindex, BOOL CompleteAccess);

/////////////////////////////////////////////////////////////////////////////////////////
/**
\param     Index            Index of the object which was written
\param     Subindex         Subindex of the object entry which was written
\param     CompleteAccess   Indicates if the object was written with complete access

\brief    The function is called after an object/entry was successfully written
*////////////////////////////////////////////////////////////////////////////////////////
PROTO void(*pAPPL_CoeWriteInd)(UINT16 Index, UINT8 Subindex, BOOL CompleteAccess);



/*ECATCHANGE_START(V5.12) APPL1*/
/////////////////////////////////////////////////////////////////////////////////////////
/**
\brief    This function is called by the SSC from the main loop
*////////////////////////////////////////////////////////////////////////////////////////
PROTO void(*pAPPL_MainLoop)();
/*ECATCHANGE_END(V5.12) APPL1*/

/*-----------------------------------------------------------------------------------------
------
------    Functions provided by the SSC to be called from the application
------
-----------------------------------------------------------------------------------------*/


/////////////////////////////////////////////////////////////////////////////////////////
/**
\return   0 if successful or greater 0 in case of an error

\brief    Initialize the generic slave stack.
\brief    This function should be called after the platform including operating system and
\brief    ESC is ready to use.
*////////////////////////////////////////////////////////////////////////////////////////
PROTO UINT16 MainInit(void);


/////////////////////////////////////////////////////////////////////////////////////////
/**
\brief    This function handles the low priority function like EtherCAT state machine
\brief    handling, mailbox protocols and if no synchronization is enabled also the
\brief    application.
\brief    This function shall be called cyclically from the application.
*////////////////////////////////////////////////////////////////////////////////////////
PROTO void MainLoop(void);


/////////////////////////////////////////////////////////////////////////////////////////
/**
\param    alStatus       requested AL Status 
\param    alStatusCode   requested AL Status Code

\brief    This function shall be called by the application to trigger state transition in case
\brief    of an application error or to complete a pending transition.
\brief    If the function was called due to an error it shall be again if the error is gone.
\brief    NOTE: state requests to a higher state than the current state are not allowed.
*////////////////////////////////////////////////////////////////////////////////////////
PROTO void ECAT_StateChange(UINT8 alStatus, UINT16 alStatusCode);

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return   0 if successful or greater 0 in case of an error
 
 \param    wordaddr      Word address of the EEPROM data to be read
 
 \brief    This function shall copy EEPROM data to the ESC EEPROM data register (0x508:0x50F/0x50B).
 \brief    The EEPROM data starting at the specified word address and the length specified in register 0x502.6
 \brief    The data shall be copied to the ESC EEPROM buffer (ESC offset 0x508)
 \brief	   The function pointer is reset in MainInit() so it shall be set afterwards
*////////////////////////////////////////////////////////////////////////////////////////
PROTO UINT16 (* pAPPL_EEPROM_Read)(UINT32 wordaddr);

/////////////////////////////////////////////////////////////////////////////////////////
/**
\return   0 if successful or greater 0 in case of an error

\param    wordaddr      Word address of the EEPROM data to be written

\brief    This function shall copy data from the ESC EEPROM data register (0x508:0x50F/0x50B) to the EEPROM memory.
\brief    The EEPROM data starting at the specified word address and the length specified with "EEPROM_WRITE_SIZE".
\brief	   The function pointer is reset in MainInit() so it shall be set afterwards
*////////////////////////////////////////////////////////////////////////////////////////
PROTO UINT16(*pAPPL_EEPROM_Write)(UINT32 wordaddr);

/////////////////////////////////////////////////////////////////////////////////////////
/**
\return   0 if successful or greater 0 in case of an error

\brief    This function shall copy the EEPROM reload information to the ESC EEPROM data register (0x508:0x50F/0x50B).
\brief    Read the ESC data sheet for the reload information (e.g. Beckhoff IPCore ESC Datasheet section II, clause 3.45.1)
\brief	   The function pointer is reset in MainInit() so it shall be set afterwards
*////////////////////////////////////////////////////////////////////////////////////////
PROTO UINT16(*pAPPL_EEPROM_Reload)(void);

/////////////////////////////////////////////////////////////////////////////////////////
/**
\brief    If EEPROM Emulation is enabled and the written data is not stored directly during 
\brief    the EEPROM Write commands to the permanent memory this function can be used to store the EEPROM data.
\brief    It is called 1000 ms after the last EEPROM access. Using this function shall only be used if it is 
\brief    not possible to store the EEPROM data directly during the EEPROM write access.
\brief	   The function pointer is reset in MainInit() so it shall be set afterwards
*////////////////////////////////////////////////////////////////////////////////////////
PROTO void(*pAPPL_EEPROM_Store)(void);

PROTO void DynObj_Create(UINT16 index);
PROTO void DynObj_Mapping(UINT16 index,UINT8 Axis,UINT8 Dyn_Num);
PROTO ST_OBJPDO_TRANS *ObjPt_Trans(UINT16 index,UINT8 Axis);

#undef PROTO
