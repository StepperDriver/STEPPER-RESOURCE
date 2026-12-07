#include "aux_servo_object_table.h"
#include "aux_object_operation_func.h"
#include "app_servo_schedule.h"


static const char sdoname1000[] = "Device_type";
static const char sdoname3000[] = "Motor_param";
static const char sdoname3000_01[] = "Max_current";

extern servo_driver_t gservo_driver;

const aux_object_desc_t SDO_1000[] = 
{

    {   .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED32,
        .bitlength = 32,
        .flag      = ATYPE_RO,
        .name      = &sdoname1000[0],
        .attr.all  = 0x00,
        .fram_addr = 0x0000,
        .ram_addr  = 0x0000,
        .ulim      = 0x10000,
        .llim      = -0x10000,
        .default_value = 0x20000,
        .callback  = NULL,
    }
};


const aux_object_desc_t SDO_3000[] = 
{
    {   
        .subindex  = 0x00,
        .datatype  = DTYPE_UNSIGNED8,
        .bitlength = 8,
        .flag      = ATYPE_RO,
        .name      = &sdoname3000[0],
        .attr.all  = 0x00,
        .fram_addr = 0x0000,
        .ram_addr  = 0x0000,
        .ulim      = 0x10000,
        .llim      = -0x10000,
        .default_value = 0x04,
        .callback  = NULL,
    },
    {   
        .subindex  = 0x01,
        .datatype  = DTYPE_UNSIGNED16,
        .bitlength = 16,
        .flag      = ATYPE_RW,
        .name      = &sdoname3000_01[0],
        .attr.all  = 0x00,
        .fram_addr = 0x0000,
        .ram_addr  = (uint32_t)&gservo_driver.servo_object[0].cur.mot.Imax,
        .ulim      = 0x10000,
        .llim      = -0x10000,
        .default_value = 0x4455,
        .callback  = sdo_3000_01_callback,
    }
    
};


const aux_object_list_t gobject_list[] = 
{

    {0x1000,OTYPE_VAR,0,&sdoname1000[0],&SDO_1000[0]},
    {0x3000,OTYPE_RECORD,(sizeof(SDO_3000) / sizeof(aux_object_desc_t) -1),&sdoname3000[0],&SDO_3000[0]},

};

const aux_object_table_t gobject_table = 
{
    .list = (aux_object_list_t*)&gobject_list,
    .maxnode = sizeof(gobject_list) / sizeof(aux_object_list_t) - 1,
};
