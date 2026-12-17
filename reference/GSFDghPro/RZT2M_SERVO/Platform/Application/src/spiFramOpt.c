#include "spiFramOpt.h"
//#include "driver_spi.h"
#include "hal_interface.h"

//initialization external variate
int16_t     gFlashReadErrSts = 0;
#if 0
void SclFramOpt_Write16(Uint32 addr, Uint16 *dat)
{
    Uint8 *data = (Uint8 *)dat;
    Uint32 addrB = addr << 1;

    //写使能
    MR25_Write_Enable();
    //MR25H10片选信号拉低
    MR25H10_CS_LOW();
    //写入地址
    (void)spi_readwrite_byte(MR25_FLASH_INSTR_WRITE_DATA);
    (void)spi_readwrite_byte((Uint8)((addrB & 0xFF0000UL) >> 16U));
    (void)spi_readwrite_byte((Uint8)((addrB & 0xFF00U) >> 8U));
    (void)spi_readwrite_byte((Uint8)(addrB & 0xFFU));
    //写入数据
    (void)spi_readwrite_byte(*data);
    (void)spi_readwrite_byte(*(data + 1));
     MR25H10_CS_HIGH();

}

void SclFramOpt_Write32(Uint32 addr, Uint32 *dat)
{
    Uint8 *data = (Uint8 *)dat;
    Uint32 addrB = addr << 1;


        //写使能
    MR25_Write_Enable();
        //MR25H10片选信号拉低
    MR25H10_CS_LOW();

    (void)spi_readwrite_byte(MR25_FLASH_INSTR_WRITE_DATA);
    (void)spi_readwrite_byte((Uint8)((addrB & 0xFF0000UL) >> 16U));
    (void)spi_readwrite_byte((Uint8)((addrB & 0xFF00U) >> 8U));
    (void)spi_readwrite_byte((Uint8)(addrB & 0xFFU));

    (void)spi_readwrite_byte(*data);
    (void)spi_readwrite_byte(*(data + 1));
    (void)spi_readwrite_byte(*(data + 2));
    (void)spi_readwrite_byte(*(data + 3));
    MR25H10_CS_HIGH();
}

void SclFramOpt_Write64(Uint32 addr, Uint64 *dat)
{
    Uint8 *data = (Uint8 *)dat;
    Uint32 addrB = addr << 1;


		//写使能
    MR25_Write_Enable();
    //MR25H10片选信号拉低
    MR25H10_CS_LOW();
    (void)spi_readwrite_byte(MR25_FLASH_INSTR_WRITE_DATA);
    (void)spi_readwrite_byte((Uint8)((addrB & 0xFF0000UL) >> 16U));
    (void)spi_readwrite_byte((Uint8)((addrB & 0xFF00U) >> 8U));
    (void)spi_readwrite_byte((Uint8)(addrB & 0xFFU));

    (void)spi_readwrite_byte(*data);
    (void)spi_readwrite_byte(*(data + 1));
    (void)spi_readwrite_byte(*(data + 2));
    (void)spi_readwrite_byte(*(data + 3));
    (void)spi_readwrite_byte(*(data + 4));
    (void)spi_readwrite_byte(*(data + 5));
    (void)spi_readwrite_byte(*(data + 6));
    (void)spi_readwrite_byte(*(data + 7));
    MR25H10_CS_HIGH();

}

void SclFramOpt_Read16(Uint32 addr, Uint16 *dat)
{
    Uint8 *data = (Uint8 *)dat;
    Uint32 addrB = addr << 1;


    MR25H10_CS_LOW();

    (void)spi_readwrite_byte(MR25_FLASH_INSTR_READ_DATA);
    (void)spi_readwrite_byte((Uint8)((addrB & 0xFF0000UL) >> 16U));
    (void)spi_readwrite_byte((Uint8)((addrB & 0xFF00U) >> 8U));
    (void)spi_readwrite_byte((Uint8)(addrB & 0xFFU));

    *data = spi_readwrite_byte(MR25_FLASH_DUMMY_BYTE_VALUE);
    *(data + 1) = spi_readwrite_byte(MR25_FLASH_DUMMY_BYTE_VALUE);

    MR25H10_CS_HIGH();

}

