#include "cia402Interface.h"
#include "cia402appl.h"
//#include "d_var_def.h"
#include "d_shm_api.h"


st_ec_pro_sta_instance g_ec_pro_sta_instance;

/* 向上对齐，align 必须是 1/2/4/8 这类 2 的幂 */
static uint32_t align_up_u32(uint32_t value, uint32_t align)
{
    if ((align == 0U) || ((align & (align - 1U)) != 0U))
    {
        /* 非法对齐值，保底按 1 处理 */
        return value;
    }

    return (value + align - 1U) & ~(align - 1U);
}

/* 检查 base + offset 是否会溢出 */
static int add_u32_overflow(uint32_t base, uint32_t offset, uint32_t *result)
{
    if (result == 0)
    {
        return -1;
    }

    if (base > (uint32_t)(0xFFFFFFFFU - offset))
    {
        return -1;
    }

    *result = base + offset;
    return 0;
}

void pdo_shm_map(ST_PDO_FASTMAPPING *pPdoInfo, uint32_t base_adr)
{
    OBJCONST TOBJECT *pObjEntry;
    OBJCONST TSDOINFOENTRYDESC OBJMEM *pEntryDesc;
    ST_PDO_FASTMAPPING *pmapInfo;

    uint32_t offset_size = 0U;
    uint32_t pdo_adr = 0U;

    UINT8 Dyn_Num;
    int i,k=0;

    /* 如果 base_adr 本身都不满足最大对齐，先整体对齐一次
     * 这样后面 2/4/8 对齐更稳
     */
    base_adr = align_up_u32(base_adr, MAX_ALIGN_SIZE);

    for (Dyn_Num = 0U; Dyn_Num < MAX_DYN_PDOOBJ; Dyn_Num++)
    {
        pmapInfo = &pPdoInfo[Dyn_Num];
        pmapInfo->shm_obj_sum=0;

        /* 先把该映射项的地址表清零，避免残留旧值 */
        for (i = 0; i < DYNMAPPING_MAXSIZE; i++)
        {
            pmapInfo->map_shm_addr[i] = 0;
        }
        k=0;
        /* 再正式分配 */
        for (i = 0; i < pmapInfo->Obj_Sum; i++)
        {
            uint32_t obj_size;
            uint32_t obj_align;
            uint32_t aligned_offset;

            pObjEntry = OBJ_GetObjectHandle(pmapInfo->Obj_Index[i]);

            if (pObjEntry == NULL)
            {
                continue;
            }

            pEntryDesc = OBJ_GetEntryDesc(pObjEntry, pmapInfo->Obj_Subindex[i]);
            if (pEntryDesc == NULL)
            {
                continue;
            }

            /* 只给 local_pdo 对象分配共享内存地址 */
            if (pEntryDesc->local_pdo == 0U)
            {
                continue;
            }

            obj_size = pmapInfo->Obj_Size[i];

            /* 大小非法，直接跳过 */
            if (obj_size == 0U)
            {
                continue;
            }

            obj_align = obj_size;

            /* 双保险：不要超过系统允许的最大对齐 */
            if (obj_align > MAX_ALIGN_SIZE)
            {
                obj_align = MAX_ALIGN_SIZE;
            }

            aligned_offset = align_up_u32(offset_size, obj_align);

            /* 检查地址计算是否溢出 */
            if (add_u32_overflow(base_adr, aligned_offset, &pdo_adr) != 0)
            {
                pmapInfo->map_shm_addr[i] = 0;
                continue;
            }

            
            {
              pmapInfo->shm_obj_Index[i]=pmapInfo->Obj_Index[i];
              pmapInfo->shm_obj_Subindex[i]=pmapInfo->Obj_Subindex[i];
              pmapInfo->shm_obj_size[i]=pmapInfo->Obj_Size[i];
            }
            
            //这里有个比较严重问题，如果相同pdo重复了，通讯核没问题，但是伺服核不能重复，导致最新pdo给了伺服核最新pdo刷新，导致前面的60fd刷新地址不对了，控制器读不到了
            pmapInfo->shm_idx_map[k]=i;
            k++;
            pmapInfo->map_shm_addr[i] = pdo_adr;

            pmapInfo->shm_obj_sum++;
            
            /* 更新 offset，继续给下一个对象分配 */
            if (aligned_offset > (uint32_t)(0xFFFFFFFFU - obj_size))
            {
                /* 防止 offset_size 自己溢出 */
                pmapInfo->map_shm_addr[i] = 0;
                continue;
            }

            offset_size = aligned_offset + obj_size;
        }
    }
}


