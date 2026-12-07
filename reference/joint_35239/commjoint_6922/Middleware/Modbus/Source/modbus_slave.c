/**
 * @file    modbus_slave.c
 * @brief   Modbus slave source file
 * @author  zhang.dechong(zhang.dechong@googoltech.com)
 * @date    2024-6-11
 * @attention
 * All rights reserved.</center></h2>
 *
 */

#include "modbus_slave.h"
#include "modbus_rtu.h"
#include "misc_basic.h"
#include "misc_assert.h"

MISC_DEFINE_THIS_MODULE("modbus_slave")




/**
 * @brief modbus slave process handle

 * @param   m_slave      modbus slave pointer
 * @return  SERVO_OK
 */
int16_t modbus_slave_process_loop(modbus_slave_t *m_slave)
{
    modbus_expcode_t rtn = MODBUS_OK;

    switch (m_slave->state)
    {
    case MODBUS_SLAVE_STATES_RECIEVE:

        if(1 == m_slave->rx_states)
        {
            m_slave->rx_states = 0;
            m_slave->state = MODBUS_SLAVE_STATES_PARSE;

        }

        break;
    case MODBUS_SLAVE_STATES_PARSE:

        //parse the request frame
        rtn = modbus_slave_parse_frame(m_slave);

        //return value handle
        if(rtn == MODBUS_OK)
        {
            m_slave->state = MODBUS_SLAVE_STATES_REQUEST;
        }
        else if(rtn == MODBUS_EXCEPTION_UNKNOW)
        {
            m_slave->req_len = 0;
            m_slave->state = MODBUS_SLAVE_STATES_RECIEVE;
            //Change 485 to recieve state
            m_slave->ops->fp_rs485_turn_receive();
        }
        else
        {
            m_slave->expcode = rtn;
            m_slave->state = MODBUS_SLAVE_STATES_EXCEPTION;
        }
        break;
    case MODBUS_SLAVE_STATES_REQUEST:

        m_slave->rsp_len = modbus_slave_request_process(m_slave);
        
        if(m_slave->rsp_len == 0)
        {
            m_slave->req_len = 0;
            m_slave->state = MODBUS_SLAVE_STATES_RECIEVE;
            //Change 485 to recieve state
            m_slave->ops->fp_rs485_turn_receive();
        }
        else
        {
            m_slave->state = MODBUS_SLAVE_STATES_SEND;
        }
        
        break;
    case MODBUS_SLAVE_STATES_EXCEPTION:
        //modbus generate the exception frame
        m_slave->rsp_len = modbus_rtu_generate_exception_frame(m_slave->req_buffer,\
                                                    m_slave->expcode,\
                                                    m_slave->rsp_buffer);
        //if no data to send
        if(m_slave->rsp_len == 0)
        {
            m_slave->req_len = 0;
            m_slave->state = MODBUS_SLAVE_STATES_RECIEVE;
            //Change 485 to recieve state
            m_slave->ops->fp_rs485_turn_receive();
        }
        else
        {
            m_slave->tx_states = 1;
            m_slave->state = MODBUS_SLAVE_STATES_SEND;
        }
    
        break;
    case MODBUS_SLAVE_STATES_SEND:

        //send respond frame
        if(0 != m_slave->rsp_len)
        {
            m_slave->ops->fp_rs485_sender(m_slave->rsp_buffer,\
                                        m_slave->rsp_len,&m_slave->tx_states);  
            m_slave->rsp_len = 0;  
        }
                
        if(0 == m_slave->tx_states)
        {
            //states reset
            m_slave->req_len = 0;

            //Change 485 to recieve state
            m_slave->ops->fp_rs485_turn_receive();

            m_slave->state = MODBUS_SLAVE_STATES_RECIEVE;
        }

        break;    
    default:
        break;
    }

    return SERVO_OK;
}

/**
 * @brief set address for 485
 * 
    @verbatim
        init the 485 address 
    @endverbatim
 * @param   m_slave      modbus slave pointer
 * @param   addr         addr from core0
 * @return  NONE
 */
int16_t modbus_slave_set_address(modbus_slave_t *m_slave,uint8_t addr)
{

	m_slave->address = addr;

	return SERVO_OK;
}

/**
 * @brief receive the data from rs485
 * 
    @verbatim
        put in rs485 receive interrupt function
    @endverbatim
 * @param   m_slave      modbus slave pointer
 * @param   data         data from serial
 * @return  NONE
 */
