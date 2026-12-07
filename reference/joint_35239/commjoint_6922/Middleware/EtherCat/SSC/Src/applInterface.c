#include "applInterface.h"
#include "inter_master.h"
#include "cia402appl.h"
static void notifyPDOListRefresh(UINT16 Index, UINT8 Subindex,BOOL CompleteAccess,ST_PDO_FASTMAPPING *pdo_info,inter_master_data_t *pinter_master);

void ecatWriteObjTrans(UINT16 Index, UINT8 Subindex, BOOL CompleteAccess)
{
  OBJCONST TOBJECT OBJMEM * volatile pObjEntry=NULL;
  uint16_t dataSize,maxSubindex=0,subindex=0;
  uint8_t *volatile pu8;
  uint8_t axis_id=0,objCode;
  uint16_t bitOffset = 0;
  volatile void MBXMEM *pData;
  switch(Index)
  {
  case 0x1600:
  {
    DynObj_Create(0x6060);
    notifyPDOListRefresh(Index,Subindex,CompleteAccess,&Pdo_DynMapping.RXPDO[0],&ginter_master);
    break;
  }
  case 0x1601:
  case 0x1602:
  case 0x1603:
  case 0x1604:
  case 0x1A00:
  {
    DynObj_Create(0x6060);
    notifyPDOListRefresh(Index,Subindex,CompleteAccess,&Pdo_DynMapping.TXPDO[0],&ginter_master);
    break;
  }
  case 0x1A01:
  case 0x1A02:
  case 0x1A03:
  case 0x1A04:
    {
      
      break;
    }
  case 0x1C12:
  {
    break;
  }
  case 0x1C13:
  {
    break;
  }
   default:
    {
     
      pObjEntry=OBJ_GetObjectHandle(Index);
      objCode = (pObjEntry->ObjDesc.ObjFlags & OBJFLAGS_OBJCODEMASK) >> OBJFLAGS_OBJCODESHIFT;

      if(objCode == OBJCODE_VAR)
      {
        subindex=0;
      }
      else {
        subindex=1;
      }
      maxSubindex = (pObjEntry->ObjDesc.ObjFlags & OBJFLAGS_MAXSUBINDEXMASK) >> OBJFLAGS_MAXSUBINDEXSHIFT;
      for (int16_t i = maxSubindex; i >= subindex; i--)//数组和结构体得考虑对齐，所以得用指针指向，而变量不需要了
      {
        pu8=((uint8_t *)pObjEntry->pVarPtr);
        bitOffset = OBJ_GetEntryOffset((UINT8)i, pObjEntry);
        pu8 += (bitOffset >> 3);
        dataSize=(OBJ_GetEntryDesc(pObjEntry, (UINT8)i)->BitLength)>>3;
        pData=pu8;
        switch(dataSize)
        {
        case 1:
          {
            inter_master_write_one_bytes(&ginter_master,pObjEntry->pEntryDesc[i].ObjMap>>16,(pObjEntry->pEntryDesc[i].ObjMap>>8)&0x000000FF,*((uint8_t *)pObjEntry->pVarPtr),axis_id);
            break;
          }
        case 2:
          {
            inter_master_write_two_bytes(&ginter_master,pObjEntry->pEntryDesc[i].ObjMap>>16,(pObjEntry->pEntryDesc[i].ObjMap>>8)&0x000000FF,*((uint16_t *)pObjEntry->pVarPtr),axis_id);
            break;
          }
        case 4:
          {
            inter_master_write_four_bytes(&ginter_master,pObjEntry->pEntryDesc[i].ObjMap>>16,(pObjEntry->pEntryDesc[i].ObjMap>>8)&0x000000FF,*((uint32_t *)pObjEntry->pVarPtr),axis_id);
            break;
          }
        case 8:
          {
            
            break;
          }
        default:
          {
            
            break;
          }
        }
      }
       break;
    }
   
  }
 
}



void ecatReadObjTrans(UINT16 Index, UINT8 Subindex, BOOL CompleteAccess)
{
 OBJCONST TOBJECT OBJMEM * volatile pObjEntry=NULL;
  uint16_t dataSize,maxSubindex=0,subindex=0;
  uint8_t *volatile pu8;
  uint8_t axis_id=0,objCode;
  uint16_t bitOffset = 0;
  volatile void MBXMEM *pData;
  uint32_t obj_data_tmp=0;
  switch(Index)
  {
  case 0x1600:
  case 0x1601:
  case 0x1602:
  case 0x1603:
  case 0x1604:
  case 0x1A01:
  case 0x1A02:
  case 0x1A03:
  case 0x1A04:
    {
      
      break;
    }
   case 0x1C12:
  {
    break;
  }
  case 0x1C13:
  {
    break;
  }
   default:
    {
      if(Index<=0x1C33)
      break;
     
      pObjEntry=OBJ_GetObjectHandle(Index);
      objCode = (pObjEntry->ObjDesc.ObjFlags & OBJFLAGS_OBJCODEMASK) >> OBJFLAGS_OBJCODESHIFT;

      if(objCode == OBJCODE_VAR)
      {
        subindex=0;
      }
      else {
        subindex=1;
      }

      if((Index==0x6099))
      {
        obj_data_tmp=0;
      }
      maxSubindex = (pObjEntry->ObjDesc.ObjFlags & OBJFLAGS_MAXSUBINDEXMASK) >> OBJFLAGS_MAXSUBINDEXSHIFT;
      for (int16_t i = maxSubindex; i >= subindex; i--)//数组和结构体得考虑对齐，所以得用指针指向，而变量不需要了
      {
        pu8=((uint8_t *)pObjEntry->pVarPtr);
        bitOffset = OBJ_GetEntryOffset((UINT8)i, pObjEntry);
        pu8 += (bitOffset >> 3);
        dataSize=(OBJ_GetEntryDesc(pObjEntry, (UINT8)i)->BitLength)>>3;
        pData=pu8;

        inter_master_read_bytes(&ginter_master,pObjEntry->pEntryDesc[i].ObjMap>>16,(pObjEntry->pEntryDesc[i].ObjMap>>8)&0x000000FF,&obj_data_tmp,axis_id);

        switch(dataSize)
        {
        case 1:
          {
            (*((uint8_t *)pData))=obj_data_tmp&0x000000FF;
            break;
          }
        case 2:
          {
            (*((uint16_t *)pData))=obj_data_tmp&0x0000FFFF;
            break;
          }
        case 4:
          {
            (*((uint32_t *)pData))=obj_data_tmp;
            break;
          }
        case 8:
          {
            
            break;
          }
        default:
          {
            
            break;
          }
        }
      }
       break;
    }
  }
 

}



void notifyPDOListRefresh(UINT16 Index, UINT8 Subindex,BOOL CompleteAccess,ST_PDO_FASTMAPPING *pdo_info,inter_master_data_t *pinter_master)
{
  uint8_t axis_id=0;
  OBJCONST TOBJECT OBJMEM * volatile pObjEntry;
  uint16_t listindex,listSubindex;
  inter_master_write_one_bytes(pinter_master,Index,0,pdo_info->Obj_Sum,axis_id);
  for(int i=0;i<pdo_info->Obj_Sum;i++)
  {
    listindex=pdo_info->Obj_Index[i];
    listSubindex=pdo_info->Obj_Subindex[i];
    pObjEntry=OBJ_GetObjectHandle(listindex);
    inter_master_write_four_bytes(pinter_master,Index,1+i,pObjEntry->pEntryDesc[listSubindex].ObjMap,axis_id);//1600的数据大小
  }
}



#undef PROTO
