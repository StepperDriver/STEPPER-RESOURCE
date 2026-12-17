/**
 * @file    agile_modbus_slave_util.c
 * @brief   Agile Modbus software package provides simple slave access source files
 * @author  Ma Longwei (2544047213@qq.com)
 * @date    2022-07-28
 *
 * @attention
 *
 * <h2><center>&copy; Copyright (c) 2022 Ma Longwei.
 * All rights reserved.</center></h2>
 *
 */

#include "agile_modbus.h"
#include "agile_modbus_slave_util.h"
#include <string.h>
#include <stdlib.h>
#include "d_bsp_api.h"
#include "EcatObjTrans.h"
#include "app_modbus_slaves.h"

static uint16_t map_buf[AGILE_MODBUS_MAX_PDU_LENGTH];

/** @addtogroup UTIL
 * @{
 */

/** @defgroup SLAVE_UTIL Slave Util
 * @{
 */

/** @defgroup SLAVE_UTIL_Private_Functions Slave Util Private Functions
 * @{
 */

/**
 * @brief   Get the mapping object from the mapping object array according to the register address
 * @param   maps mapping object array
 * @param   nb_maps number of arrays
 * @param   address register address
 * @return  !=NULL: mapping object; =NULL: failure
 */
static const agile_modbus_slave_util_map_t *get_map_by_addr(const agile_modbus_slave_util_map_t *maps, int32_t nb_maps, int32_t address)
{
    if ((maps == NULL) || (address < 0) || (address >= nb_maps))
        return NULL;

    return &maps[address];
}

/* New addressing mode:
   - High byte 0x02..0x09 -> Index 0x2000..0x9000
   - Low byte            -> SubIndex 0..255
*/
static int16_t mb_decode_ecat_addr(const agile_modbus_slave_util_t *slave_utils,int32_t addr, uint16_t *pIndex, uint8_t *pSub)
{
  int16_t cur_obj_sum=0;
  *pIndex=(uint16_t)addr;
  *pSub=0;

  if((slave_utils!=NULL) && (slave_utils->tab_registers!=NULL) &&
     (addr>=0) && (addr<slave_utils->nb_registers))
  {
   const agile_modbus_slave_util_map_t *p_map_info=&slave_utils->tab_registers[addr];//第二种情况都处理了
    if(p_map_info->md_sum==1)//制定规则，对于
    {
      pIndex[0]=p_map_info->index[0];
      pSub[0]=p_map_info->subindex[0]; 
    }
    else //第三种情况，
    {
      cur_obj_sum=p_map_info->md_sum;
      if(p_map_info->md_sum>MODBUS_TO_ECAT_SUBINDEX_CNT)
        cur_obj_sum=MODBUS_TO_ECAT_SUBINDEX_CNT;

      for(int16_t i=0;i<cur_obj_sum;i++)
      {
        pIndex[i]=p_map_info->index[i];
        pSub[i]=p_map_info->subindex[i]; 
      }
    }
  }
  else//第一种情况
  {
    *pIndex=(int16_t)addr;
    *pSub=0; 
  }

  return cur_obj_sum;
}

/* Unified decode:
   - If addr matches new addressing mode: decode to (Index,SubIndex)
   - Otherwise: legacy mode -> Index = addr, SubIndex = 0
*/
static int16_t mb_decode_any_addr(const agile_modbus_slave_util_t *slave_utils,int32_t addr, uint16_t *pIndex, uint8_t *pSub)
{
    return mb_decode_ecat_addr(slave_utils,addr, pIndex, pSub);
}

/* Read one 16-bit Modbus register from OD (Index/SubIndex). Supports 8/16-bit OD entries. */
static uint8_t mb_od_read_u16(uint16_t index, uint8_t sub, uint16_t *pOut)
{
   uint16_t val16=0;
   int16_t ret = ecatReadObj(index, sub, 2u, 0u, (uint8_t *)pOut, NULL);
   if ((ret != DRIVER_SUCCESS))
   {
       *pOut = val16;
       return DRIVER_ERR_ECAT_READ_FAILURE;
   }
   else
   {
      ;
   } 
   return DRIVER_SUCCESS;
}

/* Write one 16-bit Modbus register to OD (Index/SubIndex). Supports 8/16-bit OD entries. */
static uint8_t mb_od_write_u16(uint16_t index, uint8_t sub, uint16_t* value)
{
    int16_t ret = ecatWriteObj(index, sub, 2u, 0u, (uint8_t *)value, NULL);
    if ((ret != DRIVER_SUCCESS))
    {
        return DRIVER_ERR_ECAT_READ_FAILURE;
    }
    return DRIVER_SUCCESS;
}

