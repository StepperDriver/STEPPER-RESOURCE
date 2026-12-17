#include "spiFramOpt.h"
#include "hal_interface.h"

//initialization external variate
int16_t     gFlashReadErrSts = 0;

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

/////////////////USER API FUNCTIONS///////////////////

void SclFram_Write16(Uint8 axis, Uint32 offAddr, Uint16 *dat)
{
    Uint32 addr = 0;

    if ((axis >= FRAM_AXIS_CHUNK_MAX_NUM))
    {
        return ;
    }
    else
    {
        addr = axis * FRAM_AXIS_CHUNK_SIZE + offAddr;
        if (addr > FRAM_MAX_ADDR - 1)
        {
            return ;
        }
        SclFramOpt_Write16(addr, dat);
    }

}

void SclFram_Write32(Uint8 axis, Uint32 offAddr, Uint32 *dat)
{
    Uint32 addr = 0;
    if ((axis >= FRAM_AXIS_CHUNK_MAX_NUM))
    {
        return ;
    }
    else
    {
        addr = axis * FRAM_AXIS_CHUNK_SIZE + offAddr;
        if (addr > FRAM_MAX_ADDR - 2)
        {
            return ;
        }
        SclFramOpt_Write32(addr, dat);
    }


}

void SclFram_Write64(Uint8 axis, Uint32 offAddr, Uint64 *dat)
{
    Uint32 addr = 0;

    if ((axis >= FRAM_AXIS_CHUNK_MAX_NUM))
    {
        return ;
    }
    else
    {
        addr = axis * FRAM_AXIS_CHUNK_SIZE + offAddr;
        if (addr > FRAM_MAX_ADDR - 4)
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

    if ((axis >= FRAM_AXIS_CHUNK_MAX_NUM))
    {
        return ;
    }
    else
    {
        addr = axis * FRAM_AXIS_CHUNK_SIZE + offAddr;
        if (addr > FRAM_MAX_ADDR - 1)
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
            gFlashReadErrSts			=	FRAM_READ_ERROR_CODE_ID;
        }

        *dat = dataA;
    }
    

}

void SclFramInit_Read32(Uint8 axis, Uint32 offAddr, Uint32 *dat)
{
    Uint32 addr = 0;
    Uint32 dataA, dataB, dataC;
    Uint8 cnt = 0;

    if ((axis >= FRAM_AXIS_CHUNK_MAX_NUM))
    {
        return ;
    }
    else
    {
        addr = axis * FRAM_AXIS_CHUNK_SIZE + offAddr;
        if (addr > FRAM_MAX_ADDR - 2)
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
            gFlashReadErrSts			=	FRAM_READ_ERROR_CODE_ID;
        }

        *dat = dataA;
    }


}

void SclFramInit_Read64(Uint8 axis, Uint32 offAddr, Uint64 *dat)
{
    Uint32 addr = 0;
    uint64_t dataA, dataB, dataC;
    Uint8 cnt = 0;

    if ((axis >= FRAM_AXIS_CHUNK_MAX_NUM) )
    {
        return ;
    }
    else
    {
        addr = axis * FRAM_AXIS_CHUNK_SIZE + offAddr;
        if (addr > FRAM_MAX_ADDR - 4)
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
            gFlashReadErrSts			=	FRAM_READ_ERROR_CODE_ID;
        }

        *dat = dataA;
    }


}




