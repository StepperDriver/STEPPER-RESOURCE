#include "su_status.h"

uint32_t LuaRTOS_status[] = {0};

void MA_IRAM status_set(uint16_t flag)
{
	LuaRTOS_status[(flag >> 8)] |= (1 << (flag & 0x00ff));
}

void MA_IRAM status_clear(uint16_t flag)
{
	LuaRTOS_status[(flag >> 8)] &= ~(1 << (flag & 0x00ff));
}

int MA_IRAM status_get(uint16_t flag)
{
	int value;

	value = (LuaRTOS_status[(flag >> 8)] & (1 << (flag & 0x00ff)));

	return value;
}

