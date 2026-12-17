#ifndef INC_SHM_FIELDS_H_
#define INC_SHM_FIELDS_H_

#include <stddef.h>
#include <stdint.h>

#include "d_shm_api.h"
#include "d_shm_struct.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
  SHM_F_CFG_PCMD_DIR    = 0,
  SHM_F_DATA_PPCMD      = 1,
  SHM_F_HOME_FINISH_FLAG =2,
  SHM_F_FIX_POS_FLAG     =3,
  SHM_F_LED1_DATA     =4,
  SHM_F_MODBUS_INV_DATA =5,
  SHM_F_MAIN_CORE_INIT=6,
  SHM_F_PCMD_SRC=7,
  SHM_F_ERROR_CODE=8,
  SHM_F_WARN_CODE=9,
  SHM_F_HOME_TYPE,
  SHM_F_SF_MODBUS_STATION,
  SHM_F_DIP_SWITCH,
  SHM_F_INDEX_SEL,
  SHM_F_TOUCH_PROBE_IO_NUM,
  SHM_F_ECAT_EXT_CFG,
  SHM_F_ENC_SEL_CFG,
  //SHM_F_DATA_TOUCH_POS,
  SHM_F_POS_CMP1_NUM,
  SHM_F_POS_CMP2_NUM,
  SHM_F_SDO_FLASH,
  SHM_F__COUNT
} ShmFieldKey;


typedef struct
{
  ShmFieldKey key;
  const char* name;

  uint32_t axis_base;     /* offsetof(struct st_shm, cfg_region/region) */
  uint32_t axis_stride;   /* sizeof(element) */
  uint32_t off_in_axis;   /* offset inside axis element (e.g., offsetof(..., rd_region)+offsetof(...)) */
  uint16_t size;          /* sizeof(field) */
} ShmFieldDesc;

