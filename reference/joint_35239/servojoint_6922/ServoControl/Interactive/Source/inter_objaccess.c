#include "inter_objaccess.h"
#include "misc_assert.h"
#include "misc_log.h"
#include "app_servo_driver.h"
#include "hal_fram.h"

MISC_DEFINE_THIS_MODULE("INTER_OBJACCESS")


/* Fetch value from object dictionary */
#define BITS2BYTES(b) ((b + 7U) >> 3)

#define OBJ_VALUE_FETCH(v, o) \
   ((o).attr.ram_addr ? *(__typeof__ (v) *)(o).attr.ram_addr: (__typeof__ (v))(o).value)


#define READ_ACCESS(access,state) \
       (((access  ==  ATYPE_RO)  || (access  ==  ATYPE_RW))              || \
	    ((access & ATYPE_Ridle)  && (state == SERVO_STATUS_SERVO_IDLE))  || \
		((access & ATYPE_Rready) && (state == SERVO_STATUS_SERVO_READY)) || \
		((access & ATYPE_Ron)    && (state == SERVO_STATUS_SERVO_ON))    || \
		((access & ATYPE_Rop)    && (state == SERVO_STATUS_SERVO_OP)))

#define WRITE_ACCESS(access,state) \
       (((access  ==  ATYPE_WO)  || (access  ==  ATYPE_RW))              || \
	    ((access & ATYPE_Widle)  && (state == SERVO_STATUS_SERVO_IDLE))  || \
		((access & ATYPE_Wready) && (state == SERVO_STATUS_SERVO_READY)) || \
		((access & ATYPE_Won)    && (state == SERVO_STATUS_SERVO_ON))    || \
		((access & ATYPE_Wop)    && (state == SERVO_STATUS_SERVO_OP)))



/** Search for an object index matching the wanted value in the Object List.
 *
 * @param[in] index   = value on index of object we want to locate
 * @return local array index if we succeed, -1 if we didn't find the index.
 */
static int32_t _find_object(uint16_t index)
{
    int32_t n = 0;
    inter_object_list_t *list = gobject_table.list;

    while ( (n < gobject_table.maxnode) )
    {
        if(list[n].index == index)
        {
            return n;
        }
        n++;
    }
    MISC_LOG_DEBUG("donot find the object = %d\r\n",n);

    return SERVO_NG;

}

/** Search for an object sub-index.
 *
 * @param[in] index   = local array index of object we want to find sub-index to
 * @param[in] subindex   = value on sub-index of object we want to locate
 * @return local array index if we succeed, -1 if we didn't find the index.
 */
static int16_t _find_subindex(int32_t index , uint8_t subindex)
{
    const inter_object_desc_t *m_pdesc;
    int16_t n = 0;
    uint8_t maxsub;


    inter_object_list_t *list = gobject_table.list;

    m_pdesc = list[index].objdesc;      //get sub-object list pointer
    maxsub  = list[index].maxsub;       //get max sub-index value

    //check the most likely scenario first
    if((subindex <= maxsub) && ((m_pdesc + subindex)->subindex == subindex) )
    {
        return subindex;
    }

    while (((m_pdesc + n)->subindex < subindex) && (n < maxsub))
    {
        n++;
    }

    if((m_pdesc + n)->subindex != subindex)
    {
        return SERVO_NG;
    }

    return n;

}


/** Copy to usb.
 *
 * @param[in] source = pointer to source
 * @param[in] dest   = pointer to destination
 * @param[in] size   = Size to copy
 */
static void _copy2usb (void *source, void *dest, size_t size)
{
	memcpy (dest, source, size);
}


/**
 * Get value from bitmap
 *
 * This function gets a value from a bitmap.
 *
 * @param[in] bitmap = bitmap containing value
 * @param[in] offset = start offset
 * @param[in] length = number of bits to get
 * @return bitslice value
 */
