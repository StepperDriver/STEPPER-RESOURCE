#ifndef		__HALRESRZT2M_H__
#define		__HALRESRZT2M_H__

// encoder regsiser address version define in FPGA
#define		FPGA_ENC_REG_4R		0									// old encoder address define in 4R with DSP version (V123)
#define		FPGA_ENC_REG_6R		1									// new encoder address define in 6R 

#define		FPGA_ENC_REG_ADDR_REV			FPGA_ENC_REG_6R			// version select for encoder regsiser address define 

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#define		FPGA_AMB1_ADRR_BASE			0x50000000
#define	        pFPGA_AMB1_ADRR_BASE		((vUint16 *)0x50000000)

// power manage register enable bit
#define		FPGA_DBUS_BRK_BIT  			0x0001
#define		FPGA_SW_RELAY_BIT  			0x0002
#define 	FPGA_SOFT_RELAY_BIT  		0x0004
#define		FPGA_FAB_EN_BIT				0x0008

#define		FPGA_FAN_SPD_BIT			0x0180
// power axis control register enable bit
#define		FPGA_PWM_DRV_EN_BIT			0x0001
#define		FPGA_PWM_HIGH_DRV_EN_BIT	0x0002
#define		FPGA_MOT_BRAKE_EN_BIT		0x0004
#define		FPGA_MOT_BRAKE_POL_BIT		0x0008

// FPGA GPIO control bit
#define		FPGA_GPIO1_BIT				0x0004
#define		FPGA_GPIO2_BIT  			0x0008
#define		FPGA_GPIO3_BIT  			0x0010
#define 	FPGA_GPIO4_BIT  			0x0020
// Emergency stop digital IO bit
#define		DIGIT_IO_STOP_BIT			0x0080
// GLINK2 Reference write & read flag
#define		GLINK2_WRITE_STS_BIT		        0x0001
#define		GLINK2_READ_STS_BIT			0x0002

//FPGA Instantaneous Over Current zhang.dechong
#define         FPGA_IOC_MASK_FLAG                      (0X2000)

// encoder comb type define
#define         ABS_ONLY_COMB_TYPE                      0
#define         SIN_COS_PLUS_INDEX_COMB_TYPE            1
#define         SIN_COS_PLUS_ABS_COMB_TYPE              2
#define         SINGLE_RESOLVER_COMB_TYPE               3
#define         MULTI_RESOLVER_COMB_TYPE                4
#define         ABZ_ONLY_COMB_TYPE                      5
#define         AB_PLUS_ABS_COMB_TYPE                   6
#define         REMOTE_ENC_COMB_TYPE                    8
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// FPGA config finished test flag
#define		pFPGA_CONFIG_TEST			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x002))

#define		pFPGA_STO_ALARM_IN			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x008))

#define		pFPGA_ENC_READY_FLAG		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x010))

#define		pFPGA_GLINK2_SYNC_STS		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x012))

#define		pFPGA_GLINK2_ABS_CLK		((Uint32 *)(FPGA_AMB1_ADRR_BASE + 0x01c))

typedef union
{
    struct
    {
        Uint16 GCNT  : 12;
        Uint16 RSVD  : 3;
        Uint16 SYNCF : 1;
    }bits;
    
    Uint16 all;
  
  
}glink2_sync_sts_t;

///////////////////////////////////////////////////////////////////////////////////////////////////////////
// FPGA INTERRUPT PERIOD REGISTER DEFINE
#define		pFPGA_ISR_EX_SYNC_EN_REG		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x020))
#define		pFPGA_ISR_FRE_HI_PRI_REG		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x022))												// high priority interrupt frequency register
#define		pFPGA_ISR_FRE_MD_PRI_REG		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x024))												// middle priority interrupt frequency register
#define		pFPGA_ISR_FRE_LW_PRI_REG		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x026))												// low priority interrupt frequency register

///////////////////////////////////////////////////////////////////////////////////////////////////////////
#define		pFPGA_EHMI_RESOLUTION_REG		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x01A))

///////////////////////////////////////////////////////////////////////////////////////////////////////////
// system absolute time (64bit = 4 words little-endian, read only; format defined by system, stored raw into black-box)
#define		pFPGA_SYS_TIME_W0			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x0A0))		// Time[15:0]
#define		pFPGA_SYS_TIME_W1			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x0A2))		// Time[31:16]
#define		pFPGA_SYS_TIME_W2			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x0A4))		// Time[47:32]
#define		pFPGA_SYS_TIME_W3			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x0A6))		// Time[63:48]


