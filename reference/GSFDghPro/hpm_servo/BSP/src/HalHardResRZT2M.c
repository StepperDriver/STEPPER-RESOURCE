#include	"DspCpu.h"


#include    "PrmMacroDef.h"
#include	"VirFloatMath.h"
#include	"HalResource.h"
#include	"HalHardResRZT2M.h"
#include	"SevObjMang.h"
#include	"SevTaskSched.h"
#include 	"rn_com.h"

#include        "shm_io.h"
#include        "ecatCia402.h"
#include        "gs_device_port.h"

#include "hal_interface.h"
#include "gs_ph_res.h"

//**********************************************************************************************************
int16		HalGetAlarmIOInf(Uint16 * m_inf, int16	n_axis)										// include in BSP application procedure
{
  	Uint16		utmp, utmp1, utmp2;

  	if (n_axis == 0)
	{
	  	utmp1 		=	*pFPGA_POWER_ALM_AXIS0;

		utmp2		=	*pFPGA_POWER_ALM_AXIS0;
	}
	else
	{
	  	utmp1 		=	*pFPGA_POWER_ALM_AXIS1;

	  	utmp2 		=	*pFPGA_POWER_ALM_AXIS1;
	}

  	*m_inf			=	utmp1;

	if (utmp1 != utmp2)
	{
	  	return		FALSE;
	}
	else
	{
		return		TRUE;
	}
}

//**********************************************************************************************************
int16		HalGetEncAlarmInf(Uint16 * m_inf, int16	n_axis)
{
  	Uint16		utmp;

    if (n_axis == 0)
	{
	 	utmp	=	*pFPGA_ALM_STS_ENCD0;
	}
	else
	{
	  	utmp	=	*pFPGA_ALM_STS_ENCD1;
	}

	*m_inf		=	utmp;

  	return		TRUE;
}
//**********************************************************************************************************
int16		HalGetAbsEncStas(Uint16 * m_sts, int16	n_axis)
{
   	Uint16		utmp;

    if (n_axis == 0)
	{
	 	utmp	=	*pFPGA_CFG_ENCD0;
	}
	else
	{
	  	utmp	=	*pFPGA_CFG_ENCD1;
	}

	*m_sts		=	utmp;
  	return		TRUE;
}



int16	HalGetSecAbsEncStas(Uint16 * m_sts, int16 n_axis)
{
   	Uint16		utmp;

    if (n_axis == 0)
	{
	 	utmp	=	*pFPGA_CFG_ENCD0_SEC;
	}
	else
	{
	  	utmp	=	*pFPGA_CFG_ENCD1_SEC;
	}

	*m_sts		=	utmp;
  	return		TRUE;
}


//**********************************************************************************************************
int16     	HalGetSecEncPosValue(int32 * m_pos, Uint16 n_axis)
{
  	Uint32	utmp;

  	if (n_axis == 0)
	{
	  	utmp			=	(Uint32)(*(pFPGA_ABS_ENCD0_SEC + 1)) << 16;
		utmp			=	utmp + (*pFPGA_ABS_ENCD0_SEC);
		*m_pos			=	utmp;
	}
	else
	{
	  	utmp			=	(Uint32)(*(pFPGA_ABS_ENCD1_SEC + 1)) << 16;
		utmp			=	utmp + (*pFPGA_ABS_ENCD1_SEC);
		*m_pos			=	utmp;
	}

  	return		TRUE;
}

int16		HalGetAuxEncStas(Uint16 * m_sts, int16	n_axis)
{
   	Uint16		utmp;

    if (n_axis == 0)
	{
	 	utmp	=	*pFPGA_CFG_ENCD0_SEC;
	}
	else
	{
	  	utmp	=	*pFPGA_CFG_ENCD1_SEC;
	}

	*m_sts		=	utmp;

  	return		TRUE;
}

//**********************************************************************************************************
int16		HalGetCurrSensorValue(int16 * m_ia, int16 * m_ib, int16 * m_ic, int16 n_axis)		// include in BSP application procedure
{
 	if (n_axis == 0)
	{
	  *m_ia		=	*(pFPGA_CURR_ADC_IU_AXIS0);
	  *m_ib		=	*(pFPGA_CURR_ADC_IV_AXIS0);
	  *m_ic 	= 	*(pFPGA_CURR_ADC_IW_AXIS0);
	}
	else
	{
	  *m_ia		=	*(pFPGA_CURR_ADC_IU_AXIS1);
	  *m_ib		=	*(pFPGA_CURR_ADC_IV_AXIS1);
	  *m_ic 	= 	*(pFPGA_CURR_ADC_IW_AXIS1);
	}

 	return	TRUE;
}
//**********************************************************************************************************
// adc input channel read function & bind table define
typedef	int16	(*tAdcChReadFunc)(void * m_ctx);                                            // adc channel read function type | m_ctx = channel context (fpga register address / mcu channel descriptor)

typedef	struct	adc_ch_bind
{
	tAdcChReadFunc		read;                                                               // adc channel read function
	void			*	ctx;                                                                // adc channel context
}ADC_CH_BIND;
//**********************************************************************************************************
// adc input source select bit define (bit layout follow servo analog sample source select spec)
typedef	struct	adc_in_sel_bits
{
	Uint16		VDC_SEL		:	2;                                                          // [1:0] dc bus voltage source
	Uint16		MOT_SEL		:	2;                                                          // [3:2] motor temperature source
	Uint16		IGBT_SEL	:	2;                                                          // [5:4] igbt temperature source
	Uint16		CMD_SEL		:	3;                                                          // [8:6] analog cmd input channel
	Uint16		PRE_SEL		:	3;                                                          // [11:9] pressure feedback channel
	Uint16		LIMIT_SEL	:	3;                                                          // [14:12] analog limit channel select
	Uint16		rsvd		:	1;                                                          // [15] reserved
}ADC_IN_SEL_BITS;

typedef	union
{
	Uint16					all;
	ADC_IN_SEL_BITS			bit;
}tAdcInputSel;

//**********************************************************************************************************
typedef	enum
{
	ADC_IN_SRC_EXT		=	0,                                                              // external sample unit (fpga) | default
	ADC_IN_SRC_MCU		=	1                                                               // mcu internal adc
}tAdcInSrcSel;                                                                              // monitor signal source select (vdc/mot/igbt)

typedef	enum
{
	ADC_IN_AI_EXT_AI1	=	0,                                                              // external sample unit ai1 | default
	ADC_IN_AI_EXT_AI2	=	1,                                                              // external sample unit ai2
	ADC_IN_AI_MCU_AI1	=	2,                                                              // mcu internal adc ai1
	ADC_IN_AI_MCU_AI2	=	3                                                               // mcu internal adc ai2
}tAdcInAiSel;                                                                               // analog input pool channel select (cmd/pre)