/**
 * @brief   read register
 * @param   ctx modbus handle
 * @param   slave_info slave information body
 * @param   slave_util slave function structure
 * @return  =0: normal;
 *          <0: Abnormal
 *             (-AGILE_MODBUS_EXCEPTION_UNKNOW(-255): Unknown exception, the slave will not package the response data)
 *             (Other negative exception codes: package exception response data from the opportunity)
 */
static int32_t read_registers(agile_modbus_t *ctx, struct agile_modbus_slave_info *slave_info, const agile_modbus_slave_util_t *slave_util)
{
    //static uint16_t map_buf[AGILE_MODBUS_MAX_PDU_LENGTH];
    
    int32_t function = slave_info->sft->function;
    int32_t address = slave_info->address;
    int32_t nb = slave_info->nb;
    int32_t send_index = slave_info->send_index;
    const agile_modbus_slave_util_map_t *maps = NULL;
    int32_t nb_maps = 0, map_len=0,map_addr=0;;
    int32_t now_address;
    int32_t base_i=0;
    uint16_t m_index[MODBUS_TO_ECAT_SUBINDEX_CNT],objHandleMethod,ret;
    uint8_t m_subindex[MODBUS_TO_ECAT_SUBINDEX_CNT];
    
    switch (function) {
    case AGILE_MODBUS_FC_READ_COILS: {
        maps = slave_util->tab_bits;
        nb_maps = slave_util->nb_bits;
    } break;

    case AGILE_MODBUS_FC_READ_DISCRETE_INPUTS: {
        maps = slave_util->tab_input_bits;
        nb_maps = slave_util->nb_input_bits;
    } break;

    case AGILE_MODBUS_FC_READ_HOLDING_REGISTERS: {
        maps = slave_util->tab_registers;
        nb_maps = slave_util->nb_registers;
    } break;

    case AGILE_MODBUS_FC_READ_INPUT_REGISTERS: {
        maps = slave_util->tab_input_registers;
        nb_maps = slave_util->nb_input_registers;
    } break;

    default:
        return -AGILE_MODBUS_EXCEPTION_ILLEGAL_FUNCTION;
    }

    if (maps == NULL)
        return 0;

    now_address=address;

    //三种情况，第一种本身索引和modbus对应的，大小对应的，第二种modbus与ecat不对应的，但是大小对应，第三种modbus和ecat对应，但是大小也不对应的。这里大小指的读多个ecat子索引才能凑齐数据
        //if (map->get) 
    //for (int32_t now_address = address, i = 0; now_address < address + nb; now_address++, i++) 
       
    
    objHandleMethod=mb_decode_any_addr(slave_util,now_address,m_index,m_subindex);
    
    int32_t need_len = address + nb - now_address;

    switch(objHandleMethod)
    {
      case 0:
      {
        memset(map_buf, 0, sizeof(map_buf));
        int16_t ret = mb_od_read_u16(m_index[0], m_subindex[0],map_buf);

        if(ret==DRIVER_SUCCESS)
        {
          
        }
        else 
        {
          return ret;
        }

        if(getModbusDataInv()==0)
        {
          uint16_t u16Val;
          if(need_len>=2)
          {
            u16Val=map_buf[1];
            map_buf[1]=map_buf[0];
            map_buf[0]=u16Val;
          }
        }
        break;
        
      }
      default:
      {
        const agile_modbus_slave_util_map_t *map = get_map_by_addr(maps, nb_maps, now_address);
        if (map == NULL)
            return MODBUS_ERR_INVALID_REGISTER_ADDR;

        for(int16_t i=0;i<map->md_sum && i<MODBUS_TO_ECAT_SUBINDEX_CNT;i++)
        {
          map_len+= map->md_size[i];
        }

        if (need_len > map_len)
            need_len = map_len;
        if (need_len > AGILE_MODBUS_MAX_PDU_LENGTH)
            need_len = AGILE_MODBUS_MAX_PDU_LENGTH;
        
        uint16_t *map_buf_two=aligned_alloc(2,(AGILE_MODBUS_MAX_PDU_LENGTH<<1));
        if (map_buf_two == NULL)
            return -AGILE_MODBUS_EXCEPTION_SLAVE_OR_SERVER_FAILURE;
        memset(map_buf_two, 0, AGILE_MODBUS_MAX_PDU_LENGTH<<1);
        //test
        //map_buf_two[0]=0x1234;
        //map_buf_two[1]=0x5678;
        //map_buf_two[2]=0x9011;
        //map_buf_two[3]=0x1214;

         for(int16_t i=0;i<objHandleMethod && map_addr<need_len;i++)
        {
          int16_t ret = mb_od_read_u16(m_index[i], m_subindex[i],(uint16_t *)(&map_buf_two[0]+map_addr));

          if(ret==DRIVER_SUCCESS)
          {
          
          }
          else 
          {
            free(map_buf_two);
            return ret;
          }
          map_addr+=map->md_size[i];
        }
        
        /* md_keep_order==1 的表项字序固定，不参与全局字序反转；
         * 其余表项以及 case 0 直通 OD 路径行为不变。*/
        if((getModbusDataInv()==0) && (map->md_keep_order==0))
        {
          
          uint16_t u16Val;
          map_addr=0;
          /*uint16_t *map_ptr;
          for(int16_t i=0;i<need_len;i++)
          {
            map_ptr=(uint16_t *)(map_buf+map_addr);
            switch(map->md_size[i])
            {
              case 1:
              {
                break;
              }
              case 2:
              {
                u16Val=map_ptr[1];
                map_ptr[1]=map_ptr[0];
                map_ptr[0]=u16Val;
                break;
              }
            }
           map_addr+=map->md_size[i];*/
           
            for(int16_t i=0,j=need_len-1;i<need_len;i++,j--)
            {
              map_buf[i] = (map_buf_two[j]);
            }

            
          }
          else 
          {
            for(int16_t i=0;i<need_len;i++)
            {
              map_buf[i] = (map_buf_two[i]);
            }
          }
          
          free(map_buf_two);

          break;
        }
        
      }
      


      if (function == AGILE_MODBUS_FC_READ_COILS || function == AGILE_MODBUS_FC_READ_DISCRETE_INPUTS) 
      {
          uint8_t *ptr = (uint8_t *)map_buf;
          for (int32_t j = 0; j < need_len; j++) {
              agile_modbus_slave_io_set(ctx->send_buf + send_index, base_i + j, ptr[j]);
          }
      } else {
          uint16_t *ptr = (uint16_t *)map_buf;
          for (int32_t j = 0; j < need_len; j++) {//这里又是单字节读写，处理倒序问题也得弄一下，到时
              agile_modbus_slave_register_set(ctx->send_buf + send_index, base_i + j, ptr[j]);
          }
      }

  

    return 0;
}