///////////////////////////////////////////////////////////////////////////////////////////////////////////
#define		HalFpgaExIsrEN()				((*pFPGA_ISR_EX_SYNC_EN_REG)		=	1)
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#if (FPGA_ENC_REG_ADDR_REV == FPGA_ENC_REG_4R)
// encoder resource define in 4R 
	#define		pFPGA_ABS_ENCD0				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x100))
	#define		pFPGA_ABS_ENCD1				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x104))

	#define		pFPGA_INC_ENCD0				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x118))
	#define		pFPGA_INC_ENCD1				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x11c))

	#define		pFPGA_CFG_ENCD0				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x10C))
	#define		pFPGA_CFG_ENCD1				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x10E))

	#define		pFPGA_ALM_STS_ENCD0			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x110))
	#define		pFPGA_ALM_STS_ENCD1			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x112))

	#define		pFPGA_ALM_CLR_ENCD0			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x114))
	#define		pFPGA_ALM_CLR_ENCD1			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x116))

	#define		pFPGA_LINE_NUM_ENCD0		((Uint32 *)(FPGA_AMB1_ADRR_BASE + 0x114))
	#define		pFPGA_LINE_NUM_ENCD1		((Uint32 *)(FPGA_AMB1_ADRR_BASE + 0x124))

#else
// encoder resource define in 6R 
	#define		pFPGA_ABS_ENCD0				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x118))
	#define		pFPGA_ABS_ENCD1				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x128))
	
	#define		pFPGA_ABS_MULTI_ENCD0		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x11C))
	#define		pFPGA_ABS_MULTI_ENCD1		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x13C))

	#define		pFPGA_ABS_ENCD0_SEC			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x138))
	#define		pFPGA_ABS_ENCD1_SEC			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x148))		
//---------------------------------------------------------------------------------------------------------
	#define		pFPGA_INC_ENCD0				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x118))
	#define		pFPGA_INC_ENCD1				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x128))

	#define		pFPGA_CFG_ENCD0				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x110))
	#define		pFPGA_CFG_ENCD0_HIGH		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x112))

	#define		pFPGA_CFG_ENCD1				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x120))
	#define		pFPGA_CFG_ENCD1_HIGH		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x122))

	#define		pFPGA_CFG_ENCD0_SEC			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x130))
	#define		pFPGA_CFG_ENCD0_SEC_HIGH	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x132))

	#define		pFPGA_CFG_ENCD1_SEC			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x140))
	#define		pFPGA_CFG_ENCD1_SEC_HIGH	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x142))


	#define		pFPGA_ALM_STS_ENCD0			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x190))
	#define		pFPGA_ALM_STS_ENCD1			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x192))

	#define		pFPGA_ALM_STS_ENCD0_SEC		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x194))
	#define		pFPGA_ALM_STS_ENCD1_SEC		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x196))

	#define		pFPGA_LINE_NUM_ENCD0		((Uint32 *)(FPGA_AMB1_ADRR_BASE + 0x114))
	#define		pFPGA_LINE_NUM_ENCD1		((Uint32 *)(FPGA_AMB1_ADRR_BASE + 0x124))

	#define		pFPGA_LINE_NUM_ENCD0_SEC	((Uint32 *)(FPGA_AMB1_ADRR_BASE + 0x134))
	#define		pFPGA_LINE_NUM_ENCD1_SEC	((Uint32 *)(FPGA_AMB1_ADRR_BASE + 0x144))

#endif

#define         pFPGA_ENCD_AXIS_SEL_ID          ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x104))   
#define         pFPGA_ENCD_PAGE_ID              ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x106))   

#define         pFPGA_ENCD_COMB_TYPE            ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1F0))    
#define         pFPGA_SIN_COS_DIFF_ABS          ((Uint32 *)(FPGA_AMB1_ADRR_BASE + 0x1F0))    
   
#define         pFPGA_ABS_LINE_NUM              ((Uint32 *)(FPGA_AMB1_ADRR_BASE + 0x1F4))  
#define         pFPGA_SIN_COS_CFG               ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1F4)) 

#define         pFPGA_SIN_COS_ADC_GAIN          ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1F6)) 
//---------------------------------------------------------------------------------------------------------
#define			pFPGA_PULSE_AB_LINE_CNT_LOW		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1F0))
#define			pFPGA_PULSE_AB_LINE_CNT_HIGH	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1F2))

#define			pFPGA_PULSE_SHIFT_NUM			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1F4)) 
#define			pFPGA_PULSE_AB_OUT_MODEL		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1F6)) 

#define			pFPGA_PULSE_AB_OUT_GEAR_DEN_LOW		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1F8))
#define			pFPGA_PULSE_AB_OUT_GEAR_DEN_HIGH	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1FA))

#define			pFPGA_PULSE_AB_OUT_GEAR_NUM_LOW		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1FC))
#define			pFPGA_PULSE_AB_OUT_GEAR_NUM_HIGH	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1FE))

#define			pFPGA_PULSE_ABS_PROTOCOL_VALUE	((Uint32 *)(FPGA_AMB1_ADRR_BASE + 0x1F0)) 
#define			pFPGA_PULSE_ABS_PROTOCOL_LOW	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1F0)) 
#define			pFPGA_PULSE_ABS_PROTOCOL_HIGH	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1F2)) 

#define			pFPGA_ENC_CTRL_STS0_AXIS0		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1B0)) 				
#define			pFPGA_ENC_CTRL_STS0_AXIS1		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1C0)) 	

#define			pFPGA_ENC_CTRL_STS0_AXIS0_SEC	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1D0)) 				
#define			pFPGA_ENC_CTRL_STS0_AXIS1_SEC	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1E0)) 	

