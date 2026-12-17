#include "EcatObjTrans.h"
#include "objdef.h"

#include "drv_core_com.h"
#include "inter_master.h"

#include "cia402Interface.h"
#include "cia402appl.h"

#include "ph_res.h"

static void notifyPDOListRefresh(UINT16 Index, UINT8 Subindex,BOOL CompleteAccess,ST_PDO_FASTMAPPING *pdo_info,inter_master_data_t *pinter_master,uint16_t axis_id)
{
  
  OBJCONST TOBJECT OBJMEM * volatile pObjEntry;
  uint16_t listindex,listSubindex;
  inter_master_write_one_bytes(pinter_master,Index,0,pdo_info->Obj_Sum,axis_id);
  for(int i=0;i<pdo_info->Obj_Sum;i++)
  {
    listindex=pdo_info->Obj_Index[i];
    listSubindex=pdo_info->Obj_Subindex[i];
    pObjEntry=OBJ_GetObjectHandle(listindex);
    inter_master_write_four_bytes(pinter_master,Index,1+i,pObjEntry->pEntryDesc[listSubindex].gl_obj_map,axis_id);//1600的数据大小
  }
}



static uint16_t ecatDataTypeToSize(uint16_t dataType)
{
  switch(dataType)
  {
  case DEFTYPE_BOOLEAN:
  case DEFTYPE_INTEGER8:
  case DEFTYPE_UNSIGNED8:
  case DEFTYPE_BYTE:
    return 1;

  case DEFTYPE_INTEGER16:
  case DEFTYPE_UNSIGNED16:
  case DEFTYPE_WORD:
    return 2;

  case DEFTYPE_INTEGER24:
  case DEFTYPE_UNSIGNED24:
    return 3;

  case DEFTYPE_INTEGER32:
  case DEFTYPE_UNSIGNED32:
  case DEFTYPE_REAL32:
  case DEFTYPE_DWORD:
  case DEFTYPE_PDOMAPPING:
    return 4;

  case DEFTYPE_INTEGER40:
  case DEFTYPE_UNSIGNED40:
    return 5;

  case DEFTYPE_INTEGER48:
  case DEFTYPE_UNSIGNED48:
    return 6;

  case DEFTYPE_INTEGER56:
  case DEFTYPE_UNSIGNED56:
    return 7;

  case DEFTYPE_INTEGER64:
  case DEFTYPE_UNSIGNED64:
  case DEFTYPE_REAL64:
    return 8;

  default:
    return 0;
  }
}

static uint16_t ecatGetSubObjDataSize(TOBJECT OBJMEM *pProperty, uint8_t Subindex)
{
  TSDOINFOENTRYDESC OBJMEM *pEntryDesc;
  uint16_t mapBits;

  if((pProperty == NULL) || (pProperty->pEntryDesc == NULL))
  {
    return 0;
  }

  pEntryDesc = (TSDOINFOENTRYDESC OBJMEM *)OBJ_GetEntryDesc((OBJCONST TOBJECT OBJMEM *)pProperty, Subindex);

  /*if(pEntryDesc->gl_obj_map != 0)
  {
    mapBits = (uint16_t)(pEntryDesc->gl_obj_map & 0x000000FF);
    if(mapBits != 0)
    {
      return BITS2BYTES(mapBits);
    }
  }*/

  if(pEntryDesc->BitLength != 0)
  {
    return BITS2BYTES(pEntryDesc->BitLength);
  }

  return ecatDataTypeToSize(pEntryDesc->DataType);
}

static uint32_t ecatGetCompleteAccessPayloadSize(TOBJECT OBJMEM *pProperty,
                                                 uint8_t startSubindex,
                                                 uint8_t maxSubindex)
{
  uint32_t totalSize = 0;
  uint16_t subSize;

  if(startSubindex > maxSubindex)
  {
    return 0;
  }

  for(uint16_t sub = startSubindex; sub <= maxSubindex; sub++)
  {
    subSize = ecatGetSubObjDataSize(pProperty, (uint8_t)sub);
    if(subSize == 0)
    {
      return 0;
    }

    totalSize += subSize;
  }

  return totalSize;
}

static uint32_t ecatLoadU32FromData(uint8_t *pData, uint16_t dataSize)
{
  uint32_t value = 0;

  if(pData == NULL)
  {
    return 0;
  }

  if(dataSize > 4)
  {
    dataSize = 4;
  }

  for(uint16_t i = 0; i < dataSize; i++)
  {
    value |= ((uint32_t)pData[i]) << (8U * i);
  }

  return value;
}

static void ecatStoreU32ToData(uint8_t *pData, uint16_t dataSize, uint32_t value)
{
  if(pData == NULL)
  {
    return;
  }

  if(dataSize > 4)
  {
    dataSize = 4;
  }

  for(uint16_t i = 0; i < dataSize; i++)
  {
    pData[i] = (uint8_t)((value >> (8U * i)) & 0xFFU);
  }
}