#ifdef _CIA402_GS_OBJXML_SLOTS_
void DynObj_Create(UINT16 index)
{
    if(index==0x6060)
    {
       ///  态PDO映  墓   
      UINT16 Pdo_MapObj;
      for(UINT8 Axis=0;Axis<MAX_AXES;Axis++)
      {
        Pdo_MapObj=sRxPDOassign.aEntries[Axis];
        DynObj_Mapping(Pdo_MapObj,Axis,0);
        
        Pdo_MapObj=sTxPDOassign.aEntries[Axis];
        DynObj_Mapping(Pdo_MapObj,Axis,0);
      }
      mData_Mge.Console.Ctl_Reg.BIT.DynPdo_Setup_Finish=1;
    }
}
#else
void DynObj_Create(UINT16 index)
{
    if(index==0x6060)
    {
       ///  态PDO映  墓   
      UINT16 Pdo_MapObj;
      
      for(UINT8 Axis=0;Axis<MAX_AXES;Axis++)
      {
        for(UINT8 Dyn_Num=0;Dyn_Num<sTxPDOassign.u16SubIndex0;Dyn_Num++)//这里sTxPDOassign.u16SubIndex0,原先是MAX_DYN_PDOOBJ有个比较严重问题，如果相同pdo重复了，通讯核没问题，但是伺服核不能重复，导致最新pdo给了伺服核最新pdo刷新，导致前面的60fd刷新地址不对了，控制器读不到了
        {
          Pdo_MapObj=sRxPDOassign.aEntries[Dyn_Num];
          DynObj_Mapping(Pdo_MapObj,Axis,Dyn_Num);
          
          //进行虚拟定子分配
          pdo_shm_map(g_ec_pro_sta_instance.RXPDO,RX_PDO_BUFFER_ADDR);
        }
      }
      
      for(UINT8 Axis=0;Axis<MAX_AXES;Axis++)
      {
        for(UINT8 Dyn_Num=0;Dyn_Num<sTxPDOassign.u16SubIndex0;Dyn_Num++)
        {

          Pdo_MapObj=sTxPDOassign.aEntries[Dyn_Num];
          DynObj_Mapping(Pdo_MapObj,Axis,Dyn_Num);

          pdo_shm_map(g_ec_pro_sta_instance.TXPDO,TX_PDO_BUFFER_ADDR);
        }
      }

      
    }
}
#endif