int16_t modbus_slave_receive(modbus_slave_t *m_slave,uint8_t data)
{
    //stop the timer
    m_slave->ops->fp_stop_timer();

    //put in buffer
    if(m_slave->req_len > MODBUS_MAX_ADU_LENGTH)
    {
        m_slave->req_len = 0;
    }

    m_slave->req_buffer[m_slave->req_len++] = data;

    //clear and start the timer
    m_slave->ops->fp_clear_timer();
    m_slave->ops->fp_start_timer();

    return 0;
}

/**
 * @brief timer interrupt handle function
 * 
    @verbatim
        put in timer interrupt handle function
    @endverbatim
 * @param   m_slave      modbus slave pointer
 * @return  NONE
 */
int16_t modbus_slave_timer_handle(modbus_slave_t *m_slave)
{
    //rx finish
    m_slave->rx_states = 1;

    //stop timer
    m_slave->ops->fp_stop_timer();

    //Change 485 to send state
    m_slave->ops->fp_rs485_turn_send();

    return SERVO_OK;
}

/**
 * @brief modbus slave init
 * 

 * @param   m_slave      modbus slave pointer
 * @param   m_ops        modbus slave operation function pointer
 * @param   m_cfg        modbus slave config structure pointer 
 * @return  NONE
 */
int16_t modbus_slave_init(modbus_slave_t *m_slave , modbus_slave_ops_t *m_ops,\
                            modbus_slave_cfg_t *m_cfg,void *m_userdata)
{
    MISC_ASSERT(m_slave != NULL);
    MISC_ASSERT(m_ops != NULL);
    MISC_ASSERT(m_cfg != NULL);

    //operation function init 
    m_slave->ops = m_ops;
    
    // m_slave->cfg.address = m_cfg->address;
    // m_slave->cfg.bps.bps = m_cfg->bps.bps;
    // m_slave->cfg.bps.timeout_us = m_cfg->bps.timeout_us;

    m_slave->address = m_cfg->address;
    m_slave->reg_start = m_cfg->reg_start;
    m_slave->reg_limit = m_cfg->reg_limit;
    m_slave->coil_start = m_cfg->coil_start;
    m_slave->coil_limit = m_cfg->coil_limit;
    m_slave->user_data = m_userdata;

    //variables clear and states init
    m_slave->expcode = MODBUS_OK;
    m_slave->req_len = 0;
    m_slave->rsp_len = 0;
    m_slave->rx_states = 0;
    m_slave->tx_states = 0;
    m_slave->state = MODBUS_SLAVE_STATES_RECIEVE;
    
    return SERVO_OK;

}

/**
 * @brief check the frame data validity

 @endverbatim
 * @param   m_slave      modbus slave pointer
 * @return  the exception code
 */
modbus_expcode_t modbus_slave_validity_check(modbus_slave_t *m_slave)
{
    modbus_expcode_t rtn = MODBUS_OK;

    uint8_t* m_reqbuff = m_slave->req_buffer;
    //get the function code
    modbus_fc_t func = m_reqbuff[1];

    switch (func)
    {
    case MODBUS_FC_READ_HOLDING_REGISTERS:  //0x03
        {
            //get the quantity of register
            uint16_t count = ((m_reqbuff[4] << 8) | m_reqbuff[5]);
                
            if((count < 0x01) || (count > MODBUS_MAX_READ_REGISTERS))
            {
                rtn = MODBUS_EXCEPTION_ILLEGAL_DATA_VALUE;
                break;
            }

            //get the start address of operation
            uint16_t address = ((m_reqbuff[2] << 8) | m_reqbuff[3]);

            if(address < m_slave->reg_start \
                || (address + count) > (m_slave->reg_start + m_slave->reg_limit))
            {
                rtn = MODBUS_EXCEPTION_ILLEGAL_DATA_ADDRESS;
                break;
            }
            
        }
        break;
    case MODBUS_FC_WRITE_SINGLE_REGISTER:   //0x06
        {
            //get the value of register 
            //uint16_t value = ((m_reqbuff[4] << 8) | m_reqbuff[5]);
            //check the value 0x0000 <= value <= 0xFFFF

            //get the start address of operation
            uint16_t address = ((m_reqbuff[2] << 8) | m_reqbuff[3]);
            if(address < m_slave->reg_start \
                || address > (m_slave->reg_start + m_slave->reg_limit))
            {
                rtn = MODBUS_EXCEPTION_ILLEGAL_DATA_ADDRESS;
                break;
            }            
        }
        break;
    case MODBUS_FC_WRITE_MULTIPLE_REGISTERS:    //0x10
        {
            //get the quantity of register and bytes
            uint16_t count = ((m_reqbuff[4] << 8) | m_reqbuff[5]);
            uint8_t byte   =   m_reqbuff[6];
                
            if((count < 0x01) || (count > MODBUS_MAX_WRITE_REGISTERS) || \
                (byte != (count << 1)))
            {
                rtn = MODBUS_EXCEPTION_ILLEGAL_DATA_VALUE;
                break;
            }

            //get the start address of operation
            uint16_t address = ((m_reqbuff[2] << 8) | m_reqbuff[3]);
            if(address < m_slave->reg_start \
                || ((address + count) > (m_slave->reg_start + m_slave->reg_limit)))
            {
                rtn = MODBUS_EXCEPTION_ILLEGAL_DATA_ADDRESS;
                break;
            }   

        }
        break;
    
    default:
        rtn = MODBUS_EXCEPTION_ILLEGAL_FUNCTION;
        break;
    }

    return rtn;
}