static int16_t ecatWriteObjCompleteAccess(uint16_t Index,
                                          uint8_t Subindex,
                                          uint32_t Size,
                                          uint8_t *pData,
                                          void *pPara)
{
  TOBJECT OBJMEM *pProperty;
  uint8_t maxSubindex;
  uint8_t startSubindex;
  uint8_t *pSubData;
  uint32_t remainSize;
  uint16_t subSize;
  int16_t rtn;

  if(pData == NULL)
  {
    return MODBUS_ERR_DATA_NULL_POINTER;
  }

  pProperty = (TOBJECT OBJMEM *)OBJ_GetObjectHandle(Index);
  if(pProperty == NULL)
  {
    return MODBUS_ERR_ETRYDESC_NULL_POINTER;
  }

  maxSubindex = (pProperty->ObjDesc.ObjFlags & OBJFLAGS_MAXSUBINDEXMASK) >> OBJFLAGS_MAXSUBINDEXSHIFT;
  if(Subindex > maxSubindex)
  {
    return DRIVER_ERR_HMI_SUBINDEX_BIG;
  }

  startSubindex = (Subindex == 0) ? 1 : Subindex;
  if(startSubindex > maxSubindex)
  {
    return DRIVER_ERR_HMI_SUBINDEX_BIG;
  }

  pSubData = pData;
  remainSize = Size;

  /*
   * CompleteAccess 写通常只写 0x01~maxSubindex。
   * 如果主站数据里带了 0x00，这里只跳过 0x00，不写子索引 0。
   */
  if(Subindex == 0)
  {
    uint16_t sub0Size = ecatGetSubObjDataSize(pProperty, 0);
    uint32_t sizeWithoutSub0 = ecatGetCompleteAccessPayloadSize(pProperty, 1, maxSubindex);
    uint32_t sizeWithSub0 = sizeWithoutSub0 + sub0Size;

    if((sub0Size != 0) && (sizeWithoutSub0 != 0) && (Size >= sizeWithSub0))
    {
      pSubData += sub0Size;
      remainSize -= sub0Size;
    }
  }

  for(uint16_t sub = startSubindex; sub <= maxSubindex; sub++)
  {
    subSize = ecatGetSubObjDataSize(pProperty, (uint8_t)sub);
    if(subSize == 0)
    {
      return INTER_CORE_COMM_ERR_DATA_TYPE;
    }

    if(remainSize < subSize)
    {
      return MODBUS_ERR_INVALID_DATA_SIZE;
    }

    /* 拆成单个子索引写入，让 cToCPreWriteDataHandle 按原有单对象逻辑处理。 */
    rtn = ecatWriteObj(Index, (uint8_t)sub, subSize, 0, pSubData, pPara);
    if(rtn != DRIVER_SUCCESS)
    {
      return rtn;
    }

    pSubData += subSize;
    remainSize -= subSize;
  }

  return DRIVER_SUCCESS;
}

static int16_t ecatReadObjCompleteAccess(uint16_t Index,
                                         uint8_t Subindex,
                                         uint32_t Size,
                                         uint8_t *pData,
                                         void *pPara)
{
  TOBJECT OBJMEM *pProperty;
  uint8_t maxSubindex;
  uint8_t startSubindex;
  uint8_t *pSubData;
  uint32_t remainSize;
  uint16_t subSize;
  int16_t rtn;

  if(pData == NULL)
  {
    return MODBUS_ERR_DATA_NULL_POINTER;
  }

  pProperty = (TOBJECT OBJMEM *)OBJ_GetObjectHandle(Index);
  if(pProperty == NULL)
  {
    return MODBUS_ERR_ETRYDESC_NULL_POINTER;
  }

  maxSubindex = (pProperty->ObjDesc.ObjFlags & OBJFLAGS_MAXSUBINDEXMASK) >> OBJFLAGS_MAXSUBINDEXSHIFT;
  if(Subindex > maxSubindex)
  {
    return DRIVER_ERR_HMI_SUBINDEX_BIG;
  }

  startSubindex = (Subindex == 0) ? 1 : Subindex;
  if(startSubindex > maxSubindex)
  {
    return DRIVER_ERR_HMI_SUBINDEX_BIG;
  }

  pSubData = pData;
  remainSize = Size;

  /*
   * 如果主站分配的读取长度包含 0x00，则先返回子索引 0。
   * 0x00 直接填 maxSubindex，避免某些对象 pVarPtr 不含 0x00 时读失败。
   */
  if(Subindex == 0)
  {
    uint16_t sub0Size = ecatGetSubObjDataSize(pProperty, 0);
    uint32_t sizeWithoutSub0 = ecatGetCompleteAccessPayloadSize(pProperty, 1, maxSubindex);
    uint32_t sizeWithSub0 = sizeWithoutSub0 + sub0Size;

    if((sub0Size != 0) && (sizeWithoutSub0 != 0) && (Size >= sizeWithSub0))
    {
      ecatStoreU32ToData(pSubData, sub0Size, maxSubindex);
      pSubData += sub0Size;
      remainSize -= sub0Size;
    }
  }

  for(uint16_t sub = startSubindex; sub <= maxSubindex; sub++)
  {
    subSize = ecatGetSubObjDataSize(pProperty, (uint8_t)sub);
    if(subSize == 0)
    {
      return INTER_CORE_COMM_ERR_DATA_TYPE;
    }

    if((Size != 0) && (remainSize < subSize))
    {
      return MODBUS_ERR_INVALID_DATA_SIZE;
    }

    /* 拆成单个子索引读取，让 readDataHandle 按原有单对象逻辑处理。 */
    rtn = ecatReadObj(Index, (uint8_t)sub, subSize, 0, pSubData, pPara);
    if(rtn != DRIVER_SUCCESS)
    {
      return rtn;
    }

    pSubData += subSize;

    if(Size != 0)
    {
      remainSize -= subSize;
    }
  }

  return DRIVER_SUCCESS;
}

