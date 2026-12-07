#ifndef __DRV_ENCODER_H
#define __DRV_ENCODER_H

#include "hpm_sei_drv.h"
#include "hal_encoder.h"
#include "hpm_clock_drv.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct drv_encdata
{
	//encoder index
	uint8_t index;
	hal_encoder_config_t config;
	TRGM_Type * trgm_base;

    //gpio for de a
	uint32_t dea_ioc_index;
	uint32_t dea_gpio_index;
	uint8_t  dea_pin;

    uint32_t deb_ioc_index;
	uint32_t deb_gpio_index;
	uint8_t  deb_pin;

    //
    uint8_t    idx_start;
    uint8_t    sei_cmd;

	///bissc
	SEI_Type * sei_base;
	uint8_t    sei_index;
	clock_name_t sei_clock_name;
	uint8_t    sei_data_ins;
	uint8_t    sei_data_mt;
	uint8_t    sei_data_st;
	uint8_t    sei_data_ew;
	uint8_t    sei_data_crc;
	uint8_t    sei_latch_idx0;
	uint8_t    sei_latch_idx1;
	//bissc for trgm
	uint8_t    sei_input0;
	uint8_t    sei_input1;
	uint8_t    sei_output0;
	uint8_t    sei_output1;

    //tamagawa
    uint8_t    sei_data_non;
	uint8_t    sei_data_tcf;
	uint8_t    sei_data_rcf;
	uint8_t    sei_data_rsf;
	uint8_t    sei_data_rabs;
	uint8_t    sei_data_renid;
    uint8_t    sei_data_rabm;
    uint8_t    sei_data_ralmc;
    uint8_t    sei_data_rcrc;

	//ABZ
	QEIV2_Type * qei_base;
	uint8_t      qei_in;
	//PLB for abz
	PLB_Type * plb_base;
	uint8_t    plb_channel;
	uint8_t    plb_table;
	uint8_t    plb_input0;
	uint8_t    plb_input1;
	uint8_t    plb_out;
	//gpio for abz fault
	GPIO_Type * gpio_base;
	uint32_t ioc_index;
	uint32_t gpio_index;
	uint8_t  pin;


}drv_encdata_t;



typedef enum drv_enc_channel
{
    DRV_ENC_CHN_A     = 0,
    DRV_ENC_CHN_B     = 1,

    DRV_ENC_CHN_RSVD  = 0xFF,

}drv_enc_channel_t;


typedef enum drv_enc_direction
{
    DRV_ENC_DIR_INPUT  = 0,
    DRV_ENC_DIR_OUTPUT = 1,

    DRV_ENC_DIR_RSVD   = 0xFF,

}drv_enc_direction_t;


#define TAMAGAWA_DATA_ID3 (0x1A)    //get abs abm
#define TAMAGAWA_DATA_ID7 (0xBA)    //clear all status
#define TAMAGAWA_DATA_IDC (0x62)    //clear multi-turns

#define NIKON_SEND_SINK_CODE (0x02)
#define NIKON_REV_SINK_CODE (0x04)
#define NIKON_CDF0 (0X0000)
#define NIKON_CDF8 (0X0040)
#define NIKON_CDF9 (0X0240)

#define ENDATA_CMD (0x07)


int16_t drv_encoder_init(void);







#ifdef __cplusplus
}
#endif

#endif