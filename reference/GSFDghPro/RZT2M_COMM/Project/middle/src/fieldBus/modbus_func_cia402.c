/***********************************************************************************************************************
 * DISCLAIMER
 * This software is supplied by Renesas Electronics Corporation and is only intended for use with Renesas products. No
 * other uses are authorized. This software is owned by Renesas Electronics Corporation and is protected under all
 * applicable laws, including copyright laws.
 * THIS SOFTWARE IS PROVIDED "AS IS" AND RENESAS MAKES NO WARRANTIES REGARDING
 * THIS SOFTWARE, WHETHER EXPRESS, IMPLIED OR STATUTORY, INCLUDING BUT NOT LIMITED TO WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT. ALL SUCH WARRANTIES ARE EXPRESSLY DISCLAIMED. TO THE MAXIMUM
 * EXTENT PERMITTED NOT PROHIBITED BY LAW, NEITHER RENESAS ELECTRONICS CORPORATION NOR ANY OF ITS AFFILIATED COMPANIES
 * SHALL BE LIABLE FOR ANY DIRECT, INDIRECT, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES FOR ANY REASON RELATED TO THIS
 * SOFTWARE, EVEN IF RENESAS OR ITS AFFILIATES HAVE BEEN ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.
 * Renesas reserves the right, without notice, to make changes to this software and to discontinue the availability of
 * this software. By using this software, you agree to the additional terms and conditions found by accessing the
 * following link:
 * http://www.renesas.com/disclaimer
 *
 * Copyright (C) 2023 Renesas Electronics Corporation. All rights reserved.
 ***********************************************************************************************************************/


/*============================================================================*/
/* I N C L U D E                                                              */
/*============================================================================*/
#include "modbus.h"
#include "modbusCommon.h"
#include "EcatObjTrans.h"
#include "objdef.h"

/*============================================================================*/
/* E X T E R N                                                                */
/*============================================================================*/
/* definitions in modbus_user.c */
extern uint32_t g_coil_end_addr;
extern uint8_t (*MB_Coils_Read[])(uint8_t *data);
extern uint8_t (*MB_Coils_Write[])(uint8_t data);
extern uint32_t g_discrete_input_end_addr;
extern uint8_t (*MB_Discretes_Input[])(uint8_t *data);
extern uint32_t g_holding_reg_end_addr;
extern uint8_t (*MB_HoldingRegs_Read[])(uint16_t *data);
extern uint8_t (*MB_HoldingRegs_Write[])(uint16_t data);
extern uint32_t g_input_reg_end_addr;
extern uint8_t (*MB_Input_Regs[])(uint16_t *data);
extern int16_t getModbusDataInv();

/*============================================================================*/
/* D E F I N E                                                                */
/*============================================================================*/
#define MODBUS_COIL_START_ADDR           (0)
#define MODBUS_DISCRETE_INPUT_START_ADDR (0)
#define MODBUS_HOLDING_REG_START_ADDR    (0)
#define MODBUS_INPUT_REG_START_ADDR      (0)
#define MODBUS_COIL_END_ADDR             (0xFFFF)
#define MODBUS_DISCRETE_INPUT_END_ADDR   (0xFFFF)
#define MODBUS_HOLDING_REG_END_ADDR      (0xFFFF)
/* --- EtherCAT OD / legacy compatible addressing helpers --- */
#define MB_ECAT_ADDR_HIGH_MIN   (0x02u)
#define MB_ECAT_ADDR_HIGH_MAX   (0x09u)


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

    //for (int32_t i = 0; i < nb_maps; i++) {
        const agile_modbus_slave_util_map_t *map = &maps[address];
        //if (address >= map->md_start_addr && address <= (map->md_start_addr+map->md_sum))
        if(map!=NULL)
            return map;
    //}

    return NULL;
}

/*
static bool mb_is_ecat_addr(uint16_t addr)
{
    uint8_t high = (uint8_t)((addr >> 8) & 0xFFu);
    return (high >= MB_ECAT_ADDR_HIGH_MIN) && (high <= MB_ECAT_ADDR_HIGH_MAX);
}
*/

/* New addressing mode:
   - High byte 0x02..0x09 -> Index 0x2000..0x9000
   - Low byte            -> SubIndex 0..255
*/


//static bool mb_decode_ecat_addr(uint16_t addr, uint16_t *pIndex, uint8_t *pSub)
//{
//    uint8_t high = (uint8_t)((addr >> 8) & 0xFFu);
//    if ((high < MB_ECAT_ADDR_HIGH_MIN) || (high > MB_ECAT_ADDR_HIGH_MAX))
//    {
//        return false;
//    }
//    *pIndex = (uint16_t)high << 12; /* high * 0x1000 */
//    *pSub   = (uint8_t)(addr & 0xFFu);
//    return true;
//}