static int16_t readDataHandle(uint16_t Index, uint8_t Subindex,uint8_t bCompleteAccess,uint16_t dataType,uint32_t *data)
{
  int32_t *pi32Val,i32Val;
  switch(Index)
  {
  case 0x5000:
    {
      //if(bCompleteAccess==0)
      //{
      //  switch(Subindex)
      //  {
      //  case 0x01:
      //    {
      //      *data=(*data)>>8;
      //      break;
      //    }
      //  }
      //}
      break;
    }
  case 0x3001:
    {
       float tmp;
       pi32Val=(int32_t *)data;
       tmp=(float)(*pi32Val);
       memcpy(data,(int8_t *)&tmp,4);
      break;
    }
  case 0x3002:
    {
    //case 0x02:
      //{
        float tmp;
        pi32Val=(int32_t *)data;
        tmp=(float)(*pi32Val);
        tmp=tmp/100.0;
        memcpy(data,(int8_t *)&tmp,4);
        break;
      //}
    }
  case 0x3000:
    {
      float tmp;
      pi32Val=(int32_t *)data;
      tmp=(float)(*pi32Val);
      tmp=tmp/10.0;
      memcpy(data,(int8_t *)&tmp,4);
      break;
    }
  case 0x203b:
    {
        i32Val=*(int32_t *)data;
        i32Val=i32Val/1000;
        *(int32_t *)data=i32Val;
        break;
    }
  }
  
  return DRIVER_SUCCESS;
}

static int16_t cToCPreWriteDataHandle(uint16_t Index, uint8_t Subindex,uint8_t bCompleteAccess,TOBJECT OBJMEM * pProperty,uint8_t *data)
{
  uint32_t u32Val;
  uint16_t *p16Val;
  int32_t i32Val,*pi32Val;
  int16_t rtn=DRIVER_SUCCESS,axis_id=0;
  TSDOINFOENTRYDESC OBJMEM     *pEntryDesc=(TSDOINFOENTRYDESC OBJMEM     *)OBJ_GetEntryDesc((OBJCONST TOBJECT OBJMEM *)pProperty, Subindex);
  switch(Index)
  {
  case 0x5000:
    {
      //if(bCompleteAccess==0)
      //{
      //  switch(Subindex)
      //  {
      //  case 0x01:
      //    {
      //      if(pEntryDesc->memory_method.bit.flash)
      //      {
      //        rtn=inter_master_read_bytes_fram(&ginter_master, Index,Subindex, &u32Val,axis_id);
      //      }
            
      //      if(pEntryDesc->memory_method.bit.ram)
      //      {
      //        rtn=inter_master_read_bytes(&ginter_master, Index,Subindex, &u32Val,axis_id);
      //      }
            
      //      p16Val=(uint16_t *)data;
            
      //      *p16Val=(*p16Val)<<8;
      //      *p16Val|=(u32Val&0x000000FF);
            
      //      break;
      //    }
        
      //  }
      //}
      break;
    }
  case 0x3001:
    {
      //switch(Subindex)
      //{
        case 0x01:
        {
          float tmp;
          pi32Val=(int32_t *)data;
          tmp=*((float *)data);
          
          i32Val=(int32_t)tmp;
          
          *pi32Val=i32Val;
          break;
        }
      
      
      break;
    }
  case 0x3002:
    {
      float tmp;
      pi32Val=(int32_t *)data;
      tmp=*((float *)data);
      tmp=tmp*100;
      
      i32Val=(int32_t)tmp;
      
      *pi32Val=i32Val;
      break;
    }
  case 0x3000:
    {
      float tmp;
      pi32Val=(int32_t *)data;
      tmp=*((float *)data);
      tmp=tmp*10.0;
      i32Val=(int32_t)tmp;
      
      *pi32Val=i32Val;
      break;
    }
  }
  
  if(rtn==SERVO_OK)
  {
    return DRIVER_SUCCESS;
  }
  else
  {
    return rtn;
  }
}

static uint8_t ecatObjTransGetObjCode(OBJCONST TOBJECT OBJMEM *pProperty)
{
  return (uint8_t)((pProperty->ObjDesc.ObjFlags & OBJFLAGS_OBJCODEMASK) >> OBJFLAGS_OBJCODESHIFT);
}

