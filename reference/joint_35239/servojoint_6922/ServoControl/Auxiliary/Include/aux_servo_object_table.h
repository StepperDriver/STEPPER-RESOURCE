/**
 * @file    aux_servo_object_table.h
 * @brief   servo object dictionary define
 * @author  zhang.dechong(zhang.dechong@googoltech.com)
 * @date    2024-7-2
 *
 * @attention
 * All rights reserved.</center></h2>
 *
 */
#ifndef __AUX_SERVO_OBJECT_TABLE_H
#define __AUX_SERVO_OBJECT_TABLE_H

#include "misc_basic.h"


#ifdef __cplusplus
extern "C" {
#endif

/*-------------------[servo object dictionary object definitions define]---------------*/
#define OTYPE_NULL              0x0000
#define OTYPE_DOMAIN            0x0002
#define OTYPE_DEFTYPE           0x0005
#define OTYPE_DEFSTRUCT         0x0006
#define OTYPE_VAR               0x0007
#define OTYPE_ARRAY             0x0008
#define OTYPE_RECORD            0x0009

/*----------------------[servo object dictionary data types define]--------------------*/
#define DTYPE_BOOLEAN           0x0001
#define DTYPE_INTEGER8          0x0002
#define DTYPE_INTEGER16         0x0003
#define DTYPE_INTEGER32         0x0004
#define DTYPE_UNSIGNED8         0x0005
#define DTYPE_UNSIGNED16        0x0006
#define DTYPE_UNSIGNED32        0x0007
//unused below
#define DTYPE_REAL32            0x0008  
#define DTYPE_VISIBLE_STRING    0x0009
#define DTYPE_OCTET_STRING      0x000A
#define DTYPE_UNICODE_STRING    0x000B
#define DTYPE_INTEGER24         0x0010
#define DTYPE_UNSIGNED24        0x0016
#define DTYPE_INTEGER64         0x0015
#define DTYPE_UNSIGNED64        0x001B
#define DTYPE_REAL64            0x0011
#define DTYPE_PDO_MAPPING       0x0021
#define DTYPE_IDENTITY          0x0023
#define DTYPE_BITARR8           0x002D
#define DTYPE_BITARR16          0x002E
#define DTYPE_BITARR32          0x002F
#define DTYPE_BIT1              0x0030
#define DTYPE_BIT2              0x0031
#define DTYPE_BIT3              0x0032
#define DTYPE_BIT4              0x0033
#define DTYPE_BIT5              0x0034
#define DTYPE_BIT6              0x0035
#define DTYPE_BIT7              0x0036
#define DTYPE_BIT8              0x0037
#define DTYPE_ARRAY_OF_INT      0x0260
#define DTYPE_ARRAY_OF_SINT     0x0261
#define DTYPE_ARRAY_OF_DINT     0x0262
#define DTYPE_ARRAY_OF_UDINT    0x0263

/*-------------[servo object dictionary data access attributes define]----------------*/
#define ATYPE_Rpre              0x01
#define ATYPE_Rsafe             0x02
#define ATYPE_Rop               0x04
#define ATYPE_Wpre              0x08
#define ATYPE_Wsafe             0x10
#define ATYPE_Wop               0x20

#define ATYPE_RO                (ATYPE_Rpre | ATYPE_Rsafe | ATYPE_Rop)
#define ATYPE_WO                (ATYPE_Wpre | ATYPE_Wsafe | ATYPE_Wop)
#define ATYPE_RW                (ATYPE_RO | ATYPE_WO)
#define ATYPE_RWpre             (ATYPE_Wpre | ATYPE_RO)
#define ATYPE_RWop              (ATYPE_Wop | ATYPE_RO)
#define ATYPE_RWpre_safe        (ATYPE_Wpre | ATYPE_Wsafe | ATYPE_RO)

#define ATYPE_RW_MASK           (0xFF)

/*---------------------------[servo object list define]-------------------------------*/

//
typedef struct aux_object_list aux_object_list_t;
typedef struct aux_object_desc aux_object_desc_t;
typedef struct aux_object_table aux_object_table_t;

/**
 * @brief servo object word read write store call back
 * 
 * @param   uint16_t                command
 * @param   aux_object_list_t*      object desc pointer
 * @param   void*                   servo driver pointer
 * @param   uint32_t*               input value pointer
 * @param   uint32_t*               output value pointer
 * 
 * @return  uint32_t                return value(aux_parv_t)
 */
typedef uint32_t(*object_operation_callback_t)(uint16_t m_cmd,aux_object_desc_t* m_desc,void* m_servo,uint32_t *m_in,uint32_t *m_out);


typedef union aux_object_attr
{

    struct
    {

        uint16_t axis_common    :   1;      //Whether all axes are available 
        uint16_t need_reboot    :   1;      //Whether reboot takes effect
        uint16_t sign           :   1;      //0:unsigned 1:signed
        uint16_t byte           :   4;      //the number of bytes 
        uint16_t rsvd           :   9;      //reserved

    }bit;

    uint16_t all;
    
}aux_object_attr_t;


struct aux_object_desc
{
    uint8_t  subindex;              //object sub-index
    uint16_t datatype;              //object data type
    uint16_t bitlength;             //object data bit length
    uint16_t flag;                  //object read/write attributes flag 
    aux_object_attr_t attr;         //object attributes

    uint32_t fram_addr;             //fram store address
    uint32_t ram_addr;              //mcu ram address

    uint32_t ulim;                  //object upper limitation
    int32_t  llim;                  //object lower limitation
    int64_t  default_value;         //object default value

    const char *name;               //object name reserved(16 bytes max)

    //function pointer
    object_operation_callback_t callback;     //sdo operation callback

};


struct aux_object_list
{

    uint16_t index;                         //the object index
    uint16_t type;                          //the object type
    uint8_t  maxsub;                        //max subindex
    
    const char *name;                       //the object name(16 bytes max)
    const aux_object_desc_t *objdesc;       //the subobject pointer

};

struct aux_object_table
{
    aux_object_list_t *list;
    uint32_t          maxnode;
};


/*----------------------[servo object public function define]--------------------------*/
//global object list
//extern const aux_object_list_t gobject_list[];
extern const aux_object_table_t gobject_table;

int32_t aux_find_object(uint16_t index);
int16_t aux_find_subindex(int32_t index , uint8_t subindex);


#ifdef __cplusplus
}
#endif

#endif // !__AUX_ALARM_MANAGEMENT_H