#define			pFPGA_ENC_PULSE_FILT_SEL_AXIS0	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1B2)) 
#define			pFPGA_ENC_PULSE_FILT_SEL_AXIS1	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x1C2)) 

#define			pFPGA_AUX_ENC_VALUE_AXIS0		((int32 *)(FPGA_AMB1_ADRR_BASE + 0x1B8)) 
#define			pFPGA_AUX_ENC_VALUE_AXIS1		((int32 *)(FPGA_AMB1_ADRR_BASE + 0x1C8)) 

#define			pFPGA_ENC_ERR_COMP_AXIS0		((int32 *)(FPGA_AMB1_ADRR_BASE + 0x810)) 
#define			pFPGA_ENC_ERR_COMP_AXIS1		((int32 *)(FPGA_AMB1_ADRR_BASE + 0x814)) 

#define			pFPGA_PRM_ENC_CFG_EXT_RSV_LOW	((int16 *)(FPGA_AMB1_ADRR_BASE + 0x1f8)) 
#define			pFPGA_PRM_ENC_CFG_EXT_RSV_HIGH	((int16 *)(FPGA_AMB1_ADRR_BASE + 0x1fA)) 

#define			pFPGA_PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW		((int16 *)(FPGA_AMB1_ADRR_BASE + 0x1fC))
#define			pFPGA_PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH		((int16 *)(FPGA_AMB1_ADRR_BASE + 0x1fE))
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// ADC sample module define
// Glink2 command regeister address area define
#define			FPGA_ADC_SAMPLE_BASE		                (FPGA_AMB1_ADRR_BASE + 0x300)

#define			FPGA_ADC_AXIS0_SAMPLE_BASE	                (FPGA_ADC_SAMPLE_BASE + 0x20)
#define			FPGA_ADC_AXIS1_SAMPLE_BASE	                (FPGA_ADC_SAMPLE_BASE + 0x50)  
  
#define         pFPGA_EX_CMD_ADC_AXIS0                          (int16 *)(FPGA_ADC_AXIS0_SAMPLE_BASE + 0x10)    
#define         pFPGA_EX_CMD_ADC_AXIS1                          (int16 *)(FPGA_ADC_AXIS1_SAMPLE_BASE + 0x10)  

//zhang.dechong add 
#define         pFPGA_CHANNEL2_ADC_AXIS0                        (int16 *)(FPGA_ADC_AXIS0_SAMPLE_BASE + 0x18)    
#define         pFPGA_CHANNEL2_ADC_AXIS1                        (int16 *)(FPGA_ADC_AXIS1_SAMPLE_BASE + 0x18)


#define			FPGA_DAC_AXIS0_SAMPLE_BASE	                (FPGA_ADC_SAMPLE_BASE + 0xA0)
#define         pFPGA_DAC_OUTPUT_AXIS0                      (int16 *)(FPGA_DAC_AXIS0_SAMPLE_BASE)
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// power manage hardware resource
#define			pFPGA_POWER_MAG_AXIS0			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x700))
#define			pFPGA_POWER_MAG_AXIS1			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x702))
#define			pFPGA_POWER_FAN_DUTY_AXIS0		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x704))
#define			pFPGA_POWER_FAN_DUTY_AXIS1		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x706))

#define			pFPGA_POWER_CTL_AXIS0			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x710))
#define			pFPGA_POWER_CTL_AXIS1			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x712))

#define			pFPGA_POWER_ALM_AXIS0			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x720))
#define			pFPGA_POWER_ALM_AXIS1			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x722))

#define			pFPGA_STO_CTL_AXIS0			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x728))
#define			pFPGA_STO_CTL_AXIS1			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x72A))


#define         pFPGA_POWER_OC_DUTY_AXIS0       ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x730))
#define         pFPGA_POWER_OC_DUTY_AXIS1       ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x732))

#define			pFPGA_DIGIT_IO_IN_ADR			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x400))
#define			pFPGA_GPIO_ADR					((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x414))

#define			pFPGA_LED_STATE_DISP_AXIS0		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x792))
#define			pFPGA_LED_DISP_MODE_AXIS0		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x796))
//---------------------------------------------------------------------------------------------------------
#define			pFPGA_CURR_ADC_SAMP_SEL			(vint16 *)(FPGA_AMB1_ADRR_BASE + 0x7A8)

#define         pFPGA_CURR_ADC_IU_AXIS0         (vint16 *)(FPGA_AMB1_ADRR_BASE + 0x7b0)
#define         pFPGA_CURR_ADC_IV_AXIS0         (vint16 *)(FPGA_AMB1_ADRR_BASE + 0x7b2)
#define         pFPGA_CURR_ADC_IW_AXIS0         (vint16 *)(FPGA_AMB1_ADRR_BASE + 0x7b4)

#define			pFPGA_ADC_UDC_AXIS0				(vint16 *)(FPGA_AMB1_ADRR_BASE + 0x7b6)
#define			pFPGA_ADC_NTC_AXIS0				(vint16 *)(FPGA_AMB1_ADRR_BASE + 0x7b8)
#define			pFPGA_ADC_IGBT_AXIS0			(vint16 *)(FPGA_AMB1_ADRR_BASE + 0x7bA)