//**********************************************************************************************************
// MCU adc channel descriptor | slot & device pass in by descriptor, not hard code in read function
typedef	struct	mcu_adc_ch_desc
{
	void		*	dev;                                                                    // MCU adc device handle
	Uint16			slot;                                                                   // MCU adc sample sequence slot
}MCU_ADC_CH_DESC;
//**********************************************************************************************************
static	int16	HalReadFpgaAdcCh(void * m_ctx)                                              // read adc channel from external sample unit (fpga register)
{
	return	*(vUint16 *)(m_ctx);
}
//**********************************************************************************************************
static	int16	HalReadNullAdcCh(void * m_ctx)                                              // channel not bind (reserved value)
{
	return	0;
}
//**********************************************************************************************************
// MCU internal ADC channel read function | m_ctx = MCU_ADC_CH_DESC pointer
static	int16	HalReadMcuAdcMonCh(void * m_ctx)                                            // monitor channel (VDC/IGBT/MOT) | format: adc_data >> 1
{
	MCU_ADC_CH_DESC	*	ch		=	(MCU_ADC_CH_DESC *)m_ctx;
	int32_t			adc_data	=	0;

	hal_adc_read((hal_device_t *)ch->dev, ch->slot, &adc_data);

	return	(int16)(adc_data >> 1);
}
//**********************************************************************************************************
// MCU internal ADC channel read function | m_ctx = MCU_ADC_CH_DESC pointer
static	int16	HalReadMcuAdcAiCh(void * m_ctx)                                             // analog input pool channel (AI1/AI2) | format: adc_data - 32768
{
	MCU_ADC_CH_DESC	*	ch		=	(MCU_ADC_CH_DESC *)m_ctx;
	int32_t			adc_data	=	0;

	hal_adc_read((hal_device_t *)ch->dev, ch->slot, &adc_data);

	return	(int16)(adc_data - 32768);
}
//**********************************************************************************************************
// adc input channel bind table | static default = adc_in_sel 0x0000 (all signal from external sample unit)
static	ADC_CH_BIND	s_adc_bind_vdc[2]	=                                                   // dc bus voltage channel bind
{
	{HalReadFpgaAdcCh, (void *)pFPGA_ADC_UDC_AXIS0},                                        // axis0 external sample unit
	{HalReadFpgaAdcCh, (void *)pFPGA_ADC_UDC_AXIS1},                                        // axis1 external sample unit
};
static	ADC_CH_BIND	s_adc_bind_igbt[2]	=                                                   // igbt temperature channel bind
{
	{HalReadFpgaAdcCh, (void *)pFPGA_ADC_IGBT_AXIS0},                                       // axis0 external sample unit
	{HalReadFpgaAdcCh, (void *)pFPGA_ADC_IGBT_AXIS1},                                       // axis1 external sample unit
};
static	ADC_CH_BIND	s_adc_bind_mot[2]	=                                                   // motor temperature channel bind
{
	{HalReadFpgaAdcCh, (void *)pFPGA_ADC_NTC_AXIS0},                                        // axis0 external sample unit
	{HalReadFpgaAdcCh, (void *)pFPGA_ADC_NTC_AXIS1},                                        // axis1 external sample unit
};
static	ADC_CH_BIND	s_adc_bind_cmd[2]	=                                                   // analog cmd input channel bind
{
	{HalReadFpgaAdcCh, (void *)pFPGA_EX_CMD_ADC_AXIS0},                                     // axis0 external sample unit AI1
	{HalReadFpgaAdcCh, (void *)pFPGA_EX_CMD_ADC_AXIS1},                                     // axis1 external sample unit AI1
};
static	ADC_CH_BIND	s_adc_bind_pre[2]	=                                                   // pressure feedback channel bind
{
	{HalReadFpgaAdcCh, (void *)pFPGA_EX_CMD_ADC_AXIS0},                                     // axis0 external sample unit AI1
	{HalReadFpgaAdcCh, (void *)pFPGA_EX_CMD_ADC_AXIS1},                                     // axis1 external sample unit AI1
};
static	ADC_CH_BIND	s_adc_bind_limit[2]	=                                                   // analog limit input channel bind (vadc_in2)
{
	{HalReadFpgaAdcCh, (void *)pFPGA_CHANNEL2_ADC_AXIS0},                                     // axis0 external sample unit AI2
	{HalReadFpgaAdcCh, (void *)pFPGA_CHANNEL2_ADC_AXIS1},                                     // axis1 external sample unit AI2
};
//**********************************************************************************************************
// monitor channel id (fpga register & MCU descriptor table index)
typedef	enum	adc_mon_ch_id
{
	ADC_MON_CH_VDC		=	0,                                                              // dc bus voltage
	ADC_MON_CH_IGBT		=	1,                                                              // igbt temperature
	ADC_MON_CH_MOT		=	2,                                                              // motor temperature
}tAdcMonChId;
//**********************************************************************************************************
// adc channel fpga register table | index [ch][n_axis]: row = channel id, column 0/1 = axis0/axis1
static	void	*	s_fpga_mon_reg[3][2]	=                                               // monitor channel fpga register (per signal per axis)
{
	{(void *)pFPGA_ADC_UDC_AXIS0,	(void *)pFPGA_ADC_UDC_AXIS1},                           // ADC_MON_CH_VDC
	{(void *)pFPGA_ADC_IGBT_AXIS0,	(void *)pFPGA_ADC_IGBT_AXIS1},                          // ADC_MON_CH_IGBT
	{(void *)pFPGA_ADC_NTC_AXIS0,	(void *)pFPGA_ADC_NTC_AXIS1},                           // ADC_MON_CH_MOT
};
static	void	*	s_fpga_ai_reg[2][2]	=                                                   // analog input pool fpga register (per source per axis)
{
	{(void *)pFPGA_EX_CMD_ADC_AXIS0,		(void *)pFPGA_EX_CMD_ADC_AXIS1},                // ADC_IN_AI_EXT_AI1
	{(void *)pFPGA_CHANNEL2_ADC_AXIS0,		(void *)pFPGA_CHANNEL2_ADC_AXIS1},              // ADC_IN_AI_EXT_AI2
};
//**********************************************************************************************************
// MCU adc channel descriptor table | slot fixed here, device fill in HalSetAdcInputSel (from interface device group)
// index [ch][n_axis]: row = channel id, column 0/1 = axis0/axis1
static	MCU_ADC_CH_DESC	s_mcu_desc_mon[3][2]	=                                           // monitor channel descriptor (per signal per axis)
{
	{{0, HAL_ADC_VDC_SLOT}, {0, HAL_ADC_VDC_SLOT}},                                         // ADC_MON_CH_VDC
	{{0, HAL_ADC_TTC_SLOT}, {0, HAL_ADC_TTC_SLOT}},                                         // ADC_MON_CH_IGBT
	{{0, HAL_ADC_NTC_SLOT}, {0, HAL_ADC_NTC_SLOT}},                                         // ADC_MON_CH_MOT
};
static	MCU_ADC_CH_DESC	s_mcu_desc_ai[2][2]	=                                               // analog input pool descriptor (per source per axis)
{
	{{0, HAL_ADC_AIN1_SLOT}, {0, HAL_ADC_AIN1_SLOT}},                                       // ADC_IN_AI_MCU_AI1
	{{0, HAL_ADC_AIN2_SLOT}, {0, HAL_ADC_AIN2_SLOT}},                                       // ADC_IN_AI_MCU_AI2
};
//**********************************************************************************************************
static	void	HalBindAdcMonCh(ADC_CH_BIND * m_bind, Uint16 m_src_sel, Uint16 m_ch, int16 n_axis)	// bind monitor channel (VDC/MOT/IGBT source 2 select 1, fpga reg & mcu desc look up by ch/axis inside)
{
	if (m_src_sel == ADC_IN_SRC_MCU)
	{
		m_bind->read	=	HalReadMcuAdcMonCh;                                             // mon format read function (slot & device in descriptor)
		m_bind->ctx		=	&s_mcu_desc_mon[m_ch][n_axis];
	}
	else
	{
		m_bind->read	=	HalReadFpgaAdcCh;
		m_bind->ctx		=	s_fpga_mon_reg[m_ch][n_axis];
	}
}
//**********************************************************************************************************
static	void	HalBindAdcAiCh(ADC_CH_BIND * m_bind, Uint16 m_ai_sel, int16 n_axis)         // bind analog input pool channel (CMD/PRE pool 4 select 1, fpga reg & mcu desc look up by axis inside)
{
	switch (m_ai_sel)
	{
		case 	ADC_IN_AI_EXT_AI1:                                                          // external sample unit AI1
		case 	ADC_IN_AI_EXT_AI2:                                                          // external sample unit AI2 (table index = m_ai_sel)
		{
			m_bind->read	=	HalReadFpgaAdcCh;
			m_bind->ctx		=	s_fpga_ai_reg[m_ai_sel][n_axis];
		  	break;
		}
		case 	ADC_IN_AI_MCU_AI1:                                                          // MCU ADC AI1
		case 	ADC_IN_AI_MCU_AI2:                                                          // MCU ADC AI2 (table index = m_ai_sel - ADC_IN_AI_MCU_AI1)
		{
			m_bind->read	=	HalReadMcuAdcAiCh;                                          // ai format read function (slot & device in descriptor)
			m_bind->ctx		=	&s_mcu_desc_ai[m_ai_sel - ADC_IN_AI_MCU_AI1][n_axis];
		  	break;
		}
		default:                                                                            // reserved value
		{
			m_bind->read	=	HalReadNullAdcCh;
			m_bind->ctx		=	0;
		  	break;
		}
	}
}
//**********************************************************************************************************
int16		HalSetAdcInputSel(Uint16 m_sel, int16 n_axis)                                   // include in BSP application procedure (set adc input source select)
{
	tAdcInputSel	sel;

	if ((n_axis == 0) || (n_axis == 1))
	{
                                                                                            // fill mcu adc descriptor device (from interface device group, ai device per axis)
		s_mcu_desc_mon[ADC_MON_CH_VDC][0].dev	=	(void *)gdev_group.p_adc_mon0;          // axis0 monitor adc device
		s_mcu_desc_mon[ADC_MON_CH_VDC][1].dev	=	(void *)gdev_group.p_adc_mon1;          // axis1 monitor adc device
		s_mcu_desc_mon[ADC_MON_CH_IGBT][0].dev	=	(void *)gdev_group.p_adc_mon0;
		s_mcu_desc_mon[ADC_MON_CH_IGBT][1].dev	=	(void *)gdev_group.p_adc_mon1;
		s_mcu_desc_mon[ADC_MON_CH_MOT][0].dev	=	(void *)gdev_group.p_adc_mon0;
		s_mcu_desc_mon[ADC_MON_CH_MOT][1].dev	=	(void *)gdev_group.p_adc_mon1;
		s_mcu_desc_ai[0][0].dev	=	(void *)gdev_group.p_adc_ain0;                          // axis0 ai device
		s_mcu_desc_ai[0][1].dev	=	(void *)gdev_group.p_adc_ain1;
		s_mcu_desc_ai[1][0].dev	=	(void *)gdev_group.p_adc_ain0;
		s_mcu_desc_ai[1][1].dev	=	(void *)gdev_group.p_adc_ain1;

		sel.all		=		m_sel;
		HalBindAdcMonCh(&s_adc_bind_vdc[n_axis], sel.bit.VDC_SEL, ADC_MON_CH_VDC, n_axis);
		HalBindAdcMonCh(&s_adc_bind_igbt[n_axis], sel.bit.IGBT_SEL, ADC_MON_CH_IGBT, n_axis);
		HalBindAdcMonCh(&s_adc_bind_mot[n_axis], sel.bit.MOT_SEL, ADC_MON_CH_MOT, n_axis);
		HalBindAdcAiCh(&s_adc_bind_cmd[n_axis], sel.bit.CMD_SEL, n_axis);
		HalBindAdcAiCh(&s_adc_bind_pre[n_axis], sel.bit.PRE_SEL, n_axis);
		HalBindAdcAiCh(&s_adc_bind_limit[n_axis], sel.bit.LIMIT_SEL, n_axis);
	}

	return	TRUE;
}
//**********************************************************************************************************
int16		HalGetVoltageSensorValue(int16 * m_vdc, int16 * m_va, int16 * m_vb, int16 n_axis)	// include in BSP application procedure
{
	*m_vdc	=	s_adc_bind_vdc[n_axis].read(s_adc_bind_vdc[n_axis].ctx);

        *m_va   =   0;
	*m_vb	=	0;

	return	TRUE;
}
//**********************************************************************************************************
int16		HalGetPressureSensorValue(int16 * m_pre, int16 n_axis)                          // include in BSP application procedure
{
	*m_pre  =   s_adc_bind_pre[n_axis].read(s_adc_bind_pre[n_axis].ctx);

    return	TRUE;
}
//**********************************************************************************************************
int16		HalGetTemperatureSensorValue(int16 * m_tigbt, int16 * m_mot, int16 n_axis)      // include in BSP application procedure
{
	*m_tigbt    =   s_adc_bind_igbt[n_axis].read(s_adc_bind_igbt[n_axis].ctx);
	*m_mot		=   s_adc_bind_mot[n_axis].read(s_adc_bind_mot[n_axis].ctx);

	return	TRUE;
}

