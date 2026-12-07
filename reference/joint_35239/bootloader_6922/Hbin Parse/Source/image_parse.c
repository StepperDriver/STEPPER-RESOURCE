#include "image_parse.h"
#include "crc_calc.h"
#include <string.h>

#define BE_LE_CONVERT_16(x) 	(uint16_t)((((uint16_t)(x) & 0x00FF) << 8) | \
                                        (((uint16_t)(x) & 0xFF00) >> 8))

#define BE_LE_CONVERT_32(x) 	(uint32_t)((((uint32_t)(x) & 0x000000FF) << 24) | \
                                        (((uint32_t)(x) & 0x0000FF00) << 8) | \
                                        (((uint32_t)(x) & 0x00FF0000) >> 8) | \
                                        (((uint32_t)(x) & 0xFF000000) >> 24))

#define BE_LE_CONVERT_64(x) 	(uint64_t)((((uint64_t)BE_LE_CONVERT_32(x) << 32) & 0xFFFFFFFF00000000) | \
                                        (((uint64_t)BE_LE_CONVERT_32((uint64_t)x >> 32)) & 0x00000000FFFFFFFF))


#define IHTYPE1_FLAG_IMAGE_TYPE_POS             (0)
#define IHTYPE1_FLAG_IMAGE_TYPE_MASK            (0x0003)

#define IHTYPE2_FLAG_IMAGE_TYPE_POS             (0)
#define IHTYPE2_FLAG_IMAGE_TYPE_MASK            (0x0003)
#define IHTYPE2_FLAG_DCOMP_MARK_POS             (2)
#define IHTYPE2_FLAG_DCOMP_MARK_MASK            (0x0004)
#define IHTYPE2_FLAG_DOWNLOAD_HEADER_POS        (3)
#define IHTYPE2_FLAG_DOWNLOAD_HEADER_MASK       (0x0008)
#define IHTYPE2_FLAG_DOWNLOAD_DLEN_POS          (4)
#define IHTYPE2_FLAG_DOWNLOAD_DLEN_MASK         (0x0010)


static tImageHeader imageHeader;
static tImageHeader *m_imageHeader = &imageHeader;
static uint8_t *m_fileData;
static uint8_t *m_imageData;
static uint32_t m_imageDataLen;
static bool m_isParsePassed;
static uint16_t m_iHType;



static retcode_t iparse_header_type1_parse(void)
{
    retcode_t rtn;

    memcpy(&m_imageHeader->u.type1, m_fileData + IMAGE_HEADER_TYPE_FIELD_SIZE, sizeof(tImageHeaderType1));
    rtn = crc16_check_code((uint8_t *)m_imageHeader, IMAGE_HEADER_TYPE_1_SIZE, STORAGE_TYPE_LITTLE_ENDIAN);
    if (rtn != RC_SUCCESS)
    {
        return rtn;
    }

    m_imageDataLen = BE_LE_CONVERT_32(m_imageHeader->u.type1.iDLen);
    m_imageData = m_fileData + IMAGE_HEADER_TYPE_1_SIZE;
    int16_t iDCheckCode = m_imageHeader->u.type1.iDCheckCode;
    int16_t calcCheckCode = crc16_lookup_tbl((uint8_t *)m_imageData, m_imageDataLen);
    if (iDCheckCode != calcCheckCode)
    {
        return RC_ERROR_CHECK_CRC;
    }

    return RC_SUCCESS;
}

static retcode_t iparse_header_type2_parse(void)
{
    retcode_t rtn;

    memcpy(&m_imageHeader->u.type2, m_fileData + IMAGE_HEADER_TYPE_FIELD_SIZE, sizeof(tImageHeaderType2));
    rtn = crc16_check_code((uint8_t *)m_imageHeader, IMAGE_HEADER_TYPE_2_SIZE, STORAGE_TYPE_LITTLE_ENDIAN);
    if (rtn != RC_SUCCESS)
    {
        return rtn;
    }

    m_imageDataLen = BE_LE_CONVERT_32(m_imageHeader->u.type2.iDLen);
    m_imageData = m_fileData + IMAGE_HEADER_TYPE_2_SIZE;
    int16_t iDCheckCode = m_imageHeader->u.type2.iDCheckCode;
    int16_t calcCheckCode = crc16_lookup_tbl((uint8_t *)m_imageData, m_imageDataLen);
    if (iDCheckCode != calcCheckCode)
    {
        return RC_ERROR_CHECK_CRC;
    }

    return RC_SUCCESS;
}