/**
 * @brief   write register
 * @param   ctx modbus handle
 * @param   slave_info slave information body
 * @param   slave_util slave function structure
 * @return  =0: normal;
 *          <0: Abnormal
 *             (-AGILE_MODBUS_EXCEPTION_UNKNOW(-255): Unknown exception, the slave will not package the response data)
 *             (Other negative exception codes: package exception response data from the opportunity)
 */
static int32_t write_registers(agile_modbus_t *ctx, struct agile_modbus_slave_info *slave_info, const agile_modbus_slave_util_t *slave_util)
{
    
    int32_t function = slave_info->sft->function;
    int32_t address = slave_info->address;
    int32_t nb = 0,map_len=0;
    const agile_modbus_slave_util_map_t *maps = NULL;
    int32_t nb_maps = 0,map_addr=0;

    int32_t now_address;
    int32_t base_i=0;
    uint16_t m_index[MODBUS_TO_ECAT_SUBINDEX_CNT],objHandleMethod,ret;
    uint8_t m_subindex[MODBUS_TO_ECAT_SUBINDEX_CNT];

    (void)ctx;

    switch (function) {
    case AGILE_MODBUS_FC_WRITE_SINGLE_COIL:
    case AGILE_MODBUS_FC_WRITE_MULTIPLE_COILS: {
        maps = slave_util->tab_bits;
        nb_maps = slave_util->nb_bits;
        if (function == AGILE_MODBUS_FC_WRITE_SINGLE_COIL) {
            nb = 1;
        } else {
            nb = slave_info->nb;
        }
    } break;

    case AGILE_MODBUS_FC_WRITE_SINGLE_REGISTER:
    case AGILE_MODBUS_FC_WRITE_MULTIPLE_REGISTERS: {
        maps = slave_util->tab_registers;
        nb_maps = slave_util->nb_registers;
        if (function == AGILE_MODBUS_FC_WRITE_SINGLE_REGISTER) {
            if(slave_info->nb!=1)
            {
              return MODBUS_ERR_INVALID_DATA_SIZE;
            }
            nb = 1;
        } else {
            nb = slave_info->nb;
        }
    } break;

    default:
        return -AGILE_MODBUS_EXCEPTION_ILLEGAL_FUNCTION;
    }

    now_address=address;
    
    objHandleMethod=mb_decode_any_addr(slave_util,now_address,m_index,m_subindex);

    int32_t need_len = address + nb - now_address;
    if ((need_len>(AGILE_MODBUS_MAX_PDU_LENGTH<<1))) {
        need_len = AGILE_MODBUS_MAX_PDU_LENGTH<<1;
    }

    uint16_t *map_buf_two=aligned_alloc(2,(AGILE_MODBUS_MAX_PDU_LENGTH<<1));
    if (map_buf_two == NULL)
        return -AGILE_MODBUS_EXCEPTION_SLAVE_OR_SERVER_FAILURE;
    memset(map_buf_two, 0, AGILE_MODBUS_MAX_PDU_LENGTH<<1);

    if (function == AGILE_MODBUS_FC_WRITE_SINGLE_COIL || function == AGILE_MODBUS_FC_WRITE_MULTIPLE_COILS)
       {
          uint8_t *ptr = (uint8_t *)map_buf_two;
          if (function == AGILE_MODBUS_FC_WRITE_SINGLE_COIL) {
              int32_t data = *((int32_t *)slave_info->buf);
              ptr[base_i] = data;
          } else {
              for (int32_t j = 0; j < need_len; j++) {
                  uint8_t data = agile_modbus_slave_io_get(slave_info->buf, j);
                  ptr[base_i + j] = data;
              }
          }
      } else 
      {
          uint16_t *ptr = (uint16_t *)map_buf_two;
          if (function == AGILE_MODBUS_FC_WRITE_SINGLE_REGISTER) {
              int32_t data = *((int32_t *)slave_info->buf);
              ptr[base_i] = data;
          } else {
              for (int32_t j = 0; j < need_len; j++) {
                  uint16_t data = agile_modbus_slave_register_get(slave_info->buf,  j);
                  ptr[base_i + j] = data;
              }
          }
      }
    
    

    switch(objHandleMethod)
    {
      case 0:
      {

        if(getModbusDataInv()==0)
        {
          
          uint16_t u16Val;
          map_addr=0;
           
            for(int16_t i=0,j=need_len-1;i<need_len;i++,j--)
            {
              map_buf[i] = (map_buf_two[j]);
            }

        }
        else 
        {
          for(int16_t i=0;i<need_len;i++)
          {
            map_buf[i] = (map_buf_two[i]);
          }
        }

        int16_t ret = mb_od_write_u16(m_index[0], m_subindex[0],map_buf);

        if(ret==DRIVER_SUCCESS)
        {
          
        }
        else 
        {
          free(map_buf_two);
          return ret;
        }
        break;
        
      }
      default:
      {
        const agile_modbus_slave_util_map_t *map = get_map_by_addr(maps, nb_maps, now_address);
        if (map == NULL)
        {
            free(map_buf_two);
            return MODBUS_ERR_INVALID_REGISTER_ADDR;
        }

        for(int16_t i=0;i<map->md_sum && i<MODBUS_TO_ECAT_SUBINDEX_CNT;i++)
        {
          map_len+= map->md_size[i];
        }

        if(getModbusDataInv()==0)
        {
          
          uint16_t u16Val;
          map_addr=0;
           
            for(int16_t i=0,j=need_len-1;i<need_len;i++,j--)
            {
              map_buf[i] = (map_buf_two[j]);
            }

        }
        else 
        {
          for(int16_t i=0;i<need_len;i++)
          {
            map_buf[i] = (map_buf_two[i]);
          }
        }

         for(int16_t i=0;i<objHandleMethod && map_addr<need_len;i++)
        {
          int16_t ret = mb_od_write_u16(m_index[i], m_subindex[i],(uint16_t *)(map_buf+map_addr));

          if(ret==DRIVER_SUCCESS)
          {
          
          }
          else 
          {
            free(map_buf_two);
            return ret;
          }

          map_addr+=map->md_size[i];
        }
        break;
      }
    }
    free(map_buf_two);
      

    return 0;
}