static uint8_t ecatObjTransGetCfgMaxSubindex(OBJCONST TOBJECT OBJMEM *pProperty)
{
  return (uint8_t)((pProperty->ObjDesc.ObjFlags & OBJFLAGS_MAXSUBINDEXMASK) >> OBJFLAGS_MAXSUBINDEXSHIFT);
}

static uint8_t ecatObjTransGetActiveMaxSubindex(uint16_t Index, OBJCONST TOBJECT OBJMEM *pProperty)
{
  uint8_t cfgMaxSubindex;
  uint8_t activeMaxSubindex;
  uint8_t objCode;

  cfgMaxSubindex = ecatObjTransGetCfgMaxSubindex(pProperty);
  objCode = ecatObjTransGetObjCode(pProperty);

  /*
   * RECORD/ARRAY 的 SubIndex0 是当前有效子项数。
   * 对动态 PDO mapping 对象，CompleteAccess 时按当前有效项处理，
   * 避免遍历没有启用的映射项。
   */
  if((objCode != OBJCODE_VAR) && (Index >= 0x1000U) && (pProperty->pVarPtr != NULL))
  {
    activeMaxSubindex = (uint8_t)((*((uint16_t *)pProperty->pVarPtr)) & 0x00FFU);
    if(activeMaxSubindex < cfgMaxSubindex)
    {
      return activeMaxSubindex;
    }
  }

  return cfgMaxSubindex;
}

static uint8_t ecatObjTransNeedBackendSync(OBJCONST TSDOINFOENTRYDESC OBJMEM *pEntryDesc)
{
  if(pEntryDesc == NULL)
  {
    return 0u;
  }

  /*
   * ecatReadObj/ecatWriteObj 内部只有 ptr_remote != 0 时才访问 inter_master。
   * ptr_remote == 0 的本地对象，SSC 已经直接操作 pVarPtr，再调用一次只会
   * 做本地内存到本地内存的重复读写，因此这里跳过以降低 SDO 路径开销。
   */
  return (pEntryDesc->core_share_method.bit.ptr_remote != 0u) ? 1u : 0u;
}

static int16_t ecatObjTransGetEntryBuffer(uint16_t Index,
                                          uint8_t Subindex,
                                          OBJCONST TOBJECT OBJMEM *pProperty,
                                          uint8_t **ppData,
                                          uint32_t *pSize)
{
  uint16_t bitOffset;
  uint16_t subSize;

  if((pProperty == NULL) || (ppData == NULL) || (pSize == NULL))
  {
    return MODBUS_ERR_ETRYDESC_NULL_POINTER;
  }

  if(pProperty->pVarPtr == NULL)
  {
    return MODBUS_ERR_DATA_NULL_POINTER;
  }

  subSize = ecatGetSubObjDataSize((TOBJECT OBJMEM *)pProperty, Subindex);
  if(subSize == 0u)
  {
    subSize = (uint16_t)OBJ_GetObjectLength(Index, Subindex, pProperty, 0u);
  }

  if(subSize == 0u)
  {
    return INTER_CORE_COMM_ERR_DATA_TYPE;
  }

  bitOffset = OBJ_GetEntryOffset((UINT8)Subindex, pProperty);
  *ppData = ((uint8_t *)pProperty->pVarPtr) + (bitOffset >> 3);
  *pSize = subSize;

  return DRIVER_SUCCESS;
}

static int16_t ecatObjTransSyncOne(uint16_t Index,
                                   uint8_t Subindex,
                                   OBJCONST TOBJECT OBJMEM *pProperty,
                                   uint8_t IsWrite)
{
  OBJCONST TSDOINFOENTRYDESC OBJMEM *pEntryDesc;
  uint8_t *pData;
  uint32_t Size;
  int16_t rtn;

  pEntryDesc = OBJ_GetEntryDesc(pProperty, Subindex);
  if(!ecatObjTransNeedBackendSync(pEntryDesc))
  {
    return DRIVER_SUCCESS;
  }

  rtn = ecatObjTransGetEntryBuffer(Index, Subindex, pProperty, &pData, &Size);
  if(rtn != DRIVER_SUCCESS)
  {
    return rtn;
  }

  if(IsWrite != 0u)
  {
    return ecatWriteObj(Index, Subindex, Size, 0u, pData, NULL);
  }

  return ecatReadObj(Index, Subindex, Size, 0u, pData, NULL);
}

