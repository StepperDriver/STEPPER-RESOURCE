#ifndef __SDO_OPFUNCTION_H
#define __SDO_OPFUNCTION_H

#include "misc_basic.h"
#include "inter_table.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG


  
  
/* SDO position compare callbacks: implemented here, not gs_pos_cmp_sdo.c. */
uint32_t sdo_2212_callback(uint16_t m_cmd, inter_object_desc_t *m_desc,
                            void *p_servo, uint32_t *m_in, uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2213_callback(uint16_t m_cmd, inter_object_desc_t *m_desc,
                            void *p_servo, uint32_t *m_in, uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2214_callback(uint16_t m_cmd, inter_object_desc_t *m_desc,
                            void *p_servo, uint32_t *m_in, uint32_t *m_out, int8_t m_axis);

uint32_t sdo_1A000_default_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
/*----------------[servo parameters sdo 0x3100 function define [force control] ]-----------------*/

uint32_t sdo_2000_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);


uint32_t sdo_2050_10_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
//uint32_t sdo_2050_11_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2050_12_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2050_13_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2050_14_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_2060_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2060_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_2062_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_2303_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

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
uint32_t sdo_3102_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3102_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3102_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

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
uint32_t sdo_3103_10_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_3104_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3104_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3104_03_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_3104_04_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_2305_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

uint32_t sdo_5000_01_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);
uint32_t sdo_5000_02_callback(uint16_t m_cmd,inter_object_desc_t* m_desc,void* p_servo,uint32_t *m_in,uint32_t *m_out, int8_t m_axis);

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

 uint32_t sdo_2024_09_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

 uint32_t sdo_2024_0A_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_60FD_00_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);

uint32_t sdo_2210_01_callback(uint16_t m_cmd,
                           inter_object_desc_t* m_desc,
                           void* p_servo,
                           uint32_t *m_in,
                           uint32_t *m_out,
                           int8_t m_axis);


uint32_t sdo_2210_0A_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis);

uint32_t sdo_606D_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis);

uint32_t sdo_606E_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis);

uint32_t sdo_606F_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis);

uint32_t sdo_6070_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis);

uint32_t sdo_2190_01_callback(uint16_t m_cmd,
                              inter_object_desc_t *m_desc,
                              void *p_servo,
                              uint32_t *m_in,
                              uint32_t *m_out,
                              int8_t m_axis);


#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__AUX_OBJECT_OPERATION_FUNC_H
