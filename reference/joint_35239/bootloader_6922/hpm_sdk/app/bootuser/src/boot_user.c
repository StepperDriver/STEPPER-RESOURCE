/*
 * Copyright (c) 2022 hpmicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include "board.h"
#include "hpm_platform.h"
#include "hpm_flashmap.h"
#include "hpm_ota.h"
#include "hpm_gpio_drv.h"
#include "usb_channel.h"


/**
 * @brief Check the PBUT KEY status;上电检查PBUT KEY按下状态
 */
bool bootuser_check_pbutn_bootmode(void)
{
    uint32_t count = 0;
    gpio_set_pin_input(BOARD_APP_GPIO_CTRL, BOARD_APP_GPIO_INDEX, BOARD_APP_GPIO_PIN);
    for (uint8_t i = 0; i < 10; i++)
    {
        if (0 == gpio_read_pin(BOARD_APP_GPIO_CTRL, BOARD_APP_GPIO_INDEX, BOARD_APP_GPIO_PIN))
        {
            count++;
        }
        board_delay_ms(10);
    }
    if (count > 9)
        return true;
    return false;
}


int main(void)
{
    int ret = 0;
	uint32_t entry_addr= 0x00;
     /* Bsp initialization */
    board_init();


	/*init firmware parse function*/
    (void)iparse_init();

    /* Platform flash initialization */
    ret = hpm_platform_flash_init();
	
	//failure
    if (ret != 0)
    {
        while (1)
        {
			;
        }
    }
	
	//FIXME:check the PF20 if is low level run into USB BOOT
	//if is high level run into firmware prase
	if (bootuser_check_pbutn_bootmode())
    {
        goto LOAD_BACKUP;
    }

    /* Calculate the firmware area to be jumped */
    ret = load_user_app(&entry_addr , (FLASH_USER_APP0_ADDR     + FLASH_ADDR_BASE) ,\
                                      (FLASH_USER_APP0_RUN_ADDR + FLASH_ADDR_BASE),\
                                      (FLASH_USER_APP1_ADDR     + FLASH_ADDR_BASE),\
                                      (FLASH_USER_APP1_RUN_ADDR));
	
	//failure run into backup image
	if(ret < 0)
	{

LOAD_BACKUP:

    ret = load_user_app(&entry_addr , (FLASH_USER_APP0_BK_ADDR  + FLASH_ADDR_BASE) ,\
                                      (FLASH_USER_APP0_RUN_ADDR + FLASH_ADDR_BASE),\
                                      (FLASH_USER_APP1_BK_ADDR  + FLASH_ADDR_BASE),\
                                      (FLASH_USER_APP1_RUN_ADDR));
	}


    if (ret >= 0)
    {
        /* hpm app jump */
		hpm_app_jump_hbin(entry_addr);
    }

USB_BOOT:

    hpm_usb_device_channel_init();
    hpm_usb_device_block_task(boot_writefile_addr);

    while (1)
    {
		;
    }

    return 0;
}