static int16_t ecatObjTransSync(uint16_t Index,
                                uint8_t Subindex,
                                uint8_t CompleteAccess,
                                uint8_t IsWrite)
{
  OBJCONST TOBJECT OBJMEM *pProperty;
  uint8_t objCode;
  uint8_t maxSubindex;
  uint8_t startSubindex;
  int16_t rtn;

  pProperty = OBJ_GetObjectHandle(Index);
  if(pProperty == NULL)
  {
    return MODBUS_ERR_ETRYDESC_NULL_POINTER;
  }

  /*
   * 如果对象已经定义了专用 Read/Write 回调，SSC 会调用该回调处理 SDO。
   * Trans 层不再重复调用 ecatReadObj/ecatWriteObj，避免重复访问后端。
   */
  if(IsWrite != 0u)
  {
    if(pProperty->Write != NULL)
    {
      return DRIVER_SUCCESS;
    }
  }
  else
  {
    if(pProperty->Read != NULL)
    {
      return DRIVER_SUCCESS;
    }
  }

  objCode = ecatObjTransGetObjCode(pProperty);
  maxSubindex = (CompleteAccess != 0u) ?
                ecatObjTransGetActiveMaxSubindex(Index, pProperty) :
                ecatObjTransGetCfgMaxSubindex(pProperty);

  if(Subindex > maxSubindex)
  {
    return DRIVER_ERR_HMI_SUBINDEX_BIG;
  }

  if((CompleteAccess != 0u) && (objCode != OBJCODE_VAR))
  {
    /*
     * CompleteAccess 同步真实数据项即可。
     * SubIndex0 是有效子项数量，SSC 自己负责读写该计数字段。
     */
    startSubindex = (Subindex == 0u) ? 1u : Subindex;

    if(startSubindex > maxSubindex)
    {
      return DRIVER_SUCCESS;
    }

    for(uint16_t sub = startSubindex; sub <= maxSubindex; sub++)
    {
      rtn = ecatObjTransSyncOne(Index, (uint8_t)sub, pProperty, IsWrite);
      if(rtn != DRIVER_SUCCESS)
      {
        return rtn;
      }
    }

    return DRIVER_SUCCESS;
  }

  return ecatObjTransSyncOne(Index, Subindex, pProperty, IsWrite);
}

static uint8_t ecatObjTransIsPdoMapIndex(uint16_t Index)
{
  switch(Index)
  {
  case 0x1600:
  case 0x1603:
  case 0x1A00:
  case 0x1A03:
    return 1u;

  default:
    return 0u;
  }
}

void ecatWriteObjTrans(uint16_t Index, uint8_t Subindex, uint8_t CompleteAccess)
{
  (void)ecatObjTransSync(Index, Subindex, CompleteAccess, 1u);

  //if(ecatObjTransIsPdoMapIndex(Index) != 0u)
  //{
  //  DynObj_Create(0x6060);
  //}
}

void ecatReadObjTrans(uint16_t Index, uint8_t Subindex, uint8_t CompleteAccess)
{
  (void)ecatObjTransSync(Index, Subindex, CompleteAccess, 0u);
}

UINT8 ecat_sdo_write_func(UINT16 Index, UINT8 Subindex, UINT32 Size, UINT16 MBXMEM * pData, UINT8 bCompleteAccess)
{
  switch(Index)
  {
  case 0x1600:
  {
    DynObj_Create(0x6060);
    break;
  }
  case 0x1603:
    {
     DynObj_Create(0x6060);
      break;
    }
  case 0x1A00:
  {
    DynObj_Create(0x6060);
    break;
  }
  case 0x1A03:
    {
      DynObj_Create(0x6060);
      break;
    }
  default:
    {
      ecatWriteObj(Index,Subindex,Size,bCompleteAccess,(uint8_t *)pData,NULL);
      break;
    }
  }
  
  return DRIVER_SUCCESS;
}

UINT8 ecat_sdo_read_func(UINT16 Index, UINT8 Subindex, UINT32 Size, UINT16 MBXMEM * pData, UINT8 bCompleteAccess)
{
  ecatReadObj(Index,Subindex,Size,bCompleteAccess,(uint8_t *)pData,NULL);
  return DRIVER_SUCCESS;
}

