#include "ph_res.h"
#include "cia402appl.h"
#include "cia402Interface.h"
#include "drv_core_com.h"
#include "inter_master.h"
#include "fieldbus_com.h"

#include "DspCpu.h"
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#define		FPGA_AMB1_ADRR_BASE			0x50000000
#define	        pFPGA_AMB1_ADRR_BASE		((vUint16 *)0x50000000)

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

#define		pFPGA_ABS_ENCD0				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x118))
#define		pFPGA_ABS_ENCD1				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x128))
	
#define		pFPGA_ABS_MULTI_ENCD0		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x11C))
#define		pFPGA_ABS_MULTI_ENCD1		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x12C))

#define		pFPGA_ABS_ENCD0_SEC			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x138))
#define		pFPGA_ABS_ENCD1_SEC			((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x148))		

#define		pFPGA_INC_ENCD0				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x118))
#define		pFPGA_INC_ENCD1				((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x128))
#define			pFPGA_DIGIT_IO_OUT_POL_AXIS0	((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x428))
#define         pFPGA_DIGIT_IO_IN_AXIS0         ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x4A0))


AxisFpgaMap g_axis_fpga_map[2] = {
    {.n_axis=0,.psev_ctl_word = pFPGA_AXIS1_DSP_RAM_SEV_CTL_WORD, .psev_sts_word = pFPGA_AXIS1_DSP_RAM_SEV_STS_WORD,.pfpga_cmd_cfg=pFPGA_OTHER_FIELDBUS_CTL,.pfpga_pos_ref=pFPGA_AXIS1_DSP_RAM_CMD_POS_REF,      \
    .pfpga_enc_single[0]=pFPGA_ABS_ENCD0,.pfpga_enc_multi[0]= pFPGA_ABS_MULTI_ENCD0,.pfpga_enc_inc[0]=pFPGA_INC_ENCD0,.pfpga_enc_single[1]=pFPGA_AXIS1_ENC2_ABS ,.pfpga_enc_multi[1]= pFPGA_ABS_MULTI_ENCD1,             \
    .pfpga_vel_ref=pFPGA_AXIS1_DSP_RAM_CMD_VEL_REF,.pfpga_tor_ref=pFPGA_AXIS1_DSP_RAM_CMD_TQR_REF,.pfpga_input_io=pFPGA_DIGIT_IO_IN_AXIS0,.pfpga_input_rev=pFPGA_DIGIT_IO_OUT_POL_AXIS0
    },
    
    {.n_axis=1
      
    }
};


static void platform_init(void)
{
    
}


static void protocol_stack_init(void)
{
  CiA402_Init();
  /*Create basic mapping*/
  APPL_GenerateMapping(&nPdInputSize,&nPdOutputSize);
  
  
}

static void app_device_init(void)
{
  hmi_init(gs_device_hmi());
  
  drv_core_com_init();
  inter_master_init();
  
  fieldbus_init(gs_device_fieldbus());
}

void dr_init()
{
   /* TODO: add your own code here */
    gs_device_manager_bind();
    platform_init();
    protocol_stack_init();
    app_device_init();
}

ecat_instance_t* ph_get_ecat_ctl()
{
  return gs_device_fieldbus()->ctl;
}

mutexHandle getSdoMutex()
{
  return g_devices.mutex[mutex_type_SDO];
}

uint16_t ph_get_fieldbus_write_flash_flag(int16_t n_axis)
{
  ph_get_ecat_ctl()->ctl.comm_ctl.all_save_flash_flag;
}