retcode_t iparse_init(void)
{
    m_isParsePassed = false;
    m_iHType = 0;

    m_fileData = NULL;
    m_imageData = NULL;
    m_imageDataLen = 0;

    memset((void *)m_imageHeader, 0, sizeof(tImageHeader));

	return RC_SUCCESS;
}



retcode_t iparse_set_head_info(uint8_t *file_data)
{
	retcode_t rtn;
    m_fileData = file_data;

    memcpy(&m_imageHeader->iHType, m_fileData, sizeof(uint16_t));
    m_iHType = BE_LE_CONVERT_16(m_imageHeader->iHType);
    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_1:
        memcpy(&m_imageHeader->u.type1, m_fileData + IMAGE_HEADER_TYPE_FIELD_SIZE, sizeof(tImageHeaderType1));
		rtn = crc16_check_code((uint8_t *)m_imageHeader, IMAGE_HEADER_TYPE_1_SIZE, STORAGE_TYPE_LITTLE_ENDIAN);
		m_imageDataLen = BE_LE_CONVERT_32(m_imageHeader->u.type1.iDLen);
        break;

    case IMAGE_HEADER_TYPE_2:
        memcpy(&m_imageHeader->u.type2, m_fileData + IMAGE_HEADER_TYPE_FIELD_SIZE, sizeof(tImageHeaderType2));
		rtn = crc16_check_code((uint8_t *)m_imageHeader, IMAGE_HEADER_TYPE_2_SIZE, STORAGE_TYPE_LITTLE_ENDIAN);
		m_imageDataLen = BE_LE_CONVERT_32(m_imageHeader->u.type2.iDLen);
        break;

    default:
        rtn = RC_ERROR_FILE_FORMAT;
        break;
    }

    if (rtn != RC_SUCCESS)
    {
        m_isParsePassed = false;
    }
    else
    {
        m_isParsePassed = true;
    }

    return rtn;
}


retcode_t iparse_start_parse(uint8_t *file_data)
{
	retcode_t rtn;
    m_fileData = file_data;
    //m_fileData = (void*)(m_fileData - 0x20000000UL);

    memcpy(&m_imageHeader->iHType, m_fileData, sizeof(uint16_t));
    m_iHType = BE_LE_CONVERT_16(m_imageHeader->iHType);
    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_1:
        rtn = iparse_header_type1_parse();
        break;

    case IMAGE_HEADER_TYPE_2:
        rtn = iparse_header_type2_parse();
        break;

    default:
        rtn = RC_ERROR_FILE_FORMAT;
        break;
    }

    if (rtn != RC_SUCCESS)
    {
        m_isParsePassed = false;
    }
    else
    {
        m_isParsePassed = true;
    }

    return rtn;
}

bool iparse_is_parse_passed(void)
{
    return m_isParsePassed;
}

retcode_t iparse_get_image_data(uint32_t off_addr, uint8_t *data, uint32_t len)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;    

    if (m_imageData != NULL)
    {
        if (off_addr + len > m_imageDataLen)
        {
            return RC_ERROR_OUT_OF_RANGE;
        }
        memcpy(data, m_imageData + off_addr, len);

        return RC_SUCCESS;
    }else
    {
        return RC_ERROR_FILE_FORMAT;
    }
}

retcode_t iparse_get_image_data_len(uint32_t *iDLen)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    *iDLen = m_imageDataLen;

    return RC_SUCCESS;
}