/**
 * @brief   mask write register
 * @param   ctx modbus handle
 * @param   slave_info slave information body
 * @param   slave_util slave function structure
 * @return  =0: normal;
 *          <0: Abnormal
 *             (-AGILE_MODBUS_EXCEPTION_UNKNOW(-255): Unknown exception, the slave will not package the response data)
 *             (Other negative exception codes: package exception response data from the opportunity)
 */
static int32_t mask_write_register(agile_modbus_t *ctx, struct agile_modbus_slave_info *slave_info, const agile_modbus_slave_util_t *slave_util)
{
    uint8_t map_buf[AGILE_MODBUS_MAX_PDU_LENGTH];
    int32_t address = slave_info->address;
    const agile_modbus_slave_util_map_t *maps = slave_util->tab_registers;
    int32_t nb_maps = slave_util->nb_registers;
    (void)ctx;
    if (maps == NULL)
        return 0;

    const agile_modbus_slave_util_map_t *map = get_map_by_addr(maps, nb_maps, address);
    if (map == NULL)
        return 0;

    if (map->set) {
        memset(map_buf, 0, sizeof(map_buf));
        if (map->get) {
            map->get(map_buf, sizeof(map_buf));
        }

        int32_t index = address - map->md_start_addr;
        uint16_t *ptr = (uint16_t *)map_buf;
        if ((index < 0) || (index >= (int32_t)(sizeof(map_buf) / sizeof(uint16_t))))
            return MODBUS_ERR_INVALID_REGISTER_ADDR;
        uint16_t data = ptr[index];
        uint16_t and = (slave_info->buf[0] << 8) + slave_info->buf[1];
        uint16_t or = (slave_info->buf[2] << 8) + slave_info->buf[3];

        data = (data & and) | (or &(~and));
        ptr[index] = data;

        int32_t rc = map->set(index, 1, map_buf, sizeof(map_buf));
        if (rc != 0)
            return rc;
    }

    return 0;
}

