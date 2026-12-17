#ifndef _D_BSP_API_H_
#define _D_BSP_API_H_

#include "d_common_api.h"


#define		FPGA_AMB1_ADRR_BASE			0x50000000
#define	        pFPGA_AMB1_ADRR_BASE		((vUint16 *)0x50000000)

#define		pFPGA_LED_STATE_DISP_AXIS0		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x792))
#define		pFPGA_LED_STATE_DISP_AXIS1		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x79A))
#define		pFPGA_LED_STATE_DISP_AXIS2		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x79C))
#define		pFPGA_LED_STATE_HMI_BTN		        ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x79E))



#define GSLD_BTN_MODE  ((*pFPGA_LED_STATE_HMI_BTN)&0x0008)>>3
#define GSLD_BTN_SET   ((*pFPGA_LED_STATE_HMI_BTN)&0x0001)

#define GSLD_BTN_UP    ((*pFPGA_LED_STATE_HMI_BTN)&0x0004)>>2
#define GSLD_BTN_DOWN  ((*pFPGA_LED_STATE_HMI_BTN)&0x0002)>>1


void dec_to_hex(int32_t num,int16_t range,uint32_t *hex);

typedef enum en_res_type
{
        RES_TYPE_EMPTY = 0,                           /**< character device */

        RES_TYPE_HMI,
        RES_TYPE_ECAT,
        
        RES_TYPE_Unknown                             /**< unknown device */
}res_type_en;

typedef struct st_res_object
{
  res_type_en type;
}res_object_t;

typedef struct st_res_device
{
    res_object_t          parent;                   /**< inherit from res_object_t */
    
}res_device_t;

#endif