#ifdef _CIA402_GS_OBJXML_SLOTS_
void DynObj_Mapping(UINT16 index,UINT8 Axis,UINT8 Dyn_Num)
{
   OBJCONST TOBJECT *tmp;
   ST_OBJPDO_TRANS *pObjTrans=NULL;
   ST_PDO_FASTMAPPING *pPdo_Dynmapping=NULL;
   
  if(IS_RX_PDO(index))
    pPdo_Dynmapping=&g_ec_pro_sta_instance.RXPDO[Axis];
  else if(IS_TX_PDO(index))
    pPdo_Dynmapping=&g_ec_pro_sta_instance.TXPDO[Axis];
  else
    return;
  
  pObjTrans=ObjPt_Trans(index,Axis);
  
  if(pObjTrans==NULL)
    return;
      
  pPdo_Dynmapping->Obj_Sum=pObjTrans->u16SubIndex0;
  
  if(pPdo_Dynmapping->Obj_Sum>DYNMAPPING_MAXSIZE)
    pPdo_Dynmapping->Obj_Sum=DYNMAPPING_MAXSIZE;
  
  for(int i=0;i<pPdo_Dynmapping->Obj_Sum;i++)
  {
    pPdo_Dynmapping->Obj_Index[i]=pObjTrans->aEntries[i]>>16;
    
    pPdo_Dynmapping->Obj_Size[i]=(pObjTrans->aEntries[i]&0x000000FF)>>3;
    
    tmp=OBJ_GetObjectHandle(pPdo_Dynmapping->Obj_Index[i]);
    if(tmp!=0)
    {
      if(pPdo_Dynmapping->Obj_Index[i]==0x6099
         ||pPdo_Dynmapping->Obj_Index[i]==0x60FE)
      {
//          UINT8 tmp_index;
//          tmp_index=(pObjTrans->aEntries[i]&0x0000FF00)>>8;
//          if(tmp_index==1)
//            pPdo_Dynmapping->Map_Obj[i]=(UINT16 *)tmp->pVarPtr+2;
//          else if(tmp_index==2)
//            pPdo_Dynmapping->Map_Obj[i]=(UINT16 *)tmp->pVarPtr+6;
//          else
//            pPdo_Dynmapping->Map_Obj[i]=NULL; ///          
        UINT8 tmp_index;
        switch(pPdo_Dynmapping->Obj_Index[i])
        {
        case 0x6099:
          {
            TOBJ6099 *p_tmp;
            p_tmp=(TOBJ6099 *)tmp->pVarPtr;
            tmp_index=(pObjTrans->aEntries[i]&0x0000FF00)>>8;
            if(tmp_index==1)
              pPdo_Dynmapping->Map_Obj[i]=&p_tmp->u32SpeedDuringSearchForSwitch;
            else if(tmp_index==2)
              pPdo_Dynmapping->Map_Obj[i]=&p_tmp->u32SpeedDuringSearchForZero;
            else
              pPdo_Dynmapping->Map_Obj[i]=NULL; ///          

            break;
          }
         case 0x60FE:
          {
            TOBJ60FE *p_tmp;
            p_tmp=(TOBJ60FE *)tmp->pVarPtr;
            tmp_index=(pObjTrans->aEntries[i]&0x0000FF00)>>8;
            if(tmp_index==1)
              pPdo_Dynmapping->Map_Obj[i]=&p_tmp->OutPutIo;
            else if(tmp_index==2)
              pPdo_Dynmapping->Map_Obj[i]=&p_tmp->BitMask;
            else
              pPdo_Dynmapping->Map_Obj[i]=NULL; 

            break;
          }  
        }
      }
      else
        pPdo_Dynmapping->Map_Obj[i]=tmp->pVarPtr;
    }
    else
      pPdo_Dynmapping->Map_Obj[i]=NULL;
  }
}
#else
void DynObj_Mapping(UINT16 index,UINT8 Axis,UINT8 Dyn_Num)
{
   OBJCONST TOBJECT *pObjEntry;
   OBJCONST TSDOINFOENTRYDESC OBJMEM *pEntryDesc;
     
   ST_OBJPDO_TRANS *pObjTrans=NULL;
   ST_PDO_FASTMAPPING *pPdo_Dynmapping=NULL;
   
  if(IS_RX_PDO(index))
  {
    pPdo_Dynmapping=&g_ec_pro_sta_instance.RXPDO[Dyn_Num];
  }
  else if(IS_TX_PDO(index))
  {
    pPdo_Dynmapping=&g_ec_pro_sta_instance.TXPDO[Dyn_Num];
  }
  else
  {
    return;
  }
  
  pObjTrans=ObjPt_Trans(index,Axis);
  
  if(pObjTrans==NULL)
    return;
      
  pPdo_Dynmapping->Obj_Sum=pObjTrans->u16SubIndex0;
  
  if(pPdo_Dynmapping->Obj_Sum>DYNMAPPING_MAXSIZE)
    pPdo_Dynmapping->Obj_Sum=DYNMAPPING_MAXSIZE;
  
  for(int i=0;i<pPdo_Dynmapping->Obj_Sum;i++)
  {
    pPdo_Dynmapping->Obj_Index[i]=pObjTrans->aEntries[i]>>16;
    pPdo_Dynmapping->Obj_Subindex[i]=(pObjTrans->aEntries[i]>>8)&0x000000FF;
    pPdo_Dynmapping->Obj_Size[i]=(pObjTrans->aEntries[i]&0x000000FF)>>3;
    
    pObjEntry=OBJ_GetObjectHandle(pPdo_Dynmapping->Obj_Index[i]);
    pEntryDesc=OBJ_GetEntryDesc(pObjEntry,pPdo_Dynmapping->Obj_Subindex[i]);
      
    if((pObjEntry!=NULL)&&(pEntryDesc!=NULL))
    {
      
//      if(pPdo_Dynmapping->Obj_Index[i]==0x6099
//         ||pPdo_Dynmapping->Obj_Index[i]==0x60FE)
//      {
//          UINT8 tmp_index;
//          tmp_index=(pObjTrans->aEntries[i]&0x0000FF00)>>8;
//          if(tmp_index==1)
//            pPdo_Dynmapping->Map_Obj[i]=(UINT16 *)tmp->pVarPtr+2;
//          else if(tmp_index==2)
//            pPdo_Dynmapping->Map_Obj[i]=(UINT16 *)tmp->pVarPtr+6;
//          else
//            pPdo_Dynmapping->Map_Obj[i]=NULL; ///          
//        UINT8 tmp_index;
//        switch(pPdo_Dynmapping->Obj_Index[i])
//        {
//        case 0x6099:
//          {
//            TOBJ6099 *p_tmp;
//            p_tmp=(TOBJ6099 *)pObjEntry->pVarPtr;
//            tmp_index=(pObjTrans->aEntries[i]&0x0000FF00)>>8;
//            if(tmp_index==1)
//              pPdo_Dynmapping->map_local_obj[i]=&p_tmp->u32SpeedDuringSearchForSwitch;
//            else if(tmp_index==2)
//              pPdo_Dynmapping->map_local_obj[i]=&p_tmp->u32SpeedDuringSearchForZero;
//            else
//              pPdo_Dynmapping->map_local_obj[i]=NULL; ///          
//
//            break;
//          }
//         case 0x60FE:
//          {
//            TOBJ60FE *p_tmp;
//            p_tmp=(TOBJ60FE *)pObjEntry->pVarPtr;
//            tmp_index=(pObjTrans->aEntries[i]&0x0000FF00)>>8;
//            if(tmp_index==1)
//              pPdo_Dynmapping->map_local_obj[i]=&p_tmp->OutPutIo;
//            else if(tmp_index==2)
//              pPdo_Dynmapping->map_local_obj[i]=&p_tmp->BitMask;
//            else
//              pPdo_Dynmapping->map_local_obj[i]=NULL; 
//
//            break;
//          }  
//        }
//      }
//      else
      {
        uint8_t *volatile pu8;
        volatile void MBXMEM *pLocalPtr;
        int16_t bitOffset;
        pu8=((uint8_t *)pObjEntry->pVarPtr);
        bitOffset = OBJ_GetEntryOffset((UINT8)pPdo_Dynmapping->Obj_Subindex[i], pObjEntry);//锟斤拷锟斤拷前锟斤拷锟斤拷锟斤拷锟斤拷锟絪ubindex0锟侥达拷小
        pu8 += (bitOffset >> 3);
        pLocalPtr=pu8;
        pPdo_Dynmapping->map_local_obj[i]=pLocalPtr;

        pPdo_Dynmapping->map_gl_obj[i]=pEntryDesc->gl_obj_map;
      }
    }
    else
    {
      pPdo_Dynmapping->map_local_obj[i]=NULL;
      pPdo_Dynmapping->map_gl_obj[i]=0;
    }
  }
}
#endif