static uint64_t _bitslice_get(uint64_t * bitmap, uint32_t offset, uint16_t length)
{
   const unsigned int word_offset = offset / 64;
   const unsigned int bit_offset = offset % 64;
   const uint64_t mask = (length == 64) ? UINT64_MAX : ((1ULL << length) - 1);
   uint64_t w0;
   uint64_t w1 = 0;

   /* Get the least significant word */
   w0 = bitmap[word_offset];
   w0 = w0 >> bit_offset;

   /* Get the most significant word, if required */
   if (length + bit_offset > 64)
   {
      w1 = bitmap[word_offset + 1];
      w1 = w1 << (64 - bit_offset);
   }

   w0 = (w1 | w0);
   return (w0 & mask);
}

/**
 * Set value in bitmap
 *
 * This function sets a value in a bitmap.
 *
 * @param[in] bitmap = bitmap to contain value
 * @param[in] offset = start offset
 * @param[in] length = number of bits to set
 * @param[in] value  = value to set
 */
static void _bitslice_set(uint64_t * bitmap, uint32_t offset, uint16_t length,
                             uint64_t value)
{
   const unsigned int word_offset = offset / 64;
   const unsigned int bit_offset = offset % 64;
   const uint64_t mask = (length == 64) ? UINT64_MAX : ((1ULL << length) - 1);
   const uint64_t mask0 = mask << bit_offset;
   uint64_t v0 = value << bit_offset;
   uint64_t w0 = bitmap[word_offset];

   /* Set the least significant word */
   w0 = (w0 & ~mask0) | (v0 & mask0);
   bitmap[word_offset] = w0;

   /* Set the most significant word, if required */
   if (length + bit_offset > 64)
   {
      const uint64_t mask1 = mask >> (64 - bit_offset);
      uint64_t v1 = value >> (64 - bit_offset);
      uint64_t w1 = bitmap[word_offset + 1];

      w1 = (w1 & ~mask1) | (v1 & mask1);
      bitmap[word_offset + 1] = w1;
   }
}

/**
 * Get object value
 *
 * This function atomically gets an object value.
 *
 * @param[in] m_obj   = object description
 * @return object value
 */

static uint64_t _get_objvalue_ram(const inter_object_desc_t *m_obj)
{
	uint64_t value = 0;

	switch (m_obj->datatype) 
	{
	   case DTYPE_BIT1:
	   case DTYPE_BIT2:
	   case DTYPE_BIT3:
	   case DTYPE_BIT4:
	   case DTYPE_BIT5:
	   case DTYPE_BIT6:
	   case DTYPE_BIT7:
	   case DTYPE_BIT8:
	   case DTYPE_BOOLEAN:
	   case DTYPE_UNSIGNED8:
	   case DTYPE_INTEGER8:
	   case DTYPE_BITARR8:
	      value = *(uint8_t *)m_obj->attr.ram_addr;
	      break;

	   case DTYPE_UNSIGNED16:
	   case DTYPE_INTEGER16:
	   case DTYPE_BITARR16:
	      value = *(uint16_t *)m_obj->attr.ram_addr;
	      break;

	   case DTYPE_REAL32:
	   case DTYPE_UNSIGNED32:
	   case DTYPE_INTEGER32:
	   case DTYPE_BITARR32:
	      value = *(uint32_t *)m_obj->attr.ram_addr;
	      break;

	   case DTYPE_REAL64:
	   case DTYPE_UNSIGNED64:
	   case DTYPE_INTEGER64:
	      /* FIXME: must be atomic */
	      value = *(uint64_t *)m_obj->attr.ram_addr;
	      break;

	   default:
	      MISC_ERROR();
   }

   return value;
	
}

/**
 * Set object value
 *
 * This function atomically sets an object value.
 *
 * @param[in] obj   = object description
 * @param[in] value = new value
 */
