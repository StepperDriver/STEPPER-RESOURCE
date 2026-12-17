#include	"DspCpu.h"
#include	"SevObjMang.h"
#include	"SevTaskSched.h"
#include 	"BackGround.h"
#include	"BackGroundTask.h"
#include        "shm_io.h"

BKGD_TASK   gBackGroundTask;
LED_DISP 	gLedStateDisp;

TIME_HMS        gTimHms;
ALM_LOG_RECORD  gAlmLogRecord[EFFEC_SEV_AXIS_NUM];


const Uint8	gLedDispTbl[MAX_LED_DISP_STATE_NUM] = \
{
  0x3F, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07,
  0x7f, 0x6f, 0x77, 0x7c, 0x39, 0x5e, 0x79, 0x71,
  0x3d, 0x76, 0x38, 0x54, 0x73, 0x67, 0x50, 0x78,
  0x3e, 0x6e, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20
};
//*********************************************************************************************************
//*                                    BACK GROUND MODULE INITIALIZATION
//*
//* Description: This function is used to initialize background task module in servo system
//*
//*
//* Arguments  : m_bkgd		is a pointer to servo system background task object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	KpiInitBackGroundTaskModule(BKGD_TASK * m_bkgd)
{
  	int16	i;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_bkgd->prm.a_task_scan_tim				=	2;
	m_bkgd->prm.b_task_scan_tim				=	100;
	m_bkgd->prm.c_task_scan_tim				=	1000;
//---------------------------------------------------------------------------------------------------------
	m_bkgd->flag.all						=	0;
	m_bkgd->atk_cnt							=	0;
	m_bkgd->btk_cnt							=	0;
	m_bkgd->ctk_cnt							=	0;
//---------------------------------------------------------------------------------------------------------
	AuxInitLedStateDispTask(&gLedStateDisp);
	
	AuxInitTimHmsModule(&gTimHms);
  
  	for (i = 0; i < EFFEC_SEV_AXIS_NUM; i++)
  	{  
		AuxInitAlmLogRecordModule(&gAlmLogRecord[i],i);
  	}
//---------------------------------------------------------------------------------------------------------
	return	TRUE;
}


int16	KpiBackGroundCnt(BKGD_TASK * m_bkgd)
{
	m_bkgd->atk_cnt++;
	m_bkgd->btk_cnt++;
	m_bkgd->ctk_cnt++;

	if (m_bkgd->atk_cnt >= m_bkgd->prm.a_task_scan_tim)
	{
		m_bkgd->flag.bit.ATF				=	TRUE;
		m_bkgd->atk_cnt						=	0;
	}

	if (m_bkgd->btk_cnt >= m_bkgd->prm.b_task_scan_tim)
	{
		m_bkgd->flag.bit.BTF				=	TRUE;
		m_bkgd->btk_cnt						=	0;
	}

	if (m_bkgd->ctk_cnt >= m_bkgd->prm.c_task_scan_tim)
	{
		m_bkgd->flag.bit.CTF				=	TRUE;
		m_bkgd->ctk_cnt						=	0;
	}

	return	TRUE;
}

int16	KpiBackGroundTaskSched(BKGD_TASK * m_bkgd)
{
//---------------------------------------------------------------------------------------------------------
	if (m_bkgd->flag.bit.ATF == TRUE)
	{
		KpiBackGroundTaskA();
		m_bkgd->flag.bit.ATF				=	FALSE;
	}
//---------------------------------------------------------------------------------------------------------
	if (m_bkgd->flag.bit.BTF == TRUE)
	{
		KpiBackGroundTaskB();
		m_bkgd->flag.bit.BTF				=	FALSE;
	}
//---------------------------------------------------------------------------------------------------------
	if (m_bkgd->flag.bit.CTF == TRUE)
	{
		KpiBackGroundTaskC();
		m_bkgd->flag.bit.CTF				=	FALSE;
	}
//---------------------------------------------------------------------------------------------------------
        return TRUE;
}

int16	KpiBackGroundTaskA(void)
{
//-------------------------------------------------------------------------------------------------------------------------------
        *pFPGA_ADC_UDC_AXIS0                =   gSevDrv.sev_obj[0].cur.adc.vdc;
//-------------------------------------------------------------------------------------------------------------------------------    
	return	TRUE;
}