//**********************************************************************************************************
int16		HalGetRotatePosValue(Uint32 * m_pos1, Uint32 * m_pos2, Uint32 * m_pos3, int16 n_axis)
{
  	Uint32	utmp;

  	if (n_axis == 0)
	{
	  	utmp			=	(Uint32)(*(pFPGA_ABS_ENCD0 + 1)) << 16;
		utmp			=	utmp + (*pFPGA_ABS_ENCD0);
		*m_pos1			=	utmp;

		*m_pos2			=	(Uint16)(*pFPGA_INC_ENCD0);
		*m_pos3			=	(Uint16)(*pFPGA_INC_ENCD0);
	}
	else
	{
	  	utmp			=	(Uint32)(*(pFPGA_ABS_ENCD1 + 1)) << 16;
		utmp			=	utmp + (*pFPGA_ABS_ENCD1);
		*m_pos1			=	utmp;

		*m_pos2			=	(Uint16)(*pFPGA_INC_ENCD1);
		*m_pos3			=	(Uint16)(*pFPGA_INC_ENCD1);
	}


  	return	TRUE;
}
//**********************************************************************************************************
// include in BSP application procedure (pcode/a pointer to encoder data array[16])
int16		HalGetRotateSpeedValue(int16 * m_dpulse, int16 n_axis)								// include in BSP application procedure (pvel/a pointer to 	rotate speed value)
{
  	return	TRUE;
}

//**********************************************************************************************************
int16		HalGetAbsPosValue(Uint32 * m_pos, Uint16 n_axis)
{
  	Uint32	utmp;

  	if (n_axis == 0)
	{
	  	utmp			=	(Uint32)(*(pFPGA_ABS_ENCD0 + 1)) << 16;
		utmp			=	utmp + (*pFPGA_ABS_ENCD0);
		*m_pos			=	utmp;
	}
	else
	{
	  	utmp			=	(Uint32)(*(pFPGA_ABS_ENCD1 + 1)) << 16;
		utmp			=	utmp + (*pFPGA_ABS_ENCD1);
		*m_pos			=	utmp;
	}
	return	TRUE;
}

int16	HalGetMutiAbsPosValue(Uint32 * m_pos, Uint16 n_axis)
{
  	Uint32	utmp;

  	if (n_axis == 0)
	{
	  	utmp			=	(Uint32)(*(pFPGA_ABS_MULTI_ENCD0 + 1)) << 16;
		utmp			=	utmp + (*pFPGA_ABS_MULTI_ENCD0);
		*m_pos			=	utmp;
	}
	else
	{
	  	utmp			=	(Uint32)(*(pFPGA_ABS_MULTI_ENCD1 + 1)) << 16;
		utmp			=	utmp + (*pFPGA_ABS_MULTI_ENCD1);
		*m_pos			=	utmp;
	}
	return	TRUE;
}


int16   HalGetSlvMutiAbsPosValue(Uint32 * m_pos, int16 n_axis)
{
    *m_pos              =       *pFPGA_RD_SLAVE0_MUTI_ABS_POS;

    return  TRUE;
}


//**********************************************************************************************************
int16		HalGetEncPosValue(Uint32 * m_pos, Uint16 n_axis)
{
  	if (n_axis == 0)
	{
		*m_pos			=	(Uint16)(*pFPGA_INC_ENCD0);
	}
	else
	{
		*m_pos			=	(Uint16)(*pFPGA_INC_ENCD1);
	}

	return	TRUE;
}

//**********************************************************************************************************
// encoder capture module interface function define
int16       HalEnableEncCapture(int16 n_axis)
{
  	Uint16	cfg;
	cfg		=	3 << 13;

	if (n_axis == 0)
	{
	  	*pFPGA_TRIG_CFG_B_AXIS0		=	cfg;
	}
	else
	{
	  	*pFPGA_TRIG_CFG_B_AXIS1		=	cfg;
	}

	return      TRUE;
}

//--------------------------------------------------------------------------------------------------------
int16       HalGetEncCaptureFlag(int16 n_axis)
{
  	Uint16	cfg;
	if (n_axis == 0)
	{
  		cfg			=	*pFPGA_TRIG_CFG_B_AXIS0;
	}
	else
	{
 		cfg			=	*pFPGA_TRIG_CFG_B_AXIS1;
	}

	if (cfg & 0x8000)
	{
  		return      TRUE;
	}
	else
	{
	  	return		FALSE;
	}
}
//--------------------------------------------------------------------------------------------------------

int16       HalGetEncCaptureValue(Uint32 * m_pos, int16 n_axis)
{
  	if (n_axis == 0)
	{
	  	*m_pos			=		*pFPGA_TRIG_ENC_RES_ALL_AXIS0;
	}
	else
	{
	  	*m_pos			=		*pFPGA_TRIG_ENC_RES_ALL_AXIS1;
	}

	return      TRUE;
}

// pulse direction position command function interface declare
int16       HalGetPulsePositionCommand(int32 * m_pulse, int16 n_axis)
{
  	if (n_axis == 0)
  	{
		*m_pulse            =       *pFPGA_AUX_ENC_VALUE_AXIS0;
  	}
  	else
  	{
		*m_pulse            =       *pFPGA_AUX_ENC_VALUE_AXIS1;
  	}

	return      TRUE;
}

int16       HalGetVoltageCmdSensorValue(int16 * m_vadc, int16 n_axis)
{
	*m_vadc =   s_adc_bind_cmd[n_axis].read(s_adc_bind_cmd[n_axis].ctx);

  return      TRUE;
}

int16       HalGetVoltageLimitSensorValue(int16 * m_vlimit, int16 n_axis)
{
	*m_vlimit =   s_adc_bind_limit[n_axis].read(s_adc_bind_limit[n_axis].ctx);

  return      TRUE;
}


int16       HalSetDacOutputValue(int16 * m_vdac, int16 n_axis)
{
    *pFPGA_DAC_OUTPUT_AXIS0             =       *m_vdac;

    return      TRUE;
}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

int16           HalGetIoInputValue(Uint16 * m_in, int16 n_axis)
{
    if (n_axis == 0)
    {
      *m_in               =       *pFPGA_DIGIT_IO_IN_AXIS0;
    }
    else
    {
      *m_in               =       *pFPGA_DIGIT_IO_IN_AXIS1;
    }

    return      TRUE;
}
int16           HalSetIoOutputValue(Uint16 * m_out, int16 n_axis)
{
    if (n_axis == 0)
    {
      *pFPGA_DIGIT_IO_OUT_AXIS0               =       *m_out;
    }
    else
    {
      *pFPGA_DIGIT_IO_OUT_AXIS1               =       *m_out;
    }

    return      TRUE;
}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
int16		HalSetThreePhasePwmDuty(Uint16 * m_da, Uint16 * m_db, Uint16 * m_dc, int16 n_axis)		// include in BSP application procedure (set three PWM duty)
{
	switch(n_axis)
	{
		case 	0:
		{
			*pFPGA_PWM_DUTY_U_AXIS0			=	*m_da;
			*pFPGA_PWM_DUTY_V_AXIS0			=	*m_db;
			*pFPGA_PWM_DUTY_W_AXIS0			=	*m_dc;

		  	break;
		}
		case	1:
		{
			*pFPGA_PWM_DUTY_U_AXIS1			=	*m_da;
			*pFPGA_PWM_DUTY_V_AXIS1			=	*m_db;
			*pFPGA_PWM_DUTY_W_AXIS1			=	*m_dc;

		  break;
		}
		default:
		{
		  break;
		}
	}

	return	TRUE;
}
//**********************************************************************************************************
int16		HalEnableThreePhasePwm(int16 n_axis)												// include in BSP application procedure (PWM initialize set)
{
	switch(n_axis)
	{
		case 	0:
		{
			*pFPGA_PWM_CTL_AXIS0	|= 0x0006;

		  	break;
		}
		case	1:
		{
			*pFPGA_PWM_CTL_AXIS1	|= 0x0006;

		  break;
		}
		default:
		{
		  break;
		}
	}
//----------------------------------------------------------------------------------------------
	return	TRUE;
}
//**********************************************************************************************************
int16	HalEnableThreePhaseLowPwm(int16 n_axis)
{
//----------------------------------------------------------------------------------------------
	switch(n_axis)
	{
		case 	0:
		{
			*pFPGA_PWM_CTL_AXIS0	|= 0x0004;

		  	break;
		}
		case	1:
		{
			*pFPGA_PWM_CTL_AXIS1	|= 0x0004;

		  break;
		}
		default:
		{
		  break;
		}
	}
//----------------------------------------------------------------------------------------------
	return	TRUE;
}


//**********************************************************************************************************

