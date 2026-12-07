#include "aux_servo_param_access.h"
#include "misc_log.h"

/** Function for sending an SDO Abort reply.
 *
 * @param[in] m_reply    = sdo frame buffer pointer to use
 * @param[in] index      = index of object causing abort reply
 * @param[in] sub-index  = sub-index of object causing abort reply
 * @param[in] abortcode  = abort code to send in reply
 */
static void sdo_abort(aux_sdo_frame_t *m_reply, uint16_t index, uint8_t subindex, uint32_t abortcode)
{
    m_reply->standard.command.all = SDO_COMMAND_ABORT;
    m_reply->standard.index.all   = index;
    m_reply->standard.subindex    = subindex;
    m_reply->standard.data.all    = abortcode;
}


static void sdo_upload(aux_sdo_frame_t *m_in , aux_sdo_frame_t *m_out)
{
    uint32_t size;
    uint16_t index;
    uint8_t subindex;
    uint8_t access;
    uint8_t state = 0;
    uint8_t dss;

    int32_t nidx;
    int16_t nsub;

    aux_object_list_t *list = gobject_table.list;
    const aux_object_desc_t *m_desc;

    index = m_in->standard.index.all;       //get the index of object
    subindex = m_in->standard.subindex;     //get the sub index of the object

    nidx = aux_find_object(index);
    if(nidx >= 0)
    {
        MISC_LOG_DEBUG("find the object in object list\r\n");
        nsub = aux_find_subindex(nidx , subindex);
        if(nsub >= 0)
        {
            MISC_LOG_DEBUG("find the sub object in object list\r\n");

            m_desc = list[nidx].objdesc;    //get the sub object list head pointer
            access = m_desc[nsub].flag & ATYPE_RW_MASK; //get the access flag
            if(!READ_ACCESS(access,state))
            {
                MISC_LOG_DEBUG("the sdo can not be read.\r\n");
                sdo_abort(m_out,index,subindex,PARAM_PARV_WRITE_ONLY);

                return;
            }
            //read process
            if(m_desc[nsub].callback == NULL)
            {
                MISC_LOG_DEBUG("the sdo callback is NULL.\r\n");
                sdo_abort(m_out,index,subindex,PARAM_PARV_GENERAL_ERROR);

                return; 
            }

            uint16_t command = (m_in->standard.command.all) & SDO_COMMAND_MASK;
            uint32_t output;   
            uint32_t rtn = m_desc[nsub].callback(command,(aux_object_desc_t *)&m_desc[nsub],NULL,NULL,(uint32_t*)&output);
            
            if((rtn & PARAM_PARV_MASK)) //if upload success just return 0x00 else failure
            {
                MISC_LOG_DEBUG("the sdo callback upload failure.\r\n");
                sdo_abort(m_out,index,subindex,rtn);
                return;
            }

            MISC_LOG_DEBUG("the sdo callback upload success.\r\n");
            size = m_desc[nsub].bitlength;

            dss = 0x0c;
            if(size > 8)
            {
                dss = 0x08;
            }
            
            if(size > 16)
            {
                dss = 0x04;
            }

            if(size > 24)
            {
                dss = 0x00;
            }

            m_out->standard.index.all     = index;
            m_out->standard.subindex      = subindex;
            m_out->standard.command.all   = (command | SDO_SIZE_INDICATOR);
            m_out->standard.command.all  |= ((dss << 8) | SDO_EXPEDITED_INDICATOR);
            m_out->standard.data.all      = output;
            //size = BITS2BYTES(size);

        }
        else
        {
            MISC_LOG_DEBUG("do not find the subobject in the object dec list\r\n");
            sdo_abort(m_out,index,subindex,PARAM_PARV_SUB_NOT_EXIST);
        }
        
    }
    else
    {
        MISC_LOG_DEBUG("do not find the object in object list\r\n");
        sdo_abort(m_out,index,subindex,PARAM_PARV_NOT_EXIST);
    }
    

}