static void _set_objvalue_ram (const inter_object_desc_t * obj, uint64_t value)
{
   switch(obj->datatype)
   {
	   case DTYPE_BIT1:
	   case DTYPE_BIT2:
	   case DTYPE_BIT3:
	   case DTYPE_BIT4:
	   case DTYPE_BIT5:
	   case DTYPE_BIT6:
	   case DTYPE_BIT7:
	   case DTYPE_BIT8:
	   case DTYPE_BOOLEAN:
	   case DTYPE_UNSIGNED8:
	   case DTYPE_INTEGER8:
	   case DTYPE_BITARR8:
	      *(uint8_t *)obj->attr.ram_addr = value & 0xFF;
	      break;

	   case DTYPE_UNSIGNED16:
	   case DTYPE_INTEGER16:
	   case DTYPE_BITARR16:
	      *(uint16_t *)obj->attr.ram_addr = value & 0xFFFF;
	      break;

	   case DTYPE_REAL32:
	   case DTYPE_UNSIGNED32:
	   case DTYPE_INTEGER32:
	   case DTYPE_BITARR32:
	      *(uint32_t *)obj->attr.ram_addr = value & 0xFFFFFFFF;
	      break;

	   case DTYPE_REAL64:
	   case DTYPE_UNSIGNED64:
	   case DTYPE_INTEGER64:
	      /* FIXME: must be atomic */
	      *(uint64_t *)obj->attr.ram_addr = value;
	      break;

	   default:
	      break;
   }
}

/**
 * Calculate the size in Bytes of RxPDO or TxPDOs by adding the
 * objects in SyncManager SDO 1C1x.
 *
 * A list of mapped objects is created for fast lookup of
 * dynamically mapped process data. The max size of the list (@a
 * max_mappings) can be set to 0 if dynamic processdata is not
 * supported.
 *
 * The output variable @a nmappings is set to 0 if dynamic processdata
 * is not supported. It is set to the number of mapped objects if
 * dynamic processdata is supported, or -1 if the mapping was
 * incorrect.

 * @param[in]	index = SM index
 * @param[out]	nmappings = number of mapped objects in SM, or -1 if
 *   mapping is invalid
 * @param[out] mappings = list of mapped objects in SM
 * @param[out] max_mappings = max number of mapped objects in SM
 * @return size of RxPDO or TxPDOs in Bytes.
 */
 uint16_t inter_sizeof_pdo(uint16_t index, int16_t * nmappings, \
							inter_pdo_mapping_t * mappings,int16_t max_mappings)
{
	uint32_t offset = 0;
	int32_t nidx;
	uint16_t hobj;
	uint8_t si,sic,c;
	int16_t maxIx = 0;
	const inter_object_desc_t * obj_1c1x;
	const inter_object_desc_t * objd;
	
	if((index != C_TX_PDO_OBJIDX) && (index != C_RX_PDO_OBJIDX) &&\
	   (index != D_TX_PDO_OBJIDX) && (index != D_RX_PDO_OBJIDX))
	{	
		return 0;
	}

	nidx = _find_object(index);

	if(nidx < 0)
	{
		return 0;
	}
	//get describe of 0x1c13
	obj_1c1x = gobject_table.list[nidx].objdesc;

	//get 0x1c13 0x00 value
	si = OBJ_VALUE_FETCH(si, obj_1c1x[0]);
	
	//si != 0
	if(si)
	{
		for (sic = 1; sic <= si; sic++) 
		{
			//get pdo mapping index->0X1A00
			hobj = OBJ_VALUE_FETCH(hobj, obj_1c1x[sic]);
			//find index in the list
			nidx = _find_object(hobj);
			if(nidx >= 0)
			{
				uint8_t maxsub;
				
				//get describe pointer
				objd = gobject_table.list[nidx].objdesc;
				
				//get the num of subindex 
				maxsub = OBJ_VALUE_FETCH(maxsub, objd[0]);
				
				//get all pdo mapping
				for(c = 1; c <= maxsub;c++)
				{	
					uint32_t value = OBJ_VALUE_FETCH(value, objd[c]);
					uint8_t bitlen = value & 0xFF;

					if(max_mappings > 0)
					{
						uint16_t index    = (uint16_t)((value >> 16) & 0xFFFF);
						uint8_t  subindex = (uint8_t)((value >> 8)   & 0xFF);

						const inter_object_desc_t *mapping;
						if(maxIx == max_mappings)
						{
							/* Too many mapped objects */
							*nmappings = -1;
							return 0;
						}

						if(index == 0 && subindex == 0)
						{
							mapping = NULL;
							//There is no jump because byte completion may be required
						}
						else 
						{
							//find the index of the mapping pdo
							nidx = _find_object(index);
							if(nidx >= 0)
							{

								int16_t nsub = _find_subindex(nidx, subindex);
								if(nsub < 0)
								{
									*nmappings = -1;
									return 0;
								}
								
								//get desc
								mapping = &gobject_table.list[nidx].objdesc[nsub];
							}
							else 
							{
								*nmappings = -1;
								return 0;
							}
						
						}
						
						//set the pdo describe pointer
						mappings[maxIx].obj = mapping;

						if(mapping != NULL)
						{
							//set the list item pointer
							mappings[maxIx].objectlistitem = &gobject_table.list[nidx];
						}
						else 
						{
							mappings[maxIx].objectlistitem = NULL;
						}
						
						//set the offset of bit
						mappings[maxIx++].offset = offset;

					}

					offset += bitlen;
				}
			}
		}
	}
	
	//set num of mapping
	if(max_mappings > 0)
	{
		*nmappings = maxIx;
	}
	else 
	{
		*nmappings = 0;
	}

	return BITS2BYTES(offset) & 0xFFFF;

}

