#include "app_canopen_func.h"



misc_inline UNS32 _sdo_common_operation_write(uint8_t command,uint32_t index,uint8_t subindex,uint32_t data)
{

	UNS32 ERRCODE = 0;
	int16_t rtn;


	inter_sdo_structure_t sdo_cmd;
	sdo_cmd.command.all = command;
	sdo_cmd.index.all   = index;
	sdo_cmd.subindex    = subindex;
	sdo_cmd.data.all    = data;
	inter_master_sdo_ram_write(&ginter_master,&sdo_cmd,1,0);

	inter_sdo_structure_t *psdo_cmd;
	uint8_t count;

	do {

		rtn = inter_master_sdo_read(&ginter_master, &psdo_cmd,&count,0);

	}while (rtn != SERVO_OK);

	ERRCODE = psdo_cmd->data.all;

	return ERRCODE;
}


misc_inline UNS32 _sdo_common_operation_read(uint8_t command,uint32_t index,uint8_t subindex,uint32_t *data)
{

	UNS32 ERRCODE = 0;
	int16_t rtn;
	inter_sdo_structure_t sdo_cmd;
	sdo_cmd.command.all = command;
	sdo_cmd.index.all   = index;
	sdo_cmd.subindex    = subindex;
	sdo_cmd.data.all    = 0;
	inter_master_sdo_ram_write(&ginter_master,&sdo_cmd,1,0);

	inter_sdo_structure_t *psdo_cmd;
	uint8_t count;

	do {

		rtn = inter_master_sdo_read(&ginter_master, &psdo_cmd,&count,0);

	}while (rtn != SERVO_OK);


	if(psdo_cmd->command.all == 0x80)
	{
		ERRCODE = psdo_cmd->data.all;
	}
	else 
	{
		*data = psdo_cmd->data.all;
	}
	

	return ERRCODE;
}

static UNS8 sdo_get_command(UNS8 bits)
{
	UNS8 command = 0;
	switch (bits) 
	{
		case 0x08:
			command = 0x2F;
			break;
		case 0x10:
			command = 0x2B;
			break;
		case 0x20:
			command = 0x23;	
			break;
		default:
			break;
	}

	return command;
}

static UNS32 sdo_get_objvalue(const indextable *m_table, UNS8 bSubindex)
{
	UNS32 value = 0;
	
	switch (m_table->pSubindex[bSubindex].size) 
	{
		case 1:
			value = *((UNS8*)m_table->pSubindex[bSubindex].pObject);
		break;
		case 2:
			value = *((UNS16*)m_table->pSubindex[bSubindex].pObject);
		break;
		case 4:
			value = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
		break;
		default:

		break;
	
	}
	
	return value;
}

UNS32 sdo_default_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;

	UNS16 index = ((m_table->pSubindex[bSubindex].ObjMap & 0xFFFF0000) >> 16);
	UNS8 sub    = ((m_table->pSubindex[bSubindex].ObjMap & 0x0000FF00) >> 8);
	UNS8 bits   = ((m_table->pSubindex[bSubindex].ObjMap & 0x000000FF) >> 0);
	UNS8 command = 0x40;

	if(index == 0 && sub == 0)
	{
		return INTER_ECODE_MAPING_WRONG;
	}

	switch (flag) {

		case 0x20:

			tmp     = sdo_get_objvalue(m_table,bSubindex);
			command = sdo_get_command(bits);
			ERRCODE = _sdo_common_operation_write(command,index,sub,tmp);

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,index,sub,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;

}

UNS32 sdo_2000_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS8*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x2F,0x201B,0x28,tmp);

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x28,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;

}

UNS32 sdo_6040_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS16*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x2B,0x3000,0x01,tmp);

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x01,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}


UNS32 sdo_6041_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x02,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		case 0x20:
		default:

		break;
	
	}

	return ERRCODE;


}

UNS32 sdo_6060_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS8*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x2B,0x3000,0x04,tmp);

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x04,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}
	return ERRCODE;
}

UNS32 sdo_6061_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 ERRCODE = 0;
	
	switch (flag) {


		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x04,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		case 0x20:
		default:

		break;
	
	}
	return ERRCODE;
}


UNS32 sdo_6062_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 ERRCODE = 0;
	
	switch (flag) {


		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x05,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		case 0x20:
		default:

		break;
	
	}
	return ERRCODE;

}


UNS32 sdo_6063_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 ERRCODE = 0;
	
	switch (flag) {


		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x06,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		case 0x20:
		default:

		break;
	
	}
	return ERRCODE;
}

UNS32 sdo_6064_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 ERRCODE = 0;
	
	switch (flag) {


		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x07,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		case 0x20:
		default:

		break;
	
	}

	return ERRCODE;
}

UNS32 sdo_6067_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS8*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x23,0x201B,0x03,tmp);

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x03,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}
	return ERRCODE;
}
UNS32 sdo_6068_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS8*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x2B,0x201B,0x04,tmp);

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x04,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}
	return ERRCODE;
}

UNS32 sdo_6069_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 ERRCODE = 0;
	
	switch (flag) {


		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x08,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		case 0x20:
		default:

		break;
	
	}

	return ERRCODE;

}

UNS32 sdo_606B_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 ERRCODE = 0;
	
	switch (flag) {


		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x09,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		case 0x20:
		default:

		break;
	
	}

	return ERRCODE;

}

UNS32 sdo_606C_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 ERRCODE = 0;
	
	switch (flag) {


		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x0A,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		case 0x20:
		default:

		break;
	
	}

	return ERRCODE;

}