#define         pFPGA_CURR_ADC_IU_AXIS1         (vint16 *)(FPGA_AMB1_ADRR_BASE + 0x7d0)
#define         pFPGA_CURR_ADC_IV_AXIS1         (vint16 *)(FPGA_AMB1_ADRR_BASE + 0x7d2)
#define         pFPGA_CURR_ADC_IW_AXIS1         (vint16 *)(FPGA_AMB1_ADRR_BASE + 0x7d4)

#define			pFPGA_ADC_UDC_AXIS1				(vint16 *)(FPGA_AMB1_ADRR_BASE + 0x7D6)
#define			pFPGA_ADC_NTC_AXIS1				(vint16 *)(FPGA_AMB1_ADRR_BASE + 0x7D8)
#define			pFPGA_ADC_IGBT_AXIS1			(vint16 *)(FPGA_AMB1_ADRR_BASE + 0x7DA)
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// axis general IO resource
#define         pFPGA_DIGIT_IO_OUT_AXIS0        ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x420))
#define			pFPGA_DIGIT_IO_OUT_POL_AXIS0	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x428))
#define         pFPGA_DIGIT_IO_IN_AXIS0         ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x4A0))
#define			pFPGA_DIGIT_IO_IN_POL_AXIS0		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x4A4))

#define         pFPGA_DIGIT_IO_OUT_AXIS1        ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x440))
#define			pFPGA_DIGIT_IO_OUT_POL_AXIS1	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x448))
#define         pFPGA_DIGIT_IO_IN_AXIS1         ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x4B0))
#define			pFPGA_DIGIT_IO_IN_POL_AXIS1		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x4B4))

#define			pFPGA_DIGIT_IO_CFG_ADDR			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x404))
#define			pFPGA_DIGIT_IO_CFG_DATA			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x408))	

#define			pFPGA_DIGIT_IO_OUT_MASK_AXIS0	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x434))
#define			pFPGA_DIGIT_IO_OUT_MASK_AXIS1	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x436))

#define			FPGA_IO_IN_POS_LIM_OFST			0x1000
#define			FPGA_IO_IN_NEG_LIM_OFST			0x1002
#define			FPGA_IO_IN_HOME_SW_OFST			0x1004

#define			FPGA_IO_OUT_COMPARE_OFST		0x1040
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// triger register define
#define			pFPGA_TRIG_CFG_A_AXIS0			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x200))
#define			pFPGA_TRIG_CFG_B_AXIS0			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x202))

#define			pFPGA_TRIG_CFG_A_AXIS1			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x204))
#define			pFPGA_TRIG_CFG_B_AXIS1			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x206))

#define			pFPGA_TRIG_ENC_RES_LOW_AXIS0	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x250))
#define			pFPGA_TRIG_ENC_RES_LOW_AXIS1	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x252))

#define			pFPGA_TRIG_ENC_RES_ALL_AXIS0	((Uint32 *)(FPGA_AMB1_ADRR_BASE + 0x280))
#define			pFPGA_TRIG_ENC_RES_ALL_AXIS1	((Uint32 *)(FPGA_AMB1_ADRR_BASE + 0x288))
// Tuning command hardware register resource
#define			pFPGA_TUNING_CMD_START			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x800))
#define			pFPGA_TUNING_ACP_FLAG			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x004))

// FPGA FIFO FOR WAVE DISPLAY 
#define			pFPGA_FIFO_ENTRY				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xc00))	
#define			pFPGA_FIFO_ENTRY32				((Uint32 *)(FPGA_AMB1_ADRR_BASE + 0xc00))	
#define			pFPGA_FIFO_ENTRY64				((Uint64 *)(FPGA_AMB1_ADRR_BASE + 0xc00))	
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#define			pFPGA_GLINK2_WR_FLAG			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x018))
#define			pFPGA_KESAI_SDO_ADR_BASE		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x900))

// Glink2 command regeister address area define
#define			FPGA_GLINK2_CMD_BASE			(FPGA_AMB1_ADRR_BASE + 0x500)

#define			FPGA_GLINK2_AXIS0_CMD_BASE		(FPGA_GLINK2_CMD_BASE + 8)
#define			FPGA_GLINK2_AXIS1_CMD_BASE		(FPGA_GLINK2_CMD_BASE + 48)

// axis 0 command pointer define
#define			pFPGA_AXIS0_CMD_CTL_WORD	(vUint16 *)(FPGA_GLINK2_AXIS0_CMD_BASE)
#define			pFPGA_AXIS0_CMD_STS_WORD	(vUint16 *)(FPGA_GLINK2_AXIS0_CMD_BASE + 0x02)

#define			pFPGA_AXIS0_CMD_POS_PROF_REF	(int32 *)(FPGA_GLINK2_AXIS0_CMD_BASE + 0x08)