int16	KpiBackGroundTaskB(void)
{

	RstSystemTask(&gBgMang.rstSys);

	return	TRUE;
}

int16	KpiBackGroundTaskC(void)
{
       Uint16	sta_id_tmp;
	   int16	i;

      // led display task
        sta_id_tmp		=		*pFPGA_STATION_STATION_ID;
        sta_id_tmp		=		sta_id_tmp & 0x00ff;
        AuxLedStateDispTask(&gLedStateDisp, gSevDrv.sev_chd[0].curr_id, &gSevDrv.sev_obj[0].cur.pro, sta_id_tmp, gSevDrv.sev_obj[0].pos.seq.prm.usr_mode);
//-------------------------------------------------------------------------------------------------------------------------------
		AuxServoTimUpdate(&gTimHms);
		for (i = 0; i < EFFEC_SEV_AXIS_NUM; i++)
  		{  
			AuxServoAlmLogRecord(&gAlmLogRecord[i],&gSevDrv.sev_obj[i].cur.pro, i);        
//---------------------------------------------------------------------------------------
            if ((gSevDrv.sev_obj[i].cur.rsv.prm.coder_typ_3 == ENCOD_ABS_VALUE) && \
                (gSevDrv.sev_obj[i].cur.rsv.prm.mask_flag.bit.MUEF == TRUE) && (gSevDrv.sev_obj[i].cur.pro.mul_usr_pos_save_flag == TRUE))
            {
                AuxSaveMultiPosToFram(&gSevDrv.sev_obj[i].cur.pro.prm.muti_enc_pos, &gSevDrv.sev_obj[i].cur.pro.prm.muti_usr_pos, i);	
                gSevDrv.sev_obj[i].cur.pro.mul_usr_pos_save_flag		=	FALSE;
            }            
  		}
//-------------------------------------------------------------------------------------------------------------------------------		
	return	TRUE;
}

