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
    HAL_ENC_TYPE_NONE  = 0,
	HAL_ENC_TYPE_ABZ   = 1,
	HAL_ENC_TYPE_BISSC = 2,

	HAL_ENC_TYPE_RSVD  = 0x8000,

}encoder_type_t;

typedef struct hal_encoder_config
{

	encoder_type_t enc_type;

	struct
	{
		uint32_t st_bits;	//recv single turn
	}ABZ;

	struct
	{
		uint32_t mt_bits;	//recv Multi Turn Value 
		uint32_t st_bits;	//recv Singal Turn Value
		uint32_t bd_rate;	//recv baud rate
	}BISSC;
	

}hal_encoder_config_t;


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
	int16_t(*get_status)(hal_encoder_t * const me,uint32_t *status);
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
int16_t hal_encoder_get_status(hal_device_t *m_device,uint32_t *status);

int16_t hal_encoder_operation(hal_device_t *m_device,uint8_t opcode,uint8_t* wdata,uint32_t *rdata);

#ifdef __cplusplus
}
#endif

#endif
