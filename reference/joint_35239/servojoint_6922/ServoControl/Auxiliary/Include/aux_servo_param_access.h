#ifndef __AUX_SERVO_PARAM_ACCESS_H
#define __AUX_SERVO_PARAM_ACCESS_H

#include "aux_servo_object_table.h"
#include "misc_basic.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG


/*-----------------------[servo parameters access command define]----------------------*/
//bit0:Fram bit1:Write bit2:Read bit3:reset |

#define ACC_CMD_FRAM_BIT_MASK              (0x1000)
#define ACC_CMD_WRITE_BIT_MASK             (0x2000)
#define ACC_CMD_READ_BIT_MASK              (0x4000)
#define ACC_CMD_DEFAULT_BIT_MASK           (0x8000)
typedef enum aux_pacmd
{

    //Base instruction
    ACC_CMD_WRITE           =   0x2000,       //write ram(mcu) and update relevant parameter
    ACC_CMD_WRITE_FRAM      =   0x3000,       //write FRAM|RAM and recalculate relevant parameter
    ACC_CMD_READ            =   0x4000,       //read ram(mcu)
    ACC_CMD_READ_FRAM       =   0x5000,       //read FRAM

    //extended instruction
    ACC_CMD_RESTORE_DEFAULT =   0xB000,       //restore default value (ram fram and relevant parameter)
    
}aux_pacmd_t;

/*--------------------[servo parameters access return value define]--------------------*/
typedef enum aux_parv
{
    //sdo operation successful
    PARAM_PARV_SUCCESS              =   (uint32_t)0x00000000L,      //-> operation success
    PARAM_PARV_REBOOT               =   (uint32_t)0x00000001L,      //-> reset effect
    PARAM_PARV_RAM_ONLY             =   (uint32_t)0x00000002L,      //-> write ram only
    PARAM_PARV_NO_DIFF              =   (uint32_t)0x00000003L,      //-> the same as ram and flash

    //sdo operation failure

    PARAM_PARV_CMD_UNKNOWN          =   (uint32_t)0x05030000L,      //-> command specifier unknown
    
    PARAM_PARV_WRITE_ONLY           =   (uint32_t)0x06010001L,      //-> Attempt to read a write only object
    PARAM_PARV_READ_ONLY            =   (uint32_t)0x06010002L,      //-> Attempt to write a read only object
    PARAM_PARV_NOT_EXIST            =   (uint32_t)0x06020000L,      //-> Object does not exist in the object dictionary
    PARAM_PARV_TYPE_MISMATCH        =   (uint32_t)0x06070010L,
    PARAM_PARV_TOO_LONG             =   (uint32_t)0x06070012L,      //-> Data type does not match, length of service parameter too high
    PARAM_PARV_TOO_SHORT            =   (uint32_t)0x06070013L,      //-> Data type does not match, length of service parameter too low 
    PARAM_PARV_SUB_NOT_EXIST        =   (uint32_t)0x06090011L,      //-> Sub-index does not exist
    PARAM_PARV_VALUE_TOO_HIGH       =   (uint32_t)0x06090031L,      //-> Value of parameter written too high
    PARAM_PARV_VALUE_TOO_LOW        =   (uint32_t)0x06090032L,      //-> Value of parameter written too low
    
    PARAM_PARV_GENERAL_ERROR        =   (uint32_t)0x08000000L,      //-> General error 
    PARAM_PARV_STORE_ERROR          =   (uint32_t)0x08000020L,      //-> Data cannot be transferred or stored to the application
    PARAM_PARV_STORE_LOCAL_ERROR    =   (uint32_t)0x08000021L,      //-> Data cannot be transferred or stored to the application because of local control 
    PARAM_PARV_NOT_IN_THIS_STATE    =   (uint32_t)0x08000022L,      //-> Data cannot be transferred or stored to the application because of the present device state
    PARAM_PARV_OBJ_DICTIONARY_FAIL  =   (uint32_t)0x08000023L,      //-> Object dictionary dynamic generation fails or no object dictionary is present

    PARAM_PARV_MASK                 =   (uint32_t)0x0FFFFFF0L,      //-> mask

}aux_parv_t;

/*--------------------[servo parameters access sdo frame define]--------------------*/

