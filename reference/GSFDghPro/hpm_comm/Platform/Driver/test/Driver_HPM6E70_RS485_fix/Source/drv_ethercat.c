#include "drv_ethercat.h"

#include "ecat_def.h"
#include "ecatappl.h"
#include "ecatslv.h"
#include "cia402Interface.h"
#include "hpm_ecat_hw.h"
#include "cia402appl.h"


int16_t drv_ethercat_init(void)
{
	
	hpm_stat_t stat;
//ethercat----------------------------------
    board_init_ethercat(HPM_ESC); /* init ESC function pins */
    //board_init_switch_led();      /* init switch and led for ECAT display */

    /* hardware init */
    stat = ecat_hardware_init(HPM_ESC);
    if (stat != status_success) {

        return SERVO_NG;

    }


    board_delay_ms(1000);

    MainInit(); /* SSC Initilize the stack */

#if defined(ESC_EEPROM_EMULATION) && ESC_EEPROM_EMULATION
    pAPPL_EEPROM_Read  = ecat_eeprom_emulation_read;
    pAPPL_EEPROM_Write = ecat_eeprom_emulation_write;
    pAPPL_EEPROM_Reload = ecat_eeprom_emulation_reload;
    pAPPL_EEPROM_Store  = ecat_eeprom_emulation_store;
#endif

    /*Initialize Axes structures*/
    CiA402_Init();

    /* Create basic mapping */
    APPL_GenerateMapping(&nPdInputSize, &nPdOutputSize);


	return SERVO_OK;
}
