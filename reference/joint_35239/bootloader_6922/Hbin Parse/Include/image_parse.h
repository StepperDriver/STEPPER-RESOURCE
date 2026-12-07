#ifndef __IMAGE_PARSE_H__
#define __IMAGE_PARSE_H__

#include "result_val_def.h"
#include <stdint.h>
#include <stdbool.h>

#define REMARK_INFO_FSIZE       128

enum
{
    IMAGE_HEADER_TYPE_1 = 1,
    IMAGE_HEADER_TYPE_2,
    IMAGE_HEADER_TYPE_MAX
};

enum
{
    IMAGE_DOWNLOAD_CHN_FPGA = 0,
    IMAGE_DOWNLOAD_CHN_DSP,
    IMAGE_DOWNLOAD_CHN_MAX
};

enum
{
    IMAGE_TYPE_FPGA_FIRM = 0,
    IMAGE_TYPE_DSP_FIRM  = 1,
    IMAGE_TYPE_MAX
};

enum
{
    IMAGE_STYPE_UNDIVIDED               = 0x0000,

    IMAGE_STYPE_FPGA_MAINBOARD          = 0x0001,
    IMAGE_STYPE_FPGA_SUBBOARD           = 0x0002,
    IMAGE_STYPE_FPGA_MAX,

    IMAGE_STYPE_DSP_ALT_CV_SPL          = 0x0001,
    IMAGE_STYPE_DSP_ALT_CV_CR0          = 0x0002,
    IMAGE_STYPE_DSP_ALT_CV_CR1          = 0x0003,
    IMAGE_STYPE_DSP_ALT_CV_CR1RSTBT     = 0x0004,
    IMAGE_STYPE_DSP_HC_F4A0_BOOTLOAD    = 0x0005,
    IMAGE_STYPE_DSP_HC_F4A0_BACKUP      = 0x0006,
    IMAGE_STYPE_DSP_HC_F4A0_OFFICIAL    = 0x0007,
    IMAGE_STYPE_DSP_RNSS_T1_DUAL        = 0x0008,
    IMAGE_STYPE_DSP_MAX,
};

#pragma pack(2)

typedef struct IHType1FlagBit
{
    int16_t dChn          : 2;
    int16_t rsv           : 14;
}tIHType1FlagBit;

typedef union IHType1Flag
{
    tIHType1FlagBit bit;
    int16_t all;
}tIHType1Flag;

typedef struct ImageHeaderType1
{
    tIHType1Flag flag;
    uint32_t devCheckCode;
    uint32_t storageAddr;
    uint32_t iDLen;
    int16_t iDCheckCode;  //小端存储
    int8_t remarkInfo[REMARK_INFO_FSIZE];
    int16_t iHCheckCode;  //小端存储
}tImageHeaderType1;


typedef struct IHType2FlagBit
{
    int16_t dChn          : 2;
    int16_t dCompMark     : 1;
    int16_t dHeader       : 1;
    int16_t dDLen         : 1;
    int16_t rsv           : 11;
}tIHType2FlagBit;

typedef union IHType2Flag
{
    tIHType2FlagBit bit;
    int16_t all;
}tIHType2Flag;

typedef struct ImageHeaderType2
{
    tIHType2Flag flag;
    int16_t iDType;
    int16_t iDSubtype;
    uint32_t iDLen;
    uint32_t createTimeStamp;
    uint32_t devCheckCode;
    uint32_t earseBUnitSize;

    uint32_t storageAddr;
    uint32_t loadAddr;
    uint32_t entryAddr;

    uint64_t dCompMarkData;
    uint32_t dCompMarkAddr;

    int16_t iDCheckCode;  //小端存储
    int8_t remarkInfo[REMARK_INFO_FSIZE];
    int16_t iHCheckCode;  //小端存储
}tImageHeaderType2;

typedef struct ImageHeader
{
    uint16_t iHType;
    union
    {
        tImageHeaderType1 type1;
        tImageHeaderType2 type2;
    }u;

}tImageHeader;

#pragma pack()

#define IMAGE_HEADER_TYPE_FIELD_SIZE            (2)
#define IMAGE_HEADER_TYPE_1_SIZE                (IMAGE_HEADER_TYPE_FIELD_SIZE + sizeof(tImageHeaderType1))
#define IMAGE_HEADER_TYPE_2_SIZE                (IMAGE_HEADER_TYPE_FIELD_SIZE + sizeof(tImageHeaderType2))

retcode_t iparse_init(void);
retcode_t iparse_start_parse(uint8_t *file_data);
bool iparse_is_parse_passed(void);
retcode_t iparse_get_image_data(uint32_t off_addr, uint8_t *data, uint32_t len);
retcode_t iparse_get_image_data_len(uint32_t *iDLen);
retcode_t iparse_get_image_header_len(uint16_t *iHLen);
retcode_t iparse_get_image_header_type(uint16_t *iHType);
retcode_t iparse_get_image_download_channel(uint8_t *iDChn);
retcode_t iparse_get_image_type(int16_t *iDType);
retcode_t iparse_get_image_subtype(int16_t *iDSubtype);
retcode_t iparse_get_dev_check_code(uint32_t *dCCode);
retcode_t iparse_get_storage_addr(uint32_t *strgAddr);
retcode_t iparse_get_iDCheckCode(int16_t *dCCode);
retcode_t iparse_get_iHCheckCode(int16_t *dCCode);
retcode_t iparse_get_load_addr(uint32_t *loadAddr);
retcode_t iparse_get_entry_addr(uint32_t *entryAddr);
retcode_t iparse_is_dcomp_mark(bool *isEn);
retcode_t iparse_dcomp_mark_info(uint64_t *markData, uint32_t *markAddr);
retcode_t iparse_is_download_header(bool *isEn);
retcode_t iparse_is_download_data_len(bool *isEn);
retcode_t iparse_get_earse_bunit_size(uint32_t *bUSize);

//FIXME:zhang.dechong 
retcode_t iparse_set_head_info(uint8_t *file_data);

#endif
