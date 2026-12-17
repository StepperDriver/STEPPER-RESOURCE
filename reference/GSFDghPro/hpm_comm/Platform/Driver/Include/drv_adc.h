#ifndef __DRV_ADC_H
#define __DRV_ADC_H

#include "hpm_common.h"
#include "hpm_adc16_drv.h"
#include "misc_basic.h"
#include "hpm_trgm_drv.h"
#include "hpm_interrupt.h"


#ifdef __cplusplus
extern "C" {
#endif

#define HALL_U_OUT		HPM_ADC0
#define HALL_V_OUT		HPM_ADC1
#define HALL_VBUS_AIN	HPM_ADC3

#define HALL_U_OUT_CH (7U)
#define HALL_V_OUT_CH (8U)

#define HALL_AIN_CH   (1U)	//模拟量输入
#define HALL_VDC_CH   (3U)	//母线电压: PF20 -> ADC3_IN03
#define HALL_VBT_CH   (5U)	//编码器电池


#define ADC_TRGM0   HPM_TRGM0
//#define ADC_TRGM1   HPM_TRGM1

#define ADC_TRIGMUX_INPUT_0  HPM_TRGM0_INPUT_SRC_PWM1_TRGO_0
#define ADC_TRIGMUX_INPUT_1  HPM_TRGM0_INPUT_SRC_PWM1_TRGO_1

#define ADC_TRIGMUX_OUTPUT_NUM0 TRGM_TRGOCFG_ADCX_PTRGI0A
#define ADC_TRIGMUX_OUTPUT_NUM1 TRGM_TRGOCFG_ADCX_PTRGI0B

#define ADC_TRG_GROUP0   ADC16_CONFIG_TRG0A
#define ADC_TRG_GROUP1   ADC16_CONFIG_TRG0B

#define ADC_HALL_U_OUT_LEN		(1U)
#define ADC_HALL_V_OUT_LEN		(1U)
#define ADC_HALL_VBUS_AIN_LEN	(3U)

#define ADC_TRIG_FLAG     adc16_event_trig_complete

//FIXME: if want to set others IRQ source
#define ADC_IRQ_BASE      HPM_ADC0
#define ADC_IRQn          IRQn_ADC0

typedef struct drv_adc_config
{

	ADC16_Type *adc_base;
	adc16_config_t adc16;

}drv_adc_config_t;

typedef struct drv_adc_channel_config
{

	ADC16_Type *adc_base;
	adc16_channel_config_t adc16_ch;

}drv_adc_channel_config_t;



typedef struct adc_pmt_config
{

	ADC16_Type *adc_base;
	adc16_pmt_config_t adc16_pmt;

}adc_pmt_config_t;


typedef struct drv_adc_data
{

	ADC16_Type * base;
	uint32_t channel;
	adc16_pmt_dma_data_t *data;

}drv_adc_data_t;

int16_t drv_adc_init(void);

#ifdef __cplusplus
}
#endif

#endif