int16_t ecatReadObj(uint16_t Index, uint8_t Subindex, uint32_t Size, uint8_t bCompleteAccess,uint8_t  *pData,void *pPara)
{
  if(bCompleteAccess)
  {
    return ecatReadObjCompleteAccess(Index, Subindex, Size, pData, pPara);
  }

  mutexHandle pMutex;
  pMutex=getSdoMutex();
  
  //xSemaphoreTake(pMutex,portMAX_DELAY);
  
  int16_t rtn=DRIVER_SUCCESS;
  int16_t axis_id=0,bitOffset;
  data_all_type tmpData={0};
  TSDOINFOENTRYDESC OBJMEM     *pEntryDesc;
  uint8_t *volatile pu8,maxSubindex;
  volatile void MBXMEM *pLocalPtr;
  uint16_t in_dateTpye;
  
  TOBJECT OBJMEM * pProperty=(TOBJECT OBJMEM *)OBJ_GetObjectHandle(Index);
  if(pProperty==NULL)
  {
    rtn=MODBUS_ERR_ETRYDESC_NULL_POINTER;
    goto ecatReadObj_done;
  }
  
  maxSubindex = (pProperty->ObjDesc.ObjFlags & OBJFLAGS_MAXSUBINDEXMASK) >> OBJFLAGS_MAXSUBINDEXSHIFT;
  if(Subindex>maxSubindex)
  {
    rtn=DRIVER_ERR_HMI_SUBINDEX_BIG;
    goto ecatReadObj_done;
  }
  
  pEntryDesc=(TSDOINFOENTRYDESC OBJMEM     *)OBJ_GetEntryDesc((OBJCONST TOBJECT OBJMEM *)pProperty, Subindex);
  
  if(pEntryDesc==NULL)
  {
    rtn=MODBUS_ERR_TSDOINFOENTRYDESC_NULL_POINTER;
    goto ecatReadObj_done;
  }

  pu8=((uint8_t *)pProperty->pVarPtr);
  bitOffset = OBJ_GetEntryOffset((UINT8)Subindex, pProperty);//跳过前面的子索引subindex0的大小
  pu8 += (bitOffset >> 3);
  pLocalPtr=pu8;
  
  in_dateTpye=pEntryDesc->DataType;
  
  if(pEntryDesc->core_share_method.bit.ptr_remote==0)//本地内存数据
  {
    if(pProperty->pVarPtr==NULL)
    {
      rtn=MODBUS_ERR_DATA_NULL_POINTER;
      goto ecatReadObj_done;
    }
  
    switch(pEntryDesc->DataType)
      {
      case    DEFTYPE_INTEGER8:
        {
          tmpData.i8Val[0]=*((int8_t *)pLocalPtr);
          break;
        }
      case    DEFTYPE_UNSIGNED8:
        {
          tmpData.u8Val[0]=*((uint8_t *)pLocalPtr);
          break;
        }
      case  DEFTYPE_INTEGER16:
        {
          tmpData.i16Val[0]=*((int16_t *)pLocalPtr);
          break;
        }
      case  DEFTYPE_UNSIGNED16:
        {
         tmpData.u16Val[0]=*((uint16_t *)pLocalPtr);
          break;
        }
      case   DEFTYPE_INTEGER32:
        {
          tmpData.i32Val=*((int32_t *)pLocalPtr);
          break;
        }
      case   DEFTYPE_UNSIGNED32:
        {
          tmpData.u32Val=*((uint32_t *)pLocalPtr);
          break;
        }
      default:
        {
          rtn=MODBUS_ERR_INVALID_DATA_SIZE;
          goto ecatReadObj_done;
          break;
        }
      }
  }
  else
  {
    uint16_t in_index;
    uint8_t in_subIndex;
    if(pEntryDesc->gl_obj_map!=0)
    {
      in_index=pEntryDesc->gl_obj_map>>16;
      in_subIndex=(pEntryDesc->gl_obj_map>>8)&0x000000FF;
      in_dateTpye=ecatDataSizeToType(BITS2BYTES(pEntryDesc->gl_obj_map&0x000000FF));
    }
    else
    {
      in_index=Index;
      in_subIndex=Subindex;
    }
    
    if(pEntryDesc->memory_method.bit.flash)
    {
      rtn=inter_master_read_bytes_fram(&ginter_master, in_index,in_subIndex, &tmpData.u32Val,axis_id);
    }
    
    if(pEntryDesc->memory_method.bit.ram)
    {
      rtn=inter_master_read_bytes(&ginter_master, in_index,in_subIndex, &tmpData.u32Val,axis_id);
    }
    
    if(rtn==SERVO_OK)
    {
      rtn=DRIVER_SUCCESS;
    }
  }
                                
  readDataHandle(Index,Subindex, bCompleteAccess,pEntryDesc->DataType,&tmpData.u32Val);
  
  if(rtn==DRIVER_SUCCESS)
  {
    switch(in_dateTpye)
    {
    case    DEFTYPE_INTEGER8:
      {
        (*((int8_t *)pData))=tmpData.i8Val[0];
        break;
      }
    case    DEFTYPE_UNSIGNED8:
      {
        (*((uint8_t *)pData))=tmpData.u8Val[0];
        break;
      }
    case   DEFTYPE_INTEGER16:
      {
        (*((int16_t *)pData))=tmpData.i16Val[0];
        break;
      }
    case   DEFTYPE_UNSIGNED16:
      {
        (*((uint16_t *)pData))=tmpData.u16Val[0];
        break;
      }
    case   DEFTYPE_INTEGER32:
      {
        (*((int32_t *)pData))=tmpData.i32Val;
        break;
      }
    case   DEFTYPE_UNSIGNED32:
      {
        (*((uint32_t*)pData))=tmpData.u32Val;
        break;
      }
    default:
      {
        rtn=INTER_CORE_COMM_ERR_DATA_TYPE;
        goto ecatReadObj_done;
        break;
      }
    }
  }

ecatReadObj_done:
  
  //xSemaphoreGive(pMutex);
  return rtn;

}

