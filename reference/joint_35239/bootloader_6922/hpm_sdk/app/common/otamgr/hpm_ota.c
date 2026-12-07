/*
 * Copyright (c) 2021 hpmicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include "hpm_l1c_drv.h"
#include "hpm_platform.h"
#include "hpm_romapi.h"
#include "hpm_ota.h"
#include "hpm_flashmap.h"
#include "board.h"

#define DUAL_CORE (1)

ATTR_PLACE_AT_NONCACHEABLE static sdp_dma_ctx_t s_dma_ctx;
static hpm_ota_handle_t ota_handle = {0};


static int hpm_ota_hbin_complete_end(void)
{
	int ret = -1;

    /*init firmware parse function*/
    (void)iparse_init();

	ret = iparse_start_parse((uint8_t *)(ota_handle.current_addr + FLASH_ADDR_BASE));
        
	return ret;
}

int hpm_ota_auto_write_of_hbin(uint32_t addr, void const *src, uint32_t len)
{
    int ret = -1;
	static uint32_t image_len;
	static uint16_t head_len;
	uint32_t sec_size;
	uint32_t ltmp;
	
	if(ota_handle.current_addr == 0)//first pack
	{
		ota_handle.pack_offset = 0;
		
		if(iparse_set_head_info((uint8_t*)src) == RC_SUCCESS)
		{
			//hbin head is right
			//get flash store address
			iparse_get_storage_addr(&ota_handle.current_addr);
			
			//get the offset address
			ota_handle.current_addr -= FLASH_ADDR_BASE;

			//get hbin file length
			iparse_get_image_data_len(&image_len);
			
			//get hbin head len
			iparse_get_image_header_len(&head_len);

			image_len += head_len;
			iparse_get_earse_bunit_size(&sec_size);
			
			//calculate length
			ltmp = ((image_len + sec_size) / sec_size) * sec_size;

			hpm_flash_erase(ota_handle.current_addr, ltmp);

		}
		else 
		{
			ota_handle.current_addr = 0;
		}

	}

    if (ota_handle.current_addr != 0)
    {
        ret = 0;
        hpm_flash_write(ota_handle.current_addr + addr, src, len);

        ota_handle.pack_offset += len;
        if (ota_handle.pack_offset >= image_len)
        {
            // complete checksum and reset
            ret = hpm_ota_hbin_complete_end();

			//reset 
            memset(&ota_handle, 0, sizeof(hpm_ota_handle_t));
        }
    }
    return ret;

}


int boot_writefile_addr(unsigned int addr, unsigned char* data, int len)
{
    /* First packet contain file header info */
	hpm_ota_auto_write_of_hbin(addr, (void*)data, len);
    return 0;
}

retcode_t get_app_information(param_info_t *p_params , void *p_src)
{
    retcode_t ret = RC_ERROR;
    uint16_t head_len = 0;
    do
    {
        ret = iparse_start_parse((uint8_t *)p_src);
        
        if(ret != RC_SUCCESS)
        {
            break;
        }
        
        /*get the source store address*/
        ret = iparse_get_storage_addr(&p_params->src_addr);
        if(ret != RC_SUCCESS)
        {
            break;
        }

        
        /*add the hbin offset get the real bin file */
		iparse_get_image_header_len(&head_len);

        
        /*get the bin file size*/
        ret = iparse_get_image_data_len(&p_params->size);
        if(ret != RC_SUCCESS)
        {
            break;
        }
        
        /*get the dest address*/
        ret = iparse_get_load_addr(&p_params->dest_addr);
        
        if(ret != RC_SUCCESS)
        {
            break;
        }  
        
        /*get the entry address*/
        ret = iparse_get_entry_addr(&p_params->entry_addr);
        if(ret != RC_SUCCESS)
        {
            break;
        }

        /*get crc*/
        ret = iparse_get_iDCheckCode(&p_params->iDCheckCode);
        if(ret != RC_SUCCESS)
        {
            break;
        }

        ret = iparse_get_iHCheckCode(&p_params->iHCheckCode);
        if(ret != RC_SUCCESS)
        {
            break;
        }
        p_params->size     = p_params->size + head_len;
        p_params->src_addr = p_params->src_addr;
        p_params->dest_addr = p_params->dest_addr;
        p_params->entry_addr = p_params->entry_addr + head_len;


    }while(0);


    return ret;
    
}

