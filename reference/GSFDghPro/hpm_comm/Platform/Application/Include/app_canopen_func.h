#ifndef __HAL_SYSCTL_H
#define __HAL_SYSCTL_H

#include "data.h"
#include "inter_master.h"

#ifdef __cplusplus
extern "C" {
#endif


UNS32 sdo_default_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);


  
UNS32 sdo_2000_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);


UNS32 sdo_6040_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6041_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6060_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6061_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6062_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6063_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6064_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6067_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6068_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6069_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_606B_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_606C_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_606D_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_606E_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_606F_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6070_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6071_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6072_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6073_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6074_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6075_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6076_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6077_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6078_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6079_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_607A_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_607B_01_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_607B_02_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_607C_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_607D_01_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_607D_02_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_607E_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_607F_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6080_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6081_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6082_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6083_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6084_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6085_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_6087_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_60C5_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);
UNS32 sdo_60C6_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag);





#ifdef __cplusplus
}
#endif

#endif