//*********************************************************************************************************
//*                             SERVO STATE DISPLAY IN LED
//*
//* Description: This function is used to do driver state display in servo system
//*
//*
//* Arguments  : m_taskid		current servo task id
//*				 m_almcode		current servo alarm code
//*			     n_axis		current servo axis
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16 	AuxLedStateDispTask(LED_DISP * m_led, tTaskId m_taskid, DRV_PROC * m_pro, Uint16 m_staid, tSeqWorkMode m_mode)
{
  	Uint16		utmp;
	Uint16		disp_inx;
        Uint16          ec_alarm;
	tProcFlag 	m_almcode;
	
	m_almcode		=	m_pro->alm_code;
//---------------------------------------------------------------------------------------------------------
    if ((m_almcode.all == 0) && (m_pro->alm_code_sec.all == 0) && (m_pro->warn_code_sec.bit.PIOLIM == FALSE) && (m_pro->warn_code_sec.bit.SOFTLIM == FALSE))
    {
      if (m_led->disp_flag.bit.STAON == FALSE)
      {
        m_led->disp_mod				=	STATION_ID_DISP_LED;
      }
      else
			{
			  	m_led->disp_mod				=	RUN_INF_DISP_LED;
			}

			m_led->disp_flag.bit.SHNE	=	FALSE;
		}
    else
    {
      m_led->disp_mod				=	ALARM_INF_DISP_LED;
      m_led->disp_flag.bit.SHNE	    =	TRUE;
    }    
//---------------------------------------------------------------------------------------------------------    
  	if (m_taskid  == IDLE)
	{
	  	m_led->disp_flag.bit.SEON 	= 	FALSE;
	}
	else
	{
	  	m_led->disp_flag.bit.SEON	=	TRUE;
	}
//---------------------------------------------------------------------------------------------------------
	switch (m_led->disp_mod)
	{
	case	RUN_INF_DISP_LED:
	  {
		  utmp				=	m_mode;
		  
		  if ((gSevDrv.sev_obj[0].pos.seq.prm.mask_flag.bit.GTRY == TRUE) && (utmp == 10))
		  {
				disp_inx			=	16;
		  }
		  else
		  {
				disp_inx			=	utmp;				
		  }
		break;
	  }
	case	STATION_ID_DISP_LED:
	  {
		disp_inx			=	m_staid;
		break;
	  }
	case	ALARM_INF_DISP_LED:
	  {
//---------------------------------------------------------------------------------------------------------
		if (m_almcode.bit.OC == TRUE)
		{
		  	disp_inx						=		0;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_E;
		}
		else if (m_almcode.bit.OV == TRUE)
		{
		  	disp_inx		=	1;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_E;
		}
		else if (m_almcode.bit.UV == TRUE)
		{
		  	disp_inx		=	2;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_E;
		}
		else if (m_almcode.bit.BrkPh == TRUE)
		{
		  	disp_inx		=	3;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_E;
		}
		else if (m_almcode.bit.ResErr == TRUE)
		{
		  	disp_inx		=	4;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_E;
		}
		else if (m_almcode.bit.OL == TRUE)
		{
		  	disp_inx		=	5;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_E;
		}
		else if (m_almcode.bit.OT == TRUE)
		{
		  	disp_inx		=	6;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_E;
		}
		else if (m_almcode.bit.IO_err == TRUE)
		{
		  	disp_inx		=	7;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_E;
		}
		else if (m_almcode.bit.REG == TRUE)
		{
		  	disp_inx		=	8;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_E;
		}
		else if (m_almcode.bit.PS == TRUE)
		{
		  	disp_inx		=	9;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_E;
		}
		else if (m_almcode.bit.OS == TRUE)
		{
		  	disp_inx		=	0;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_F;
		}
		else if (m_almcode.bit.OPRE == TRUE)
		{
		  	disp_inx		=	1;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_F;
		}
		else if (m_almcode.bit.DIR == TRUE)
		{
		  	disp_inx		=	2;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_F;
		}
		else if (m_almcode.bit.SOC == TRUE)
		{
		  	disp_inx		=	3;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_F;
		}
		else if (m_almcode.bit.OBPH == TRUE)
		{
		  	disp_inx		=	4;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_F;
		}
		else if (m_almcode.bit.OT_MOT == TRUE)
		{
		  	disp_inx		=	5;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_F;
		}
		else if (m_almcode.bit.PTE == TRUE)
		{
		  	disp_inx		=	6;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_F;
		}
		else if (m_almcode.bit.STO == TRUE)
		{
		  	disp_inx		=	7;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_F;
		}
		else if (m_almcode.bit.OB_ERR == TRUE)
		{
		  	disp_inx		=	8;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_F;
		}
		else if (m_almcode.bit.FAN == TRUE)
		{
		  	disp_inx		=	9;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_F;
		}
		else if (m_almcode.bit.SRF == TRUE)
		{
		  	disp_inx		=	0;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_L;
		}
		else if (m_almcode.bit.OBP == TRUE)
		{
		  	disp_inx		=	1;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_L;
		}
		else if (m_almcode.bit.NET == TRUE)
		{
		  	disp_inx		=	2;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_L;
		}
		else if (m_almcode.bit.VTE == TRUE)
		{
		  	disp_inx		=	3;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_L;
		}
		else if (m_almcode.bit.MPHA == TRUE)
		{
		  	disp_inx		=	4;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_L;
		}
		else if (m_almcode.bit.HOME == TRUE)
		{
		  	disp_inx		=	5;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_L;
		}
                else if (m_almcode.bit.PPNE == TRUE)
		{
		  	disp_inx		=	6;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_L;
		}
                else if(m_almcode.bit.HALL == TRUE)
                {
                        disp_inx		=	7;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_L;
                }
                else if(m_almcode.bit.SYN_ERR == TRUE)
                {
                        disp_inx		=	8;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_L;
                }
                else if(m_almcode.bit.OLD == TRUE)
                {
                        disp_inx		=	9;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_L;
                }
                else if(m_almcode.bit.SENCER == TRUE)
                {
                        disp_inx		=	0;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_P;
                }
			else if (m_almcode.bit.POWDN == TRUE)
		{
		  	disp_inx		=	1;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_P;			  	
		}		
		else if (m_pro->alm_code_sec.bit.SLVALM == TRUE)
		{
		  	disp_inx		=	2;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_P;			  	
		}
        else if (m_pro->alm_code_sec.bit.PIOLIM == TRUE)
        {
 		  	disp_inx		=	4;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_P;	            
        }
        else if (m_pro->alm_code_sec.bit.PRETE == TRUE)
        {
 		  	disp_inx		=	5;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_P;	                  
        }
		else if (m_pro->alm_code_sec.bit.STALL == TRUE)
        {
 		  	disp_inx		=	6;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_P;	                  
        }   
        else if (m_pro->alm_code_sec.bit.BKROL == TRUE)
        {
 		  	disp_inx		=	7;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_P;	                  
        }          
        else if (m_pro->warn_code_sec.bit.PIOLIM == TRUE)
        {
		  	disp_inx		=	3;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_P;	            
        }
        else if ((m_pro->warn_code_sec.bit.SOFTLIM == TRUE) || (m_pro->alm_code_sec.bit.SOFTLIM == TRUE))
        {
  		  	disp_inx		=	8;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_P;	            
        }
        else if (m_pro->alm_code_sec.bit.UPRE == TRUE)
        {
 		  	disp_inx		=	1;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_F;	           
        }
        else if (m_pro->alm_code_sec.bit.EXFALT == TRUE)
        {
   		  	disp_inx		=	9;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_P;	                   
        }
        else if (m_pro->alm_code_sec.bit.FOLDBK == TRUE)
        {
   		  	disp_inx		=	1;
			m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_Q;	               
        }
        else if (m_pro->alm_code_sec.bit.DEFS_ERR == TRUE)
        {
                       disp_inx		        =	2;
                       m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_Q;
        }
        else if (m_pro->alm_code_sec.bit.SAFEFUNC == TRUE)
        {
                       disp_inx		        =	3;
                       m_led->disp_flag.bit.LETTE		=		LED_DISP_INDEX_Q;           
        }
		else
		{
		  	disp_inx		=	31;
		}
		break;
	  }
	default:
	  {
		m_led->disp_mod		=	STATION_ID_DISP_LED;
	  	break;
	  }
	}
//---------------------------------------------------------------------------------------------------------
	disp_inx				=	IQSatLimit(disp_inx, 31, 0);
	utmp					=	gLedDispTbl[disp_inx];
	
	if (m_led->disp_flag.bit.SEON	==	TRUE)
	{
	  	utmp				=	utmp | 0x80;
	}
	
	m_led->shine_cnt++;
	if (m_led->shine_cnt >= 2) 
	{
	  	if (m_led->disp_flag.bit.SHNE == TRUE)
		{
		  	if (m_led->disp_flag.bit.LETTE  == LED_DISP_INDEX_E)
			{
			  	utmp		=	0x79;
			}
		  	else if (m_led->disp_flag.bit.LETTE  == LED_DISP_INDEX_F)
			{
			  	utmp		=	0x71;
			}
		  	else if (m_led->disp_flag.bit.LETTE  == LED_DISP_INDEX_L)
			{
			  	utmp		=	0x38;
			}	
		  	else if (m_led->disp_flag.bit.LETTE  == LED_DISP_INDEX_P)
			{
			  	utmp		=	0x73;
			} 
                        else if (m_led->disp_flag.bit.LETTE  == LED_DISP_INDEX_Q)
			{
			  	utmp		=	0x67;
			}   
			else
			{
		  		utmp		=	0;			  	
			}

		}	  
		m_led->shine_cnt		=	0;		
                
                if(m_led->disp_mod==ALARM_INF_DISP_LED)
              {
                switch(m_led->disp_flag.bit.LETTE)
                {
                case LED_DISP_INDEX_E:
                  {
                    ec_alarm        =       0xFF00;
                    break;
                  }
                case LED_DISP_INDEX_F:
                  {
                     ec_alarm        =       0xFF20;
                    break;
                  }
                case LED_DISP_INDEX_L:
                  {
                    ec_alarm        =       0xFF40;
                    break;
                  }
                case LED_DISP_INDEX_P:
                  {
                    ec_alarm        =       0xFF60;
                    if((disp_inx==3)||(disp_inx==8))
                    {
                      shm_write_u16(0,SHM_F_WARN_CODE,ec_alarm+disp_inx);
                      disp_inx=0;
                      ec_alarm=0;
                    }
                    break;
                  }
                case LED_DISP_INDEX_Q:
                  {
                    ec_alarm        =       0xFF70;
                    break;
                  }
                default:
                  {
                    ec_alarm        =       0x0000;
                    break;
                  }
                }
                shm_write_u16(0,SHM_F_ERROR_CODE,(ec_alarm+disp_inx));
              }
              else
              {
                shm_write_u16(0,SHM_F_ERROR_CODE,0);
                
                if(m_pro->warn_code.bit.UV==TRUE)
                {
                  shm_write_u16(0,SHM_F_WARN_CODE,0xFF00+0x0002);
                }
                else
                {
                  shm_write_u16(0,SHM_F_WARN_CODE,0);
                }
              }
	}
//---------------------------------------------------------------------------------------------------------	
	//*pFPGA_LED_STATE_DISP_AXIS0			=	utmp;
   pGS_SHMDATA->region1.rd_region.led1_data			=	utmp;
//---------------------------------------------------------------------------------------------------------	
	return	TRUE;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////
// led disp task module initialization
int16	AuxInitLedStateDispTask(LED_DISP * m_led)
{
  	m_led->disp_flag.all			=	0;
	m_led->disp_flag.bit.STAON		=	1;
	
	m_led->disp_mod					=	STATION_ID_DISP_LED;
  	m_led->shine_cnt				=	0;
	m_led->usr_mode					=	SINGLE_LED_USR_DISP_LED;
  	return	TRUE;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////
// multi circle encoder save to FRAM

int16	AuxSaveMultiPosToFram(int32 *m_muti_enc, int32 *m_muti_usr, int16 n_axis)
{
    Uint32	lutmp, lutmp2;
//---------------------------------------------------------------------------------------------------------    
    lutmp                               =   *m_muti_enc;
    do 
    {
      SclFram_Write32(n_axis, SEV_OBJ_CUR_PRO_PRM_MUTI_ENC_POS, &lutmp);       
        
      SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_MUTI_ENC_POS, &lutmp2);
    }
    while (lutmp != lutmp2);
//---------------------------------------------------------------------------------------------------------
    lutmp                               =   *m_muti_usr;
    do
    {
        SclFram_Write32(n_axis, SEV_OBJ_CUR_PRO_PRM_MUTI_USR_POS, &lutmp);
	
        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_MUTI_USR_POS, &lutmp2);      
    }
    while (lutmp != lutmp2);
 //---------------------------------------------------------------------------------------------------------   
    return	TRUE;
}