int16	HalDisableThreePhasePwm(int16 n_axis)													// include in BSP application procedure (disable three phase pwm output)
{
//----------------------------------------------------------------------------------------------
	switch(n_axis)
	{
		case 	0:
		{
			*pFPGA_PWM_CTL_AXIS0	&= 0xfff9;

		  	break;
		}
		case	1:
		{
			*pFPGA_PWM_CTL_AXIS1	&= 0xfff9;

		  break;
		}
		default:
		{
		  break;
		}
	}
	return	TRUE;
}
//**********************************************************************************************************
int16		HalEnableBrakePwmOutput(int16 n_axis)												// include in BSP application procedure (enable brake pwm output)
{
	switch(n_axis)
	{
		case 	0:
		{
			*pFPGA_POWER_MAG_AXIS0		|=		FPGA_DBUS_BRK_BIT;
		  	break;
		}
		case	1:
		{
			*pFPGA_POWER_MAG_AXIS1		|=		FPGA_DBUS_BRK_BIT;
		  	break;
		}
		default:
		{
		  break;
		}
	}

  	return		TRUE;
}
//**********************************************************************************************************
int16		HalDisableBrakePwmOutput(int16 n_axis)												// include in BSP application procedure (disable Brake pwm output)
{
	switch(n_axis)
	{
		case 	0:
		{
			*pFPGA_POWER_MAG_AXIS0		&=		~FPGA_DBUS_BRK_BIT;
		  	break;
		}
		case	1:
		{
			*pFPGA_POWER_MAG_AXIS1		&=		~FPGA_DBUS_BRK_BIT;
		  	break;
		}
		default:
		{
		  break;
		}
	}

  	return		TRUE;
}
//**********************************************************************************************************
int16		HalEnableOcPwmOutput(Uint16 * m_dt,int16 n_axis)									// include in BSP application procedure (enable over current protect pwm output)
{
  	return		TRUE;
}
//**********************************************************************************************************
int16		HalDisableOcPwmOutput(int16 n_axis)													// include in BSP application procedure (disable over current protect pwm output)
{
  	return		TRUE;
}
//**********************************************************************************************************
int16		HalEnableRelayOutput(int16 n_axis)													// include in BSP application procedure (enable relay output)
{
	switch(n_axis)
	{
		case 	0:
		{
			*pFPGA_POWER_MAG_AXIS0		|=		FPGA_SOFT_RELAY_BIT;
		  	break;
		}
		case	1:
		{
			*pFPGA_POWER_MAG_AXIS1		|=		FPGA_SOFT_RELAY_BIT;
		  	break;
		}
		default:
		{
		  break;
		}
	}

  	return		TRUE;
}
//**********************************************************************************************************
int16		HalDisableRelayOutput(int16 n_axis)													// include in BSP application procedure (disable relay output)
{
	switch(n_axis)
	{
		case 	0:
		{
			*pFPGA_POWER_MAG_AXIS0		&=		~FPGA_SOFT_RELAY_BIT;
		  	break;
		}
		case	1:
		{
			*pFPGA_POWER_MAG_AXIS1		&=		~FPGA_SOFT_RELAY_BIT;
		  	break;
		}
		default:
		{
		  break;
		}
	}

  	return		TRUE;
}
//**********************************************************************************************************
int16		HalEnableFanOutput(int16 n_axis)													// include in BSP application procedure (enable fan output)
{
	switch(n_axis)
	{
		case 	0:
		{
			*pFPGA_POWER_MAG_AXIS0		|=		FPGA_FAB_EN_BIT;
		  	break;
		}
		case	1:
		{
			*pFPGA_POWER_MAG_AXIS1		|=		FPGA_FAB_EN_BIT;
		  	break;
		}
		default:
		{
		  break;
		}
	}

  	return		TRUE;
}
//**********************************************************************************************************
int16		HalDisableFanOutput(int16 n_axis)													// include in BSP application procedure (disable fan output)
{
	switch(n_axis)
	{
		case 	0:
		{
			*pFPGA_POWER_MAG_AXIS0		&=		~FPGA_FAB_EN_BIT;
		  	break;
		}
		case	1:
		{
			*pFPGA_POWER_MAG_AXIS1		&=		~FPGA_FAB_EN_BIT;
		  	break;
		}
		default:
		{
		  break;
		}
	}

  	return		TRUE;
}

int16       HalSetFanPwmDuty(Uint16 m_duty, int16 n_axis)
{
	if ((m_duty >= 1) && (m_duty <= 3))
	{
		switch(n_axis)
		{
			case 	0:
			{
				*pFPGA_POWER_FAN_DUTY_AXIS0	=		3;
			  	break;
			}
			case	1:
			{
				*pFPGA_POWER_FAN_DUTY_AXIS1	=		3;
			  	break;
			}
			default:
			{
			  break;
			}
		}
	}
	else
	{
		switch(n_axis)
		{
			case 	0:
			{
				*pFPGA_POWER_FAN_DUTY_AXIS0	=		0;
			  	break;
			}
			case	1:
			{
				*pFPGA_POWER_FAN_DUTY_AXIS1	=		0;
			  	break;
			}
			default:
			{
			  break;
			}
		}
	}

	return		TRUE;
}

//**********************************************************************************************************
int16		HalEnableDynamicBrakePwm(int16 n_axis)																// dynamic brake hold interface function
{
//----------------------------------------------------------------------------------------------
	switch(n_axis)
	{
		case 	0:
		{
			HalEnableThreePhaseLowPwm(0);

		  	break;
		}
		case	1:
		{
			HalEnableThreePhaseLowPwm(1);

		  break;
		}
		default:
		{
		  break;
		}
	}


	return		TRUE;
}

//**********************************************************************************************************
int16		HalEnableHighEdgePowerDrv(int16 n_axis)
{
	switch(n_axis)
	{
		case 	0:
		{
			*pFPGA_POWER_CTL_AXIS0		  |=	FPGA_PWM_HIGH_DRV_EN_BIT;
		  	break;
		}
		case	1:
		{
			*pFPGA_POWER_CTL_AXIS1		  |=	FPGA_PWM_HIGH_DRV_EN_BIT;
		  	break;
		}
		default:
		{
		  break;
		}
	}

	return		TRUE;
}
int16		HalDisableHighEdgePowerDrv(int16 n_axis)
{

	switch(n_axis)
	{
		case 	0:
		{
			*pFPGA_POWER_CTL_AXIS0		  &=	~FPGA_PWM_HIGH_DRV_EN_BIT;
		  	break;
		}
		case	1:
		{
			*pFPGA_POWER_CTL_AXIS1		  &=	~FPGA_PWM_HIGH_DRV_EN_BIT;
		  	break;
		}
		default:
		{
		  break;
		}
	}

	return		TRUE;
}
// disable high edge power driver output

//**********************************************************************************************************
int16		HalOutsideBrakeHold(int16 n_axis)																// outside brake hold interface function
{
	switch(n_axis)
	{
		case 	0:
		{
			*pFPGA_POWER_CTL_AXIS0		  &=	~FPGA_MOT_BRAKE_EN_BIT;
		  	break;
		}
		case	1:
		{
			*pFPGA_POWER_CTL_AXIS1		  &=	~FPGA_MOT_BRAKE_EN_BIT;
		  	break;
		}
		default:
		{
		  break;
		}
	}
	return		TRUE;
}

//**********************************************************************************************************
int16		HalOutsideBrakeRelease(int16 n_axis)															// outside brake release interface function
{
	switch(n_axis)
	{
		case 	0:
		{
			*pFPGA_POWER_CTL_AXIS0		  |=	FPGA_MOT_BRAKE_EN_BIT;
		  	break;
		}
		case	1:
		{
			*pFPGA_POWER_CTL_AXIS1		  |=	FPGA_MOT_BRAKE_EN_BIT;
		  	break;
		}
		default:
		{
		  break;
		}
	}
	return		TRUE;
}

//**********************************************************************************************************
int16		HalClearPwmFaultTripFlag(int16 n_axis)
{
	switch(n_axis)
	{
		case 	0:
		{
                        *pFPGA_POWER_ALM_AXIS0                    |=    FPGA_IOC_MASK_FLAG;
		  	break;
		}
		case	1:
		{
                        *pFPGA_POWER_ALM_AXIS1                    |=    FPGA_IOC_MASK_FLAG;
		  	break;
		}
		default:
		{
		  break;
		}
	}
	return		TRUE;
}