#define			pFPGA_AXIS0_CMD_POS_REF		(int32 *)(FPGA_GLINK2_AXIS0_CMD_BASE + 0x04)
#define			pFPGA_AXIS0_CMD_VEL_REF		(int32 *)(FPGA_GLINK2_AXIS0_CMD_BASE + 0x0c)
#define			pFPGA_AXIS0_CMD_TQR_REF		(int32 *)(FPGA_GLINK2_AXIS0_CMD_BASE + 0x10)

#define			pFPGA_AXIS0_CMD_POS_FB		(int32 *)(FPGA_GLINK2_AXIS0_CMD_BASE + 0x14)
#define			pFPGA_AXIS0_CMD_VEL_FB		(int32 *)(FPGA_GLINK2_AXIS0_CMD_BASE + 0x18)
#define			pFPGA_AXIS0_CMD_TQR_FB		(int32 *)(FPGA_GLINK2_AXIS0_CMD_BASE + 0x1c)
#define			pFPGA_AXIS0_CMD_PERR_FB		(int32 *)(FPGA_GLINK2_AXIS0_CMD_BASE + 0x20)
// axis 1 command pointer define
#define			pFPGA_AXIS1_CMD_CTL_WORD	(vUint16 *)(FPGA_GLINK2_AXIS1_CMD_BASE)
#define			pFPGA_AXIS1_CMD_STS_WORD	(vUint16 *)(FPGA_GLINK2_AXIS1_CMD_BASE + 0x02)

#define			pFPGA_AXIS1_CMD_POS_REF		(int32 *)(FPGA_GLINK2_AXIS1_CMD_BASE + 0x04)
#define			pFPGA_AXIS1_CMD_VEL_REF		(int32 *)(FPGA_GLINK2_AXIS1_CMD_BASE + 0x0c)
#define			pFPGA_AXIS1_CMD_TQR_REF		(int32 *)(FPGA_GLINK2_AXIS1_CMD_BASE + 0x10)

#define			pFPGA_AXIS1_CMD_POS_FB		(int32 *)(FPGA_GLINK2_AXIS1_CMD_BASE + 0x14)
#define			pFPGA_AXIS1_CMD_VEL_FB		(int32 *)(FPGA_GLINK2_AXIS1_CMD_BASE + 0x18)
#define			pFPGA_AXIS1_CMD_TQR_FB		(int32 *)(FPGA_GLINK2_AXIS1_CMD_BASE + 0x1c)
#define			pFPGA_AXIS1_CMD_PERR_FB		(int32 *)(FPGA_GLINK2_AXIS1_CMD_BASE + 0x20)
// glink2 read & write flah function 
#define			GLINK2_WRITE_FINISH()		((*pFPGA_GLINK2_WR_FLAG) |= GLINK2_WRITE_STS_BIT)

#define			GLINK2_READ_BEGIN()			((*pFPGA_GLINK2_WR_FLAG) |= GLINK2_READ_STS_BIT)
#define			GLINK2_READ_FINISH()		((*pFPGA_GLINK2_WR_FLAG) &= (~GLINK2_READ_STS_BIT))

#define			pFPGA_PT_SYNC_MODAL			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x202E))

#define			pFPGA_STATION_STATION_ID	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x2006))
#define			pFPGA_STATION_RSVA			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x2002))
#define			pFPGA_RNNET_DUAT_STATE		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x2000))

#define			pFPGA_NET_PORT_ERR_A		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x2008))
#define			pFPGA_NET_PORT_ERR_B		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x200A))


//zhang.dechong add modbus id setting reg
#define			pFPGA_MODBUS_ADDR_SET	        ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x2120))



//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// glink2 data transform from master to slave
#define			pFPGA_TO_SLAVE0_CTL_WORD	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x2800))
#define			pFPGA_TO_SLAVE0_CURR_CMD	((int32 *)(FPGA_AMB1_ADRR_BASE + 0x280E))
#define			pFPGA_RD_SLAVE0_STS_WORD	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x2800))
#define			pFPGA_RD_SLAVE0_POS_FB		((int32 *)(FPGA_AMB1_ADRR_BASE + 0x2802))
#define			pFPGA_RD_SLAVE0_SPD_FB		((int32 *)(FPGA_AMB1_ADRR_BASE + 0x2806))

#define			pFPGA_RD_SLAVE0_MUTI_ABS_POS    ((int32 *)(FPGA_AMB1_ADRR_BASE + 0x2814))


#define			pFPGA_NET_PORT_TIM_CNT		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x2030))

#define			pFPGA_NET_USER_REG_A		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x3000))
#define			pFPGA_NET_USER_REG_B		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x3002))

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// FPGA GPIO MANAGE 
#define 		FPGA_GPIO1_SET()  			((*pFPGA_GPIO_ADR) |= FPGA_GPIO1_BIT)
#define 		FPGA_GPIO2_SET()  			((*pFPGA_GPIO_ADR) |= FPGA_GPIO2_BIT)
#define 		FPGA_GPIO3_SET()  			((*pFPGA_GPIO_ADR) |= FPGA_GPIO3_BIT)
#define 		FPGA_GPIO4_SET()  			((*pFPGA_GPIO_ADR) |= FPGA_GPIO4_BIT)