ST_OBJPDO_TRANS *ObjPt_Trans(UINT16 index,UINT8 Axis)
{
    ST_OBJPDO_TRANS *tmp=NULL;
    if(index==0x1600)
      tmp=(ST_OBJPDO_TRANS*)&LocalAxes[Axis].Objects.sRxPDOMap0;
    else if(index==0x1601)
      tmp=(ST_OBJPDO_TRANS*)&LocalAxes[Axis].Objects.sRxPDOMap1;
    else if(index==0x1602)
      tmp=(ST_OBJPDO_TRANS*)&LocalAxes[Axis].Objects.sRxPDOMap2;
    else if(index==0x1603)
      tmp=(ST_OBJPDO_TRANS*)&LocalAxes[Axis].Objects.sRxPDOMap3;
    else if(index==0x1604)
      tmp=(ST_OBJPDO_TRANS*)&LocalAxes[Axis].Objects.sRxPDOMap4;
    
    else if(index==0x1A00)
      tmp=(ST_OBJPDO_TRANS*)&LocalAxes[Axis].Objects.sTxPDOMap0;
    else if(index==0x1A01)
      tmp=(ST_OBJPDO_TRANS*)&LocalAxes[Axis].Objects.sTxPDOMap1;
    else if(index==0x1A02)
      tmp=(ST_OBJPDO_TRANS*)&LocalAxes[Axis].Objects.sTxPDOMap2;
    else if(index==0x1A03)
      tmp=(ST_OBJPDO_TRANS*)&LocalAxes[Axis].Objects.sTxPDOMap3;
    else if(index==0x1A04)
      tmp=(ST_OBJPDO_TRANS*)&LocalAxes[Axis].Objects.sTxPDOMap4;
    
    return tmp;
}
