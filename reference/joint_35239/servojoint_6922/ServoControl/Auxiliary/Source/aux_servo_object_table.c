#include "aux_servo_object_table.h"
#include "misc_log.h"

//aux_object_list_t gobject_list[1];

/** Search for an object index matching the wanted value in the Object List.
 *
 * @param[in] index   = value on index of object we want to locate
 * @return local array index if we succeed, -1 if we didn't find the index.
 */
int32_t aux_find_object(uint16_t index)
{
    uint32_t n = 0;
    aux_object_list_t *list = gobject_table.list;

    while ( (n <= gobject_table.maxnode) )
    {
        if((list[n].index == index))
        {
            return n;
        }
        n++;
    }
    MISC_LOG_DEBUG("n = %d\r\n",n);

    return SERVO_NG;
    // if(list[n].index != index)
    // {
    //     return SERVO_NG;
    // }
    
    // return n;

}

/** Search for an object sub-index.
 *
 * @param[in] index   = local array index of object we want to find sub-index to
 * @param[in] subindex   = value on sub-index of object we want to locate
 * @return local array index if we succeed, -1 if we didn't find the index.
 */
int16_t aux_find_subindex(int32_t index , uint8_t subindex)
{
    const aux_object_desc_t *m_pdesc;
    int16_t n = 0;
    uint8_t maxsub;

    aux_object_list_t *list = gobject_table.list;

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


