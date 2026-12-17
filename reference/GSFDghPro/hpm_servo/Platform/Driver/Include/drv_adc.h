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

//模拟量采样ADC实例(每轴一个ADC:同一引脚同时接到两个ADC且通道号相同,按轴分配,见UM第19章引脚表)
#define ADC_AXIS0_BASE	HPM_ADC2	//轴0:模拟量指令+母线电压/温度
#define ADC_AXIS1_BASE	HPM_ADC3	//轴1:模拟量指令+母线电压/温度

//轴0采样通道(ADC2)
#define ADC_AXIS0_AIN1_CH	(11U)	//轴0模拟量指令1(PF19)
#define ADC_AXIS0_AIN2_CH	(12U)	//轴0模拟量指令2(PF17)
#define ADC_AXIS0_VDC_CH	(3U)	//轴0母线电压(PF20)
#define ADC_AXIS0_NTC_CH	(7U)	//轴0电机温度(PF31)
#define ADC_AXIS0_TTC_CH	(4U)	//轴0IGBT温度(PF29)

//轴1采样通道(ADC3)
#define ADC_AXIS1_AIN1_CH	(10U)	//轴1模拟量指令1(PF24)
#define ADC_AXIS1_AIN2_CH	(8U)	//轴1模拟量指令2(PF16)
#define ADC_AXIS1_VDC_CH	(13U)	//轴1母线电压(PF18)
#define ADC_AXIS1_NTC_CH	(0U)	//轴1电机温度(PF27)
#define ADC_AXIS1_TTC_CH	(9U)	//轴1IGBT温度(PF25)


#define ADC_TRGM0   HPM_TRGM0

//事件链接(PD05每个上升沿两路输出:两轴序列队列各连续转完整16槽(一轮);纯序列拓扑,不与抢占队列同沿共存)
#define ADC_TRIGMUX_INPUT_0     HPM_TRGM0_INPUT_SRC_TRGM0_P05
#define ADC_TRIGMUX_OUTPUT_NUM1 TRGM_TRGOCFG_ADC2_STRGI	//轴0序列队列
#define ADC_TRIGMUX_OUTPUT_NUM2 TRGM_TRGOCFG_ADC3_STRGI	//轴1序列队列

//序列队列:AIN1/AIN2/VDC各连采4次,NTC/TTC各连采2次,共16槽(CONT_EN=1:一次触发~4.5µs连续转完整轮)
//新鲜度检测用SEQ_CMPT轮询+轮次计数(见_read);cycle_bit为1bit翻转,cont_en=1下回卷率=触发率16kHz,
//为读取率整数倍时混叠致翻转检测永久失效(2026-10-22 FAE定位),弃用
#define ADC_SEQ_LEN	(16U)

//队列转换长度(指令/母线电压通道连续转换4次过采样)
#define ADC_TRG_LEN	(4U)

//温度通道连续转换次数(槽位不足,NTC/TTC各2次过采样)
#define ADC_MON_SHORT_LEN	(2U)

//每轴采样通道数(顺序:AIN1,AIN2,VDC,NTC,TTC)
#define ADC_AXIS_CH_NUM	(5U)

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


//通道块映射:设备某通道在序列DMA缓冲中的(起始槽,槽长)
typedef struct drv_adc_blk
{

	uint8_t start;
	uint8_t len;

}drv_adc_blk_t;



typedef struct drv_adc_data
{

	ADC16_Type * base;
	adc16_pmt_dma_data_t *data;	//序列DMA数据(result[15:0]/cycle_bit[31]位域兼容借用PMT类型)
	const drv_adc_blk_t *blk;	//本设备各通道的(起始槽,槽长)映射表
	volatile int32_t last_data[ADC_SOC_MAX_TRIG_CH_LEN];
	volatile uint32_t last_round[ADC_SOC_MAX_TRIG_CH_LEN];	//各通道已处理到的轮次(配合SEQ_CMPT轮询)

}drv_adc_data_t;

int16_t drv_adc_init(void);

#ifdef __cplusplus
}
#endif

#endif