/**
 * @brief parse the host request frame

 @endverbatim
 * @param   m_slave      modbus slave pointer
 * @return  the exception code
 */
modbus_expcode_t modbus_slave_parse_frame(modbus_slave_t *m_slave)
{
    modbus_expcode_t rtn = MODBUS_OK;
    uint8_t *m_preqbuffer = m_slave->req_buffer;

    //check the buffer length
    if(m_slave->req_len < 4)
    {
        return MODBUS_EXCEPTION_UNKNOW; 
    }

    //slave address check
    if(m_preqbuffer[0] != m_slave->address && m_preqbuffer[0] != MODBUS_BROADCAST_ADDRESS)
    {
        return MODBUS_EXCEPTION_UNKNOW;
    }

    //salve frame crc16 check
    if(!modbus_rtu_check_frame_integrality(m_slave->req_buffer,m_slave->req_len))
    {
        return MODBUS_EXCEPTION_UNKNOW;
    }

    //check the frame validity
    rtn = modbus_slave_validity_check(m_slave);

    return rtn;

}

/**
 * @brief request processing for the frame

 @endverbatim
 * @param   m_slave      modbus slave pointer
 * @return  the length of respond
 */
uint16_t modbus_slave_request_process(modbus_slave_t *m_slave)
{
    uint16_t len = 0;
    //get the modbus function code
    modbus_fc_t func = m_slave->req_buffer[1];

    switch (func)
    {
    case MODBUS_FC_READ_HOLDING_REGISTERS:
    {
        //assert
        MISC_ASSERT(m_slave->ops->fp_read_holding_reg != NULL);

        uint16_t reg_list[MODBUS_MAX_READ_REGISTERS];

        //operation code
        m_slave->ops->fp_read_holding_reg(m_slave,reg_list);

        //generate the rspond frame
        len = modbus_rtu_generate_rsp_frame(m_slave->req_buffer,\
                                                NULL,reg_list,\
                                                m_slave->rsp_buffer);
    }
        break;
    case MODBUS_FC_WRITE_SINGLE_REGISTER:
    {
        //assert
         MISC_ASSERT(m_slave->ops->fp_write_single_reg != NULL);

        uint16_t reg_list;

        //operation code
        m_slave->ops->fp_write_single_reg(m_slave,&reg_list);

        //generate the rspond frame
        len = modbus_rtu_generate_rsp_frame(m_slave->req_buffer,\
                                                NULL,&reg_list,\
                                                m_slave->rsp_buffer);   
    }
        break;
    case MODBUS_FC_WRITE_MULTIPLE_REGISTERS:
    {
        //assert
        MISC_ASSERT(m_slave->ops->fp_write_multi_reg != NULL);

        uint16_t reg_list[MODBUS_MAX_WR_WRITE_REGISTERS];

        //operation code
        m_slave->ops->fp_write_multi_reg(m_slave,reg_list);

        //generate the rspond frame
        len = modbus_rtu_generate_rsp_frame(m_slave->req_buffer,\
                                                NULL,reg_list,\
                                                m_slave->rsp_buffer);
    }
        break;
    default:
        break;
    }

    return len;
}