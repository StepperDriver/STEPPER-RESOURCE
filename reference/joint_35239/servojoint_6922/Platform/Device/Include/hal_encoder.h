/*****************************************************************
File:        hal_encoder.h
Summary:     encoder abstraction layer
Autor:       zhang.dechong
Date:        2024/8/28
Amendment record:
*****************************************************************/
#ifndef __HAL_ENCODER_H
#define __HAL_ENCODER_H

#include "hal_device.h"

#ifdef __cplusplus
extern "C" {
#endif


/**
 * IC-HAUS MU OPCODE
 */
#define IC_MU_OPCODE_ACTIVE			(0xB0)

#define IC_MU_OPCODE_SDAD_TRANS		(0xA6)

#define IC_MU_OPCODE_SDAD_STATUS	(0xF5)

#define IC_MU_OPCODE_READ_REG		(0x97)

#define IC_MU_OPCODE_WRITE_REG		(0xD2)

#define IC_MU_OPCODE_REG_SD			(0xAD)

/**
 * IC-HAUS MU STATUS MASK
 */
#define IC_MU_STATUS_MASK_VALID		(0x01)

#define IC_MU_STATUS_MASK_BUSY		(0x02)

#define IC_MU_STATUS_MASK_FAIL		(0x04)

#define IC_MU_STATUS_MASK_DIAMISS	(0x08)

#define IC_MU_STATUS_MASK_ERROR		(0x80)

typedef enum encoder_type
{

    HAL_ENC_TYPE_NONE       = 0,
	HAL_ENC_TYPE_ABZ        = 1,
	HAL_ENC_TYPE_BISSC      = 2,
    HAL_ENC_TYPE_TAMAGAWA   = 3,
    HAL_ENC_TYPE_SSI        = 4,
    HAL_ENC_TYPE_NIKON      = 5,
    HAL_ENC_TYPE_ENDATA2X   = 6,

	HAL_ENC_TYPE_RSVD  = 0x8000,

}encoder_type_t;

typedef struct hal_encoder_config
{

	encoder_type_t enc_type;

    //inc
	struct
	{

		uint32_t st_bits;	//recv single turn

	}ABZ;

    //sync
	struct
	{

		uint32_t mt_bits;	//recv Multi Turn Value 
		uint32_t st_bits;	//recv Singal Turn Value
		uint32_t bd_rate;	//recv baud rate

	}BISSC;
	
    //async
	struct
	{

		uint32_t mt_bits;	//recv Multi Turn Value 
		uint32_t st_bits;	//recv Singal Turn Value
        uint32_t bd_rate;	//recv baud rate

	}TAMAGAWA;

}hal_encoder_config_t;


typedef struct hal_enc_status
{
    union
    {
        struct
        {
            uint16_t ALM  : 1;
            uint16_t ERR  : 1;
            uint16_t ZCAP : 1;

            uint16_t      : 15;
        }bits;
        uint16_t all;
    }sts;

    union
    {
        struct
        {
            uint16_t BAT_ERR : 1;   // Battery error
            uint16_t BAT_ALM : 1;   // Battery alarm
            uint16_t POS     : 1;   // position error
            uint16_t MTUD    : 1;   // Multi-turn error

            uint16_t COUT    : 1;   // count error
            uint16_t OS      : 1;   // over speed
            uint16_t OT      : 1;   // over temperature
            uint16_t FAS     : 1;   // Full absolute status

            uint16_t OF      : 1;   // count overflow
            uint16_t MEM     : 1;   // memory error
            uint16_t MEM_BSY : 1;   // memory busy
            uint16_t ST	     : 1;   // ST error

            uint16_t BUSY_F	 : 1;   // busy flag
            uint16_t rsvd	 : 3;   // rsvd

        }bits;
        uint16_t all;
    }err;

}hal_enc_status_t;


typedef struct hal_encoder
{
    hal_device_t base;
    
    const struct hal_encoder_ops *ops;
  
}hal_encoder_t;
  
typedef struct hal_encoder_ops
{
	int16_t (*config)(hal_encoder_t * const me,hal_encoder_config_t *cfg);
	int16_t(*get_multi_pos)(hal_encoder_t * const me,uint32_t *pos);
	int16_t(*get_single_pos)(hal_encoder_t * const me,uint32_t *pos);
	int16_t(*set_pos)(hal_encoder_t * const me,uint32_t *pos);
	int16_t(*get_status)(hal_encoder_t * const me,hal_enc_status_t *m_status);
    int16_t(*clear_status)(hal_encoder_t * const me,hal_enc_status_t *m_status);
	//spi read write
	int16_t(*wr)(hal_encoder_t *const me,const uint8_t *wbuf,uint32_t wlen,uint8_t *rbuf,uint32_t rlen);


}hal_encoder_ops_t;


int16_t hal_enc_register(hal_encoder_t * const me, const char *name,
                        const hal_encoder_ops_t *ops, void *driver_data);

//setting inetrface--
int16_t hal_encoder_config(hal_device_t *m_device,hal_encoder_config_t *cfg);
int16_t hal_encoder_set_pos(hal_device_t *m_device,uint32_t *pos);


//int16_t hal_encoder_get_pos(hal_device_t *m_device,uint32_t *pos);
int16_t hal_encoder_get_multi_pos(hal_device_t *m_device,uint32_t *pos);
int16_t hal_encoder_get_single_pos(hal_device_t *m_device,uint32_t *pos);
int16_t hal_encoder_get_status(hal_device_t *m_device,hal_enc_status_t *m_status);
int16_t hal_encoder_clear_status(hal_device_t *m_device,hal_enc_status_t *m_status);

int16_t hal_encoder_operation(hal_device_t *m_device,uint8_t opcode,uint8_t* wdata,uint32_t *rdata);

#ifdef __cplusplus
}
#endif

#endif