#include "inter_access.h"
#include "misc_log.h"
#include "SevObjMang.h"
#include "SevTaskSched.h"

//MISC_DEFINE_THIS_MODULE("INTER_OBJACCESS")


/* Fetch value from object dictionary */
#define BITS2BYTES(b) ((b + 7U) >> 3)

#define OBJ_VALUE_FETCH(v, o) \
   ((o).attr.ram_addr ? *(__typeof__ (v) *)(o).attr.ram_addr: (__typeof__ (v))(o).value)


#define READ_ACCESS(access,state) \
       (((access  ==  ATYPE_RO)  || (access  ==  ATYPE_RW)))

#define WRITE_ACCESS(access,state) \
       (((access  ==  ATYPE_WO)  || (access  ==  ATYPE_RW)))


/**
 * @brief Get axis number based on EtherCAT Object Dictionary index.
 * @param index The Object Dictionary index (e.g., 0x6040, 0x2000).
 * @return Axis index (0-7), 0 for public/common area, or -1 if undefined.
 */
static int _get_axis_number(uint16_t index) 
{
    // 1. Generic Area: 0x6000 ~ 0x9FFF (Offset 0x800 per axis)
    // 0x800 = 2^11, so we can use a simple bitwise shift.
    if (index >= 0x6000 && index <= 0x9FFF) 
    {
        return (index - 0x6000) >> 11;
    }
    
    // 2. Custom Area: 0x2000 ~ 0x4FFF (Offset 0x600 per axis)
    if (index >= 0x2000 && index <= 0x4FFF) 
    {
        if(index>=0x3000&&index<=0x3103)
        {
          return 0;
        }
        else
        {
          //return (index - 0x2000) / 0x600;
			 //return (index - 0x2000) / 0x600;
        uint32_t x = (uint32_t)index - 0x2000u;

        // x / 0x600 = (x >> 9) / 3
        uint32_t y = x >> 9;

        // y / 3 = (y * 0xAAAB) >> 17
        return (int)((y * 0xAAABu) >> 17);
        }
    }
    
    // 3. Public Area & Others: 0x5000 ~ 0x5FFF
    // Returns 0 as defined for common configuration area.
    if (index >= 0x5000 && index <= 0x5FFF) 
    {
        return 0; // Axis 0
    }
    
    // 4. Undefined Area
    return -1; 
}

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

//tx 0x60FD,inputs
void _write_value_to_slot(inter_pdo_mapping_t *mapping, uint32_t val) 
{
    if(mapping->slot_addr == 0) return;
    
    switch(mapping->slot_size) {
        case 1://bytes
            *(uint8_t*)(mapping->slot_addr) = (uint8_t)(val & 0xFF);
            break;
            
        case 2:
            *(uint16_t*)(mapping->slot_addr) = (uint16_t)(val & 0xFFFF);
            break;
            
        case 4:
            *(uint32_t*)(mapping->slot_addr) = (uint32_t)(val & 0xFFFFFFFF);
            break;
            
//        case 8:
//
//            memcpy((void*)(m_desc->slot_addr), &val, 8);
//            break;
            
        default:

            break;
    }
}