retcode_t iparse_get_image_header_len(uint16_t *iHLen)
{
    
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_1:
        *iHLen = IMAGE_HEADER_TYPE_1_SIZE;
        return RC_SUCCESS;

    case IMAGE_HEADER_TYPE_2:
        *iHLen = IMAGE_HEADER_TYPE_2_SIZE;
        return RC_SUCCESS;

    default:
        *iHLen = 0;
        return RC_ERROR_FILE_FORMAT;
    }
}

retcode_t iparse_get_image_header_type(uint16_t *iHType)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    *iHType = m_iHType;

    return RC_SUCCESS;
}

retcode_t iparse_get_image_download_channel(uint8_t *iDChn)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_1:
        *iDChn = BE_LE_CONVERT_16(m_imageHeader->u.type1.flag.all) & IHTYPE1_FLAG_IMAGE_TYPE_MASK;
        break;

    case IMAGE_HEADER_TYPE_2:
        *iDChn = BE_LE_CONVERT_16(m_imageHeader->u.type2.flag.all) & IHTYPE2_FLAG_IMAGE_TYPE_MASK;
        break;

    default:
        *iDChn = 0;
        return RC_ERROR_FILE_FORMAT;
    }

    if (*iDChn >= IMAGE_DOWNLOAD_CHN_MAX)
    {
        *iDChn = 0;
        return RC_ERROR_FILE_FORMAT;
    }

    return RC_SUCCESS;
}

retcode_t iparse_get_image_type(int16_t *iDType)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_1:
        *iDType = IMAGE_TYPE_FPGA_FIRM;
        break;

    case IMAGE_HEADER_TYPE_2:
        *iDType = BE_LE_CONVERT_16(m_imageHeader->u.type2.iDType);
        break;

    default:
        *iDType = 0;
        return RC_ERROR_FILE_FORMAT;
    }

    if (*iDType >= IMAGE_TYPE_MAX)
    {
        *iDType = 0;
        return RC_ERROR_FILE_FORMAT;
    }

    return RC_SUCCESS;
}

retcode_t iparse_get_image_subtype(int16_t *iDSubtype)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_1:
        *iDSubtype = IMAGE_STYPE_UNDIVIDED;
        break;

    case IMAGE_HEADER_TYPE_2:
        {
            *iDSubtype = BE_LE_CONVERT_16(m_imageHeader->u.type2.iDSubtype);
            int16_t iDType = BE_LE_CONVERT_16(m_imageHeader->u.type2.iDType);
            if ((iDType == IMAGE_TYPE_FPGA_FIRM && *iDSubtype >= IMAGE_STYPE_FPGA_MAX) || \
                (iDType == IMAGE_TYPE_DSP_FIRM && *iDSubtype >= IMAGE_STYPE_DSP_MAX) || \
                (iDType >= IMAGE_TYPE_MAX))
            {
                *iDSubtype = 0;
                return RC_ERROR_FILE_FORMAT;
            }
        }
        break;

    default:
        *iDSubtype = 0;
        return RC_ERROR_FILE_FORMAT;
    }

    return RC_SUCCESS;
}

retcode_t iparse_get_dev_check_code(uint32_t *dCCode)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_1:
        *dCCode = BE_LE_CONVERT_32(m_imageHeader->u.type1.devCheckCode);
        return RC_SUCCESS;

    case IMAGE_HEADER_TYPE_2:
        *dCCode = BE_LE_CONVERT_32(m_imageHeader->u.type2.devCheckCode);
        return RC_SUCCESS;

    default:
        *dCCode = 0;
        return RC_ERROR_FILE_FORMAT;
    }
}

retcode_t iparse_get_iDCheckCode(int16_t *dCCode)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_1:
        *dCCode = BE_LE_CONVERT_16(m_imageHeader->u.type1.iDCheckCode);
        return RC_SUCCESS;

    case IMAGE_HEADER_TYPE_2:
        *dCCode = BE_LE_CONVERT_16(m_imageHeader->u.type2.iDCheckCode);
        return RC_SUCCESS;

    default:
        *dCCode = 0;
        return RC_ERROR_FILE_FORMAT;
    }

}
retcode_t iparse_get_iHCheckCode(int16_t *dCCode)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_1:
        *dCCode = BE_LE_CONVERT_16(m_imageHeader->u.type1.iHCheckCode);
        return RC_SUCCESS;

    case IMAGE_HEADER_TYPE_2:
        *dCCode = BE_LE_CONVERT_16(m_imageHeader->u.type2.iHCheckCode);
        return RC_SUCCESS;

    default:
        *dCCode = 0;
        return RC_ERROR_FILE_FORMAT;
    }

}