static void sdo_download(aux_sdo_frame_t *m_in , aux_sdo_frame_t *m_out)
{
    uint32_t size;
    uint32_t actsize;
    uint16_t index;
    uint8_t subindex;
    uint8_t access;
    uint8_t state = 0;

    int32_t nidx;
    int16_t nsub;

    const aux_object_list_t *list = gobject_table.list;
    aux_object_desc_t *m_desc;

    index = m_in->standard.index.all;       //get the index of object
    subindex = m_in->standard.subindex;     //get the sub index of the object

    nidx = aux_find_object(index);
    if(nidx >= 0)
    {
        MISC_LOG_DEBUG("find the object in object list\r\n");
        nsub = aux_find_subindex(nidx , subindex);
        if(nsub >= 0)
        {
            MISC_LOG_DEBUG("find the sub object in object list\r\n");

            m_desc = (aux_object_desc_t *)list[nidx].objdesc;    //get the sub object list head pointer
            access = m_desc[nsub].flag & ATYPE_RW_MASK; //get the access flag
            if(!WRITE_ACCESS(access,state))
            {
                MISC_LOG_DEBUG("the sdo can not be write.\r\n");
                sdo_abort(m_out,index,subindex,PARAM_PARV_READ_ONLY);

                return;
            }

            //write process
            if(m_in->standard.command.all & SDO_EXPEDITED_INDICATOR)
            {
                size = 4U - m_in->standard.command.bits.LENGTH;
            }

            actsize = BITS2BYTES(m_desc[nsub].bitlength);
            
            //verfiy the data size
            if(actsize != size)
            {
                MISC_LOG_DEBUG("command size is not equal to actually size\r\n");
                uint16_t type = m_desc[nsub].datatype;
                // if(type == DTYPE_VISIBLE_STRING)
                // {

                // }
                // else if ()
                // {
                    
                // }
                sdo_abort(m_out,index,subindex,PARAM_PARV_READ_ONLY);

                return;
            }

            if(m_desc[nsub].callback == NULL)
            {
                MISC_LOG_DEBUG("the sdo callback is NULL.\r\n");
                sdo_abort(m_out,index,subindex,PARAM_PARV_GENERAL_ERROR);

                return; 
            }

            uint16_t command = (m_in->standard.command.all ) & SDO_COMMAND_MASK;
            uint32_t input = m_in->standard.data.all;   
            uint32_t rtn = m_desc[nsub].callback(command,(aux_object_desc_t *)&m_desc[nsub],NULL,(uint32_t*)&input,NULL);
            
            if((rtn & PARAM_PARV_MASK)) //if upload success just return 0x00 else failure
            {
                MISC_LOG_DEBUG("the sdo callback download failure.\r\n");
                sdo_abort(m_out,index,subindex,rtn);
                return;
            }   

            MISC_LOG_DEBUG("the sdo callback download success.\r\n");

            m_out->standard.index.all     = index;
            m_out->standard.subindex      = subindex;
            m_out->standard.command.all   = (SDO_COMMAND_DOWNLOAD_RESPONSE | (m_in->standard.command.bits.FRAM << 12));
            m_out->standard.data.all      = rtn;

        }
        else
        {
            MISC_LOG_DEBUG("do not find the subobject in the object dec list\r\n");
            sdo_abort(m_out,index,subindex,PARAM_PARV_SUB_NOT_EXIST);
        }
        
    }
    else
    {
        MISC_LOG_DEBUG("do not find the object in object list\r\n");
        sdo_abort(m_out,index,subindex,PARAM_PARV_NOT_EXIST);
    }
    

}

static void sdo_restore_default(aux_sdo_frame_t *m_in , aux_sdo_frame_t *m_out)
{

    uint16_t index;
    uint8_t subindex;
    uint8_t access;
    uint8_t state = 0;

    int32_t nidx;
    int16_t nsub;

    aux_object_list_t *list = gobject_table.list;
    const aux_object_desc_t *m_desc;

    index = m_in->standard.index.all;       //get the index of object
    subindex = m_in->standard.subindex;     //get the sub index of the object

    nidx = aux_find_object(index);
    if(nidx >= 0)
    {
        MISC_LOG_DEBUG("find the object in object list\r\n");
        nsub = aux_find_subindex(nidx , subindex);
        if(nsub >= 0)
        {
            MISC_LOG_DEBUG("find the sub object in object list\r\n");

            m_desc = list[nidx].objdesc;    //get the sub object list head pointer
            access = m_desc[nsub].flag & ATYPE_RW_MASK; //get the access flag
            if(!READ_ACCESS(access,state))
            {
                MISC_LOG_DEBUG("the sdo can not be read.\r\n");
                sdo_abort(m_out,index,subindex,PARAM_PARV_WRITE_ONLY);

                return;
            }
            //read process
            if(m_desc[nsub].callback == NULL)
            {
                MISC_LOG_DEBUG("the sdo callback is NULL.\r\n");
                sdo_abort(m_out,index,subindex,PARAM_PARV_GENERAL_ERROR);

                return; 
            }

            uint16_t command = (m_in->standard.command.all) & SDO_COMMAND_MASK;
            uint32_t output;   
            uint32_t rtn = m_desc[nsub].callback(command,(aux_object_desc_t *)&m_desc[nsub],NULL,NULL,(uint32_t*)&output);
            
            if((rtn & PARAM_PARV_MASK)) //if upload success just return 0x00 else failure
            {
                MISC_LOG_DEBUG("the sdo callback upload failure.\r\n");
                sdo_abort(m_out,index,subindex,rtn);
                return;
            }

            MISC_LOG_DEBUG("the sdo callback restore success.\r\n");

            m_out->standard.index.all     = index;
            m_out->standard.subindex      = subindex;
            m_out->standard.command.all   = (command);
            m_out->standard.data.all      = rtn;
            //size = BITS2BYTES(size);

        }
        else
        {
            MISC_LOG_DEBUG("do not find the subobject in the object dec list\r\n");
            sdo_abort(m_out,index,subindex,PARAM_PARV_SUB_NOT_EXIST);
        }
        
    }
    else
    {
        MISC_LOG_DEBUG("do not find the object in object list\r\n");
        sdo_abort(m_out,index,subindex,PARAM_PARV_NOT_EXIST);
    }
  
}

