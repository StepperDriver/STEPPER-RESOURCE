/**
 * @file    inetr_obj_opfunc.h
 * @brief   servo object operation function
 * @author  zhang.dechong(zhang.dechong@googoltech.com)
 * @date    2024-10-4
 * 
 * @attention
 * All rights reserved.</center></h2>
 *
 */

#ifndef __INTER_OBJ_OPFUNC_H
#define __INTER_OBJ_OPFUNC_H

#include "misc_basic.h"
#include "inter_objtable.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG

uint32_t sdo_1A000_default_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

uint32_t sdo_default_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

uint32_t pdo_default_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

uint32_t sdo_1000_AL_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

uint32_t sdo_2002_05_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2002_0F_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2002_11_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2003_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2003_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2003_06_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2003_07_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2005_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2005_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2006_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2006_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);


uint32_t sdo_2007_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2007_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2007_05_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2007_06_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

uint32_t sdo_2008_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

uint32_t sdo_200D_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_200D_05_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_200D_0F_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

uint32_t sdo_200E_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

uint32_t sdo_200F_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_200F_0C_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_200F_10_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_200F_15_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_rpm_Q24_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

uint32_t sdo_2010_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2010_0C_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2010_16_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2010_20_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2010_2A_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2010_34_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

uint32_t sdo_2013_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2013_06_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2013_10_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2013_1A_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

uint32_t sdo_2014_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2014_07_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2014_09_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2014_0B_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2014_0D_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2014_11_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2015_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2015_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2015_07_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

uint32_t sdo_2016_AL_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

uint32_t sdo_2017_AL_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

uint32_t sdo_201B_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_201B_24_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_201C_06_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2021_06_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);   
uint32_t sdo_2021_07_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);   
uint32_t sdo_2021_08_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);   
uint32_t sdo_2021_09_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);  
uint32_t sdo_2021_0C_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out); 
uint32_t sdo_2021_0D_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out); 
uint32_t sdo_2022_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

uint32_t sdo_2023_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_2023_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

uint32_t sdo_3001_Percent_to_Cur_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_3001_Percent_to_Vol_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);
uint32_t sdo_3001_Percent_to_SPD_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,\
								void* m_servo,uint32_t *m_in,uint32_t *m_out);

















#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__AUX_OBJECT_OPERATION_FUNC_H