#define BUFF_SIZE 0X100
uint8_t bin_buff[BUFF_SIZE] = {0};
retcode_t load_user_app(uint32_t *p_addr , uint32_t core0_addr_store ,uint32_t core0_addr_run,uint32_t core1_addr_store ,uint32_t core1_addr_run)
{

	retcode_t ret = RC_ERROR;
        
    param_info_t core0_params_store;
    param_info_t core0_params_run;

    param_info_t core1_params_store;
    param_info_t core1_params_run;

    uint32_t sec_core_img_sys_addr;
    uint32_t aligned_start;
    uint32_t aligned_end;
    uint32_t aligned_size;

	sdp_dma_ctx_t *p_sdp_ctx = (sdp_dma_ctx_t *) core_local_mem_to_sys_address(HPM_CORE0, (uint32_t) &s_dma_ctx);

    do
    {   

        /*get the information of CPU0 APP Run from hbin*/
        (void)iparse_init();
        ret = get_app_information(&core0_params_run , (void*)core0_addr_run);

        /*get the information of CPU0 APP Store from hbin*/
        (void)iparse_init();
        ret = get_app_information(&core0_params_store , (void*)core0_addr_store);

        if(ret != RC_SUCCESS)
        {
            break;
        }
        
        //judge the firmware update
        if((core0_params_run.iDCheckCode != core0_params_store.iDCheckCode) ||\
           (core0_params_run.iHCheckCode != core0_params_store.iHCheckCode))
        {

UPDATE_APP0:
            
            //update
            hpm_flash_erase(FLASH_USER_APP0_RUN_ADDR,FLASH_USER_APP0_RUN_SIZE);

            uint32_t r_addr = core0_addr_store - FLASH_ADDR_BASE;
            uint32_t w_addr = FLASH_USER_APP0_RUN_ADDR;
            uint16_t num_block = core0_params_store.size /BUFF_SIZE + 1;
            for(uint16_t i = 0; i <= num_block ;i++ )
            {
                hpm_flash_read(r_addr, bin_buff,BUFF_SIZE);
                hpm_flash_write(w_addr,bin_buff,BUFF_SIZE);
                r_addr += BUFF_SIZE;
                w_addr += BUFF_SIZE;
            }

			//flush must be add
			if (l1c_ic_is_enabled() || l1c_dc_is_enabled()) 
			{

				sec_core_img_sys_addr = core_local_mem_to_sys_address(HPM_CORE1, (uint32_t)core0_params_store.src_addr);

	            aligned_start = HPM_L1C_CACHELINE_ALIGN_DOWN(sec_core_img_sys_addr);
	            aligned_end   = HPM_L1C_CACHELINE_ALIGN_UP(sec_core_img_sys_addr + core0_params_store.size);
	            aligned_size  = aligned_end - aligned_start;
	            l1c_dc_flush(aligned_start, aligned_size);
			}

			if (l1c_ic_is_enabled() || l1c_dc_is_enabled()) 
			{

				sec_core_img_sys_addr = core_local_mem_to_sys_address(HPM_CORE1, (uint32_t)core0_params_store.dest_addr);

	            aligned_start = HPM_L1C_CACHELINE_ALIGN_DOWN(sec_core_img_sys_addr);
	            aligned_end   = HPM_L1C_CACHELINE_ALIGN_UP(sec_core_img_sys_addr + core0_params_store.size);
	            aligned_size  = aligned_end - aligned_start;
	            l1c_dc_flush(aligned_start, aligned_size);
			}

            /*get the information of CPU0 APP Run from hbin*/
            (void)iparse_init();
            ret = get_app_information(&core0_params_run , (void*)core0_addr_run);
            if(ret != RC_SUCCESS)
            {
                goto UPDATE_APP0;
            }
        }


#if defined(DUAL_CORE) && (DUAL_CORE == 1)

        /*get the information of CPU1 APP from hbin*/
        (void)iparse_init();
        ret = get_app_information(&core1_params_store , (void*)core1_addr_store);
        if(ret != RC_SUCCESS)
        {
            break;
        } 

UPDATE_APP1:
        /* Deploy the user application to dest_addr on CPU1. */
        /*Core1 will be released by core0 in user application*/
		if (!sysctl_is_cpu_released(HPM_SYSCTL, HPM_CORE1)) 
		{
	        clock_add_to_group(clock_sdp, 0);
	        rom_sdp_memcpy(p_sdp_ctx, (void*)core1_params_store.dest_addr,\
						(void*)core1_params_store.src_addr,core1_params_store.size);
			
			//flush must be add
			if (l1c_ic_is_enabled() || l1c_dc_is_enabled()) 
			{

				sec_core_img_sys_addr = core_local_mem_to_sys_address(HPM_CORE1, (uint32_t)core1_params_store.src_addr);

	            aligned_start = HPM_L1C_CACHELINE_ALIGN_DOWN(sec_core_img_sys_addr);
	            aligned_end   = HPM_L1C_CACHELINE_ALIGN_UP(sec_core_img_sys_addr + core1_params_store.size);
	            aligned_size  = aligned_end - aligned_start;
	            l1c_dc_flush(aligned_start, aligned_size);
			}

            if (l1c_ic_is_enabled() || l1c_dc_is_enabled()) 
			{

				sec_core_img_sys_addr = core_local_mem_to_sys_address(HPM_CORE1, (uint32_t)core1_params_store.dest_addr);

	            aligned_start = HPM_L1C_CACHELINE_ALIGN_DOWN(sec_core_img_sys_addr);
	            aligned_end   = HPM_L1C_CACHELINE_ALIGN_UP(sec_core_img_sys_addr + core1_params_store.size);
	            aligned_size  = aligned_end - aligned_start;
	            l1c_dc_flush(aligned_start, aligned_size);
			}
		}
        
        (void)iparse_init();
        ret = get_app_information(&core1_params_run , (void*)core1_addr_run);
        if(ret != RC_SUCCESS)
        {
            goto UPDATE_APP1;
        } 
#else //Other type servo driver   
//#error Not define the type of servo driver
#endif
         
        /*set dest application address*/
        *p_addr = core0_params_run.entry_addr;
        
        ret = RC_SUCCESS;
        
    }while(0);


    return ret;
    
}




void hpm_app_jump_hbin(uint32_t addr_jump)
{

    disable_global_irq(CSR_MSTATUS_MIE_MASK);
    disable_global_irq(CSR_MSTATUS_UIE_MASK);
    l1c_dc_writeback_all();
	l1c_dc_invalidate_all();
    l1c_dc_disable();
    l1c_ic_disable();
    fencei();
	__asm("mv a0, %0" ::"r"(addr_jump));
    __asm("jr a0");
    // WFI();
    while (1)
    {
    }

}

