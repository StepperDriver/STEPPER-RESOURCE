#include "shm_fields.h"

//以 cfg_region[axis].rd_region.pcmd_dir 为例：
//
//axis_base
//offsetof(struct st_shm, cfg_region)
//👉 共享内存 st_shm 里，cfg_region[] 这个数组从哪里开始。
//
//axis_stride
//sizeof(direct_access_cfg_data_t)
//👉 cfg_region[0] 到 cfg_region[1] 之间隔多少字节（每轴结构体大小）。
//
//off_in_axis
//offsetof(direct_access_cfg_data_t, rd_region) + offsetof(read_cfg_data_region_t, pcmd_dir)
//👉 在“某一个轴元素”内部，从该轴元素起点到 pcmd_dir 的偏移。
//
//size
//sizeof(uint16_t)（由 sizeof(((read_cfg_data_region_t*)0)->pcmd_dir) 自动得出）
//👉 字段本身占用多少字节，用于读写校验/防呆。
//
//最终绝对偏移就是：
//
//abs_off = axis_base + axis * axis_stride + off_in_axis

//static const ShmFieldDesc g_shm_fields_expanded[SHM_F__COUNT] =
//{
//    [SHM_F_CFG_PCMD_DIR] = { SHM_F_CFG_PCMD_DIR, "cfg.pcmd_dir",
//      (uint32_t)offsetof(struct st_shm, cfg_region),
//      (uint32_t)sizeof(direct_access_cfg_data_t),
//      (uint32_t)(offsetof(direct_access_cfg_data_t, rd_region) + offsetof(rd_cfg_data_t, pcmd_dir)),
//      (uint16_t)sizeof(((rd_cfg_data_t*)0)->pcmd_dir) },
//
//    [SHM_F_DATA_PPCMD] = { SHM_F_DATA_PPCMD, "data.ppcmd",
//      (uint32_t)offsetof(struct st_shm, region),
//      (uint32_t)sizeof(dirct_access_data_t),
//      (uint32_t)(offsetof(dirct_access_data_t, rd_region) + offsetof(rd_data_t, ppcmd)),
//      (uint16_t)sizeof(((rd_data_t*)0)->ppcmd) },
//};

/* Descriptor array generated from the list */
#define X(_key, _name, _axis_base, _axis_stride, _off_in_axis, _size) \
  [_key] = { (_key), (_name), (uint32_t)(_axis_base), (uint32_t)(_axis_stride), (uint32_t)(_off_in_axis), (uint16_t)(_size) },

const ShmFieldDesc g_shm_fields[SHM_F__COUNT] =
{
  SHM_FIELD_LIST
};

#undef X

const ShmFieldDesc* shm_field_desc_get(uint16_t axis, ShmFieldKey key)
{
  if ((uint32_t)key >= (uint32_t)SHM_F__COUNT) return (const ShmFieldDesc*)0;
  if (axis >= (uint16_t)SHM_AXIS_MAX) return (const ShmFieldDesc*)0;
  return &g_shm_fields[(uint32_t)key];
}
