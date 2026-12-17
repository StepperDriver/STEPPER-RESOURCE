#ifndef __DRV_ENC_ICMU_H
#define __DRV_ENC_ICMU_H


#include "misc_basic.h"
#include "hpm_soc.h"
#include "hpm_clock_drv.h"
#include "drv_pwm.h"
#include "hpm_spi_drv.h"
//#include "hpm_trgm_drv.h"

#ifdef __cplusplus
extern "C" {
#endif

//ICMU heighest communcation frequency 10MHz
#define ICMU_SCLK_FREQ_MAX	(10000000UL)


#define ICMU_DMA_GET_POS	(0)


#if  ICMU_DMA_GET_POS

#define ICMU_DMA_LINKER_LENGTH (5)

#endif

typedef struct drv_encoder_data
{
	//encoder index
	uint8_t index;

	//SPI
	SPI_Type * spi_base;
	uint32_t spi_clock;
	clock_name_t spi_clock_name;
	uint8_t cs_index;
	spi_control_config_t spi_ctrl;

	//TRGM
	TRGM_Type * trgm_base;


	//PLB
	PLB_Type * plb_base;
	uint8_t    plb_channel;
	uint8_t    plb_table;
	uint8_t     plb_input0;
	uint8_t     plb_input1;
	uint8_t    plb_out;


	//QEI
	QEIV2_Type * qei_base;
	uint8_t      qei_in;
	uint32_t     resolution;
	uint8_t      res_shl;

	//gpio
	GPIO_Type * gpio_base;
	uint32_t ioc_index;
	uint32_t gpio_index;
	uint8_t  pin;

#if  ICMU_DMA_GET_POS
	//PWM
	PWMV2_Type * pwm_base;
	uint8_t cmp_src;
	pwm_dma_chn_t pwm_dma_chl;

	//TRG
	//TRGM_Type * trgm_base;
	uint8_t     trgm_dmareq_index;
	uint8_t     trgm_dmasrc_index;
	
	//DMA
	DMAV2_Type *dma_base;
	uint8_t dma_channel;
	uint8_t dma_src;

	DMAMUX_Type * dmamux_base;
#endif

}drv_encoder_data_t;






int16_t drv_enc_init(void);

#ifdef __cplusplus
}
#endif

#endif