UNS32 sdo_606D_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS8*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x2B,0x201B,0x08,tmp);

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x08,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}
	return ERRCODE;

}
UNS32 sdo_606E_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS8*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x2B,0x201B,0x09,tmp);

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x09,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}
	return ERRCODE;

}
UNS32 sdo_606F_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS8*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x2B,0x201B,0x0A,tmp);

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x0A,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}
	return ERRCODE;

}
UNS32 sdo_6070_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS8*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x2B,0x201B,0x0B,tmp);

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x0B,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}
	return ERRCODE;

}
UNS32 sdo_6071_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS8*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x2B,0X3000,0x0B,tmp);

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0X3000,0x0B,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}
	return ERRCODE;

}
UNS32 sdo_6072_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x1B,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		case 0x20:
		default:

		break;
	
	}
	return ERRCODE;

}
UNS32 sdo_6073_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		

		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x1C,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		case 0x20:
		default:

		break;
	
	}
	return ERRCODE;

}
UNS32 sdo_6074_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 ERRCODE = 0;
	
	switch (flag) {


		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x0C,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		case 0x20:
		default:

		break;
	
	}

	return ERRCODE;
}
UNS32 sdo_6075_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

	

		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x1D,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		case 0x20:
		default:

		break;
	
	}
	return ERRCODE;

}
UNS32 sdo_6076_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {



		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x1E,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		case 0x20:
		default:

		break;
	
	}
	return ERRCODE;

}
UNS32 sdo_6077_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {



		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x0D,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		case 0x20:
		default:

		break;
	
	}
	return ERRCODE;

}
UNS32 sdo_6078_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		

		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x0E,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		case 0x20:
		default:

		break;
	
	}
	return ERRCODE;

}
UNS32 sdo_6079_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		

		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x0F,&data);

			data *= 100;

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		case 0x20:
		default:

		break;
	
	}

	return ERRCODE;
}
UNS32 sdo_607A_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x23,0x3000,0x10,tmp);

			if(ERRCODE != INTER_ECODE_SUCESS)
			{
				return ERRCODE;
			}

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x10,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}

UNS32 sdo_607B_01_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x23,0x201B,0x20,tmp);

			if(ERRCODE != INTER_ECODE_SUCESS)
			{
				return ERRCODE;
			}

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x20,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}
UNS32 sdo_607B_02_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x23,0x201B,0x1F,tmp);

			if(ERRCODE != INTER_ECODE_SUCESS)
			{
				return ERRCODE;
			}

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x1F,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}
UNS32 sdo_607C_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x23,0x201B,0x21,tmp);

			if(ERRCODE != INTER_ECODE_SUCESS)
			{
				return ERRCODE;
			}

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x21,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}
UNS32 sdo_607D_01_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x23,0x201B,0x23,tmp);

			if(ERRCODE != INTER_ECODE_SUCESS)
			{
				return ERRCODE;
			}

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x23,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}
UNS32 sdo_607D_02_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x23,0x201B,0x22,tmp);

			if(ERRCODE != INTER_ECODE_SUCESS)
			{
				return ERRCODE;
			}

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x22,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}

UNS32 sdo_607E_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x2f,0x201B,0x24,tmp);

			if(ERRCODE != INTER_ECODE_SUCESS)
			{
				return ERRCODE;
			}

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x24,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}
UNS32 sdo_607F_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x23,0x201B,0x25,tmp);

			if(ERRCODE != INTER_ECODE_SUCESS)
			{
				return ERRCODE;
			}

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x25,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}
UNS32 sdo_6080_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x23,0x201B,0x26,tmp);

			if(ERRCODE != INTER_ECODE_SUCESS)
			{
				return ERRCODE;
			}

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x26,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}
UNS32 sdo_6081_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x23,0x3000,0x11,tmp);
			if(ERRCODE != INTER_ECODE_SUCESS)
			{
				return ERRCODE;
			}

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x11,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}
UNS32 sdo_6082_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x23,0x3000,0x12,tmp);
			if(ERRCODE != INTER_ECODE_SUCESS)
			{
				return ERRCODE;
			}

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x12,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}

UNS32 sdo_6083_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x23,0x3000,0x13,tmp);
			if(ERRCODE != INTER_ECODE_SUCESS)
			{
				return ERRCODE;
			}

		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x13,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}

UNS32 sdo_6084_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{

	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x23,0x3000,0x14,tmp);
			if(ERRCODE != INTER_ECODE_SUCESS)
			{
				return ERRCODE;
			}
			
		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x14,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}

UNS32 sdo_6087_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x23,0x3000,0x16,tmp);
			if(ERRCODE != INTER_ECODE_SUCESS)
			{
				return ERRCODE;
			}
			
		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x3000,0x16,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}


UNS32 sdo_60C5_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x23,0x201B,0x06,tmp);
			if(ERRCODE != INTER_ECODE_SUCESS)
			{
				return ERRCODE;
			}
			
		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x06,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}
UNS32 sdo_60C6_callback(CO_Data* d, const indextable *m_table, UNS8 bSubindex,UNS8 flag)
{
	(void)d;
	UNS32 tmp = 0;
	UNS32 ERRCODE = 0;
	
	switch (flag) {

		case 0x20:

			tmp = *((UNS32*)m_table->pSubindex[bSubindex].pObject);
			ERRCODE = _sdo_common_operation_write(0x23,0x201B,0x07,tmp);
			if(ERRCODE != INTER_ECODE_SUCESS)
			{
				return ERRCODE;
			}
			
		break;
		case 0x40:
		{
			uint32_t data;
			ERRCODE = _sdo_common_operation_read(0x40,0x201B,0x07,&data);

			if(ERRCODE == INTER_ECODE_SUCESS)
			{
				memcpy(m_table->pSubindex[bSubindex].pObject, &data,m_table->pSubindex[bSubindex].size);
			}
		}
		default:

		break;
	
	}

	return ERRCODE;
}