/** Function for sending an SDO Abort reply.
 *
 * @param[in] m_reply    = sdo frame buffer pointer to use
 * @param[in] index      = index of object causing abort reply
 * @param[in] sub-index  = sub-index of object causing abort reply
 * @param[in] abortcode  = abort code to send in reply
 */
static void _sdo_abort(inter_sdo_structure_t *m_reply, uint16_t index, uint8_t subindex, uint32_t abortcode)
{
    m_reply->command.all = SDO_COMMAND_ABORT;
    m_reply->index.all   = index;
    m_reply->subindex    = subindex;
    m_reply->data.all    = abortcode;
}

/** Function for handle reading sdo request.
 * @param[in] opcode		= operation code
 * @param[in] m_frame_in    = sdo request
 * @param[in] m_frame_out   = sdo reply
 */
static void _sdo_upload(uint8_t opcode,inter_sdo_structure_t *m_frame_in , inter_sdo_structure_t *m_frame_out,uint16_t status)
{
    uint32_t size;
    uint16_t index;
    uint8_t subindex;
    uint8_t access;
	//uint8_t state;
    uint8_t dss;

    int32_t nidx;
    int16_t nsub;

    inter_object_list_t *list = gobject_table.list;
    const inter_object_desc_t *m_desc;

    index = m_frame_in->index.all;       //get the index of object
    subindex = m_frame_in->subindex;     //get the sub index of the object

    nidx = _find_object(index);
    if(nidx >= 0)
    {
        MISC_LOG_DEBUG("find the object in object list\r\n");
        nsub = _find_subindex(nidx , subindex);
        if(nsub >= 0)
        {
            MISC_LOG_DEBUG("find the sub object in object list\r\n");

            m_desc = list[nidx].objdesc;    //get the sub object list head pointer
            access = m_desc[nsub].flag & ATYPE_RW_MASK; //get the access flag

			//FIXME:if no use delte
			//state  = gservo_driver.servo_state[axis_id].status_word.all & SERVO_STATUS_SERVO_MASK;
			
            if(!READ_ACCESS(access,status))
            {
                MISC_LOG_DEBUG("the sdo can not be read.\r\n");
                _sdo_abort(m_frame_out,index,subindex,PARAM_PARV_WRITE_ONLY);

                return;
            }
            //read process
            if(m_desc[nsub].callback == NULL)
            {
                MISC_LOG_DEBUG("the sdo callback is NULL.\r\n");
                _sdo_abort(m_frame_out,index,subindex,PARAM_PARV_GENERAL_ERROR);

                return; 
            }
			
			//FIXME:the operation code
            uint16_t command = (m_frame_in->command.all) & SDO_COMMAND_MASK;
			command |= (opcode << 8);
            uint32_t output = 0;
			
			//FIXME: callback  
            uint32_t rtn = m_desc[nsub].callback(command,(inter_object_desc_t *)&m_desc[nsub],\
													&gservo_driver,NULL,(uint32_t*)&output);
            
            if((rtn & PARAM_PARV_MASK)) //if upload success just return 0x00 else failure
            {
                MISC_LOG_DEBUG("the sdo callback upload failure.\r\n");
                _sdo_abort(m_frame_out,index,subindex,rtn);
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

            m_frame_out->index.all     = index;
            m_frame_out->subindex      = subindex;
            m_frame_out->command.all   = (command | SDO_SIZE_INDICATOR);
            m_frame_out->command.all  |= ((dss)   | SDO_EXPEDITED_INDICATOR);
            m_frame_out->data.all      = output;
            //size = BITS2BYTES(size);
            
        }
        else
        {
            MISC_LOG_DEBUG("do not find the subobject in the object dec list\r\n");
            _sdo_abort(m_frame_out,index,subindex,PARAM_PARV_SUB_NOT_EXIST);
            
        }
        
    }
    else
    {
        MISC_LOG_DEBUG("do not find the object in object list\r\n");
        _sdo_abort(m_frame_out,index,subindex,PARAM_PARV_NOT_EXIST);
        
    }
    

}

/** Function for handle reading sdo request.
 * @param[in] opcode		= operation code
 * @param[in] m_frame_in    = sdo request
 * @param[in] m_frame_out   = sdo reply
 */
static void _sdo_download(uint8_t opcode,inter_sdo_structure_t *m_frame_in , inter_sdo_structure_t *m_frame_out,uint16_t status)
{

    uint32_t size = 0;
    uint32_t actsize;
    uint16_t index;
    uint8_t subindex;
    uint8_t access;
    //uint8_t state = 0;

    int32_t nidx;
    int16_t nsub;

    const inter_object_list_t *list = gobject_table.list;
    inter_object_desc_t *m_desc;

    index = m_frame_in->index.all;       //get the index of object
    subindex = m_frame_in->subindex;     //get the sub index of the object

    nidx = _find_object(index);
    if(nidx >= 0)
    {
        MISC_LOG_DEBUG("find the object in object list\r\n");
        nsub = _find_subindex(nidx , subindex);
        if(nsub >= 0)
        {

            MISC_LOG_DEBUG("find the sub object in object list\r\n");

            m_desc = (inter_object_desc_t *)list[nidx].objdesc;    //get the sub object list head pointer
            access = m_desc[nsub].flag & ATYPE_RW_MASK; //get the access flag

			//FIXME:if no use delte
			//state  = gservo_driver.servo_state[axis_id].status_word.all & SERVO_STATUS_SERVO_MASK;
			
            if(!WRITE_ACCESS(access,status))
            {
                MISC_LOG_DEBUG("the sdo can not be write.\r\n");

				if(access == ATYPE_RO)
				{
					_sdo_abort(m_frame_out,index,subindex,PARAM_PARV_READ_ONLY);
				}
				else
				{
					_sdo_abort(m_frame_out,index,subindex,PARAM_PARV_NOT_IN_THIS_STATE);
				}

                return;
            }

            //write process
            if(m_frame_in->command.all & SDO_EXPEDITED_INDICATOR)
            {
                size = 4U - m_frame_in->command.bits.LENGTH;
            }

            actsize = BITS2BYTES(m_desc[nsub].bitlength);
            
            //verfiy the data size
            if(actsize != size)
            {
                MISC_LOG_DEBUG("command size is not equal to actually size\r\n");
                _sdo_abort(m_frame_out,index,subindex,PARAM_PARV_TYPE_MISMATCH);

                return;
            }

            if(m_desc[nsub].callback == NULL)
            {
                MISC_LOG_DEBUG("the sdo callback is NULL.\r\n");
                _sdo_abort(m_frame_out,index,subindex,PARAM_PARV_GENERAL_ERROR);

                return; 
            }
			
            uint16_t command = (m_frame_in->command.all ) & SDO_COMMAND_MASK;
			command |= (opcode << 8);
            uint32_t input = m_frame_in->data.all;  
			 
			//FIXME:callback
            uint32_t rtn = m_desc[nsub].callback(command,(inter_object_desc_t *)&m_desc[nsub],\
													&gservo_driver,(uint32_t*)&input,NULL);
            
            if((rtn & PARAM_PARV_MASK)) //if upload success just return 0x00 else failure
            {
                MISC_LOG_DEBUG("the sdo callback download failure.\r\n");
                _sdo_abort(m_frame_out,index,subindex,rtn);
                return;
            }   

            MISC_LOG_DEBUG("the sdo callback download success.\r\n");

            m_frame_out->index.all     = index;
            m_frame_out->subindex      = subindex;
            m_frame_out->command.all   = (SDO_COMMAND_DOWNLOAD_RESPONSE);
            m_frame_out->data.all      = rtn;

        }
        else
        {
            MISC_LOG_DEBUG("do not find the subobject in the object dec list\r\n");
            _sdo_abort(m_frame_out,index,subindex,PARAM_PARV_SUB_NOT_EXIST);
            
            return;
        }
        
    }
    else
    {
        MISC_LOG_DEBUG("do not find the object in object list\r\n");
        _sdo_abort(m_frame_out,index,subindex,PARAM_PARV_NOT_EXIST);
        
        return;
    }
    
}

/** Function for handle reading sdo read object.
 * @param[in] opcode		= operation code
 * @param[in] m_frame_in    = sdo request
 * @param[in] m_frame_out   = sdo reply
 */
static void _sdo_read_object(uint8_t opcode,inter_sdo_structure_t *m_frame_in , inter_sdo_structure_t *m_frame_out,uint16_t status)
{
    //TODO:coding



}



/**
 * Pack process data
 *
 * This function reads mapped objects and constructs the process data
 * inputs (TXPDO).
 *
 * @param[in] buffer     = input process data
 * @param[in] nmappings  = number of mappings in sync manager
 * @param[in] mappings   = list of mapped objects in sync manager
 */
void inter_tpdo_pack (uint8_t * buffer, int16_t nmappings, inter_pdo_mapping_t * mappings)
{
	int16_t ix = 0;
	//FIXME:If we need to support other data types not divisible by 8
	/* Check that buffer is aligned on 64-bit boundary */
	//MISC_ASSERT(((uint32_t)buffer & 0x07) == 0);

	for (ix = 0; ix < nmappings; ix++) 
	{
		const inter_object_desc_t *obj = mappings[ix].obj;
		uint32_t offset = mappings[ix].offset;

		if (obj != NULL) 
		{
			if(obj->bitlength > 64)
			{
				//FIXME:set value
			}
			else 
			{
				//get value and copy to bufferW
				uint64_t value = _get_objvalue_ram(obj);
				//memcpy(&buffer[BITS2BYTES(offset)], &value,BITS2BYTES(obj->bitlength));
				//DONE:use bit map
				_bitslice_set((uint64_t *)buffer, offset,obj->bitlength,value);
			}
		}
	}
}


/**
 * Unpack process data
 *
 * This function unpacks process data output (RXPDO) and writes to the
 * mapped objects.
 *
 * @param[in] buffer    = output process data
 * @param[in] nmappings = number of mappings in sync manager
 * @param[in] mappings  = list of mapped objects in sync manager
 */
void inter_rpdo_unpack (uint8_t * buffer, int16_t nmappings,\
						inter_pdo_mapping_t * mappings)
{
	int16_t ix = 0;
	//FIXME:If we need to support other data types not divisible by 8
	/* Check that buffer is aligned on 64-bit boundary */
	//MISC_ASSERT(((uint32_t)buffer & 0x07) == 0);

	for (ix = 0; ix < nmappings; ix++) 
	{
		const inter_object_desc_t *obj = mappings[ix].obj;
		uint32_t offset = mappings[ix].offset;

		if (obj != NULL) 
		{
			if(obj->bitlength > 64)
			{
				//FIXME:set value
			}
			else 
			{
				//get value and copy to bufferW
				uint64_t value = 0;
				//memcpy(&value,&buffer[BITS2BYTES(offset)],BITS2BYTES(obj->bitlength));
				//DONE:use bit map
				value = _bitslice_get ((uint64_t *)buffer, offset,obj->bitlength);
				_set_objvalue_ram(obj,value);
			}
		}
	}

}

/** Function for sdo process
 * @param[in] opcode		= operation code
 * @param[in] m_frame_in    = sdo request
 * @param[in] m_frame_out   = sdo reply
 */
int16_t inter_sdo_process(uint8_t opcode,inter_sdo_structure_t *m_frame_in,inter_sdo_structure_t *m_frame_out,uint16_t status)
{

    const inter_sdo_structure_t *p_frame;

    p_frame = m_frame_in;

	MISC_LOG_DEBUG("entry sdo process !\r\n");
	//if the service is sdo request
    if(SDO_COMMAND(p_frame->command.all) == SDO_COMMAND_UPLOAD_REQUST)
	{

		MISC_LOG_DEBUG("entry sdo upload request!\r\n");
		//SDO upload branch
		_sdo_upload(opcode,m_frame_in , m_frame_out,status);

	}
    else if(SDO_COMMAND(p_frame->command.all) == SDO_COMMAND_DOWNLOAD_REQUST)
	{
		MISC_LOG_DEBUG("entry sdo download request!\r\n");
		//SDO download branch
		_sdo_download(opcode,m_frame_in , m_frame_out,status);
	}
    else if (SDO_COMMAND(p_frame->command.all) == SDO_COMMAND_READ_OBJECT) 
    {
        MISC_LOG_DEBUG("entry sdo read object request!\r\n");

		//SDO read object branch
        _sdo_read_object(opcode,m_frame_in , m_frame_out,status);

        //FIXME:Reuse this field
        return (int16_t)m_frame_in->data.all;
    }
    else
	{
		MISC_LOG_DEBUG("entry sdo extend request!\r\n");
		_sdo_abort(m_frame_out,p_frame->index.all,m_frame_in->subindex,PARAM_PARV_CMD_UNKNOWN);
	}
	
    return SERVO_OK;
}



#define UPLOAD_STATE_IDLE  0  
#define UPLOAD_STATE_BUSY  1  
#define UPLOAD_STATE_EOF   2  

static int16_t s_node_idx = 0;
static uint8_t s_sub_idx = 0;
static uint8_t s_upload_state = UPLOAD_STATE_IDLE;

int16_t inter_read_attr(uint8_t *buffer,int16_t max_len)
{

    if (s_upload_state == UPLOAD_STATE_EOF) 
    {
        s_upload_state = UPLOAD_STATE_IDLE; 
        buffer[0] = '\0';            
        return 1;                           
    }

    if (s_upload_state == UPLOAD_STATE_IDLE) 
    {
        s_node_idx = 0;
        s_sub_idx = 0;
        s_upload_state = UPLOAD_STATE_BUSY;
    }

    int offset = 0;
    const inter_object_list_t *list = gobject_table.list;

    while (s_node_idx < gobject_table.maxnode) 
    {
        uint16_t main_idx = list[s_node_idx].index;
        uint8_t max_sub = list[s_node_idx].maxsub;
        const inter_object_desc_t *m_desc = list[s_node_idx].objdesc;

        while (s_sub_idx <= max_sub) 
        {
            if ((m_desc + s_sub_idx)->subindex != s_sub_idx) 
            {
                s_sub_idx++;
                continue;
            }

            const inter_object_desc_t *curr_desc = m_desc + s_sub_idx;
            const char *obj_name = (curr_desc->name != NULL) ? curr_desc->name : "Resv";

            uint64_t current_ram_val = 0;
            uint64_t current_flash_val = 0;

            if (s_sub_idx == 0) 
            {
                current_ram_val = max_sub;
                current_flash_val = 0; 
            } 
            else 
            {
                if (curr_desc->callback != NULL) 
                {
                    curr_desc->callback(ACC_CMD_READ, (inter_object_desc_t *)curr_desc, 
                                        &gservo_driver, NULL, (uint32_t *)&current_ram_val);
                    curr_desc->callback(ACC_CMD_READ_FRAM, (inter_object_desc_t *)curr_desc, 
                                        &gservo_driver, NULL, (uint32_t *)&current_flash_val);
                } else 
                {
                    current_ram_val = curr_desc->value;
                    current_flash_val = curr_desc->value;
                }
            }

            if (max_len - offset < 150)
            {
                return offset; 
            }

            int len = snprintf((char*)(buffer + offset), max_len - offset,
                               "%04X|%02X|%s|%u|%u|%u|%d|%d|%lld|%u|%lld|%lld\n",
                               main_idx, s_sub_idx, obj_name,
                               curr_desc->datatype,
                               curr_desc->bitlength,
                               curr_desc->flag,
                               curr_desc->attr.ulim,
                               curr_desc->attr.llim,
                               curr_desc->attr.default_value,
                               curr_desc->attr.attr.bit.need_reboot,
                               current_ram_val,       
                               current_flash_val);    
            offset += len;
            s_sub_idx++;
        }
        s_node_idx++;
        s_sub_idx = 0;
    }

    if (max_len - offset >= 1) {
        buffer[offset] = '\0';   
        offset += 1;
        s_upload_state = UPLOAD_STATE_IDLE; 
    } else {
        s_upload_state = UPLOAD_STATE_EOF;  
    }

    return offset;
}


int16_t inter_param_get(uint16_t index ,uint32_t *fram_addr,uint8_t **ram_addr,uint32_t *len)
{
	int32_t m_index;
    const inter_object_desc_t *m_pdesc;
    inter_object_list_t *list = gobject_table.list;

	m_index = _find_object(index);
	
	//the index not exist
	if(m_index == SERVO_NG)
	{
		return SERVO_NG;
	}

	m_pdesc = list[m_index].objdesc;      //get sub-object list pointer
	
	//set value
	*fram_addr = m_pdesc->attr.fram_addr;
	*ram_addr  = (uint8_t *)m_pdesc->attr.ram_addr;
	*len       = m_pdesc->attr.default_value;

	return SERVO_OK;
}

int16_t inter_desc_get(uint16_t index,const inter_object_desc_t **m_desc)
{


	int32_t m_index;
    inter_object_list_t *list = gobject_table.list;

	m_index = _find_object(index);
	
	//the index not exist
	if(m_index == SERVO_NG)
	{
		return SERVO_NG;
	}

	*m_desc = list[m_index].objdesc;      //get sub-object list pointer

	return SERVO_OK;

}