///////////////////////////////////////////////////////////////////////////////////////////////////
int16		HalSyncDspFpga(void)																	// synchronous DSP AND FPGA
{
  	int16	i, j;
	Uint16	utmp, comb_type, axis_num;
	Uint32	lutmp;
    int32   ltmp, line_num[2];
    int64   lltmp;
	Uint16	utmp2;

	StGantryCfg		gantry_cfg_tmp;
//////////////////////////////////////////////////////////////////////////////////////////////////
// config FPGA
	while(HalWaitForFpgaWork() != 1)
	{
		feed_watch_dog();
	}

	for (i = 0; i < 100; i++)
	{
	  for (j = 0; j < 100; j++)
	  {;}
   	}

// system power on initialization
	*pFPGA_POWER_MAG_AXIS0		= 	FPGA_SW_RELAY_BIT | FPGA_FAB_EN_BIT | FPGA_FAN_SPD_BIT;
	*pFPGA_POWER_MAG_AXIS1		= 	FPGA_SW_RELAY_BIT | FPGA_FAB_EN_BIT | FPGA_FAN_SPD_BIT;

	*pFPGA_POWER_FAN_DUTY_AXIS0	=	0;
	*pFPGA_POWER_FAN_DUTY_AXIS1	=	0;
// SOC PWM OC DUTY initialization
	SclFramInit_Read16(0, SEV_OBJ_CUR_DRV_PRM_OC_DUTY, &utmp);
        *pFPGA_POWER_OC_DUTY_AXIS0      =       utmp;

	SclFramInit_Read16(1, SEV_OBJ_CUR_DRV_PRM_OC_DUTY, &utmp);
        *pFPGA_POWER_OC_DUTY_AXIS1      =       utmp;
// enable  power PWM output
	*pFPGA_POWER_CTL_AXIS0	|=	FPGA_PWM_DRV_EN_BIT | FPGA_PWM_HIGH_DRV_EN_BIT;
// enable  high edge power PWM output
	*pFPGA_POWER_CTL_AXIS1	|=	FPGA_PWM_DRV_EN_BIT | FPGA_PWM_HIGH_DRV_EN_BIT;

	*pFPGA_LED_DISP_MODE_AXIS0			=		0;
//////////////////////////////////////////////////////////////////////////////////////////////////////////
// interrupt period initialization
    SclFramInit_Read16(0, SEV_OBJ_CUR_MOT_TS, &utmp);

    if (utmp == 3125)
    {
        *pFPGA_ISR_FRE_HI_PRI_REG			=		320;										// 32K HZ

        *pFPGA_PWM_FRE_AXIS0				=		6250;										// PWM 16K HZ ((200 * 62.5) / 2)
        *pFPGA_PWM_FRE_AXIS1				=		6250;										// PWM 16K HZ ((200 * 62.5) / 2)

        *pFPGA_PWM_DEAD_TIME_AXIS0			=		480;										// dead times 2.4us | 2.4*200
        *pFPGA_PWM_DEAD_TIME_AXIS1			=		480;										// dead times 2.4us | 2.4*200
    }
    else if (utmp == 2500)
    {
        *pFPGA_ISR_FRE_HI_PRI_REG			=		400;										// 40K HZ

        *pFPGA_PWM_FRE_AXIS0				=		5000;										// PWM 20K HZ ((200 * 50) / 2)
        *pFPGA_PWM_FRE_AXIS1				=		5000;										// PWM 20K HZ ((200 * 50) / 2)

        *pFPGA_PWM_DEAD_TIME_AXIS0			=		400;										// dead times 2us | 2*200
        *pFPGA_PWM_DEAD_TIME_AXIS1			=		400;										// dead times 2us | 2*200
    }
    else if (utmp == 12500)
    {
        *pFPGA_ISR_FRE_HI_PRI_REG			=		80;										// 8K HZ

        *pFPGA_PWM_FRE_AXIS0				=		25000;										// PWM 4K HZ ((200 * 250) / 2)
        *pFPGA_PWM_FRE_AXIS1				=		25000;										// PWM 4K HZ ((200 * 250) / 2)

        *pFPGA_PWM_DEAD_TIME_AXIS0			=		600;										// dead times 3us | 3*200
        *pFPGA_PWM_DEAD_TIME_AXIS1			=		600;										// dead times 3us | 3*200
    }
    else
    {
        *pFPGA_ISR_FRE_HI_PRI_REG			=		160;										// 16K HZ

        *pFPGA_PWM_FRE_AXIS0				=		12500;										// PWM 8K HZ ((200 * 125) / 2)
        *pFPGA_PWM_FRE_AXIS1				=		12500;										// PWM 8K HZ ((200 * 125) / 2)

        *pFPGA_PWM_DEAD_TIME_AXIS0			=		600;										// dead times 3us | 3*200
        *pFPGA_PWM_DEAD_TIME_AXIS1			=		600;										// dead times 3us | 3*200
    }
//--------------------------------------------------------------------------------------------------------
    SclFramInit_Read16(0, SEV_OBJ_VEL_CTL_PRM_TS, &utmp);

    if (utmp == 50)
    {
      	*pFPGA_ISR_FRE_MD_PRI_REG			=		200;									    // 20k HZ
    }
    else
    {
      	*pFPGA_ISR_FRE_MD_PRI_REG			=		80;											// 8k HZ
    }

	*pFPGA_ISR_FRE_LW_PRI_REG			=		10;											    // 1K HZ

//////////////////////////////////////////////////////////////////////////////////////////////////////////
    HalFpgaExIsrEN();
//**********************************************************************************************************
	SclFramInit_Read16(0, SEV_OBJ_CUR_ADC_PRM_ISAMP_PHA_SEL, &utmp);
	*pFPGA_CURR_ADC_SAMP_SEL			=		utmp;
//**********************************************************************************************************
// digit IO config
	SclFramInit_Read16(0, PRM_IO_CFG_DI_POLARITY_LOW, &utmp);
    *pFPGA_DIGIT_IO_IN_POL_AXIS0      	=       utmp;

	SclFramInit_Read16(1, PRM_IO_CFG_DI_POLARITY_LOW, &utmp);
    *pFPGA_DIGIT_IO_IN_POL_AXIS1      	=       utmp;

	SclFramInit_Read16(0, PRM_IO_CFG_DO_POLARITY_LOW, &utmp);
    *pFPGA_DIGIT_IO_OUT_POL_AXIS0      	=       utmp;

	SclFramInit_Read16(1, PRM_IO_CFG_DO_POLARITY_LOW, &utmp);
    *pFPGA_DIGIT_IO_OUT_POL_AXIS1      	=       utmp;

	SclFramInit_Read16(0, SEV_OBJ_POS_APIO_PRM_POS_LIM_SW_IOI_MASK, &utmp);
	*pFPGA_DIGIT_IO_CFG_ADDR			=		FPGA_IO_IN_POS_LIM_OFST;
	*pFPGA_DIGIT_IO_CFG_DATA			=		utmp;

    SclFramInit_Read16(0, SEV_OBJ_POS_APIO_PRM_NEG_LIM_SW_IOI_MASK, &utmp);
	*pFPGA_DIGIT_IO_CFG_ADDR			=		FPGA_IO_IN_NEG_LIM_OFST;
	*pFPGA_DIGIT_IO_CFG_DATA			=		utmp;

    SclFramInit_Read16(0, SEV_OBJ_POS_APIO_PRM_HOME_SW_IOI_MASK, &utmp);
	*pFPGA_DIGIT_IO_CFG_ADDR			=		FPGA_IO_IN_HOME_SW_OFST;
	*pFPGA_DIGIT_IO_CFG_DATA			=		utmp;

    SclFramInit_Read16(0, SEV_OBJ_POS_APIO_PRM_IOO_VISIT_BITS_MASK, &utmp);
	*pFPGA_DIGIT_IO_OUT_MASK_AXIS0		=		utmp;
//**********************************************************************************************************
// encoder capture function config
	SclFramInit_Read16(0, PRM_TRIG_CFG_TRIG_CFG_A_ALL, &utmp);
    *pFPGA_TRIG_CFG_A_AXIS0      		=       utmp;

	SclFramInit_Read16(1, PRM_TRIG_CFG_TRIG_CFG_A_ALL, &utmp);
    *pFPGA_TRIG_CFG_A_AXIS1      		=       utmp;

	SclFramInit_Read16(0, PRM_TRIG_CFG_TRIG_CFG_B_ALL, &utmp);
    *pFPGA_TRIG_CFG_B_AXIS0      		=       utmp;

	SclFramInit_Read16(1, PRM_TRIG_CFG_TRIG_CFG_B_ALL, &utmp);
    *pFPGA_TRIG_CFG_B_AXIS1      		=       utmp;
//**********************************************************************************************************
	SclFramInit_Read16(0, PRM_STATION_STATION_ID, &utmp);
//	utmp2								=		utmp >> 8;
//	*pFPGA_STATION_STATION_ID			=		IQSatLimit(utmp2, 240, 0);
//
//	*pFPGA_STATION_RSVA					=		((utmp & 0x0010) << 2) ^ 0x0040;
    SclFramInit_Read16(0, ETH_PRM_RESERVE_FOR_DEVP_12, &utmp2);
	InitialStation(*(DSP_STORE_MSG*)&utmp, utmp2);
//**********************************************************************************************************
// gantry register config
	SclFramInit_Read32(0, PRM_FPGA_GANTRY_STATION_CFG_ALL, &lutmp);
	gantry_cfg_tmp.all					=		lutmp;

	if ((gantry_cfg_tmp.bit.gantry_cfg == 0) && (gantry_cfg_tmp.bit.gantry_en == TRUE))
	{
		if (gantry_cfg_tmp.bit.gantry_type == 0)
		{
			*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x2004))		=	0x7a12;     // interrupt period
			*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x2006))		=	0;          // station number
			*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x2018))		=	0x205;      // switch control source to local
			*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x2018))		=	0x205;      // enable DMA
			*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x2018))		=	0x207;      // switch control source to network

			*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x2002))		=	0xc040;     // configure as master
			*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x2002))		=	0xc044;     // sync_on
			*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x64))		=	0x200;      // DMA interrupt period

                        //zhang.dechong modified for 20KHz
			//*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x66))		=	0x800c;     // enable DMA interrupt
            *((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x66))		=	0xE004;

			*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x40))		=	0xe001;     // enable safety mode
		}
		else
		{
			*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x2006))		=	1;          // station number
			*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x2018))		=	0x205;      // switch control source to local
			*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x2018))		=	0x205;      // enable DMA
			*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x2018))		=	0x207;      // switch control source to network

			*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x2002))		=	0x4040;     // configure as slave
			*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x68))		=	0x200;      // DMA interrupt period

                        //zhang.dechong modified for 20KHz
			//*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x6a))		=	0x800c;     // enable DMA interrupt
            *((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x6a))		=	0xE004;

			*((Uint16 *)(FPGA_AMB1_ADRR_BASE + 0x40))		=	0xe000;     // enable safety mode
		}
	}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