void SclFramOpt_Read32(Uint32 addr, Uint32 *dat)
{
    Uint8 *data = (Uint8 *)dat;
    Uint32 addrB = addr << 1;


    MR25H10_CS_LOW();

    (void)spi_readwrite_byte(MR25_FLASH_INSTR_READ_DATA);
    (void)spi_readwrite_byte((Uint8)((addrB & 0xFF0000UL) >> 16U));
    (void)spi_readwrite_byte((Uint8)((addrB & 0xFF00U) >> 8U));
    (void)spi_readwrite_byte((Uint8)(addrB & 0xFFU));

    *data = spi_readwrite_byte(MR25_FLASH_DUMMY_BYTE_VALUE);
    *(data + 1) = spi_readwrite_byte(MR25_FLASH_DUMMY_BYTE_VALUE);
    *(data + 2) = spi_readwrite_byte(MR25_FLASH_DUMMY_BYTE_VALUE);
    *(data + 3) = spi_readwrite_byte(MR25_FLASH_DUMMY_BYTE_VALUE);

    MR25H10_CS_HIGH();

}

void SclFramOpt_Read64(Uint32 addr, Uint64 *dat)
{
    Uint8 *data = (Uint8 *)dat;
    Uint32 addrB = addr << 1;


    MR25H10_CS_LOW();

    (void)spi_readwrite_byte(MR25_FLASH_INSTR_READ_DATA);
    (void)spi_readwrite_byte((Uint8)((addrB & 0xFF0000UL) >> 16U));
    (void)spi_readwrite_byte((Uint8)((addrB & 0xFF00U) >> 8U));
    (void)spi_readwrite_byte((Uint8)(addrB & 0xFFU));

    *data = spi_readwrite_byte(MR25_FLASH_DUMMY_BYTE_VALUE);
    *(data + 1) = spi_readwrite_byte(MR25_FLASH_DUMMY_BYTE_VALUE);
    *(data + 2) = spi_readwrite_byte(MR25_FLASH_DUMMY_BYTE_VALUE);
    *(data + 3) = spi_readwrite_byte(MR25_FLASH_DUMMY_BYTE_VALUE);
    *(data + 4) = spi_readwrite_byte(MR25_FLASH_DUMMY_BYTE_VALUE);
    *(data + 5) = spi_readwrite_byte(MR25_FLASH_DUMMY_BYTE_VALUE);
    *(data + 6) = spi_readwrite_byte(MR25_FLASH_DUMMY_BYTE_VALUE);
    *(data + 7) = spi_readwrite_byte(MR25_FLASH_DUMMY_BYTE_VALUE);

    MR25H10_CS_HIGH();

}
#else
void SclFramOpt_Write16(Uint32 addr, Uint16 *dat)
{
    Uint8 *data = (Uint8 *)dat;
    Uint32 addrB = addr << 1;

    hal_fram_write(gdev_group.p_fram,addrB,data, 2,FRAM_OPERATE_RANDOM);

}

void SclFramOpt_Write32(Uint32 addr, Uint32 *dat)
{
    Uint8 *data = (Uint8 *)dat;
    Uint32 addrB = addr << 1;

    hal_fram_write(gdev_group.p_fram,addrB,data, 4,FRAM_OPERATE_RANDOM);


}

void SclFramOpt_Write64(Uint32 addr, Uint64 *dat)
{
    Uint8 *data = (Uint8 *)dat;
    Uint32 addrB = addr << 1;

    hal_fram_write(gdev_group.p_fram,addrB,data, 8,FRAM_OPERATE_RANDOM);

}

void SclFramOpt_Read16(Uint32 addr, Uint16 *dat)
{
    Uint8 *data = (Uint8 *)dat;
    Uint32 addrB = addr << 1;


    hal_fram_read(gdev_group.p_fram, addrB,data,2,FRAM_OPERATE_RANDOM);

}

void SclFramOpt_Read32(Uint32 addr, Uint32 *dat)
{
    Uint8 *data = (Uint8 *)dat;
    Uint32 addrB = addr << 1;

    hal_fram_read(gdev_group.p_fram, addrB,data,4,FRAM_OPERATE_RANDOM);

}

void SclFramOpt_Read64(Uint32 addr, Uint64 *dat)
{
    Uint8 *data = (Uint8 *)dat;
    Uint32 addrB = addr << 1;

    hal_fram_read(gdev_group.p_fram, addrB,data,8,FRAM_OPERATE_RANDOM);
}

#endif

/////////////////USER API FUNCTIONS///////////////////

