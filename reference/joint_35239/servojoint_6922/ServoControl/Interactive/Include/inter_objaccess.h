/**
 * @file    inetr_objaccess.h
 * @brief   servo object access
 * @author  zhang.dechong(zhang.dechong@googoltech.com)
 * @date    2024-10-3
 * 
 * classic SDO frame:
 * /----------------------------------------------------------------------------------/
 * /  <-------------------------------------sdo------------------------------------>  /
 * /  <------1 byte------><---2 bytes--->  <-----1 byte----->  <-----4 bytes---->     /
 * / /----------------------------------------------------------------------------/   /
 * / /      command     /     index     /      sub-index     /     data           /   /
 * / /----------------------------------------------------------------------------/   /
 * /  <-----------------------------------8 bytes-----------------------------------> /
 * /----------------------------------------------------------------------------------/
 *
 * @attention
 * All rights reserved.</center></h2>
 *
 */
#ifndef __INTER_OBJACCESS_H
#define __INTER_OBJACCESS_H

#include "inter_objtable.h"

#ifdef __cplusplus
extern "C" {
#endif
/*----------------[servo parameters access sdo public function define]-----------------*/
#define SDO_COMMAND(byte)               (byte & 0xE0)
#define SDO_COMMAND_MASK                (0xF0)
#define SDO_COMMAND_ABORT               (0x80)
#define SDO_COMMAND_UPLOAD_REQUST       (0x40)
#define SDO_COMMAND_DOWNLOAD_REQUST     (0x20)
#define SDO_COMMAND_READ_OBJECT         (0XE0)
#define SDO_COMMAND_DOWNLOAD_RESPONSE   (0x60)
#define SDO_SIZE_INDICATOR              (0x01)
#define SDO_EXPEDITED_INDICATOR         (0x02)


//curve
#define D_TX_PDO_OBJIDX		0x1c11
#define D_RX_PDO_OBJIDX		0x1c10

//core
#define C_TX_PDO_OBJIDX		0x1c13
#define C_RX_PDO_OBJIDX		0x1c12

/*-----------------------[servo parameters access command define]----------------------*/

    
typedef enum aux_pacmd
{

    //Base instruction
    ACC_CMD_WRITE           =   0x0020,			//write ram(mcu) and update relevant parameter
    ACC_CMD_READ            =   0x0040,			//read ram(mcu)
    
	//extended instruction
	ACC_CMD_WRITE_FRAM		=	0x0120,			//write fram
	ACC_CMD_READ_FRAM		=	0x0140,			//read fram
    

    ACC_CMD_RSVD            =   0xFFFF,
}aux_pacmd_t;

/*--------------------[servo parameters access return value define]--------------------*/
typedef enum inter_parv
{
    //sdo operation successful
    PARAM_PARV_SUCCESS              =   (uint32_t)0x00000000L,      //-> operation success
    PARAM_PARV_REBOOT               =   (uint32_t)0x00000001L,      //-> reset effect
    PARAM_PARV_RAM_ONLY             =   (uint32_t)0x00000002L,      //-> write ram only
    PARAM_PARV_NO_DIFF              =   (uint32_t)0x00000003L,      //-> the same as ram and flash

    //sdo operation failure
    PARAM_PARV_CMD_UNSUPPORT        =   (uint32_t)0x04030000L,      //-> command not support
    PARAM_PARV_CMD_UNKNOWN          =   (uint32_t)0x05030000L,      //-> command specifier unknown
    
    PARAM_PARV_WRITE_ONLY           =   (uint32_t)0x06010001L,      //-> Attempt to read a write only object
    PARAM_PARV_READ_ONLY            =   (uint32_t)0x06010002L,      //-> Attempt to write a read only object
    PARAM_PARV_NOT_EXIST            =   (uint32_t)0x06020000L,      //-> Object does not exist in the object dictionary
    PARAM_PARV_TYPE_MISMATCH        =   (uint32_t)0x06070010L,		//-> Data type does not match
    PARAM_PARV_TOO_LONG             =   (uint32_t)0x06070012L,      //-> Data type does not match, length of service parameter too high
    PARAM_PARV_TOO_SHORT            =   (uint32_t)0x06070013L,      //-> Data type does not match, length of service parameter too low 
    PARAM_PARV_SUB_NOT_EXIST        =   (uint32_t)0x06090011L,      //-> Sub-index does not exist
    PARAM_PARV_VALUE_TOO_HIGH       =   (uint32_t)0x06090031L,      //-> Value of parameter written too high
    PARAM_PARV_VALUE_TOO_LOW        =   (uint32_t)0x06090032L,      //-> Value of parameter written too low
	PARAM_PARV_VALUE_INVAILD        =   (uint32_t)0x06090033L,      //-> Value of parameter invaild
    
    PARAM_PARV_GENERAL_ERROR        =   (uint32_t)0x08000000L,      //-> General error 
    PARAM_PARV_STORE_ERROR          =   (uint32_t)0x08000020L,      //-> Data cannot be transferred or stored to the application
    PARAM_PARV_STORE_LOCAL_ERROR    =   (uint32_t)0x08000021L,      //-> Data cannot be transferred or stored to the application because of local control 
    PARAM_PARV_NOT_IN_THIS_STATE    =   (uint32_t)0x08000022L,      //-> Data cannot be transferred or stored to the application because of the present device state
    PARAM_PARV_OBJ_DICTIONARY_FAIL  =   (uint32_t)0x08000023L,      //-> Object dictionary dynamic generation fails or no object dictionary is present

    PARAM_PARV_MASK                 =   (uint32_t)0x0FFFFFF0L,      //-> mask

}inter_parv_t;


/*--------------------[servo parameters access sdo frame define]--------------------*/
#pragma pack(1)

typedef union inter_sdo_cmd
{
    struct
    {
        uint8_t INDICATOR   :   1;  //the size indicator
        uint8_t TYPE        :   1;  //the transfer type 
        uint8_t LENGTH      :   2;  //the length of object
        uint8_t RSVD        :   1;  //RSVD
        uint8_t XCS         :   3;  //client command specifier

    }bits;

    uint8_t all;

}inter_sdo_cmd_t;

typedef union inter_sdo_index
{

    struct
    {

        uint16_t BYTE0  :   8;
        uint16_t BYTE1  :   8;

    }bytes;

    uint16_t all;

}inter_sdo_index_t;

typedef union inter_sdo_data
{

    struct
    {

        uint32_t BYTE0  :   8;
        uint32_t BYTE1  :   8;
        uint32_t BYTE2  :   8;
        uint32_t BYTE3  :   8;

    }bytes;

    uint32_t all;

}inter_sdo_data_t;

typedef struct inter_sdo_structure
{

    inter_sdo_cmd_t   command;        //the command of the sdo frame

    inter_sdo_index_t index;          //the operation object index

    uint8_t         subindex;       //the operation object sub-index

    inter_sdo_data_t  data;           //the data / return value

}inter_sdo_structure_t;

#pragma pack()         //end pack




/*----------------------------------[public functions]---------------------------------*/

uint16_t inter_sizeof_pdo(uint16_t index, int16_t * nmappings, \
							inter_pdo_mapping_t * mappings,int16_t max_mappings);

int16_t inter_sdo_process(uint8_t opcode,inter_sdo_structure_t *m_in,inter_sdo_structure_t *m_out,uint16_t status);

int16_t inter_read_attr(uint8_t *buffer,int16_t max_len);

void inter_tpdo_pack (uint8_t * buffer, int16_t nmappings,\
						inter_pdo_mapping_t * mappings);
void inter_rpdo_unpack (uint8_t * buffer, int16_t nmappings,\
						inter_pdo_mapping_t * mappings);

//int16_t inter_param_save_init(struct inter_save *m_save);
//int16_t inter_param_save(struct inter_save *m_save);

int16_t inter_param_get(uint16_t index ,uint32_t *fram_addr,uint8_t **ram_addr,uint32_t *len);
int16_t inter_desc_get(uint16_t index,const inter_object_desc_t **m_desc);

/*---------------------[servo parameters sdo table global struct]----------------------*/

extern const inter_object_table_t gobject_table;



#ifdef __cplusplus
}
#endif

 #endif