#define 		FPGA_GPIO1_CLEAR()  		((*pFPGA_GPIO_ADR) &= (~FPGA_GPIO1_BIT))
#define 		FPGA_GPIO2_CLEAR()  		((*pFPGA_GPIO_ADR) &= (~FPGA_GPIO2_BIT))
#define 		FPGA_GPIO3_CLEAR()  		((*pFPGA_GPIO_ADR) &= (~FPGA_GPIO3_BIT))
#define 		FPGA_GPIO4_CLEAR()  		((*pFPGA_GPIO_ADR) &= (~FPGA_GPIO4_BIT))

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
typedef struct
{
	Uint32 gantry_en 		: 1;																	//0 : close , 1 : enable
	Uint32 gantry_model 	: 1;																	////0 default,(one master one slaver) 1 : others
	Uint32 gantry_type 		: 1; 																	//0 : master 1 : slaver
	Uint32 gantry_cfg 		: 1; 																	//0 : the dma cfg by dsp. 1 : dma cfg by motion card.
	Uint32 reserve			: 12;
	Uint32 relation_id 		: 8;																	// which station is related to
	Uint32 master_axi_id 	: 4;																	//0~3, other reserve
	Uint32 slaver_axi_id 	: 4;																	// 0~3, other reserve
}StGantryCfgBit;

typedef union
{
	StGantryCfgBit bit;
	Uint32	all;
}StGantryCfg;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// FPGA PWM MODULE REGISTER
#define			pFPGA_PWM_CTL_AXIS0			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x718))

#define			pFPGA_PWM_FRE_AXIS0			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x740))
#define			pFPGA_PWM_DUTY_U_AXIS0		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x742))
#define			pFPGA_PWM_DUTY_V_AXIS0		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x744))
#define			pFPGA_PWM_DUTY_W_AXIS0		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x746))
#define			pFPGA_PWM_DEAD_TIME_AXIS0	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x748))
//---------------------------------------------------------------------------------------------------------
#define			pFPGA_PWM_CTL_AXIS1			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x71A))

#define			pFPGA_PWM_FRE_AXIS1			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x750))
#define			pFPGA_PWM_DUTY_U_AXIS1		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x752))
#define			pFPGA_PWM_DUTY_V_AXIS1		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x754))
#define			pFPGA_PWM_DUTY_W_AXIS1		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x756))
#define			pFPGA_PWM_DEAD_TIME_AXIS1	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x758))

//------------------------------------------------------------------------------------------------------
// FPGA ENCODER EXTENSION REGISTER
#define                pFPGA_ENC2_FB_SEL                ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x830))
//------------------------------------------------------------------------------------------------------
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// FPGA POSTION CONPARISON MODULE REGISTER zhang.dechong add
#define                FPGA_POS_COM_MAX_NUM             (64)
#define                pFPGA_COM1_REG_CTRL_LOW          ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA00))
#define                pFPGA_COM1_REG_CTRL_HIGH         ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA02))
#define                pFPGA_COM1_POS_NUM               ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA04))
#define                pFPGA_COM1_PULSE_CTRL            ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA06))
#define                pFPGA_COM1_START_LOW             ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA08))
#define                pFPGA_COM1_START_HIGH            ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA0A))
#define                pFPGA_COM1_POS_INIT_LOW          ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA0C))
#define                pFPGA_COM1_POS_INIT_HIGH         ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA0E))
#define                pFPGA_COM1_POS_RAM_ADDR          ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA1C))
#define                pFPGA_COM1_POS_DATA              ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA1E))
#define                FPGA_COM1_START_ADDR             (0)

#define                pFPGA_COM2_REG_CTRL_LOW          ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA20))
#define                pFPGA_COM2_REG_CTRL_HIGH         ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA22))
#define                pFPGA_COM2_POS_NUM               ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA24))
#define                pFPGA_COM2_PULSE_CTRL            ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA26))
#define                pFPGA_COM2_START_LOW             ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA28))
#define                pFPGA_COM2_START_HIGH            ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA2A))
#define                pFPGA_COM2_POS_INIT_LOW          ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA2C))
#define                pFPGA_COM2_POS_INIT_HIGH         ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA2E))
#define                pFPGA_COM2_POS_RAM_ADDR          ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA3C))
#define                pFPGA_COM2_POS_DATA              ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0xA3E))
#define                FPGA_COM2_START_ADDR             (0)

#define         pFPGA_DSP_RAM_CTL                       ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x2200))
#define         pFPGA_OTHER_FIELDBUS_CTL                ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x0502))

#define         pFPGA_AXIS1_DSP_RAM_SEV_CTL_WORD              ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x2208))
#define         pFPGA_AXIS1_DSP_RAM_SEV_STS_WORD              ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x220A))

#define		pFPGA_AXIS1_DSP_RAM_CMD_POS_REF		(int32 *)(FPGA_AMB1_ADRR_BASE + 0x220C)
#define		pFPGA_AXIS1_DSP_RAM_CMD_VEL_REF		(int32 *)(FPGA_AMB1_ADRR_BASE + 0x2214)
#define		pFPGA_AXIS1_DSP_RAM_CMD_TQR_REF		(int32 *)(FPGA_AMB1_ADRR_BASE + 0x2218)