int16_t ecatWriteObj(uint16_t Index, uint8_t Subindex, uint32_t Size, uint8_t bCompleteAccess,uint8_t  *pData,void *pPara)
{
  if(bCompleteAccess)
  {
    return ecatWriteObjCompleteAccess(Index, Subindex, Size, pData, pPara);
  }

  mutexHandle pMutex;
  pMutex=getSdoMutex();
  
  //xSemaphoreTake(pMutex,portMAX_DELAY);
  
  int16_t rtn=DRIVER_SUCCESS;
  int16_t axis_id=0,bitOffset;
  uint32_t u32Val;
  TSDOINFOENTRYDESC OBJMEM     *pEntryDesc;
  uint8_t *volatile pu8,maxSubindex;
  volatile void MBXMEM *pLocalPtr;
  
  TOBJECT OBJMEM * pProperty=(TOBJECT OBJMEM *)OBJ_GetObjectHandle(Index);
  if(pProperty==NULL)
  {
    rtn=MODBUS_ERR_ETRYDESC_NULL_POINTER;
    goto ecatWriteObj_done;
  }
  pEntryDesc=(TSDOINFOENTRYDESC OBJMEM     *)OBJ_GetEntryDesc((OBJCONST TOBJECT OBJMEM *)pProperty, Subindex);
  
  maxSubindex = (pProperty->ObjDesc.ObjFlags & OBJFLAGS_MAXSUBINDEXMASK) >> OBJFLAGS_MAXSUBINDEXSHIFT;
  if(Subindex>maxSubindex)
  {
    rtn=DRIVER_ERR_HMI_SUBINDEX_BIG;
    goto ecatWriteObj_done;
  }

  pu8=((uint8_t *)pProperty->pVarPtr);
  bitOffset = OBJ_GetEntryOffset((UINT8)Subindex, pProperty);//跳过前面的子索引subindex0的大小
  pu8 += (bitOffset >> 3);
  pLocalPtr=pu8;
  
  if(pEntryDesc->core_share_method.bit.ptr_remote==0)//本地内存数据
  {
    if(pProperty->pVarPtr==NULL)
    {
      rtn=MODBUS_ERR_DATA_NULL_POINTER;
      goto ecatWriteObj_done;
    }
  
    switch(pEntryDesc->DataType)
      {
      case    DEFTYPE_INTEGER8:
        {
          *((int8_t *)pLocalPtr)=*((int8_t *)pData);
          break;
        }
      case    DEFTYPE_UNSIGNED8:
        {
          *((uint8_t *)pLocalPtr)=*((uint8_t *)pData);
          break;
        }
      case  DEFTYPE_INTEGER16:
        {
          *((int16_t *)pLocalPtr)=*((int16_t *)pData);
          break;
        }
      case  DEFTYPE_UNSIGNED16:
        {
          *((uint16_t *)pLocalPtr)=*((uint16_t *)pData);
          break;
        }
      case   DEFTYPE_INTEGER32:
        {
          *((int32_t *)pLocalPtr)=*((int32_t *)pData);
          break;
        }
      case   DEFTYPE_UNSIGNED32:
        {
          *((uint32_t *)pLocalPtr)=*((uint32_t *)pData);
          break;
        }
      default:
        {
          rtn=MODBUS_ERR_INVALID_DATA_SIZE;
          goto ecatWriteObj_done;
          break;
        }
      }
  }
  else
  {
    u32Val=ecatLoadU32FromData(pData, ecatGetSubObjDataSize(pProperty, Subindex));//这里这样处理避免修改*pdata数据导致显示出现原始数据
  
    if(cToCPreWriteDataHandle(Index,Subindex, bCompleteAccess,pProperty,(uint8_t *)&u32Val))
    {
      rtn=DATA_TRANS_OBJ_ERR_WRITE;
      goto ecatWriteObj_done;
    }
  
    uint16_t in_index,in_dateTpye;
    uint8_t in_subIndex;
    if(pEntryDesc->gl_obj_map!=0)
    {
      in_index=pEntryDesc->gl_obj_map>>16;
      in_subIndex=(pEntryDesc->gl_obj_map>>8)&0x000000FF;
      in_dateTpye=ecatDataSizeToType(BITS2BYTES((pEntryDesc->gl_obj_map&0x000000FF)));
    }
    else
    {
      in_index=Index;
      in_subIndex=Subindex;
      in_dateTpye=pEntryDesc->DataType;
    }
    
    if((pEntryDesc->memory_method.bit.flash)||(ph_get_fieldbus_write_flash_flag(axis_id)))
    {

      switch(in_dateTpye)
      {
      case    DEFTYPE_INTEGER8:
      case    DEFTYPE_UNSIGNED8:
        {
          rtn=inter_master_write_one_bytes_fram(&ginter_master, in_index,in_subIndex, u32Val,axis_id);
          break;
        }
      case   DEFTYPE_INTEGER16:
      case DEFTYPE_UNSIGNED16:
        {
          rtn=inter_master_write_two_bytes_fram(&ginter_master, in_index,in_subIndex, u32Val,axis_id);
          break;
        }
      case   DEFTYPE_INTEGER32:
      case DEFTYPE_UNSIGNED32:
        {
           rtn=inter_master_write_four_bytes_fram(&ginter_master, in_index,in_subIndex, u32Val,axis_id);
          break;
        }
      default:
        {
          rtn=INTER_CORE_COMM_ERR_DATA_TYPE;
          goto ecatWriteObj_done;
          break;
        }
      }
      
    } 
    else//if(pProperty->pEntryDesc[Subindex].memory_method.bit.ram)
    {
      switch(in_dateTpye)
      {
      case    DEFTYPE_INTEGER8:
      case    DEFTYPE_UNSIGNED8:
        {
          rtn=inter_master_write_one_bytes(&ginter_master, in_index,in_subIndex, u32Val,axis_id);
          break;
        }
      case   DEFTYPE_INTEGER16:
      case   DEFTYPE_UNSIGNED16:
        {
          rtn=inter_master_write_two_bytes(&ginter_master, in_index,in_subIndex, u32Val,axis_id);
          break;
        }
      case   DEFTYPE_INTEGER32:
      case DEFTYPE_UNSIGNED32:
        {
          rtn=inter_master_write_four_bytes(&ginter_master, in_index,in_subIndex, u32Val,axis_id);
          break;
        }
      default:
        {
          
          break;
        }
      }
     
    }
    
    if(rtn==SERVO_OK)
    {
      rtn=DRIVER_SUCCESS;
    }
  }
  
ecatWriteObj_done:
  
  //xSemaphoreGive(pMutex);
  
  return rtn;
}

