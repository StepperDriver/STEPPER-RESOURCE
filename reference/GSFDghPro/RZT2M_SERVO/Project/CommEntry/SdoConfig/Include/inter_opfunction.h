#ifndef __SDO_OPFUNCTION_H
#define __SDO_OPFUNCTION_H

#include "misc_basic.h"
#include "inter_table.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG


  
  
uint32_t sdo_1A000_default_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
/*----------------[servo parameters sdo 0x3100 function define [force control] ]-----------------*/

uint32_t sdo_2000_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2000_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_2050_10_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
//uint32_t sdo_2050_11_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2050_12_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2050_13_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2050_14_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2050_15_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_2060_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2060_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2062_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

//by zzd
uint32_t    sdo_2061_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t    sdo_2100_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t    sdo_2210_0A_callback(uint16_t m_cmd,inter_object_desc_t *m_desc,void *p_servo,uint32_t *m_in,uint32_t *m_out,  int8_t m_axis);
uint32_t sdo_2210_0C_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis);
uint32_t sdo_2210_0E_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis);


uint32_t sdo_2210_01_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t    sdo_2303_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t    sdo_2304_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t    sdo_2305_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2406_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2406_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2406_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_default_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3100_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3100_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis); 
uint32_t sdo_3100_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3100_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3100_07_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3100_08_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3100_09_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3100_0B_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_3101_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3101_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3101_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3101_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3101_05_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3101_09_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3100_0E_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3101_0F_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3101_11_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3101_12_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3101_13_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3101_14_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_3103_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3103_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3103_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3103_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3103_05_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3103_06_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3103_07_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3103_08_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3103_09_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3103_0A_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3103_0B_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3103_0D_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3103_0E_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3103_0F_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_3104_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3104_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3104_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3104_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_5000_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_5000_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_2070_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2071_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2073_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2073_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2073_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_5000_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_5000_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_607C_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_6081_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_6083_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_6084_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_6098_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_6099_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_6099_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_609A_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_60B8_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_60B9_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_60BA_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_60BB_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_60BC_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_60BD_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_6080_00_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_2020_01_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);
uint32_t sdo_2020_02_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);
uint32_t sdo_2020_03_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);
uint32_t sdo_2020_04_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);
                           

uint32_t sdo_5500_mapping_callback(uint16_t m_cmd, inter_object_desc_t* m_desc, void* p_servo, uint32_t *m_in, uint32_t *m_out, int8_t m_axis);


uint32_t sdo_60E0_00_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_60E1_00_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);
uint32_t sdo_6073_00_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_607F_00_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2400_01_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2400_02_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_60FE_01_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);


uint32_t sdo_60FE_02_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2024_01_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2024_02_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2024_03_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2024_04_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2020_05_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2020_06_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2020_07_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2020_08_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2020_09_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2020_0A_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2020_0B_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2024_05_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2024_06_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2024_07_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2024_08_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2024_0B_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2110_01_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);




uint32_t sdo_2403_02_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2403_03_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2403_05_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);
uint32_t 	sdo_2404_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out,int8_t m_axis);

uint32_t    sdo_2405_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t    sdo_2405_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t    sdo_2405_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t    sdo_2405_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t    sdo_2405_05_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t    sdo_2405_06_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t    sdo_2405_07_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);						   
						   

int16_t       KpiUpdatePreRampStep(void * m_sev_obj);                               // update pressure ramp step according to 0x209C period

#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__AUX_OBJECT_OPERATION_FUNC_H