//*********************************************************************************************************
//*                                    HMS MODULE INITIALIZATION
//*
//* Description: This function is used to initialize hms module in servo system
//*
//*
//* Arguments  : m_hms		is a pointer to servo system hms object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   AuxInitTimHmsModule(TIME_HMS * m_hms)
{
    Uint16	utmp;
    Uint32	lutmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SclFramInit_Read32(0, AUX_PRM_TIME_HMS_HOURS, &lutmp);
    m_hms->hours                            =	lutmp;

    SclFramInit_Read16(0, AUX_PRM_TIME_HMS_MINUTES, &utmp);
    m_hms->minutes							=	IQSatLimit(utmp, 59, 0);

    SclFramInit_Read16(0, AUX_PRM_TIME_HMS_SECONDS, &utmp);
    m_hms->seconds                          =   IQSatLimit(utmp, 59, 0);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}

//*********************************************************************************************************
//*                               ALARM LOG RECORD MODULE INITIALIZATION
//*
//* Description: This function is used to initialize alarm log record module in servo system
//*
//*
//* Arguments  : m_hms		is a pointer to servo system hms object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   AuxInitAlmLogRecordModule(ALM_LOG_RECORD * m_alre, int16 n_axis)
{
    Uint16	utmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SclFramInit_Read16(n_axis, AUX_ALM_LOG_RECORD_PRM_INX, &utmp);
    m_alre->prm.index               =   IQSatLimit(utmp, (ALM_HMS_LOG_MAX_NUM-1), 0);

    m_alre->alm_code.all                =   0;
    m_alre->alm_code_lst.all            =   0;
	m_alre->alm_code_sec.all			=	0;
	m_alre->alm_code_sec_lst.all		=	0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}