// AUX encoder config and ABZ output parameter config
	for (axis_num = 0; axis_num < EFFEC_SEV_AXIS_NUM; axis_num++)
	{
	  	*pFPGA_ENCD_AXIS_SEL_ID         		=       axis_num;
		*pFPGA_ENCD_PAGE_ID               		=       5;

		SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_LOW, &utmp);
		*pFPGA_PULSE_AB_LINE_CNT_LOW			=		utmp;

		SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_HIGH, &utmp);
		*pFPGA_PULSE_AB_LINE_CNT_HIGH			=		utmp;

		SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_PULSE_SHIFT_NUM, &utmp);
		*pFPGA_PULSE_SHIFT_NUM					=		utmp;

		SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_PULSE_AB_MODEL, &utmp);
		*pFPGA_PULSE_AB_OUT_MODEL				=		utmp;

		SclFramInit_Read16(axis_num, PRM_PULSE_SCALING_DENOMINATOR_LOW, &utmp);
		*pFPGA_PULSE_AB_OUT_GEAR_DEN_LOW		=		utmp;

		SclFramInit_Read16(axis_num, PRM_PULSE_SCALING_DENOMINATOR_HIGH, &utmp);
		*pFPGA_PULSE_AB_OUT_GEAR_DEN_HIGH		=		utmp;

		SclFramInit_Read16(axis_num, PRM_PULSE_SCALING_NUMERATOR_LOW, &utmp);
		*pFPGA_PULSE_AB_OUT_GEAR_NUM_LOW		=		utmp;

		SclFramInit_Read16(axis_num, PRM_PULSE_SCALING_NUMERATOR_HIGH, &utmp);
		*pFPGA_PULSE_AB_OUT_GEAR_NUM_HIGH		=		utmp;

                *pFPGA_ENCD_PAGE_ID               		=       8;

		SclFramInit_Read16(axis_num, PRM_PULSE_SCALING2_DENOMINATOR_LOW, &utmp);
		*pFPGA_PULSE_AB_OUT_GEAR_DEN_LOW		=		utmp;

		SclFramInit_Read16(axis_num, PRM_PULSE_SCALING2_DENOMINATOR_HIGH, &utmp);
		*pFPGA_PULSE_AB_OUT_GEAR_DEN_HIGH		=		utmp;

		SclFramInit_Read16(axis_num, PRM_PULSE_SCALING2_NUMERATOR_LOW, &utmp);
		*pFPGA_PULSE_AB_OUT_GEAR_NUM_LOW		=		utmp;

		SclFramInit_Read16(axis_num, PRM_PULSE_SCALING2_NUMERATOR_HIGH, &utmp);
		*pFPGA_PULSE_AB_OUT_GEAR_NUM_HIGH		=		utmp;

	}
//---------------------------------------------------------------------------------------------------------
	for (axis_num = 0; axis_num < EFFEC_SEV_AXIS_NUM; axis_num++)
	{
	  	utmp2									=		axis_num + 2;
	  	*pFPGA_ENCD_AXIS_SEL_ID         		=       utmp2;
		*pFPGA_ENCD_PAGE_ID               		=       5;

		SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_LOW_SEC, &utmp);
		*pFPGA_PULSE_AB_LINE_CNT_LOW			=		utmp;

		SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_HIGH_SEC, &utmp);
		*pFPGA_PULSE_AB_LINE_CNT_HIGH			=		utmp;

		SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_PULSE_SHIFT_NUM_SEC, &utmp);
		*pFPGA_PULSE_SHIFT_NUM					=		utmp;

		SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_PULSE_AB_MODEL_SEC, &utmp);
		*pFPGA_PULSE_AB_OUT_MODEL				=		utmp;

		SclFramInit_Read16(axis_num, PRM_PULSE_SCALING_DENOMINATOR_LOW_SEC, &utmp);
		*pFPGA_PULSE_AB_OUT_GEAR_DEN_LOW		=		utmp;

		SclFramInit_Read16(axis_num, PRM_PULSE_SCALING_DENOMINATOR_HIGH_SEC, &utmp);
		*pFPGA_PULSE_AB_OUT_GEAR_DEN_HIGH		=		utmp;

		SclFramInit_Read16(axis_num, PRM_PULSE_SCALING_NUMERATOR_LOW_SEC, &utmp);
		*pFPGA_PULSE_AB_OUT_GEAR_NUM_LOW		=		utmp;

		SclFramInit_Read16(axis_num, PRM_PULSE_SCALING_NUMERATOR_HIGH_SEC, &utmp);
		*pFPGA_PULSE_AB_OUT_GEAR_NUM_HIGH		=		utmp;

                *pFPGA_ENCD_PAGE_ID               		=       8;

		SclFramInit_Read16(axis_num, PRM_PULSE_SCALING2_DENOMINATOR_LOW_SEC, &utmp);
		*pFPGA_PULSE_AB_OUT_GEAR_DEN_LOW		=		utmp;

		SclFramInit_Read16(axis_num, PRM_PULSE_SCALING2_DENOMINATOR_HIGH_SEC, &utmp);
		*pFPGA_PULSE_AB_OUT_GEAR_DEN_HIGH		=		utmp;

		SclFramInit_Read16(axis_num, PRM_PULSE_SCALING2_NUMERATOR_LOW_SEC, &utmp);
		*pFPGA_PULSE_AB_OUT_GEAR_NUM_LOW		=		utmp;

		SclFramInit_Read16(axis_num, PRM_PULSE_SCALING2_NUMERATOR_HIGH_SEC, &utmp);
		*pFPGA_PULSE_AB_OUT_GEAR_NUM_HIGH		=		utmp;
	}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// FPGA encoder control register initialization
	SclFramInit_Read16(0, SEV_OBJ_CUR_RSV_PRM_HALL_SEL, &utmp);
	*pFPGA_ENC_PULSE_FILT_SEL_AXIS0		=		utmp;

    *pFPGA_ENCD_PAGE_ID             	=       0;
//---------------------------------------------------------------------------------------------------------
	SclFramInit_Read16(0, PRM_ABS_ENC_CFG_ALL, &utmp);
	*pFPGA_CFG_ENCD0					=	utmp;

	SclFramInit_Read16(0, PRM_ABS_ENC_CFG_HIGH, &utmp);
	*pFPGA_CFG_ENCD0_HIGH				=	utmp;

	SclFramInit_Read16(1, PRM_ABS_ENC_CFG_ALL, &utmp);
	*pFPGA_CFG_ENCD1					=	utmp;

	SclFramInit_Read16(1, PRM_ABS_ENC_CFG_HIGH, &utmp);
	*pFPGA_CFG_ENCD1_HIGH				=	utmp;
//---------------------------------------------------------------------------------------------------------
	SclFramInit_Read16(0, PRM_ABS_ENC_CFG_ALL_SEC, &utmp);
	*pFPGA_CFG_ENCD0_SEC					=	utmp;

	SclFramInit_Read16(0, PRM_ABS_ENC_CFG_HIGH_SEC, &utmp);
	*pFPGA_CFG_ENCD0_SEC_HIGH				=	utmp;

	SclFramInit_Read16(1, PRM_ABS_ENC_CFG_ALL_SEC, &utmp);
	*pFPGA_CFG_ENCD1_SEC					=	utmp;

	SclFramInit_Read16(1, PRM_ABS_ENC_CFG_HIGH_SEC, &utmp);
	*pFPGA_CFG_ENCD1_SEC_HIGH				=	utmp;
//---------------------------------------------------------------------------------------------------------
	SclFramInit_Read16(0, PRM_ENC_CFG_EXT_AUX_ENC_CFG_ALL, &utmp);
	*pFPGA_ENC_CTRL_STS0_AXIS0			=	utmp;


	SclFramInit_Read16(1, PRM_ENC_CFG_EXT_AUX_ENC_CFG_ALL, &utmp);
	*pFPGA_ENC_CTRL_STS0_AXIS1			=	utmp;


	SclFramInit_Read16(0, PRM_ENC_CFG_EXT_AUX_ENC_CFG_ALL_SEC, &utmp);
	*pFPGA_ENC_CTRL_STS0_AXIS0_SEC		=	utmp;

	SclFramInit_Read16(1, PRM_ENC_CFG_EXT_AUX_ENC_CFG_ALL_SEC, &utmp);
	*pFPGA_ENC_CTRL_STS0_AXIS1_SEC		=	utmp;

	SclFramInit_Read32(0, SEV_OBJ_CUR_RSV_PRM_LINE_NUM_3, &lutmp);
	*pFPGA_LINE_NUM_ENCD0	        	=	lutmp;
	line_num[0]                     	=   lutmp;

	SclFramInit_Read32(1, SEV_OBJ_CUR_RSV_PRM_LINE_NUM_3, &lutmp);
	*pFPGA_LINE_NUM_ENCD1	        	=	lutmp;
    line_num[1]                     	=   lutmp;
