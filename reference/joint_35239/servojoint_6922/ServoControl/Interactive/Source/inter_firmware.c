//#include "inter_firmware.h"
//#include "hal_interface.h"
//#include "hal_sflash.h"


//int16_t inter_firmware_operation(flash_cmd_t *m_cmd,uint8_t *m_data_in,uint8_t *m_data_out)
//{


//	int16_t rtn = SERVO_OK;
//	switch (m_cmd->cmd) 
//	{
	
//		case INTER_FIRMWARE_ERASE_FLASE:
//			rtn =  hal_sflash_erase(gdev_group.p_flash,m_cmd->addr,m_cmd->len);
//		break;

//		case INTER_FIRMWARE_READ_FLASE:
//			rtn =  hal_sflash_read(gdev_group.p_flash,m_cmd->addr ,m_data_in,m_cmd->len);

//		break;

//		case INTER_FIRMWARE_WRITE_FLASE:
//			rtn =  hal_sflash_write(gdev_group.p_flash,m_cmd->addr ,m_data_out,m_cmd->len);

//		break;
//		default:
//			rtn = SERVO_NG;
//		break;
	
//	}

//	return rtn;
//}