/**
 * @brief   Write and read registers
 * @param   ctx modbus handle
 * @param   slave_info slave information body
 * @param   slave_util slave function structure
 * @return  =0: normal;
 *          <0: Abnormal
 *             (-AGILE_MODBUS_EXCEPTION_UNKNOW(-255): Unknown exception, the slave will not package the response data)
 *             (Other negative exception codes: package exception response data from the opportunity)
 */
static int32_t write_read_registers(agile_modbus_t *ctx, struct agile_modbus_slave_info *slave_info, const agile_modbus_slave_util_t *slave_util)
{
    uint8_t map_buf[AGILE_MODBUS_MAX_PDU_LENGTH];
    int32_t address = slave_info->address;
    int32_t nb = (slave_info->buf[0] << 8) + slave_info->buf[1];
    int32_t address_write = (slave_info->buf[2] << 8) + slave_info->buf[3];
    int32_t nb_write = (slave_info->buf[4] << 8) + slave_info->buf[5];
    int32_t send_index = slave_info->send_index;

    const agile_modbus_slave_util_map_t *maps = slave_util->tab_registers;
    int32_t nb_maps = slave_util->nb_registers;

    if (maps == NULL)
        return 0;

    /* Write first. 7 is the offset of the first values to write */
    for (int32_t now_address = address_write, i = 0; now_address < address_write + nb_write; now_address++, i++) {
        const agile_modbus_slave_util_map_t *map = get_map_by_addr(maps, nb_maps, now_address);
        if (map == NULL)
            continue;
        int32_t map_len=0;
        for(int16_t i=0;i<map->md_sum && i<MODBUS_TO_ECAT_SUBINDEX_CNT;i++)
        {
          map_len+= map->md_size[i];
        }
        if (map_len <= 0)
            continue;
        if (map->set) {
            memset(map_buf, 0, sizeof(map_buf));
            if (map->get) {
                map->get(map_buf, sizeof(map_buf));
            }

            int32_t index = now_address - map->md_start_addr;
            uint16_t *ptr = (uint16_t *)map_buf;
            if ((index < 0) || (index >= (int32_t)(sizeof(map_buf) / sizeof(uint16_t))))
                return MODBUS_ERR_INVALID_REGISTER_ADDR;
            int32_t need_len = address_write + nb_write - now_address;
            if (need_len > map_len) {
                need_len = map_len;
            }

            for (int32_t j = 0; j < need_len; j++) {
                uint16_t data = agile_modbus_slave_register_get(slave_info->buf + 7, i + j);
                ptr[index + j] = data;
            }

            int32_t rc = map->set(index, need_len, map_buf, sizeof(map_buf));
            if (rc != 0)
                return rc;
        }

        now_address += map_len - 1;
        i += map_len - 1;
    }

    /* and read the data for the response */
    for (int32_t now_address = address, i = 0; now_address < address + nb; now_address++, i++) {
        const agile_modbus_slave_util_map_t *map = get_map_by_addr(maps, nb_maps, now_address);
        if (map == NULL)
            continue;

        int32_t map_len=0;
        for(int16_t i=0;i<map->md_sum && i<MODBUS_TO_ECAT_SUBINDEX_CNT;i++)
        {
          map_len+= map->md_size[i];
        }
        if (map_len <= 0)
            continue;
        if (map->get) {
            memset(map_buf, 0, sizeof(map_buf));
            map->get(map_buf, sizeof(map_buf));
            int32_t index = now_address - map->md_start_addr;
            uint16_t *ptr = (uint16_t *)map_buf;
            if ((index < 0) || (index >= (int32_t)(sizeof(map_buf) / sizeof(uint16_t))))
                return MODBUS_ERR_INVALID_REGISTER_ADDR;
            int32_t need_len = address + nb - now_address;
            if (need_len > map_len) {
                need_len = map_len;
            }

            for (int32_t j = 0; j < need_len; j++) {
                agile_modbus_slave_register_set(ctx->send_buf + send_index, i + j, ptr[index + j]);
            }
        }

        now_address += map_len - 1;
        i += map_len - 1;
    }

    return 0;
}