#define		pFPGA_AXIS1_DSP_RAM_CMD_POS_fed		(int32 *)(FPGA_AMB1_ADRR_BASE + 0x221C)
#define		pFPGA_AXIS1_DSP_RAM_CMD_VEL_fed		(int32 *)(FPGA_AMB1_ADRR_BASE + 0x2220)
#define		pFPGA_AXIS1_DSP_RAM_CMD_TQR_fed		(int32 *)(FPGA_AMB1_ADRR_BASE + 0x2224)

#define         pFPGA_AXIS1_ENC2_ABS              ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x01A0))


#define         pFPGA_AXIS1_OUTPUT_IO              ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x2280))

// GLINK2 Reference write & read flag
#define		DSP_RAM_WRITE_STS_BIT		        0x0001
#define		DSP_RAM_READ_STS_BIT			0x0002

#define			DSP_RAM_WRITE_FINISH()		((*pFPGA_DSP_RAM_CTL) |= DSP_RAM_WRITE_STS_BIT)
#define			DSP_RAM_READ_BEGIN()		((*pFPGA_DSP_RAM_CTL) |= DSP_RAM_READ_STS_BIT)
#define			DSP_RAM_READ_FINISH()		((*pFPGA_DSP_RAM_CTL) &= (~DSP_RAM_READ_STS_BIT))

#define		pFPGA_FIELDBUS_TYPY		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x2300))

#define		pFPGA_DIP_VALUE		        ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x79E))
#define		pFPGA_FIELDBUS_CYCLETIME		((vUint32 *)(FPGA_AMB1_ADRR_BASE + 0x2302))

int16		HalGetAlarmIOInf(Uint16 * m_inf, int16	n_axis);										// include in BSP application procedure
int16		HalGetEncAlarmInf(Uint16 * m_inf, int16	n_axis);
int16		HalGetAbsEncStas(Uint16 * m_sts, int16	n_axis);
int16		HalGetSecAbsEncStas(Uint16 * m_sts, int16	n_axis);


int16		HalGetCurrSensorValue(int16 * m_ia, int16 * m_ib, int16 * m_ic, int16 n_axis);			// include in BSP application procedure
int16		HalGetVoltageSensorValue(int16 * m_vdc, int16 * m_va, int16 * m_vb, int16 n_axis);		// include in BSP application procedure
int16		HalGetPressureSensorValue(int16 * m_pre, int16 n_axis);									// include in BSP application procedure
int16		HalGetTemperatureSensorValue(int16 * m_tigbt, int16 * m_mot, int16 n_axis);			// include in BSP application procedure
int16		HalSetAdcInputSel(Uint16 m_sel, int16 n_axis);										// include in BSP application procedure (set adc input source select at init)

int16		HalGetRotatePosValue(Uint32 * m_pos1, Uint32 * m_pos2, Uint32 * m_pos3, int16 n_axis);	// include in BSP application procedure (pcode/a pointer to encoder data array[16])
int16		HalGetRotateSpeedValue(int16 * m_dpulse, int16 n_axis);									// include in BSP application procedure (pvel/a pointer to 	rotate speed value)	
int16		HalGetAbsPosValue(Uint32 * m_pos, Uint16 n_axis);										// get absolute encoder value
int16		HalGetEncPosValue(Uint32 * m_pos, Uint16 n_axis);										// get general encoder value

int16     	HalGetSecEncPosValue(int32 * m_pos, Uint16 n_axis);										// get the second encoder value
int16		HalGetAuxEncStas(Uint16 * m_sts, int16	n_axis);										// get auxencoder value
int16		HalGetMutiAbsPosValue(Uint32 * m_pos, Uint16 n_axis);									// get multicycle absolute position value
int16		HalGetSysAbsTime(Uint64 * m_time);														// get system absolute time raw value (64bit)
int16       HalGetSlvMutiAbsPosValue(Uint32 * m_pos, int16 n_axis);                                 

// get encoder value
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// encoder capture module interface function define
int16       HalEnableEncCapture(int16 n_axis);
int16       HalGetEncCaptureFlag(int16 n_axis);
int16       HalGetEncCaptureValue(Uint32 * m_pos, int16 n_axis);

// pulse direction position command function interface declare
int16       HalGetPulsePositionCommand(int32 * m_pulse, int16 n_axis);
int16       HalGetVoltageCmdSensorValue(int16 * m_vadc, int16 n_axis);
int16       HalGetVoltageLimitSensorValue(int16 * m_vlimit, int16 n_axis);