//----------------------------------------------------------------------------------------------------------
	for (axis_num = 0; axis_num < EFFEC_SEV_AXIS_NUM; axis_num++)
	{
	  *pFPGA_ENCD_AXIS_SEL_ID         	=       axis_num;

	  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ENC_COMB_TYPE, &utmp);
	  comb_type		          			=	  utmp;

	  *pFPGA_ENCD_COMB_TYPE           	=       comb_type;
 //---------------------------------------------------------------------------------------------------------
      switch(comb_type)
	  {
          case    REMOTE_ENC_COMB_TYPE:
	  case    ABS_ONLY_COMB_TYPE:
		{
		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_RSV_LOW, &utmp);
		  *pFPGA_PRM_ENC_CFG_EXT_RSV_LOW		=		  utmp;

		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_RSV_HIGH, &utmp);
		  *pFPGA_PRM_ENC_CFG_EXT_RSV_HIGH		=		  utmp;
 //-------------------------------------------------------------------------------------------------
		  *pFPGA_ENCD_PAGE_ID                   =         3;

		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ABS_LINE_NUM_HIGH, &utmp);

		  lutmp                                   =       (Uint32)(utmp) << 16;
		  lutmp                                   =       (lutmp & 0xffff0000);

		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ABS_LINE_NUM_LOW, &utmp);
		  lutmp                                   =       lutmp + (Uint32)(utmp);
		  *pFPGA_ABS_LINE_NUM                     =       lutmp;

		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW, &utmp);
		  *pFPGA_PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW		=	utmp;

		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH, &utmp);
		  *pFPGA_PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH		=	utmp;

		  *pFPGA_ENCD_PAGE_ID                      =       0;
		  break;
		}
	  case    SIN_COS_PLUS_INDEX_COMB_TYPE:
		{
		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_AD_GAIN_ALL, &utmp);
		  *pFPGA_SIN_COS_ADC_GAIN                 =       utmp;

		  break;
		}
	  case    SIN_COS_PLUS_ABS_COMB_TYPE:
		{
		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_AD_GAIN_ALL, &utmp);
		  *pFPGA_SIN_COS_ADC_GAIN                 =       utmp;

		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_RSV_LOW, &utmp);
		  *pFPGA_PRM_ENC_CFG_EXT_RSV_LOW		=		  utmp;

		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_RSV_HIGH, &utmp);
		  *pFPGA_PRM_ENC_CFG_EXT_RSV_HIGH		=		  utmp;
 //-------------------------------------------------------------------------------------------------
		  *pFPGA_ENCD_PAGE_ID                     =       3;
		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ABS_LINE_NUM_HIGH, &utmp);

		  lutmp                                   =       (Uint32)(utmp) << 16;
		  lutmp                                   =       (lutmp & 0xffff0000);

		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ABS_LINE_NUM_LOW, &utmp);
		  lutmp                                   =       lutmp + (Uint32)(utmp);
		  *pFPGA_ABS_LINE_NUM                     =       lutmp;

		  lltmp           =      ((int64)(line_num[axis_num]) << 16) / (int64)(lutmp);
		  *pFPGA_SIN_COS_DIFF_ABS                 =       (Uint32)(lltmp);

		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW, &utmp);
		  *pFPGA_PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW		=	utmp;

		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH, &utmp);
		  *pFPGA_PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH		=	utmp;
 //-------------------------------------------------------------------------------------------------
		  *pFPGA_ENCD_PAGE_ID                      =       0;

		  break;
		}
	  case    SINGLE_RESOLVER_COMB_TYPE:
		{
		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_AD_GAIN_ALL, &utmp);
		  *pFPGA_SIN_COS_ADC_GAIN                 =       utmp;

		  break;
		}
	  case    MULTI_RESOLVER_COMB_TYPE:
		{
		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_AD_GAIN_ALL, &utmp);
		  *pFPGA_SIN_COS_ADC_GAIN                 =       utmp;
		  break;
		}
	  case    ABZ_ONLY_COMB_TYPE:
		{
		  break;
		}
	  case    AB_PLUS_ABS_COMB_TYPE:
		{
		  break;
		}
	  default:
		{
		  break;
		}
	  }
//----------------------------------------------------------------------------------------------------------
	  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_SIN_COS_CFG_ALL, &utmp);
	  utmp                                    =       utmp | 0x4000;
	  *pFPGA_SIN_COS_CFG                      =       utmp;
	}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Position compare register initialization moved to gs_pos_cmp_init().
// gs_device_manager_init() calls it after preparing gs_axis_ctl_t.
////////////////////////////////////////////////////////////////////////////////////////////////////////////
//zhang.dechong add the section to Config modbus address
        SclFramInit_Read16(0, ETH_PRM_RESERVE_FOR_DEVP_12, &utmp);
        *pFPGA_MODBUS_ADDR_SET                  = utmp & 0xFF;

////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // Position compare module 2 is initialized in gs_pos_cmp_init().

	SclFramInit_Read32(0, SEV_OBJ_CUR_RSV_PRM_LINE_NUM_SEC, &lutmp);
	*pFPGA_LINE_NUM_ENCD0_SEC	        	=	lutmp;
	line_num[0]                     		=   lutmp;

	SclFramInit_Read32(1, SEV_OBJ_CUR_RSV_PRM_LINE_NUM_SEC, &lutmp);
	*pFPGA_LINE_NUM_ENCD1_SEC	        	=	lutmp;
    line_num[1]                     		=   lutmp;
//----------------------------------------------------------------------------------------------------------
	for (axis_num = 0; axis_num < EFFEC_SEV_AXIS_NUM; axis_num++)
	{
	  utmp2								=		axis_num + 2;
	  *pFPGA_ENCD_AXIS_SEL_ID         	=       utmp2;

	  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ENC_COMB_TYPE_SEC, &utmp);
	  comb_type		          			=	  	utmp;

	  *pFPGA_ENCD_COMB_TYPE           	=       comb_type;
 //---------------------------------------------------------------------------------------------------------
      switch(comb_type)
	  {
          case    REMOTE_ENC_COMB_TYPE:
	  case    ABS_ONLY_COMB_TYPE:
		{
			SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_RSV_LOW_SEC, &utmp);
		  	*pFPGA_PRM_ENC_CFG_EXT_RSV_LOW		=		  utmp;

		  	SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_RSV_HIGH_SEC, &utmp);
		  	*pFPGA_PRM_ENC_CFG_EXT_RSV_HIGH		=		  utmp;
 //-------------------------------------------------------------------------------------------------
		  	*pFPGA_ENCD_PAGE_ID                   =         3;

		  	SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ABS_LINE_NUM_HIGH_SEC, &utmp);

		  	lutmp                                   =       (Uint32)(utmp) << 16;
		  	lutmp                                   =       (lutmp & 0xffff0000);

		  	SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ABS_LINE_NUM_LOW_SEC, &utmp);
		  	lutmp                                   =       lutmp + (Uint32)(utmp);
		  	*pFPGA_ABS_LINE_NUM                     =       lutmp;

		  	SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW_SEC, &utmp);
		  	*pFPGA_PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW		=	utmp;

		  	SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH_SEC, &utmp);
		  	*pFPGA_PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH		=	utmp;

		  	*pFPGA_ENCD_PAGE_ID                      =       0;
		  break;
		}
	  case    SIN_COS_PLUS_INDEX_COMB_TYPE:
		{
		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_AD_GAIN_ALL_SEC, &utmp);
		  *pFPGA_SIN_COS_ADC_GAIN                 =       utmp;

		  break;
		}
	  case    SIN_COS_PLUS_ABS_COMB_TYPE:
		{
		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_AD_GAIN_ALL_SEC, &utmp);
		  *pFPGA_SIN_COS_ADC_GAIN                 =       utmp;

		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_RSV_LOW_SEC, &utmp);
		  *pFPGA_PRM_ENC_CFG_EXT_RSV_LOW		=		  utmp;

		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_RSV_HIGH_SEC, &utmp);
		  *pFPGA_PRM_ENC_CFG_EXT_RSV_HIGH		=		  utmp;
 //-------------------------------------------------------------------------------------------------
		  *pFPGA_ENCD_PAGE_ID                     =       3;
		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ABS_LINE_NUM_HIGH_SEC, &utmp);

		  lutmp                                   =       (Uint32)(utmp) << 16;
		  lutmp                                   =       (lutmp & 0xffff0000);

		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ABS_LINE_NUM_LOW_SEC, &utmp);
		  lutmp                                   =       lutmp + (Uint32)(utmp);
		  *pFPGA_ABS_LINE_NUM                     =       lutmp;

		  lltmp           =      ((int64)(line_num[axis_num]) << 16) / (int64)(lutmp);
		  *pFPGA_SIN_COS_DIFF_ABS                 =       (Uint32)(lltmp);

		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW_SEC, &utmp);
		  *pFPGA_PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW		=	utmp;

		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH_SEC, &utmp);
		  *pFPGA_PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH		=	utmp;
 //-------------------------------------------------------------------------------------------------
		  *pFPGA_ENCD_PAGE_ID                      =       0;

		  break;
		}
	  case    SINGLE_RESOLVER_COMB_TYPE:
		{
		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_AD_GAIN_ALL_SEC, &utmp);
		  *pFPGA_SIN_COS_ADC_GAIN                 =       utmp;

		  break;
		}
	  case    MULTI_RESOLVER_COMB_TYPE:
		{
		  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_AD_GAIN_ALL_SEC, &utmp);
		  *pFPGA_SIN_COS_ADC_GAIN                 =       utmp;
		  break;
		}
	  case    ABZ_ONLY_COMB_TYPE:
		{
		  break;
		}
	  case    AB_PLUS_ABS_COMB_TYPE:
		{
		  break;
		}
	  default:
		{
		  break;
		}
	  }
//----------------------------------------------------------------------------------------------------------
	  SclFramInit_Read16(axis_num, PRM_ENC_CFG_EXT_SIN_COS_CFG_ALL_SEC, &utmp);
	  utmp                                    =       utmp | 0x4000;
	  *pFPGA_SIN_COS_CFG                      =       utmp;
	}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
	while(HalEncReadySatus() != TRUE)
	{
	  feed_watch_dog();
	}
//**********************************************************************************************************
	HalDisableThreePhasePwm(0);
	HalDisableThreePhasePwm(1);

	*pFPGA_PWM_CTL_AXIS0		|=		0x0001;
	*pFPGA_PWM_CTL_AXIS1		|=		0x0001;

	return		TRUE;
}