/**
 * @}
 */

/** @defgroup SLAVE_UTIL_Exported_Functions Slave Util Exported Functions
 * @{
 */

/**
 * @brief   Slave callback function
 * @param   ctx modbus handle
 * @param   slave_info slave information body
 * @param   data private data
 * @return  =0: normal;
 *          <0: Abnormal
 *             (-AGILE_MODBUS_EXCEPTION_UNKNOW(-255): Unknown exception, the slave will not package the response data)
 *             (Other negative exception codes: package exception response data from the opportunity)
 */
int32_t agile_modbus_slave_util_callback(agile_modbus_t *ctx, struct agile_modbus_slave_info *slave_info, const void *data)
{
    int32_t function = slave_info->sft->function;
    int32_t ret = 0;
    const agile_modbus_slave_util_t *slave_util = (const agile_modbus_slave_util_t *)data;

    if (slave_util == NULL)
        return 0;

    if (slave_util->addr_check) {
        ret = slave_util->addr_check(ctx, slave_info);
        if (ret != 0)
            return ret;
    }

    switch (function) {
    case AGILE_MODBUS_FC_READ_COILS:
    case AGILE_MODBUS_FC_READ_DISCRETE_INPUTS:
    case AGILE_MODBUS_FC_READ_HOLDING_REGISTERS:
    case AGILE_MODBUS_FC_READ_INPUT_REGISTERS:
        ret = read_registers(ctx, slave_info, slave_util);
        break;

    case AGILE_MODBUS_FC_WRITE_SINGLE_COIL:
    case AGILE_MODBUS_FC_WRITE_MULTIPLE_COILS:
    case AGILE_MODBUS_FC_WRITE_SINGLE_REGISTER:
    case AGILE_MODBUS_FC_WRITE_MULTIPLE_REGISTERS:
        ret = write_registers(ctx, slave_info, slave_util);
        break;

    case AGILE_MODBUS_FC_MASK_WRITE_REGISTER:
        ret = mask_write_register(ctx, slave_info, slave_util);
        break;

    case AGILE_MODBUS_FC_WRITE_AND_READ_REGISTERS:
        ret = write_read_registers(ctx, slave_info, slave_util);
        break;

    default: {
        if (slave_util->special_function) {
            ret = slave_util->special_function(ctx, slave_info);
        } else {
            ret = -AGILE_MODBUS_EXCEPTION_ILLEGAL_FUNCTION;
        }
    } break;
    }

    if (slave_util->done) {
        slave_util->done(ctx, slave_info, ret);
    }

    return ret;
}

/**
 * @}
 */

/**
 * @}
 */

/**
 * @}
 */