void SclFram_Write16(Uint8 axis, Uint32 offAddr, Uint16 *dat)
{
    Uint32 addr = 0;

    if ((axis >= SERVO_AXIS_MAX_NUM))
    {
        return ;
    }
    else
    {
        addr = axis * SERVO_AXIS_FRAM_CHUNK_SIZE + offAddr;
        if (addr > SERVO_AXIS_FRAM_MAX_ADDR - 1)
        {
            return ;
        }
        SclFramOpt_Write16(addr, dat);
    }
}

void SclFram_Write32(Uint8 axis, Uint32 offAddr, Uint32 *dat)
{
    Uint32 addr = 0;

    if ((axis >= SERVO_AXIS_MAX_NUM))
    {
        return ;
    }
    else
    {
        addr = axis * SERVO_AXIS_FRAM_CHUNK_SIZE + offAddr;
        if (addr > SERVO_AXIS_FRAM_MAX_ADDR - 2)
        {
            return ;
        }
        SclFramOpt_Write32(addr, dat);
    }
}

void SclFram_Write64(Uint8 axis, Uint32 offAddr, Uint64 *dat)
{
    Uint32 addr = 0;

    if ((axis >= SERVO_AXIS_MAX_NUM))
    {
        return ;
    }
    else
    {
        addr = axis * SERVO_AXIS_FRAM_CHUNK_SIZE + offAddr;
        if (addr > SERVO_AXIS_FRAM_MAX_ADDR - 4)
        {
            return ;
        }
        SclFramOpt_Write64(addr, dat);
    }
}

void SclFramInit_Read16(Uint8 axis, Uint32 offAddr, Uint16 *dat)
{
    Uint32 addr = 0;
    Uint16 dataA, dataB, dataC;
    Uint8 cnt = 0;

    if ((axis >= SERVO_AXIS_MAX_NUM))
    {
        return ;
    }
    else
    {
        addr = axis * SERVO_AXIS_FRAM_CHUNK_SIZE + offAddr;
        if (addr > SERVO_AXIS_FRAM_MAX_ADDR - 1)
        {
            return ;
        }
        do {
            cnt++;
            SclFramOpt_Read16(addr, &dataA);
            SclFramOpt_Read16(addr, &dataB);
            SclFramOpt_Read16(addr, &dataC);
        } while ((dataA != dataB || dataB != dataC) && (cnt < 10));

        if (cnt >= 10)
        {
            gFlashReadErrSts			=	SERVO_AXIS_FRAM_READ_ERROR_CODE_ID;
        }

        *dat = dataA;
    }

}

void SclFramInit_Read32(Uint8 axis, Uint32 offAddr, Uint32 *dat)
{
    Uint32 addr = 0;
    Uint32 dataA, dataB, dataC;
    Uint8 cnt = 0;

    if ((axis >= SERVO_AXIS_MAX_NUM))
    {
        return ;
    }
    else
    {
        addr = axis * SERVO_AXIS_FRAM_CHUNK_SIZE + offAddr;
        if (addr > SERVO_AXIS_FRAM_MAX_ADDR - 2)
        {
            return ;
        }
        do {
            cnt++;
            SclFramOpt_Read32(addr, &dataA);
            SclFramOpt_Read32(addr, &dataB);
            SclFramOpt_Read32(addr, &dataC);
        } while ((dataA != dataB || dataB != dataC) && (cnt < 10));

        if (cnt >= 10)
        {
            gFlashReadErrSts			=	SERVO_AXIS_FRAM_READ_ERROR_CODE_ID;
        }

        *dat = dataA;
    }
}

void SclFramInit_Read64(Uint8 axis, Uint32 offAddr, Uint64 *dat)
{
    Uint32 addr = 0;
    uint64_t dataA, dataB, dataC;
    Uint8 cnt = 0;

    if ((axis >= SERVO_AXIS_MAX_NUM) )
    {
        return ;
    }
    else
    {
        addr = axis * SERVO_AXIS_FRAM_CHUNK_SIZE + offAddr;
        if (addr > SERVO_AXIS_FRAM_MAX_ADDR - 4)
        {
            return ;
        }
        do {
            cnt++;
            SclFramOpt_Read64(addr, &dataA);
            SclFramOpt_Read64(addr, &dataB);
            SclFramOpt_Read64(addr, &dataC);
        } while ((dataA != dataB || dataB != dataC) && (cnt < 10));

        if (cnt >= 10)
        {
            gFlashReadErrSts			=	SERVO_AXIS_FRAM_READ_ERROR_CODE_ID;
        }

        *dat = dataA;
    }
}