int16       HalSetDacOutputValue(int16 * m_vadc, int16 n_axis);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// general IO input or output register define
int16       HalGetIoInputValue(Uint16 * m_in, int16 n_axis);
int16       HalSetIoOutputValue(Uint16 * m_out, int16 n_axis);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
int16		HalSetThreePhasePwmDuty(Uint16 * m_da, Uint16 * m_db, Uint16 * m_dc, int16 n_axis);		// include in BSP application procedure (set three PWM duty)
int16		HalEnableThreePhasePwm(int16 n_axis);													// include in BSP application procedure (PWM initialize set)	
int16		HalEnableThreePhaseLowPwm(int16 n_axis);												// include in BSP application procedure (enable low side pwm output)	
int16		HalDisableThreePhasePwm(int16 n_axis);													// include in BSP application procedure (disable three phase pwm output)									
//-------------------------------------------------------------------------------------------------------
int16		HalEnableBrakePwmOutput(int16 n_axis);													// include in BSP application procedure (enable brake pwm output)
int16		HalDisableBrakePwmOutput(int16 n_axis);													// include in BSP application procedure (disable Brake pwm output)
int16		HalEnableOcPwmOutput(Uint16 * m_dt,int16 n_axis);										// include in BSP application procedure (enable over current protect pwm output)		
int16		HalDisableOcPwmOutput(int16 n_axis);													// include in BSP application procedure (disable over current protect pwm output)
int16		HalEnableRelayOutput(int16 n_axis);														// include in BSP application procedure (enable relay output)
int16		HalDisableRelayOutput(int16 n_axis);													// include in BSP application procedure (disable relay output)
int16		HalEnableFanOutput(int16 n_axis);														// include in BSP application procedure (enable fan output)
int16		HalDisableFanOutput(int16 n_axis);														// include in BSP application procedure (disable fan output)		

int16           HalSetFanPwmDuty(Uint16 m_duty, int16 n_axis);

int16           HalEnableStoOutput(int16 n_axis);
int16           HalDisableStoOutput(int16 n_axis);
//--------------------------------------------------------------------------------------------------------
int16		HalEnableDynamicBrakePwm(int16 n_axis);													// enable dynamic brake pwm output

int16		HalEnableHighEdgePowerDrv(int16 n_axis);												// enable high edge power driver output
int16		HalDisableHighEdgePowerDrv(int16 n_axis);												// disable high edge power driver output


int16		HalOutsideBrakeHold(int16 n_axis);														// outside brake hold interface function
int16		HalOutsideBrakeRelease(int16 n_axis);													// outside brake release interface function
//-------------------------------------------------------------------------------------------------------
// clear pwm fault trip status
int16		HalClearPwmFaultTripFlag(int16 n_axis);													// clear pwm fault trip flag

//-------------------------------------------------------------------------------------------------------
int16		HalSyncDspFpga(void);																	// synchronous DSP AND FPGA
int16		HalWaitForFpgaWork(void);																// wait for FPGA work
int16		HalEncReadySatus(void);
int16		HalGetPtSyncModal(void);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// get & set command information from controller
int16		SclGetCycCmdCtlWord(Uint16 * ctl_word, int16 n_axis);									// get cyclic control word information from controller			
int16		SclSetCycCmdStsWord(Uint16 * sts_word, int16 n_axis);									// set cyclic state word information form controller

int16		SclGetCycCmdPosRef(int64 * pos_cmd, int16 n_axis);										// get cyclic position command reference from controller		
int16		SclGetCycCmdVelRef(int32 * vel_cmd, int16 n_axis);										// get cyclic velocity command reference from controller
int16		SclGetCycCmdTqrRef(int32 * tqr_cmd, int16 n_axis);										// get cyclic torque command reference form controller

int16		SclSetCycCmdPosFb(int32 * pos_fb, int16 n_axis);										// set cyclic position feedback to controller
int16		SclSetCycCmdVelFb(int32 * vel_fb, int16 n_axis);										// set cyclic velocity feedback to controller
int16		SclSetCycCmdTqrFb(int32 * tqr_fb, int16 n_axis);										// set cyclic torque feedback to controller
int16		SclSetPerrCompToEnc(int32 * perr, int16 n_axis);
int16		SclSetPosCtlErrFb(int32 * pos_err, int16 n_axis);

// master &  slave servo driver command
int16		SclSetSlaveCycCmdCtlWord(Uint16 * ctl_word, int16 n_axis);								// set cyclic control word information to slave servo driver
int16		SclSetSlaveCycCmdPosRef(int32 * pos_cmd, int16 n_axis);                             	// set cyclic position command reference to slave servo driver
int16		SclSetSlaveCycCmdVelRef(int32 * vel_cmd, int16 n_axis);									// set cyclic velocity command reference to slave servo driver
int16		SclSetSlaveCycCmdTqrRef(int32 * tqr_cmd, int16 n_axis);									// set cyclic torque command reference to slave servo driver

int16		SclGetSlaveCycCmdStsWord(Uint16 * sts_word, int16 n_axis);								// get cyclic state word information form slave servo driver
int16		SclGetSlaveCycCmdPosFb(Uint32 * pos_fb, int16 n_axis);									// get cyclic position feedback from slave servo driver
int16		SclGetSlaveCycCmdVelFb(int32 * vel_fb, int16 n_axis);									// get cyclic velocity feedback from slave servo driver
int16		SclGetSlaveCycCmdTqrFb(int32 * tqr_fb, int16 n_axis);									// get cyclic torque feedback from slave servo driver

int16 CIA402_MachineState(void *p_sev);
int16 CIA402_Update(void *p_sev_all);
#endif