static void sdo_read_object(aux_sdo_frame_t *m_in , aux_sdo_frame_t *m_out)
{
    uint32_t size;
    uint16_t index;
    uint8_t subindex;
    uint8_t access;
    uint8_t state = 0;
    uint8_t dss;

    int32_t nidx;
    int16_t nsub;

    aux_object_list_t *list = gobject_table.list;
    const aux_object_desc_t *m_desc;

    index = m_in->standard.index.all;       //get the index of object
    subindex = m_in->standard.subindex;     //get the sub index of the object

    nidx = aux_find_object(index);
    if(nidx >= 0)
    {
        MISC_LOG_DEBUG("find the object in object list\r\n");
        nsub = aux_find_subindex(nidx , subindex);
        if(nsub >= 0)
        {
            MISC_LOG_DEBUG("find the sub object in object list\r\n");

            m_desc = list[nidx].objdesc;    //get the sub object list head pointer

            uint16_t command = (m_in->standard.command.all) & 0xFFFF;

            m_out->standard.index.all     = index;
            m_out->standard.subindex      = subindex;
            m_out->standard.command.all   = (command);
            m_out->standard.data.all      = 0x00;

            //attribute
            //object name 
            memcpy(&m_out->extend[SDO_EXTEND_OBJECT_NAME_INDEX],list[nidx].name,strlen(list[nidx].name) + 1);
            
            //object type
            memcpy(&m_out->extend[SDO_EXTEND_OBJECT_TYPE_INDEX],&list[nidx].type,sizeof(list[nidx].type));
            //sub object name
            memcpy(&m_out->extend[SDO_EXTEND_SUBOBJECT_NAME_INDEX],m_desc[nsub].name,strlen(m_desc[nsub].name + 1));
            memcpy(&m_out->extend[SDO_EXTEND_SUBOBJECT_TYPE_INDEX],&m_desc[nsub].datatype,sizeof(m_desc[nsub].datatype));
            memcpy(&m_out->extend[SDO_EXTEND_SUBOBJECT_BITLENGTH_INDEX],&m_desc[nsub].bitlength,sizeof(m_desc[nsub].bitlength));
            memcpy(&m_out->extend[SDO_EXTEND_SUBOBJECT_RW_INDEX],&m_desc[nsub].flag,sizeof(m_desc[nsub].flag));
            memcpy(&m_out->extend[SDO_EXTEND_SUBOBJECT_ULIM_INDEX],&m_desc[nsub].ulim,sizeof(m_desc[nsub].ulim));
            memcpy(&m_out->extend[SDO_EXTEND_SUBOBJECT_LLIM_INDEX],&m_desc[nsub].llim,sizeof(m_desc[nsub].llim));
            memcpy(&m_out->extend[SDO_EXTEND_SUBOBJECT_DEFAULT_INDEX],&m_desc[nsub].default_value,sizeof(m_desc[nsub].default_value));
    
        }
        else
        {
            MISC_LOG_DEBUG("do not find the subobject in the object dec list\r\n");
            sdo_abort(m_out,index,subindex,PARAM_PARV_SUB_NOT_EXIST);
        }
        
    }
    else
    {
        MISC_LOG_DEBUG("do not find the object in object list\r\n");
        sdo_abort(m_out,index,subindex,PARAM_PARV_NOT_EXIST);
    }
    

}

void aux_sdo_process(aux_sdo_frame_t *m_in , aux_sdo_frame_t *m_out)
{
    const aux_sdo_frame_t *p_frame;

    p_frame = m_in;

    //get the information from input frame
    //memcpy(m_out , m_in , SDO_FRAME_LENGTH_BYTES);

    MISC_LOG_DEBUG("entry sdo process !\r\n");
    //if the service is sdo request
    if(SDO_COMMAND(p_frame->standard.command.all) == SDO_COMMAND_UPLOAD_REQUST)
    {

        MISC_LOG_DEBUG("entry sdo upload request!\r\n");
        //SDO upload branch
        sdo_upload(m_in , m_out);
        
    }
    else if(SDO_COMMAND(p_frame->standard.command.all) == SDO_COMMAND_DOWNLOAD_REQUST)
    {
        MISC_LOG_DEBUG("entry sdo download request!\r\n");
        //SDO download branch
        sdo_download(m_in , m_out);
    }
    else
    {
        MISC_LOG_DEBUG("entry sdo extend request!\r\n");

        if(SDO_COMMAND(p_frame->standard.command.all) == SDO_COMMAND_RESTORE_DEFAULT)
        {
            MISC_LOG_DEBUG("entry sdo restore default value!\r\n");
            sdo_restore_default(m_in , m_out);

        }
        else if (SDO_COMMAND(p_frame->standard.command.all) == SDO_COMMAND_READ_OBJECT)
        {
            MISC_LOG_DEBUG("entry sdo read object attributes!\r\n");
            sdo_read_object(m_in , m_out);
        }
        else
        {
            sdo_abort(m_out,p_frame->standard.index.all,m_in->standard.subindex,PARAM_PARV_CMD_UNKNOWN);
        }
        
    }
    
}