/* "Table" (X-macro list). Add new fields by adding rows below. */
#define SHM_FIELD_LIST \
  X(SHM_F_CFG_PCMD_DIR, "cfg.pcmd_dir", \
    offsetof(struct st_shm, cfg_region), (uint32_t)sizeof(direct_access_cfg_data_t), \
    (uint32_t)(offsetof(direct_access_cfg_data_t, rd_region) + offsetof(read_cfg_data_region_t, pcmd_dir)), \
    (uint16_t)sizeof(((read_cfg_data_region_t*)0)->pcmd_dir)) \
  X(SHM_F_DATA_PPCMD, "data.ppcmd", \
    offsetof(struct st_shm, region), (uint32_t)sizeof(dirct_access_data_t), \
    (uint32_t)(offsetof(dirct_access_data_t, rd_region) + offsetof(read_data_region_t, ppcmd)), \
    (uint16_t)sizeof(((read_data_region_t*)0)->ppcmd)) \
  X(SHM_F_HOME_FINISH_FLAG, "home finish flag", \
    offsetof(struct st_shm, region), (uint32_t)sizeof(dirct_access_data_t), \
    (uint32_t)(offsetof(dirct_access_data_t, rd_region) + offsetof(read_data_region_t, port_home_finish_flag)), \
    (uint16_t)sizeof(((read_data_region_t*)0)->port_home_finish_flag)) \
  X(SHM_F_FIX_POS_FLAG, "fix pos flag", \
    offsetof(struct st_shm, region), (uint32_t)sizeof(dirct_access_data_t), \
    (uint32_t)(offsetof(dirct_access_data_t, rd_region) + offsetof(read_data_region_t, port_fix_pos_flag)), \
    (uint16_t)sizeof(((read_data_region_t*)0)->port_fix_pos_flag)) \
    X(SHM_F_MODBUS_INV_DATA, "cfg.modbusByteRev", \
    offsetof(struct st_shm, cfg_region), (uint32_t)sizeof(direct_access_cfg_data_t), \
    (uint32_t)(offsetof(direct_access_cfg_data_t, rd_region) + offsetof(read_cfg_data_region_t, modbusByteRev)), \
    (uint16_t)sizeof(((read_cfg_data_region_t*)0)->modbusByteRev)) \
  X(SHM_F_MAIN_CORE_INIT, "cfg.init_complete", \
    offsetof(struct st_shm, cfg_region), (uint32_t)sizeof(direct_access_cfg_data_t), \
    (uint32_t)(offsetof(direct_access_cfg_data_t, rd_region) + offsetof(read_cfg_data_region_t, main_core_ready)), \
    (uint16_t)sizeof(((read_cfg_data_region_t*)0)->main_core_ready)) \
  X(SHM_F_PCMD_SRC, "cfg.pcmd_src", \
    offsetof(struct st_shm, cfg_region), (uint32_t)sizeof(direct_access_cfg_data_t), \
    (uint32_t)(offsetof(direct_access_cfg_data_t, rd_region) + offsetof(read_cfg_data_region_t, pcmd_src)), \
    (uint16_t)sizeof(((read_cfg_data_region_t*)0)->pcmd_src))\
   X(SHM_F_ERROR_CODE, "Error code", \
  offsetof(struct st_shm, region), (uint32_t)sizeof(dirct_access_data_t), \
  (uint32_t)(offsetof(dirct_access_data_t, rd_region) + offsetof(read_data_region_t, ObjErrorCode)), \
  (uint16_t)sizeof(((read_data_region_t*)0)->ObjErrorCode))\
   X(SHM_F_WARN_CODE, "Warn code", \
  offsetof(struct st_shm, region), (uint32_t)sizeof(dirct_access_data_t), \
  (uint32_t)(offsetof(dirct_access_data_t, rd_region) + offsetof(read_data_region_t, ObjWarnCode)), \
  (uint16_t)sizeof(((read_data_region_t*)0)->ObjWarnCode))   \
   X(SHM_F_HOME_TYPE, "home type", \
  offsetof(struct st_shm, region), (uint32_t)sizeof(dirct_access_data_t), \
  (uint32_t)(offsetof(dirct_access_data_t, rd_region) + offsetof(read_data_region_t, port_home_type)), \
  (uint16_t)sizeof(((read_data_region_t*)0)->port_home_type)) \
  X(SHM_F_SF_MODBUS_STATION, "software modbus station", \
  offsetof(struct st_shm, region), (uint32_t)sizeof(direct_access_cfg_data_t), \
  (uint32_t)(offsetof(direct_access_cfg_data_t, rd_region) + offsetof(read_cfg_data_region_t, sf_mb_ad_or)), \
  (uint16_t)sizeof(((read_cfg_data_region_t*)0)->sf_mb_ad_or)) \
  X(SHM_F_DIP_SWITCH, "software modbus station", \
  offsetof(struct st_shm, region), (uint32_t)sizeof(direct_access_cfg_data_t), \
  (uint32_t)(offsetof(direct_access_cfg_data_t, rd_region) + offsetof(read_cfg_data_region_t, dip_switch)), \
  (uint16_t)sizeof(((read_cfg_data_region_t*)0)->dip_switch))     \
  X(SHM_F_LED1_DATA, "led1_data", \
    offsetof(struct st_shm, region), (uint32_t)sizeof(dirct_access_data_t), \
    (uint32_t)(offsetof(dirct_access_data_t, rd_region) + offsetof(read_data_region_t, led1_data)), \
    (uint16_t)sizeof(((read_data_region_t*)0)->led1_data)) \
  X(SHM_F_INDEX_SEL, "cfg.home_info", \
    offsetof(struct st_shm, cfg_region), (uint32_t)sizeof(direct_access_cfg_data_t), \
    (uint32_t)(offsetof(direct_access_cfg_data_t, rd_region) + offsetof(read_cfg_data_region_t, home_ext)), \
    (uint16_t)sizeof(((read_cfg_data_region_t*)0)->home_ext)) \
  X(SHM_F_TOUCH_PROBE_IO_NUM, "cfg.touch probe num", \
    offsetof(struct st_shm, cfg_region), (uint32_t)sizeof(direct_access_cfg_data_t), \
    (uint32_t)(offsetof(direct_access_cfg_data_t, rd_region) + offsetof(read_cfg_data_region_t, touch_probe_cfg_io)), \
    (uint16_t)sizeof(((read_cfg_data_region_t*)0)->touch_probe_cfg_io)) \
  X(SHM_F_ECAT_EXT_CFG, "cfg.ecat ext info", \
    offsetof(struct st_shm, cfg_region), (uint32_t)sizeof(direct_access_cfg_data_t), \
    (uint32_t)(offsetof(direct_access_cfg_data_t, rd_region) + offsetof(read_cfg_data_region_t, ecat_ext)), \
    (uint16_t)sizeof(((read_cfg_data_region_t*)0)->ecat_ext)) \
  X(SHM_F_ENC_SEL_CFG, "cfg.enc_sel_cfg", \
    offsetof(struct st_shm, cfg_region), (uint32_t)sizeof(direct_access_cfg_data_t), \
    (uint32_t)(offsetof(direct_access_cfg_data_t, rd_region) + offsetof(read_cfg_data_region_t, enc_sel_cfg)), \
    (uint16_t)sizeof(((read_cfg_data_region_t*)0)->enc_sel_cfg)) \
    X(SHM_F_POS_CMP1_NUM, "cfg.pos_cmp1_num", \
    offsetof(struct st_shm, cfg_region), (uint32_t)sizeof(direct_access_cfg_data_t), \
    (uint32_t)(offsetof(direct_access_cfg_data_t, rd_region) + offsetof(read_cfg_data_region_t, pos_cmp1_num)), \
    (uint16_t)sizeof(((read_cfg_data_region_t*)0)->pos_cmp1_num)) \
    X(SHM_F_POS_CMP2_NUM, "cfg.pos_cmp2_num", \
    offsetof(struct st_shm, cfg_region), (uint32_t)sizeof(direct_access_cfg_data_t), \
    (uint32_t)(offsetof(direct_access_cfg_data_t, rd_region) + offsetof(read_cfg_data_region_t, pos_cmp2_num)), \
    (uint16_t)sizeof(((read_cfg_data_region_t*)0)->pos_cmp2_num)) \
   X(SHM_F_SDO_FLASH, "cfg.sdo_flash", \
    offsetof(struct st_shm, cfg_region), (uint32_t)sizeof(direct_access_cfg_data_t), \
    (uint32_t)(offsetof(direct_access_cfg_data_t, rd_region) + offsetof(read_cfg_data_region_t, sdo_flash)), \
    (uint16_t)sizeof(((read_cfg_data_region_t*)0)->sdo_flash)) \
         
extern const ShmFieldDesc g_shm_fields[SHM_F__COUNT];

/* Calculate absolute byte offset for a given axis + field. */
static inline uint32_t shm_field_offset(uint16_t axis, ShmFieldKey key)
{
  const ShmFieldDesc* d = &g_shm_fields[(uint32_t)key];
  return d->axis_base + (uint32_t)axis * d->axis_stride + d->off_in_axis;
}

/* Validate axis/key and return desc (NULL if invalid) */
const ShmFieldDesc* shm_field_desc_get(uint16_t axis, ShmFieldKey key);

#ifdef __cplusplus
}
#endif

#endif /* INC_SHM_FIELDS_H_ */