retcode_t iparse_get_storage_addr(uint32_t *strgAddr)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_1:
        *strgAddr = BE_LE_CONVERT_32(m_imageHeader->u.type1.storageAddr);
        return RC_SUCCESS;

    case IMAGE_HEADER_TYPE_2:
        *strgAddr = BE_LE_CONVERT_32(m_imageHeader->u.type2.storageAddr);
        return RC_SUCCESS;

    default:
        *strgAddr = 0;
        return RC_ERROR_FILE_FORMAT;
    }
}

retcode_t iparse_get_load_addr(uint32_t *loadAddr)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_1:
        *loadAddr = 0x00000000U;
        return RC_SUCCESS;

    case IMAGE_HEADER_TYPE_2:
        *loadAddr = BE_LE_CONVERT_32(m_imageHeader->u.type2.loadAddr);
        return RC_SUCCESS;

    default:
        *loadAddr = 0x00000000U;
        return RC_ERROR_FILE_FORMAT;
    }
  
  
}

retcode_t iparse_get_entry_addr(uint32_t *entryAddr)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_1:
        *entryAddr = 0x00000000U;
        return RC_SUCCESS;

    case IMAGE_HEADER_TYPE_2:
        *entryAddr = BE_LE_CONVERT_32(m_imageHeader->u.type2.entryAddr);
        return RC_SUCCESS;

    default:
        *entryAddr = 0x00000000U;
        return RC_ERROR_FILE_FORMAT;
    }
  
}

retcode_t iparse_is_dcomp_mark(bool *isEn)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_2:
        *isEn = (BE_LE_CONVERT_16(m_imageHeader->u.type2.flag.all) & IHTYPE2_FLAG_DCOMP_MARK_MASK)? true : false;
        return RC_SUCCESS;

    default:
        *isEn = false;
        return RC_ERROR_FILE_FORMAT;
    }
}

retcode_t iparse_dcomp_mark_info(uint64_t *markData, uint32_t *markAddr)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_2:
        *markData = BE_LE_CONVERT_64(m_imageHeader->u.type2.dCompMarkData);
        *markAddr = BE_LE_CONVERT_32(m_imageHeader->u.type2.dCompMarkAddr);
        return RC_SUCCESS;

    default:
        *markData = 0;
        *markAddr = 0;
        return RC_ERROR_FILE_FORMAT;
    }
}

retcode_t iparse_is_download_header(bool *isEn)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_2:
        *isEn = (BE_LE_CONVERT_16(m_imageHeader->u.type2.flag.all) & IHTYPE2_FLAG_DOWNLOAD_HEADER_MASK)? true : false;
        return RC_SUCCESS;

    default:
        *isEn = 0;
        return RC_ERROR_FILE_FORMAT;
    }
}

retcode_t iparse_is_download_data_len(bool *isEn)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_2:
        *isEn = (BE_LE_CONVERT_16(m_imageHeader->u.type2.flag.all) & IHTYPE2_FLAG_DOWNLOAD_DLEN_MASK) ? true : false;
        return RC_SUCCESS;

    default:
        *isEn = 0;
        return RC_ERROR_FILE_FORMAT;
    }
}

retcode_t iparse_get_earse_bunit_size(uint32_t *bUSize)
{
    if (m_isParsePassed == false)
        return RC_ERROR_FILE_FORMAT;

    switch (m_iHType)
    {
    case IMAGE_HEADER_TYPE_2:
        *bUSize = BE_LE_CONVERT_32(m_imageHeader->u.type2.earseBUnitSize);
        return RC_SUCCESS;

    default:
        *bUSize = 0;
        return RC_ERROR_FILE_FORMAT;
    }
}