uint16_t ecatDataSizeToType(uint16_t size)
{
  switch(size)
  {
  case 1:
    {
      return DEFTYPE_INTEGER8;
      break;
    }
  case 2:
    {
      return DEFTYPE_INTEGER16;
      break;
    }
  case 4:
    {
      return DEFTYPE_INTEGER32;
      break;
    }
  case 8:
    {
      return DEFTYPE_INTEGER64;
      break;
    }
  }
  
  return DEFTYPE_INTEGER32;
}

void ec_config_pdo_adr(ST_PDO_FASTMAPPING *pdo,uint16_t pdo_type,bool CompleteAccess,uint16_t *pshm_cfg_index,uint16_t n_axis)
{
  uint16_t listindex,listSubindex,k;
  uint16_t entry_sel=(pdo_type==0?0x1600:0x1A00);
  OBJCONST TOBJECT OBJMEM * volatile pObjEntry;

  for (int16_t i = 0; i < pdo->shm_obj_sum; i++)
  {
    k=pdo->shm_idx_map[i];
    listindex=pdo->shm_obj_Index[k];
    listSubindex=pdo->shm_obj_Subindex[k];
    pObjEntry=OBJ_GetObjectHandle(listindex);
    


    if(pdo->map_gl_obj[k]==0)
    {
      if(listindex!=0)
      {
        inter_master_pdo_mapping(&ginter_master,listindex,listSubindex,pdo->map_shm_addr[k],pdo->shm_obj_size[k],n_axis);
        inter_master_write_four_bytes(&ginter_master,entry_sel,++(*pshm_cfg_index),pObjEntry->pEntryDesc[listSubindex].gl_obj_map,n_axis);//1600的数据大小
      }
    }
    else
    {
      inter_master_pdo_mapping(&ginter_master,((pdo->map_gl_obj[k])>>16),((pdo->map_gl_obj[k])>>8)&0x000000FF,pdo->map_shm_addr[k],((pdo->map_gl_obj[k]&0x000000FF)>>3),n_axis);
      inter_master_write_four_bytes(&ginter_master,entry_sel,++(*pshm_cfg_index),pObjEntry->pEntryDesc[listSubindex].gl_obj_map,n_axis);//1600的数据大小
    }
    
  }

}


void ec_config_pdo_entry(uint16_t n_axis)
{
  ST_PDO_FASTMAPPING *pPdo_Dynmapping;
  uint16_t shm_cfg_rx_index=0,shm_cfg_tx_index=0;
  for(UINT8 Dyn_Num=0;Dyn_Num<sRxPDOassign.u16SubIndex0;Dyn_Num++)
  {
    pPdo_Dynmapping=&g_ec_pro_sta_instance.RXPDO[Dyn_Num];
    ec_config_pdo_adr(pPdo_Dynmapping,0,0,&shm_cfg_rx_index,n_axis);
  }

  for(UINT8 Dyn_Num=0;Dyn_Num<sTxPDOassign.u16SubIndex0;Dyn_Num++)
  {
    pPdo_Dynmapping=&g_ec_pro_sta_instance.TXPDO[Dyn_Num];
    ec_config_pdo_adr(pPdo_Dynmapping,1,0,&shm_cfg_tx_index,n_axis);
  }

  inter_master_write_one_bytes(&ginter_master,0x1600,0x00,shm_cfg_rx_index,n_axis);//1600的数据大小
  inter_master_write_one_bytes(&ginter_master,0x1A00,0x00,shm_cfg_tx_index,n_axis);//1600的数据大小
}
