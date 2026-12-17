#include "driver_spi.h"


void spi_init(void);
uint8_t spi_readwrite_byte(uint8_t data);

void spi_init(void)
{
    uint32_t spcmd = g_spi3_ctrl.p_regs->SPCMD[0];
    /* Configure 8-Bit Mode.  */
    spcmd &= ~R_SPI0_SPCMD_SPB_Msk;
    spcmd |= 0x7 << R_SPI0_SPCMD_SPB_Pos;
    
    g_spi3_ctrl.p_regs->SPCMD[0] = spcmd;
    
        /* Clear the status register. */
    g_spi3_ctrl.p_regs->SPSRC = (R_SPI0_SPSRC_SPDRFC_Msk) | (R_SPI0_SPSRC_OVRFC_Msk) | (R_SPI0_SPSRC_MODFC_Msk) |
                            (R_SPI0_SPSRC_PERFC_Msk) | (R_SPI0_SPSRC_UDRFC_Msk);

    /* Clear the FIFO status */
    g_spi3_ctrl.p_regs->SPFCR = R_SPI0_SPFCR_SPFRST_Msk;

    /* Disable the transmit end interrupt */
    g_spi3_ctrl.p_regs->SPCR_b.CENDIE = 0;
    
    /* test disable all interrupt*/
    g_spi3_ctrl.p_regs->SPCR_b.SPEIE = 0;
    g_spi3_ctrl.p_regs->SPCR_b.SPRIE = 0;
    g_spi3_ctrl.p_regs->SPCR_b.SPIIE = 0;
    g_spi3_ctrl.p_regs->SPCR_b.SPDRES = 0;
    g_spi3_ctrl.p_regs->SPCR_b.SPTIE = 0;
    
    /* Enable the SPI Transfer. */
    g_spi3_ctrl.p_regs->SPCR_b.SPE = 1;
    
    g_spi3_ctrl.p_regs->SPSRC = R_SPI0_SPSRC_SPTEFC_Msk;
    g_spi3_ctrl.p_regs->SPSRC_b.SPDRFC = 1;
}

uint8_t spi_readwrite_byte(uint8_t data)
{
    uint8_t tx_buffer;
    uint8_t rx_buffer;
    
    tx_buffer = data;
    
    //I should put a timeout in the WHILE loop but I don't

    /* Enable the SPI Transfer. */
    while(g_spi3_ctrl.p_regs->SPTFSR_b.TFDN != 4)
    {
      
    }
    
    g_spi3_ctrl.p_regs->SPDR = tx_buffer;
    
    /* Clear transmit buffer empty flag */
    g_spi3_ctrl.p_regs->SPSRC = R_SPI0_SPSRC_SPTEFC_Msk;

    
    while(g_spi3_ctrl.p_regs->SPRFSR_b.RFDN == 0)
    {
        
    }
    rx_buffer = g_spi3_ctrl.p_regs->SPDR & 0xff;
    
    if (1 == g_spi3_ctrl.p_regs->SPSR_b.SPDRF)
    {
        g_spi3_ctrl.p_regs->SPSRC_b.SPDRFC = 1;
    }

    /* Clear the receive buffer full flag */
    g_spi3_ctrl.p_regs->SPSRC = R_SPI0_SPSRC_SPRFC_Msk;
    
//    g_spi3_ctrl.p_regs->SPCR_b.SPE = 0;
    return rx_buffer;
}


//128KB

/* 初始化MR25H10
 * 初始化IO复用
 * 配置SPI功能引脚
*/
void MR25_Init(void)
{
    //open spi
    R_SPI_Open(&g_spi3_ctrl,&g_spi3_cfg);
    //initial spi
    spi_init();

    //MR25H10写使能
    MR25_Write_Enable();


}

//读取MR25H10的状态函数
uint8_t MR25_Read_Status(void)
{
	uint8_t status = 0;
	MR25H10_CS_LOW();

	spi_readwrite_byte(MR25_FLASH_INSTR_READ_SR1);
	status =  spi_readwrite_byte(MR25_FLASH_DUMMY_BYTE_VALUE);

	MR25H10_CS_HIGH();

	return status;
}

//使MR25H10进入睡眠模式
void MR25_Enter_Sleep(void)
{
	MR25H10_CS_LOW();

	spi_readwrite_byte(MR25_FLASH_ENTER_SLEEP_MODE);

	MR25H10_CS_HIGH();
}

//MR25H10写使能
void MR25_Write_Enable(void)
{

    MR25H10_CS_LOW();

    spi_readwrite_byte(MR25_FLASH_INSTR_WRITE_ENABLE);

    MR25H10_CS_HIGH();

}

//MR25H10写保护
void MR25_Write_Disable(void)
{

    MR25H10_CS_LOW();
    spi_readwrite_byte(MR25_FLASH_INSTR_WRITE_DISABLE);
    MR25H10_CS_HIGH();

}
//向MR25H10写入一个字节
void MR25_Write8(uint32_t addr, uint8_t *value)
{
	/* MR25H10在使用SPI接口的时候寄存器地址为24bit，每次我们只能发三个所以要分三次发
	 * 1.MR25H10在写数据时需要进行写使能
	 * 2.MR25H10写使能后需要写信号
	 */

	uint32_t address = (addr);
	uint8_t  *data = (uint8_t *)value;

	if(address > MR25_FLASH_MAX_ADDR)
	{
		return;
	}
	else
	{
		//写使能
		MR25_Write_Enable();
		//MR25H10片选信号拉低
		MR25H10_CS_LOW();
		//写指令
		(void)spi_readwrite_byte(MR25_FLASH_INSTR_WRITE_DATA);
		//发送24bit地址 先发高位
		(void)spi_readwrite_byte((uint8_t)((address & 0XFF0000) >> 16U));
		(void)spi_readwrite_byte((uint8_t)((address & 0XFF00) >> 8U));
		(void)spi_readwrite_byte((uint8_t)((address & 0XFF)));

		(void)spi_readwrite_byte(*data);
		 MR25H10_CS_HIGH();

	}

}

//从MR25H10读取8bit数据
void MR25_Read8(uint32_t addr , uint8_t *data)
{
	/* MR25H10在使用SPI接口的时候寄存器地址为24bit，每次我们只能发三个所以要分三次发
	 * 1.MR25H10使能后需要读信号
	 */
	uint32_t address = (addr);
	uint8_t *readdata   = (uint8_t *)data;

	if(address > MR25_FLASH_MAX_ADDR)
	{
		return;
	}
	else
	{
            //MR25H10片选信号拉低
            MR25H10_CS_LOW();
            //读指令
            (void)spi_readwrite_byte(MR25_FLASH_INSTR_READ_DATA);
            //发送24bit地址 先发高位
            (void)spi_readwrite_byte((uint8_t)((address & 0XFF0000) >> 16U));
            (void)spi_readwrite_byte((uint8_t)((address & 0XFF00) >> 8U));
            (void)spi_readwrite_byte((uint8_t)((address & 0XFF)));

            //读数据8bit
            *readdata = spi_readwrite_byte(MR25_FLASH_DUMMY_BYTE_VALUE);

            //片选信号拉高
            MR25H10_CS_HIGH();

	}

}