/** 
 * classic SDO frame:
 * /----------------------------------------------------------------------------------/
 * /  <-------------------------------------sdo------------------------------------>  /
 * /  <------1 byte------><---2 bytes--->  <-----1 byte----->  <-----4 bytes---->     /
 * / /----------------------------------------------------------------------------/   /
 * / /      command     /     index     /      sub-index     /     data           /   /
 * / /----------------------------------------------------------------------------/   /
* /  <-----------------------------------8 bytes----------------------------------->  /
 * /----------------------------------------------------------------------------------/
*/

#define SDO_STANDARD_FRAME_LENGTH_BYTES         (9)
#define SDO_EXTEND_FRAME_LENGTH_BYTES           (119)
#define SDO_OBJECT_NAME_MAX_LENGTH              (16)
#define SDO_EXTEND_OBJECT_NAME_INDEX            (0)
#define SDO_EXTEND_OBJECT_TYPE_INDEX            (16)
#define SDO_EXTEND_SUBOBJECT_NAME_INDEX         (18)
#define SDO_EXTEND_SUBOBJECT_TYPE_INDEX         (34)
#define SDO_EXTEND_SUBOBJECT_BITLENGTH_INDEX    (36)
#define SDO_EXTEND_SUBOBJECT_RW_INDEX           (38)
#define SDO_EXTEND_SUBOBJECT_ULIM_INDEX         (40)
#define SDO_EXTEND_SUBOBJECT_LLIM_INDEX         (44)
#define SDO_EXTEND_SUBOBJECT_DEFAULT_INDEX      (48)
#define SDO_FRAME_LENGTH_BYTES              (SDO_STANDARD_FRAME_LENGTH_BYTES + SDO_EXTEND_FRAME_LENGTH_BYTES)



typedef union aux_sdo_cmd
{
    struct
    {
        uint16_t RSVD        :   8;

        uint16_t INDICATOR   :   1;  //the size indicator
        uint16_t TYPE        :   1;  //the transfer type 
        uint16_t LENGTH      :   2;  //the length of object
        uint16_t FRAM        :   1;  //Ferroelectric ram operation specifier
        uint16_t XCS         :   3;  //client command specifier

    }bits;

    uint16_t all;

}aux_sdo_cmd_t;

typedef union aux_sdo_index
{

    struct
    {

        uint16_t BYTE0  :   8;
        uint16_t BYTE1  :   8;

    }bytes;

    uint16_t all;

}aux_sdo_index_t;

typedef union aux_sdo_data
{

    struct
    {

        uint32_t BYTE0  :   8;
        uint32_t BYTE1  :   8;
        uint32_t BYTE2  :   8;
        uint32_t BYTE3  :   8;

    }bytes;

    uint32_t all;

}aux_sdo_data_t;

//force 1
typedef struct aux_sdo_structure
{

    aux_sdo_cmd_t   command;        //the command of the sdo frame

    aux_sdo_index_t index;          //the operation object index

    uint8_t         subindex;       //the operation object sub-index

    aux_sdo_data_t  data;           //the data / return value

} __ALIGN(1) aux_sdo_structure_t;


typedef struct aux_sdo_frame
{

    aux_sdo_structure_t standard;

    uint8_t             extend[SDO_EXTEND_FRAME_LENGTH_BYTES];

}aux_sdo_frame_t;


/*----------------[servo parameters access sdo public function define]-----------------*/
#define SDO_COMMAND(byte)               (byte & 0xE000)
#define SDO_COMMAND_MASK                (0xE0FF)
#define SDO_COMMAND_ABORT               (0x8000)
#define SDO_COMMAND_UPLOAD_REQUST       (0x4000)
#define SDO_COMMAND_DOWNLOAD_REQUST     (0x2000)
#define SDO_COMMAND_RESTORE_DEFAULT     (0xB000)
#define SDO_COMMAND_READ_OBJECT         (0XE000)
#define SDO_COMMAND_DOWNLOAD_RESPONSE   (0x6000)
#define SDO_SIZE_INDICATOR              (0x0100)
#define SDO_EXPEDITED_INDICATOR         (0x0200)
#define SDO_FRAM_SPECIFIER              (0x1000)

#define READ_ACCESS(access,state)       (access & ATYPE_RO)
#define WRITE_ACCESS(access,state)       (access & ATYPE_WO)
#define BITS2BYTES(b) ((b + 7U) >> 3)

void aux_sdo_process(aux_sdo_frame_t *m_in , aux_sdo_frame_t *m_out);


#ifdef __cplusplus
}
#endif // DEBUG

#endif // !__AUX_SERVO_PARAM_ACCESS_H
