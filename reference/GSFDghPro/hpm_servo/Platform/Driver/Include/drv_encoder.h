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







int16_t drv_encoder_init(void);








#ifdef __cplusplus
}
#endif

#endif