//*********************************************************************************************************
//*                                    HMS TIME UPDATE
//*
//* Description: This function is used to do hms time update
//*
//*
//* Arguments  : m_hms		is a pointer to servo system hms object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   AuxServoTimUpdate(TIME_HMS * m_hms)
{
    Uint16  utmp;
    Uint32  lutmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_hms->seconds++;

    if (m_hms->seconds >= 60)
    {
        m_hms->seconds      =   0;
        m_hms->minutes++;

        utmp                =   (m_hms->minutes == 60) ? 0 : m_hms->minutes;
        SclFram_Write16(0,AUX_PRM_TIME_HMS_MINUTES,&utmp);
    }
//--------------------------------------------------------------------------------------------------------
    if (m_hms->minutes >= 60)
    {
        m_hms->minutes      =   0;
        m_hms->hours++;

        lutmp               =   m_hms->hours;
        SclFram_Write32(0, AUX_PRM_TIME_HMS_HOURS, &lutmp);
    }
//--------------------------------------------------------------------------------------------------------
    utmp            =   m_hms->seconds;
    SclFram_Write16(0,AUX_PRM_TIME_HMS_SECONDS,&utmp);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}


int16   AuxServoAlmLogRecord(ALM_LOG_RECORD * m_alre, DRV_PROC * m_pro, int16 n_axis)
{
    Uint16  utmp;
    Uint32  lutmp, lutmp2;

    Uint16  hour_adr_tmp;
    Uint16  minute_adr_tmp;
    Uint16  second_adr_tmp;

    Uint16  code_adr_tmp, code_adr_tmp2;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_alre->alm_code.all            =   m_pro->alm_code.all & 0xfffffffb;
	m_alre->alm_code_sec.all		=	m_pro->alm_code_sec.all;

	lutmp	=	~m_alre->alm_code_lst.all;
	lutmp2	=	~m_alre->alm_code_sec_lst.all;
    if (((lutmp & m_alre->alm_code.all) && (m_pro->alm_code.all != UV_PROC_BIT)) || (lutmp2 & m_alre->alm_code_sec.all))
    {
        m_alre->prm.index++;
        if (m_alre->prm.index >= ALM_HMS_LOG_MAX_NUM)
        {
            m_alre->prm.index       =   0;
        }
//---------------------------------------------------------------------------------------------------------
        hour_adr_tmp                =   AUX_ALM_LOG_RECORD_HMS_HOURS_START + (m_alre->prm.index << 3);
        minute_adr_tmp              =   hour_adr_tmp + 2;
        second_adr_tmp              =   hour_adr_tmp + 3;
        code_adr_tmp                =   hour_adr_tmp + 4;
		code_adr_tmp2				=   hour_adr_tmp + 6;
        lutmp                       =   gTimHms.hours;
        SclFram_Write32(n_axis, hour_adr_tmp, &lutmp);

        utmp                        =   gTimHms.minutes;
        SclFram_Write16(n_axis, minute_adr_tmp, &utmp);

        utmp                        =   gTimHms.seconds;
        SclFram_Write16(n_axis, second_adr_tmp, &utmp);

        SclFram_Write32(n_axis, code_adr_tmp, &m_pro->alm_code.all);

		SclFram_Write32(n_axis, code_adr_tmp2, &m_pro->alm_code_sec.all);
        utmp                        =   m_alre->prm.index;
        SclFram_Write16(n_axis, AUX_ALM_LOG_RECORD_PRM_INX, &utmp);
//---------------------------------------------------------------------------------------------------------
    }

    m_alre->alm_code_lst.all        =   m_alre->alm_code.all;
	m_alre->alm_code_sec_lst.all	=	m_alre->alm_code_sec.all;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}
///////////////////////////////////////////////////////////// no more ////////////////////////////////////////////////////////////