int16 count;
////////////////////////////////////////////////////////////////////////////////////////////////////////////
int16		HalWaitForFpgaWork(void)																// wait for FPGA work
{
  	int16 i;

	*pFPGA_CONFIG_TEST		=	0xAAAA;
	for (i = 0; i < 50;i++){;}
	if ((*pFPGA_CONFIG_TEST)!= 0x5555)
	{
		return 0;
	}

	for (i = 0; i < 50;i++){;}

	*pFPGA_CONFIG_TEST		=	0x5555;
	for (i = 0; i < 50;i++){;}
	if ((*pFPGA_CONFIG_TEST) != 0xAAAA)
	{
		return 0;
	}

	return	1;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
int16		HalEncReadySatus(void)
{
  	Uint16	utmp;
	utmp		=	*pFPGA_ENC_READY_FLAG;
	utmp		=	utmp & 0x0001;

	if (utmp == 0)
	{
	  	return	TRUE;
	}
	else
	{
	  	return	FALSE;
	}
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
int16		HalGetPtSyncModal(void)
{
  	Uint16	utmp;
	utmp	=	*pFPGA_PT_SYNC_MODAL;
	utmp	=	utmp & 0x0001;

  	if(utmp != 0)
	{
	  return	TRUE;
	}
	{
	  return	FALSE;
	}
}
//*********************************************************************************************************
//									 UPDATE NETWORK COMMAND INSTRUCTION
//*********************************************************************************************************
// get command from controller
int16		SclGetCycCmdCtlWord(Uint16 * ctl_word, int16 n_axis)
{
  	*ctl_word		=	(n_axis == 0) ? (*pFPGA_AXIS0_CMD_CTL_WORD) : ((*pFPGA_AXIS1_CMD_CTL_WORD));

	return	TRUE;
}

int16		SclSetCycCmdStsWord(Uint16 * sts_word, int16 n_axis)
{
  	if (n_axis == 0)
	{
	  	*pFPGA_AXIS0_CMD_STS_WORD		=	*sts_word;
	}
	else
	{
	  	*pFPGA_AXIS1_CMD_STS_WORD		=	*sts_word;
	}

	return	TRUE;
}
//**********************************************************************************************************
int16		SclGetCycCmdPosRef(int64 * pos_cmd, int16 n_axis)									// get cyclic position command reference from controller
{
  	int32		pos_tmp;

	pos_tmp			=	(n_axis == 0) ? /*(gs_get_pp_pcmd(n_axis)*/(*pFPGA_AXIS0_CMD_POS_REF) : ((*pFPGA_AXIS1_CMD_POS_REF));
        if(gSevDrv.sev_obj[n_axis].pos.seq.prm.psrc_sel==NET_SYNC_INTERP_PCMD)
        {
          pos_cmd		=	(int64_t)pos_tmp; 
          
        }
        else {
           *pos_cmd		=	(((int64_t)pos_tmp)>> 8); 
        }
  																// 2^24 by  one circle
	return	TRUE;
}
//**********************************************************************************************************
int16		SclGetCycCmdVelRef(int32 * vel_cmd, int16 n_axis)									// get cyclic velocity command reference from controller
{
  	*vel_cmd		=	(n_axis == 0) ? (*pFPGA_AXIS0_CMD_VEL_REF) : ((*pFPGA_AXIS1_CMD_VEL_REF));
	return	TRUE;
}
//**********************************************************************************************************
int16		SclGetCycCmdTqrRef(int32 * tqr_cmd, int16 n_axis)									// get cyclic torque command reference form controller
{
  	*tqr_cmd		=	(n_axis == 0) ? (*pFPGA_AXIS0_CMD_TQR_REF) : ((*pFPGA_AXIS1_CMD_TQR_REF));
	return	TRUE;
}
//**********************************************************************************************************
int16		SclSetCycCmdPosFb(int32 * pos_fb, int16 n_axis)										// set cyclic position feedback to controller
{
  	if (n_axis == 0)
	{
	  	*pFPGA_AXIS0_CMD_POS_FB		=	*pos_fb;
	}
	else
	{
	  	*pFPGA_AXIS1_CMD_POS_FB		=	*pos_fb;
	}

	return	TRUE;
}
//**********************************************************************************************************

int16		SclSetCycCmdVelFb(int32 * vel_fb, int16 n_axis)										// set cyclic velocity feedback to controller
{
  	if (n_axis == 0)
	{
	  	*pFPGA_AXIS0_CMD_VEL_FB		=	*vel_fb;
	}
	else
	{
	  	*pFPGA_AXIS1_CMD_VEL_FB		=	*vel_fb;
	}

	return	TRUE;
}
//**********************************************************************************************************

int16		SclSetCycCmdTqrFb(int32 * tqr_fb, int16 n_axis)										// set cyclic torque feedback to controller
{
  	if (n_axis == 0)
	{
	  	*pFPGA_AXIS0_CMD_TQR_FB		=	*tqr_fb;
	}
	else
	{
	  	*pFPGA_AXIS1_CMD_TQR_FB		=	*tqr_fb;
	}

        gs_port_set_tqr_fed(n_axis,tqr_fb);
	return	TRUE;
}

int16		SclSetPerrCompToEnc(int32 * perr, int16 n_axis)
{
  	if (n_axis == 0)
	{
  		*pFPGA_ENC_ERR_COMP_AXIS0		=	*perr;
	}
	else
	{
  		*pFPGA_ENC_ERR_COMP_AXIS1		=	*perr;
	}
  	return	TRUE;
}
int16		SclSetPosCtlErrFb(int32 * pos_err, int16 n_axis)
{
  	if (n_axis == 0)
	{
  		*pFPGA_AXIS0_CMD_PERR_FB		=	*pos_err;
	}
	else
	{
  		*pFPGA_AXIS1_CMD_PERR_FB		=	*pos_err;
	}

  	return	TRUE;
}


// master &  slave servo driver command
int16		SclSetSlaveCycCmdCtlWord(Uint16 * ctl_word, int16 n_axis)
{
	*pFPGA_TO_SLAVE0_CTL_WORD		=	*ctl_word;

  	return	TRUE;
}

int16		SclSetSlaveCycCmdPosRef(int32 * pos_cmd, int16 n_axis)                             	// set cyclic position command reference to slave servo driver
{
  	return	TRUE;
}
int16		SclSetSlaveCycCmdVelRef(int32 * vel_cmd, int16 n_axis)									// set cyclic velocity command reference to slave servo driver
{
  	return	TRUE;
}
int16		SclSetSlaveCycCmdTqrRef(int32 * tqr_cmd, int16 n_axis)									// set cyclic torque command reference to slave servo driver
{
        //Modified by zhang.dechong
  	//*pFPGA_TO_SLAVE0_CURR_CMD		=	*tqr_cmd;

        *(vUint16 *)pFPGA_TO_SLAVE0_CURR_CMD			=	*(Uint16 *)tqr_cmd;
  	*(((vUint16 *)pFPGA_TO_SLAVE0_CURR_CMD) + 1)		=	*(((Uint16 *)tqr_cmd )+ 1);

        return	TRUE;
}
// get cyclic state word information form slave servo driver
int16		SclGetSlaveCycCmdStsWord(Uint16 * sts_word, int16 n_axis)
{
        //Modified by zhang.dechong
        //__asm volatile (" dsb \n "::: "memory");

        *sts_word		=	(*pFPGA_RD_SLAVE0_STS_WORD);

  	return	TRUE;
}
// get cyclic position feedback from slave servo driver
int16		SclGetSlaveCycCmdPosFb(Uint32 * pos_fb, int16 n_axis)
{
        //Modified by zhang.dechong
  	//*pos_fb			=	(*pFPGA_RD_SLAVE0_POS_FB);

    	*(Uint16 *)pos_fb	        =	*(Uint16 *)pFPGA_RD_SLAVE0_POS_FB;
	*(((Uint16 *)pos_fb) + 1)       =	*(((Uint16 *)pFPGA_RD_SLAVE0_POS_FB)+ 1);
  	return	TRUE;
}
int16		SclGetSlaveCycCmdVelFb(int32 * vel_fb, int16 n_axis)									// get cyclic velocity feedback from slave servo driver
{
    	*(Uint16 *)vel_fb	        =	*(Uint16 *)pFPGA_RD_SLAVE0_SPD_FB;
		*(((Uint16 *)vel_fb) + 1)       =	*(((Uint16 *)pFPGA_RD_SLAVE0_SPD_FB)+ 1);

  	return	TRUE;
}
int16		SclGetSlaveCycCmdTqrFb(int32 * tqr_fb, int16 n_axis)									// get cyclic torque feedback from slave servo driver
{
  	return	TRUE;
}

int16 CIA402_MachineState(void *p_sev)
{

   SERVO_DRV	* m_sev=(SERVO_DRV	* )p_sev;


  for (int16_t i = 0; i < EFFEC_SEV_AXIS_NUM; i++)
  {
   //if((m_sev->sev_obj[i].pos.seq.prm.cmd_src_sel != DRV_CMD_PULSE_ADC_SRC))
    {
      EcatSevMachine(&m_sev->sev_obj[i],i);
      //DSP_RAM_WRITE_FINISH();
    }
  }

  return	TRUE;
}

int16 CIA402_Update(void *p_sev_all)
{
  SERVO_DRV * m_drv=p_sev_all;
  DSP_RAM_READ_BEGIN();
  //if((m_sev->sev_obj[i].pos.seq.prm.psrc_sel == PROF_POS_NET_SET_PCMD))
  {
    for (int16_t i = 0; i < EFFEC_SEV_AXIS_NUM; i++)
    {
      EcatSevInnData(&m_drv->sev_obj[i],i);
    }
    //DSP_RAM_WRITE_FINISH();
  }
  DSP_RAM_WRITE_FINISH();
  DSP_RAM_READ_FINISH();
  return	TRUE;
}

////////////////////////////////////////////////////////// no more /////////////////////////////////////////////////////