//rx 0x60FE //output
uint32_t _read_value_form_slot(inter_pdo_mapping_t *mapping) 
{
    if(mapping->slot_addr == 0) 
    {
        return 0; // Or return a default/error value
    }
    
    uint32_t val = 0;
    
    switch(mapping->slot_size) 
    {
        case 1://bytes
            val = (uint32_t)(*(uint8_t*)(mapping->slot_addr));
            break;
            
        case 2:
            val = (uint32_t)(*(uint16_t*)(mapping->slot_addr));
            break;
            
        case 4:
            val = (uint32_t)(*(uint32_t*)(mapping->slot_addr));
            break;
            
        case 8:

            break;
            
        default:

            break;
    }
    
    return val;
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
	      break;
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
        //group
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
				objd = gobject_table.list[nidx].objdesc;//1a00 inter_object_desc_t
				
				//get the num of subindex 
				maxsub = OBJ_VALUE_FETCH(maxsub, objd[0]);
				
				//get all pdo mapping
				for(c = 1; c <= maxsub;c++)
				{	
					uint32_t value = OBJ_VALUE_FETCH(value, objd[c]);//1a00,子索引
					uint8_t bitlen = value & 0xFF;
                    
//                    
//                    objd[c].slot_size;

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
						mappings[maxIx].obj = mapping;//找到对应inter_object_desc_t

						if(mapping != NULL)
						{
							//real mapped object: copy slot info and list item
							mappings[maxIx].slot_addr = mapping->slot_addr;
							mappings[maxIx].slot_size = mapping->slot_size;
							mappings[maxIx].objectlistitem = &gobject_table.list[nidx];
						}
						else 
						{
							//padding / empty mapping (index==0 && subindex==0): no object.
							//slot_addr==0 is the sentinel used by the slot helpers to skip it.
							mappings[maxIx].slot_addr = 0;
							mappings[maxIx].slot_size = 0;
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
    
    int8_t m_axis = -1;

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
            
            //get axis 
            m_axis = _get_axis_number(index);
			
			//FIXME: callback  
            uint32_t rtn = m_desc[nsub].callback(command,(inter_object_desc_t *)&m_desc[nsub],\
													&gSevDrv,NULL,(uint32_t*)&output,m_axis);
            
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

    uint32_t size;
    uint32_t actsize;
    uint16_t index;
    uint8_t subindex;
    uint8_t access;
    //uint8_t state = 0;

    int32_t nidx;
    int16_t nsub;
    
    int8_t m_axis = -1;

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
            
            //get axis 
            m_axis = _get_axis_number(index);
			 
			//FIXME:callback
            uint32_t rtn = m_desc[nsub].callback(command,(inter_object_desc_t *)&m_desc[nsub],\
													&gSevDrv,(uint32_t*)&input,NULL,m_axis);
            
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
        const inter_object_list_t *list = mappings[ix].objectlistitem;//主索引{0x60FD,OTYPE_VAR,(sizeof(SDO_60FD) / sizeof(inter_object_desc_t) -1),&sdo_name_60FD_00[0],&SDO_60FD[0]},
		uint32_t offset = mappings[ix].offset;

		if ((obj != NULL) && (buffer != NULL)) 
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
        else if((obj != NULL)) 
        {
          
            uint32_t value = 0;
            int8_t   m_axis = _get_axis_number(list->index); 
         
            if(obj->callback != NULL)
            {
                //get value from callback
                obj->callback(ACC_CMD_READ,(inter_object_desc_t *)obj,&gSevDrv,NULL,&value,m_axis);
                _write_value_to_slot(&mappings[ix],value);

            } 
            
        }
        else
        {
            ;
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
        const inter_object_list_t *list = mappings[ix].objectlistitem;
        
		uint32_t offset = mappings[ix].offset;

		if((obj != NULL) && (buffer != NULL)) 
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
        else if (obj != NULL)
        {
          
            int8_t   m_axis = _get_axis_number(list->index); 
            uint32_t value  = _read_value_form_slot(&mappings[ix]);
            
            obj->callback(ACC_CMD_WRITE,(inter_object_desc_t *)obj,&gSevDrv,&value,NULL,m_axis);
        }
        else 
        {
            
        }
	}

}




/** Function for sdo process
 * @param[in] opcode		= operation code
 * @param[in] m_frame_in    = sdo request
 * @param[in] m_frame_out   = sdo reply
 */
void inter_sdo_process(uint8_t opcode,inter_sdo_structure_t *m_frame_in,inter_sdo_structure_t *m_frame_out,uint16_t status)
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
	else
	{
		MISC_LOG_DEBUG("entry sdo extend request!\r\n");
		_sdo_abort(m_frame_out,p_frame->index.all,m_frame_in->subindex,PARAM_PARV_CMD_UNKNOWN);
	}
	
    return;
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