/* Unified decode:
   - If addr matches new addressing mode: decode to (Index,SubIndex)
   - Otherwise: legacy mode -> Index = addr, SubIndex = 0
*/
/*
static void mb_decode_any_addr(&slave_util,uint16_t addr, uint16_t *pIndex, uint8_t *pSub)
{
    if (!mb_decode_ecat_addr(addr, pIndex, pSub))
    {
        *pIndex = addr;
        *pSub   = 0u;
    }
}*/

/* New addressing mode:
   - High byte 0x02..0x09 -> Index 0x2000..0x9000
   - Low byte            -> SubIndex 0..255
*/
static int16_t mb_decode_any_addr(const agile_modbus_slave_util_t *slave_utils,int32_t addr, uint16_t *pIndex, uint8_t *pSub)
{
  int16_t cur_obj_sum=0;
  uint8_t high = (uint8_t)((addr >> 8) & 0xFFu);
  *pIndex=(uint16_t)addr;
  *pSub=0;
  if((slave_utils!=NULL) && (slave_utils->tab_registers!=NULL) &&
     (addr>=0) && (addr<slave_utils->nb_registers))
  {
   const agile_modbus_slave_util_map_t *p_map_info=&slave_utils->tab_registers[addr];// ڶ              
    if(p_map_info->md_sum==1)// ƶ    򣬶   
    {
      pIndex[0]=p_map_info->index[0];
      pSub[0]=p_map_info->subindex[0]; 
    }
    else //           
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
  else//  һ     
  {
    if ((high >= MB_ECAT_ADDR_HIGH_MIN) && (high <= MB_ECAT_ADDR_HIGH_MAX))
    {
      *pIndex=(uint16_t)high << 12;
      *pSub=(uint8_t)(addr & 0xFFu);
    }
  }
  return cur_obj_sum;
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
   return ERR_OK;
}

/* Write one 16-bit Modbus register to OD (Index/SubIndex). Supports 8/16-bit OD entries. */
static uint8_t mb_od_write_u16(uint16_t index, uint8_t sub, uint16_t* value)
{
    int16_t ret = ecatWriteObj(index, sub, 2u, 0u, (uint8_t *)value, NULL);
    if ((ret != DRIVER_SUCCESS))
    {
        return DRIVER_ERR_ECAT_READ_FAILURE;
    }
    return ERR_OK;
}

/* Coil/Discrete bit access:
   - Read: non-zero => 1, zero => 0
   - Write: 0/1 written as BOOLEAN/UINT8/UINT16 depending on OD type (we pass as 16-bit value).
*/
static uint8_t mb_od_read_bit(uint16_t index, uint8_t sub, uint8_t *pOutBit)
{
    uint16_t v16 = 0;
    uint8_t res = mb_od_read_u16(index, sub, &v16);
    if (res != ERR_OK) return res;
    *pOutBit = (v16 != 0u) ? 1u : 0u;
    return ERR_OK;
}

static uint8_t mb_od_write_bit(uint16_t index, uint8_t sub, uint8_t bitVal)
{
    return mb_od_write_u16(index, sub, (uint16_t *)&bitVal/*(bitVal ? 1u : 0u)*/);
}

/*============================================================================*/
/* V A R I A B L E                                                            */
/*============================================================================*/

/*============================================================================*/
/* S T A T I C   F U N C T I O N   P R O T O T Y P E                          */
/*============================================================================*/
int MB_Func_Exp_Addr(uint8_t *res);
int MB_Func_Exp_Data(uint8_t *res);
int MB_Func_Exp_Execution(uint8_t *res, int type);

/*============================================================================*/
/* P R O G R A M                                                              */
/*============================================================================*/
uint32_t cb_func_code01(p_req_read_coils_t, p_resp_read_coils_t);
uint32_t cb_func_code02(p_req_read_inputs_t, p_resp_read_inputs_t);
uint32_t cb_func_code03(p_req_read_holding_reg_t, p_resp_read_holding_reg_t);
uint32_t cb_func_code04(p_req_read_input_reg_t, p_resp_read_input_reg_t);
uint32_t cb_func_code05(p_req_write_single_coil_t, p_resp_write_single_coil_t);
uint32_t cb_func_code06(p_req_write_single_reg_t, p_resp_write_single_reg_t);
uint32_t cb_func_code15(p_req_write_multiple_coils_t, p_resp_write_multiple_coils_t);
uint32_t cb_func_code16(p_req_write_multiple_reg_t, p_resp_write_multiple_reg_t);
uint32_t cb_func_code23(p_req_read_write_multiple_reg_t, p_resp_read_write_multiple_reg_t);

/**
 ******************************************************************************
 * @brief Call back function pointer for MODBUS function code 1(Read Coils) processing
 *
 * This call back function is only applicable in slave mode configuration of stack.
 * Application developer can assign a read coils(function code 1) processing function to this function pointer and 
 * stack invokes user registered function when a request received from client side.
 * If this function pointer is set to NULL means read coils support is not implemented or supported by application/device. 
 *
 * @param[in]  pt_request    structure pointer from stack to user with read coils request information
 * @param[out] pt_response   structure pointer to stack from user with read coils response data
 * @retval 0 on success of read coils operation
 * @retval 1 on failure of read coils operation
 ******************************************************************************
 */
uint32_t cb_func_code01(p_req_read_coils_t pt_request, p_resp_read_coils_t pt_response)
{
    uint8_t u8_data;
    uint8_t u8_num_of_bytes;
    uint8_t u8_res;
    int i;

    pt_response->u16_transaction_id = pt_request->u16_transaction_id;
    pt_response->u16_protocol_id = pt_request->u16_protocol_id;
    pt_response->u8_slave_id = pt_request->u8_slave_id;
    pt_response->u8_exception_code = 0;

    /* Check, Starting Address */
    if (1)
    {
        if ((pt_request->u16_num_of_coils % 8) == 0)
        {
            u8_num_of_bytes = (uint8_t) pt_request->u16_num_of_coils / 8U;
        }
        else
        {
            u8_num_of_bytes = (pt_request->u16_num_of_coils / 8) + 1;
        }
        pt_response->u8_num_of_bytes = u8_num_of_bytes;

        //scan_coil(&u8_data);
        for (i = 0; i < pt_request->u16_num_of_coils; i++)
        {
            if (i % 8 == 0)
            {
                pt_response->aru8_data[i / 8] = 0;
            }
            {
                uint16_t idx;
                uint8_t sub;
                mb_decode_any_addr(&slave_util,(uint16_t)(pt_request->u16_start_addr + i), &idx, &sub);
                u8_res = mb_od_read_bit(idx, sub, &u8_data);
              }
            if (u8_res != ERR_OK)
            {
                return MB_Func_Exp_Execution (&pt_response->u8_exception_code, u8_res);
            }
            pt_response->aru8_data[i / 8] |= u8_data << (i % 8);
        }
    }
    else
    {
        return MB_Func_Exp_Addr (&pt_response->u8_exception_code);
    }
    return ERR_OK;
}

/**
 ******************************************************************************
 * @brief Call back function pointer for MODBUS function code 2(Read Discrete Inputs) processing
 *
 * This call back function is only applicable in slave mode configuration of stack.
 * Application developer can assign a read discrete inputs(function code 2) processing function to this function pointer and 
 * stack invokes user registered function when a request received from client side.
 * If this function pointer is set to NULL means read discrete inputs support is not implemented or supported by application/device. 
 *
 * @param[in]  pt_request      structure pointer from stack to user with read discrete inputs request information
 * @param[out] pt_response     structure pointer to stack from user with read discrete inputs response data
 * @retval 0 on success of read discrete inputs operation
 * @retval 1 on failure of read discrete inputs operation
 ******************************************************************************
 */
uint32_t cb_func_code02(p_req_read_inputs_t pt_request, p_resp_read_inputs_t pt_response)
{
    uint8_t u8_data;
    uint8_t u8_num_of_bytes;
    uint8_t u8_res;
    int i;

    pt_response->u16_transaction_id = pt_request->u16_transaction_id;
    pt_response->u16_protocol_id = pt_request->u16_protocol_id;
    pt_response->u8_slave_id = pt_request->u8_slave_id;
    pt_response->u8_exception_code = 0;

    /* Check, Starting Address */
    if ((pt_request->u16_start_addr < MODBUS_DISCRETE_INPUT_END_ADDR)
            && ((pt_request->u16_start_addr + pt_request->u16_num_of_inputs) <= MODBUS_DISCRETE_INPUT_END_ADDR))
    {
        if ((pt_request->u16_num_of_inputs % 8) == 0)
        {
            u8_num_of_bytes = pt_request->u16_num_of_inputs / 8;
        }
        else
        {
            u8_num_of_bytes = (pt_request->u16_num_of_inputs / 8) + 1;
        }
        pt_response->u8_num_of_bytes = u8_num_of_bytes;

        //scan_input_status(&u8_data);
        for (i = 0; i < pt_request->u16_num_of_inputs; i++)
        {
            if (i % 8 == 0)
            {
                pt_response->aru8_data[i / 8] = 0;
            }
            {
                uint16_t idx;
                uint8_t sub;
                mb_decode_any_addr(&slave_util,(uint16_t)(pt_request->u16_start_addr + i), &idx, &sub);
                u8_res = mb_od_read_bit(idx, sub, &u8_data);
              }
            if (u8_res != ERR_OK)
            {
                return MB_Func_Exp_Execution (&pt_response->u8_exception_code, u8_res);
            }
            pt_response->aru8_data[i / 8] |= u8_data << (i % 8);
        }
    }
    else
    {
        return MB_Func_Exp_Addr (&pt_response->u8_exception_code);
    }
    pt_response->u8_num_of_bytes = u8_num_of_bytes;
    return ERR_OK;
}

/**
 ******************************************************************************
 * @brief Call back function pointer for MODBUS function code 3(Read Holding Registers) processing
 *
 * This call back function is only applicable in slave mode configuration of stack.
 * Application developer can assign a read holding registers(function code 3) processing function to this function pointer and 
 * stack invokes user registered function when a request received from client side.
 * If this function pointer is set to NULL means read holding registers support is not implemented or supported by application/device. 
 *
 * @param[in]  pt_request      structure pointer from stack to user with read holding registers request information
 * @param[out] pt_response     structure pointer to stack from user with read holding registers response data
 * @retval 0 on success of read holding registers operation
 * @retval 1 on failure of read holding registers operation
 ******************************************************************************
 */
uint32_t cb_func_code03(p_req_read_holding_reg_t pt_request, p_resp_read_holding_reg_t pt_response)
{
    uint16_t i=0;
    //uint16_t u16_data;
    uint8_t u8_res;

    pt_response->u16_transaction_id = pt_request->u16_transaction_id;
    pt_response->u16_protocol_id = pt_request->u16_protocol_id;
    pt_response->u8_slave_id = pt_request->u8_slave_id;
    pt_response->u8_exception_code = 0;

    
    const agile_modbus_slave_util_map_t *maps = slave_util.tab_registers;
    int32_t nb_maps = slave_util.nb_registers,map_len=0,map_addr=0;
    
    uint16_t m_index[MODBUS_TO_ECAT_SUBINDEX_CNT],objHandleMethod;
    uint8_t m_subindex[MODBUS_TO_ECAT_SUBINDEX_CNT];
    
    /* Check, Starting Address */
    if (1)
    {
        pt_response->u8_num_of_bytes = pt_request->u16_num_of_reg * 2;

        //for (i = 0; i < pt_request->u16_num_of_reg; i++) 
         objHandleMethod=mb_decode_any_addr(&slave_util,pt_request->u16_start_addr,m_index,m_subindex);

         int32_t need_len = pt_request->u16_num_of_reg;
         
          switch(objHandleMethod)
          {
            case 0:
            {
               
              u8_res = mb_od_read_u16(m_index[0], m_subindex[0], &pt_response->aru16_data[i]);
              
              if (u8_res != ERR_OK)
              {
                  return MB_Func_Exp_Execution (&pt_response->u8_exception_code, u8_res);
              }
             break;
            }
          default:
            {
              const agile_modbus_slave_util_map_t *map = get_map_by_addr(maps, nb_maps, pt_request->u16_start_addr);
              if (map == NULL)
                  return MODBUS_ERR_INVALID_REGISTER_ADDR;

               for(int16_t i=0;i<map->md_sum;i++)
              {
                map_len+= map->md_size[i];
              }

              
              if (need_len > map_len)
                  need_len = map_len;

              pt_response->u8_num_of_bytes = need_len * 2;
              
              for(int16_t i=0;i<objHandleMethod && map_addr<need_len;i++)
              {
                if((map_addr + map->md_size[i]) > need_len)
                    return MODBUS_ERR_INVALID_DATA_SIZE;

                u8_res = mb_od_read_u16(m_index[i], m_subindex[i], &pt_response->aru16_data[map_addr]);
              
                if (u8_res != ERR_OK)
                {
                    return MB_Func_Exp_Execution (&pt_response->u8_exception_code, u8_res);
                }

                map_addr+=map->md_size[i];
              }

              if((getModbusDataInv()==0) && (map->md_keep_order==1))
              {
                uint16_t u16Val;
                for(int16_t i=0,j=need_len-1;i<j;i++,j--)
                {
                  u16Val=pt_response->aru16_data[i];
                  pt_response->aru16_data[i]=pt_response->aru16_data[j];
                  pt_response->aru16_data[j]=u16Val;
                }
              }
              break;
            }
            
            //pt_response->aru16_data[i] = u16_data;
        }
    }
    else
    {
        return MB_Func_Exp_Addr (&pt_response->u8_exception_code);
    }

    return ERR_OK;
}

/**
 ******************************************************************************
 * @brief Call back function pointer for MODBUS function code 4(Read Input Registers) processing
 *
 * This call back function is only applicable in slave mode configuration of stack.
 * Application developer can assign a read input registers(function code 4) processing function to this function pointer and 
 * stack invokes user registered function when a request received from client side.
 * If this function pointer is set to NULL means read input registers support is not implemented or supported by application/device. 
 *
 * @param[in]  pt_request      structure pointer from stack to user with read input registers request information
 * @param[out] pt_response     structure pointer to stack from user with read input registers response data
 * @retval 0 on success of read input registers operation
 * @retval 1 on failure of read input registers operation
 ******************************************************************************
 */
uint32_t cb_func_code04(p_req_read_input_reg_t pt_request, p_resp_read_input_reg_t pt_response)
{
    uint16_t i;
    uint16_t u16_data;
    uint8_t u8_res;
    uint16_t idx;
    uint8_t sub;

    pt_response->u16_transaction_id = pt_request->u16_transaction_id;
    pt_response->u16_protocol_id = pt_request->u16_protocol_id;
    pt_response->u8_slave_id = pt_request->u8_slave_id;
    pt_response->u8_exception_code = 0;

    pt_response->u8_num_of_bytes = pt_request->u16_num_of_reg * 2;

    for (i = 0; i < pt_request->u16_num_of_reg; i++)
    {
        mb_decode_any_addr(&slave_util,(uint16_t)(pt_request->u16_start_addr + i), &idx, &sub);
        u8_res = mb_od_read_u16(idx, sub, &u16_data);
        if (u8_res != ERR_OK)
        {
            return MB_Func_Exp_Execution (&pt_response->u8_exception_code, u8_res);
        }
        pt_response->aru16_data[i] = u16_data;
    }

    return ERR_OK;
}
/**
 ******************************************************************************
 * @brief Call back function pointer for MODBUS function code 5(Write Single Coil) processing
 *
 * This call back function is only applicable in slave mode configuration of stack.
 * Application developer can assign a write single coil(function code 5) processing function to this function pointer and 
 * stack invokes user registered function when a request received from client side.
 * If this function pointer is set to NULL means write single coil support is not implemented or supported by application/device. 
 *
 * @param[in]  pt_req_write_single_coil      structure pointer from stack to user with write single coil request information
 * @param[out] pt_resp_write_single_coil     structure pointer to stack from user with write single coil response
 * @retval 0 on success of write single coil operation
 * @retval 1 on failure of write single coil operation
 ******************************************************************************
 */
uint32_t cb_func_code05(p_req_write_single_coil_t pt_request, p_resp_write_single_coil_t pt_response)
{
    uint8_t u8_data;
    uint8_t u8_res;

    pt_response->u16_transaction_id = pt_request->u16_transaction_id;
    pt_response->u16_protocol_id = pt_request->u16_protocol_id;
    pt_response->u8_slave_id = pt_request->u8_slave_id;
    pt_response->u8_exception_code = 0;

    /* Check, Register Value. Output Value == 0x0000 OR 0xFF00 */
    if (pt_request->u16_output_value == MAX_WRITE_COIL_VALUE)
    {
        u8_data = 0x01;
    }
    else if (pt_request->u16_output_value == MIN_WRITE_COIL_VALUE)
    {
        u8_data = 0x00;
    }
    else
    {
        return MB_Func_Exp_Data (&pt_response->u8_exception_code);
    }
    /* Check, Register Address */
    if (pt_request->u16_output_addr < MODBUS_COIL_END_ADDR)
    {
        pt_response->u16_output_addr = pt_request->u16_output_addr;
        pt_response->u16_output_value = pt_request->u16_output_value;

        uint16_t idx;
        uint8_t sub;
        mb_decode_any_addr(&slave_util,(uint16_t)(pt_request->u16_output_addr), &idx, &sub);
        u8_res = mb_od_write_bit(idx, sub, u8_data);
              
        if (u8_res != ERR_OK)
        {
            return MB_Func_Exp_Execution (&pt_response->u8_exception_code, u8_res);
        }
    }
    else
    {
        return MB_Func_Exp_Addr (&pt_response->u8_exception_code);
    }

    return ERR_OK;
}

/**
 ******************************************************************************
 * @brief Call back function pointer for MODBUS function code 6(Write Single Register) processing
 *
 * This call back function is only applicable in slave mode configuration of stack.
 * Application developer can assign a write single register(function code 6) processing function to this function pointer and 
 * stack invokes user registered function when a request received from client side.
 * If this function pointer is set to NULL means write single register support is not implemented or supported by application/device. 
 *
 * @param[in]  pt_request      structure pointer from stack to user with write single register request information
 * @param[out] pt_response     structure pointer to stack from user with write single register response
 * @retval 0 on success of write single register operation
 * @retval 1 on failure of write single register operation
 ******************************************************************************
 */
uint32_t cb_func_code06(p_req_write_single_reg_t pt_request, p_resp_write_single_reg_t pt_response)
{
    uint8_t u8_res;

    pt_response->u16_transaction_id = pt_request->u16_transaction_id;
    pt_response->u16_protocol_id = pt_request->u16_protocol_id;
    pt_response->u8_slave_id = pt_request->u8_slave_id;
    pt_response->u8_exception_code = 0;

    
    const agile_modbus_slave_util_map_t *maps = slave_util.tab_registers;
    int32_t nb_maps = slave_util.nb_registers;
    int16_t objHandleMethod;
    uint16_t m_index[MODBUS_TO_ECAT_SUBINDEX_CNT];
    uint8_t m_subindex[MODBUS_TO_ECAT_SUBINDEX_CNT];
    
    /* Check, Register Address */
    if (1)
    {
        pt_response->u16_register_addr = pt_request->u16_register_addr;
        pt_response->u16_register_value = pt_request->u16_register_value;

        
          objHandleMethod=mb_decode_any_addr(&slave_util,(uint16_t)(pt_request->u16_register_addr), m_index,m_subindex);
          
           switch(objHandleMethod)
          {
            case 0:
            {
                
                u8_res = mb_od_write_u16(m_index[0], m_subindex[0], &pt_request->u16_register_value);
              
                if (u8_res != ERR_OK)
                {
                    return MB_Func_Exp_Execution (&pt_response->u8_exception_code, u8_res);
                }
                
                break;
            }
          default:
            {
              const agile_modbus_slave_util_map_t *map = get_map_by_addr(maps, nb_maps, pt_request->u16_register_addr);
              if (map == NULL)
                  return MODBUS_ERR_INVALID_REGISTER_ADDR;

              if(map->md_size[0]!=1)
                  return MODBUS_ERR_INVALID_DATA_SIZE;
              
              u8_res = mb_od_write_u16(m_index[0], m_subindex[0], &pt_request->u16_register_value);
              
              if (u8_res != ERR_OK)
              {
                  return MB_Func_Exp_Execution (&pt_response->u8_exception_code, u8_res);
              }
              break;
            }
          }
            
    }
    else
    {
        return MB_Func_Exp_Addr (&pt_response->u8_exception_code);
    }

    return ERR_OK;
}

/**
 ******************************************************************************
 * @brief Call back function pointer for MODBUS function code 15(Write Multiple Coils) processing
 *
 * This call back function is only applicable in slave mode configuration of stack.
 * Application developer can assign a write multiple coils(function code 15) processing function to this function pointer and 
 * stack invokes user registered function when a request received from client side.
 * If this function pointer is set to NULL means write multiple coils support is not implemented or supported by application/device. 
 *
 * @param[in]  pt_request      structure pointer from stack to user with write multiple coils request information
 * @param[out] pt_response     structure pointer to stack from user with write multiple coils response
 * @retval 0 on success of write multiple coils operation
 * @retval 1 on failure of write multiple coils operation
 ******************************************************************************
 */
uint32_t cb_func_code15(p_req_write_multiple_coils_t pt_request, p_resp_write_multiple_coils_t pt_response)
{
    uint8_t u8_res;
    uint16_t i;

    pt_response->u16_transaction_id = pt_request->u16_transaction_id;
    pt_response->u16_protocol_id = pt_request->u16_protocol_id;
    pt_response->u8_slave_id = pt_request->u8_slave_id;
    pt_response->u8_exception_code = 0;

    /* Check, Starting Address */
    if ((pt_request->u16_start_addr < MODBUS_COIL_END_ADDR)
            && ((pt_request->u16_start_addr + pt_request->u16_num_of_outputs) <= MODBUS_COIL_END_ADDR))
    {
        pt_response->u16_start_addr = pt_request->u16_start_addr;
        pt_response->u16_num_of_outputs = pt_request->u16_num_of_outputs;

        for (i = 0; i < pt_request->u16_num_of_outputs; i++)
        {
            
            uint16_t idx;
            uint8_t sub;
            mb_decode_any_addr(&slave_util,(uint16_t)(pt_request->u16_start_addr + i), &idx, &sub);
            uint8_t u8_data = (uint8_t)((pt_request->aru8_data[(i / 8)] & (1 << (i % 8))) >> (i % 8));
            u8_res = mb_od_write_bit(idx, sub, u8_data);
              
            if (u8_res != ERR_OK)
            {
                return MB_Func_Exp_Execution (&pt_response->u8_exception_code, u8_res);
            }
        }

    }
    else
    {
        return MB_Func_Exp_Addr (&pt_response->u8_exception_code);
    }

    return ERR_OK;
}

/**
 ******************************************************************************
 * @brief Call back function pointer for MODBUS function code 16(Write Multiple Registers) processing
 *
 * This call back function is only applicable in slave mode configuration of stack.
 * Application developer can assign a write multiple registers(function code 16) processing function to this function pointer and 
 * stack invokes user registered function when a request received from client side.
 * If this function pointer is set to NULL means write multiple registers support is not implemented or supported by application/device. 
 *
 * @param[in]  pt_request      structure pointer from stack to user with write multiple registers request information
 * @param[out] pt_response     structure pointer to stack from user with write multiple registers response
 * @retval 0 on success of write multiple registers operation
 * @retval 1 on failure of write multiple registers operation
 ******************************************************************************
 */
uint32_t cb_func_code16(p_req_write_multiple_reg_t pt_request, p_resp_write_multiple_reg_t pt_response)
{
    uint8_t u8_res;
    uint16_t i=0;
    int16_t objHandleMethod;
    pt_response->u16_transaction_id = pt_request->u16_transaction_id;
    pt_response->u16_protocol_id = pt_request->u16_protocol_id;
    pt_response->u8_slave_id = pt_request->u8_slave_id;
    pt_response->u8_exception_code = 0;

    const agile_modbus_slave_util_map_t *maps = slave_util.tab_registers;
    int32_t nb_maps = slave_util.nb_registers,map_len=0,map_addr=0;
    
    uint16_t m_index[MODBUS_TO_ECAT_SUBINDEX_CNT];
    uint8_t m_subindex[MODBUS_TO_ECAT_SUBINDEX_CNT];
    /* Check, Starting Address */
    if (1)
    {
        pt_response->u16_start_addr = pt_request->u16_start_addr;
        pt_response->u16_num_of_reg = pt_request->u16_num_of_reg;
       
        //for (i = 0; i < pt_request->u16_num_of_reg; i++)
        {
          objHandleMethod=mb_decode_any_addr(&slave_util,(uint16_t)(pt_request->u16_start_addr + i), m_index,m_subindex);
          
           switch(objHandleMethod)
          {
            case 0:
            {
              u8_res = mb_od_write_u16(m_index[0], m_subindex[0], &(pt_request->aru16_data[i]));
                
              if (u8_res != ERR_OK)
              {
                  return MB_Func_Exp_Execution (&pt_response->u8_exception_code, u8_res);
              }
              break;
            }
            default:
            {
              const agile_modbus_slave_util_map_t *map = get_map_by_addr(maps, nb_maps, pt_request->u16_start_addr);
              if (map == NULL)
                  return MODBUS_ERR_INVALID_REGISTER_ADDR;

              for(int16_t i=0;i<map->md_sum;i++)
              {
                map_len+= map->md_size[i];
              }

              if(pt_request->u16_num_of_reg>map_len)
                  return MODBUS_ERR_INVALID_DATA_SIZE;
              
               for(int16_t i=0;i<objHandleMethod && map_addr<pt_request->u16_num_of_reg;i++)
              {
                if((map_addr + map->md_size[i]) > pt_request->u16_num_of_reg)
                    return MODBUS_ERR_INVALID_DATA_SIZE;

                u8_res = mb_od_write_u16(m_index[i], m_subindex[i], &(pt_request->aru16_data[map_addr]));
                
                if (u8_res != ERR_OK)
                {
                    return MB_Func_Exp_Execution (&pt_response->u8_exception_code, u8_res);
                }

                map_addr+=map->md_size[i];
              }
              break;
            }
            
          }
        }
    }
    else
    {
        return MB_Func_Exp_Addr (&pt_response->u8_exception_code);
    }

    return ERR_OK;
}

/**
 ******************************************************************************
 * @brief Call back function pointer for MODBUS function code 23(Read/Write Multiple Registers) processing
 *
 * This call back function is only applicable in slave mode configuration of stack.
 * Application developer can assign a read/write multiple registers(function code 23) processing function to this function pointer and 
 * stack invokes user registered function when a request received from client side.
 * If this function pointer is set to NULL means read/write multiple registers support is not implemented or supported by application/device. 
 *
 * @param[in]  pt_request      structure pointer from stack to user with read/write multiple registers request information
 * @param[out] pt_response     structure pointer to stack from user with read/write multiple registers response
 * @retval 0 on success of read/write multiple registers operation
 * @retval 1 on failure of read/write multiple registers operation
 ******************************************************************************
 */
uint32_t cb_func_code23(p_req_read_write_multiple_reg_t pt_request, p_resp_read_write_multiple_reg_t pt_response)
{
    uint16_t i;
    uint16_t u16_data;
    uint8_t u8_res;

    pt_response->u16_transaction_id = pt_request->u16_transaction_id;
    pt_response->u16_protocol_id = pt_request->u16_protocol_id;
    pt_response->u8_slave_id = pt_request->u8_slave_id;
    pt_response->u8_exception_code = 0;

    if (!(pt_request->u16_write_start_addr < MODBUS_HOLDING_REG_END_ADDR)
            || !((pt_request->u16_write_start_addr + pt_request->u16_num_to_write) <= MODBUS_HOLDING_REG_END_ADDR)
            || !(pt_request->u16_read_start_addr < MODBUS_HOLDING_REG_END_ADDR)
            || !((pt_request->u16_read_start_addr + pt_request->u16_num_to_read) <= MODBUS_HOLDING_REG_END_ADDR))
    {
        return MB_Func_Exp_Addr (&pt_response->u8_exception_code);
    }
    /*  The write operation is performed before the read.  */
    {
        pt_response->u8_num_of_bytes = pt_request->u16_num_to_read * 2;

        //u16_base = pt_request->u16_write_start_addr;
        for (i = 0; i < pt_request->u16_num_to_write; i++)
        {
            //g_HoldingRegArea[u16_base + i] = pt_request->aru16_data[i];
            
            uint16_t idx;
            uint8_t sub;
            mb_decode_any_addr(&slave_util,(uint16_t)(pt_request->u16_write_start_addr + i), &idx, &sub);
            u8_res = mb_od_write_u16(idx, sub, &(pt_request->aru16_data[i]));
              
            if (u8_res != ERR_OK)
            {
                return MB_Func_Exp_Execution (&pt_response->u8_exception_code, u8_res);
            }
        }
    }
    {
        //u16_base = pt_request->u16_write_start_addr;
        for (i = 0; i < pt_request->u16_num_to_read; i++)
        {
            //pt_response->aru16_read_data[i] = g_HoldingRegArea[u16_base + i];
            {
                uint16_t idx;
                uint8_t sub;
                mb_decode_any_addr(&slave_util,(uint16_t)(pt_request->u16_read_start_addr + i), &idx, &sub);
                u8_res = mb_od_read_u16(idx, sub, &u16_data);
              }
            if (u8_res != ERR_OK)
            {
                return MB_Func_Exp_Execution (&pt_response->u8_exception_code, u8_res);
            }
            pt_response->aru16_read_data[i] = u16_data;
        }
    }
    return ERR_OK;
}

/************************************************
 * ILLEGAL ADDRESS
 */
int MB_Func_Exp_Addr(uint8_t *res)
{
    *res = ERR_ILLEGAL_DATA_ADDRESS;
    return ERR_OK/*3byte*/;
}

/************************************************
 * ILLEGAL_VALUE
 */
int MB_Func_Exp_Data(uint8_t *res)
{
    *res = ERR_ILLEGAL_DATA_VALUE;
    return ERR_OK/*3*/;
}

/************************************************
 * ILLEGAL_CMD
 */
int MB_Func_Exp_Execution(uint8_t *res, int type)
{
    static uint16_t su2_com_flag_error;/* internal use */

    if (type == ERR_SLAVE_DEVICE_FAILURE) /* packet size error */
        su2_com_flag_error |= 0x8000;
    if (type == ERR_ILLEGAL_DATA_VALUE) /* write data error */
        su2_com_flag_error |= 0x4000;

    *res = ERR_SLAVE_DEVICE_FAILURE;
    return ERR_OK/*3*/;
}

/* End of File */
