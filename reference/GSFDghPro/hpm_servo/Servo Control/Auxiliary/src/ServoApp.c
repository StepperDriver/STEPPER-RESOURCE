//=========================================================================================================
// project		:	servo system Application Program Interface 
// File			:	ServoApp.c
// discription	:	use in servo system Application Program manage
//	
//---------------------------------------------------------------------------------------------------------
// programmer	:	liu.g		
// date			:	2013/01/04
// copyright(C)	:	googoltech	(2017-2017)	
//=========================================================================================================
#include	"SevObjMang.h"
#include	"SevTaskSched.h"
#include	"FunLutTbl.h"
#include        "TuningCmd.h"
#include        "BackGround.h"
#include        "BackGroundTask.h"
#include        "ServoApp.h"

extern	Uint64		g_unix_time;			// standard unix time in seconds (defined in wave_record_flash.c)

__attribute__((section(".wave_rec_buf"))) __attribute__((__used__)) Uint16 grecord_buf[WAVE_RECORD_BUF_MAX_SIZE];


WAVE_BUF	gWaveBuf;
WAVE_RECORD     gWaveRecord;


CUint16         gDspSoftMainVersion       = (Uint16)(SERVO_DRV_SOFTWARE_VERSION);     		// dsp software main version
CUint16         gDspSoftMiniVersion       = (Uint16)(SERVO_SOFTWARE_MINI_VERSION);     		// dsp software mini version
//*********************************************************************************************************
//*										INIT SERVO SYSTEM
//*
//* Description: This function is used to initialize Servo system
//*              
//*
//* Arguments  : none
//*
//* Returns    : none
//*********************************************************************************************************
void	SpiInitServoSys(void)
{	
	KpiInitServoDriverSys(&gSevDrv);
}

//*********************************************************************************************************
//*										INIT SERVO SYSTEM VARIABLE
//*
//* Description: This function is used to initialize Servo system variable
//*              
//*
//* Arguments  : pdata		no use
//*
//* Returns    : none
//*********************************************************************************************************
void	SpiResetServoSysVar(void)													
{

}


//*********************************************************************************************************
//*										ACCELERATION CONTROL TASK
//*
//* Description: This function is used to simulate acceleration control interrupt 
//*              
//*
//* Arguments  : pdata		no use
//*
//* Returns    : none
//*********************************************************************************************************
void	SpiAccelerationControlIsr(void * pdata)
{	
		pdata = pdata;   
//---------------------------------------------------------------------------------------------------------
		gSevDrv.pfServoSensorSignalPro(&gSevDrv);

		gSevDrv.pfServoMessageProcess(&gSevDrv);
		gSevDrv.pfServoTaskCallOne(&gSevDrv);
}

//*********************************************************************************************************
//*									POSITION AND VELOCITY CONTROL TASK
//*
//* Description: This function is used to simulate position and velocity control interrupt
//*              
//*
//* Arguments  : pdata		no use
//*
//* Returns    : none
//*********************************************************************************************************
void	SpiPosVelControlIsr(void * pdata)
{	
		pdata = pdata;
//---------------------------------------------------------------------------------------------------------
		gSevDrv.pfServoTaskCallTwo(&gSevDrv);

}


//*********************************************************************************************************
//*									ALARM AND PROTECTION TASK
//*
//* Description: This function is used to simulate alarm and protection interrupt
//*              
//*
//* Arguments  : pdata	no use
//*
//* Returns    : none
//*********************************************************************************************************
void	SpiAlarmProtectionIsr(void * pdata)
{
		pdata = pdata; 
//---------------------------------------------------------------------------------------------------------
		gSevDrv.pfServoAlarmPowerManage(&gSevDrv);
//---------------------------------------------------------------------------------------------------------

}




//*********************************************************************************************************
//*									INITIALIZATION DATA BUFFER MODULE
//*
//* Description: This function is used to do data buffer module initialization 
//*              
//*
//* Arguments  : m_buf		pointer to buffer object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	TpiInitWaveBuffModule(WAVE_BUF * m_buf)
{
  	int16	i;
//--------------------------------------------------------------------------------------------------------- 
  	m_buf->prm.cmd.bit.TIM				=	1;
	m_buf->prm.cmd.bit.NUM				=	0;
  	m_buf->prm.cmd.bit.ENP				=	FALSE;
	
	for (i = 0; i < MAX_WAVE_PLOT_NUM; i++)
	{
		m_buf->prm.inf[i].bytes			=	2;
		m_buf->prm.inf[i].ofst			=	0;
        m_buf->prm.inf[i].base			=	0;
	}
	m_buf->prm.nfd						=	256;
//---------------------------------------------------------------------------------------------------------	
  	m_buf->frm_cnt						=	0;
	m_buf->tim_cnt						=	0;
    m_buf->sum                          =   0;
//---------------------------------------------------------------------------------------------------------
	m_buf->pfInitWaveBuffModule			=	TpiInitWaveBuffModule;
	m_buf->pfFillWaveToBuffer			=	TpiFillWaveToBuffer;

	return	TRUE;
}


//*********************************************************************************************************
//*										FILL DATA TO BUFFER 
//*
//* Description: This function is used to fill data to buffer
//*              
//*
//* Arguments  : m_buf		pointer to buffer object
//*				 v_sev		void pointer to gSevDrv
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	TpiFillWaveToBuffer(WAVE_BUF * m_buf,RN_PLOT_SEND_TASK* pw)
{
	int16 	i;
    int16   tmpInx;
    Uint32  baseAddr = (Uint32)(&gSevDrv);
	Uint64	uutmp;
	
   if (m_buf->prm.cmd.bit.ENP	==	TRUE)
   {
            m_buf->tim_cnt++;
            if (m_buf->tim_cnt >= m_buf->prm.cmd.bit.TIM)
            {
                m_buf->tim_cnt	=	0;
                m_buf->frm_cnt++;
                              
                   //if has space to write data 
                if((pw->Can_w - (m_buf->sum+(int16)RN_PW_BUF_LFT))>0)
                {
                      pw->sum       = 0;
                      //if this time need to add sync frame ,number += 2 ,set flag 
                      pw->Sync_flg  = ((m_buf->frm_cnt >= m_buf->prm.nfd)? TRUE:FALSE);
                      pw->sum       = ((pw->Sync_flg == TRUE)? (m_buf->sum+2):m_buf->sum);
                      
                      //whether write index get close to the maxvalue
                      pw->Tr_flg    = (((pw->Idx_w + pw->sum) >= (Uint16)(RN_PW_BUF_MAX))?TRUE:FALSE);               

                      if(pw->Tr_flg != TRUE)
                      {
                         if(pw->Sync_flg == TRUE)
                         {
                            *((Uint32*)(&(pw->buf[pw->Idx_w])))	=	0x5555AAAA;     
                            pw->Idx_w += 2;
                            m_buf->frm_cnt			=	0;
                         }
                         for (i = 0 ; i < m_buf->prm.cmd.bit.NUM; i++)
                         {	
                              switch(m_buf->prm.inf[i].base)
                              {
							  	case BASEADDR_GSEV:   {baseAddr = (Uint32)(&gSevDrv);  break;}
							  	default:			   {baseAddr = (Uint32)(&gSevDrv); break;}                             
                              }							  
							  
                              switch (m_buf->prm.inf[i].bytes)
                              {
                                  case	2:
                                  {	 
                                      pw->buf[pw->Idx_w++]		                =	*((Uint16 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst)));	                  
                                      break;
                                  }
                                  case	4:
                                  {
                                      //low at start , high at end
                                      *((Uint32*)(&(pw->buf[pw->Idx_w])))		=	((*((Uint32 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst)))));
                                      pw->Idx_w += 2;
                                      break;
                                  }
                                  case	8:
                                  {
                                      //low at start , high at end
										uutmp									=	((*((Uint64 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst)))));	
	 
                                        pw->buf[pw->Idx_w++]                    = (uutmp & 0x0000ffff);
										pw->buf[pw->Idx_w++]                    = ((uutmp>>16)&0x0000ffff);
                                        pw->buf[pw->Idx_w++]                    = ((uutmp>>32)&0x0000ffff);
                                        pw->buf[pw->Idx_w++]                    = ((uutmp>>48)&0x0000ffff);										
                                      break;
                                  }					
                                  default:
                                  {
                                      pw->buf[pw->Idx_w++]		                =	*((Uint16 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst)));	   			  
                                      break;
                                  }
                              }  
                         }
                      }
                      else
                      {
                         //sync frame flag is true
                         if(pw->Sync_flg == TRUE)
                         {
                            //first judge if idx_w exceed RN_PW_BUF_MAX
                            tmpInx = pw->Idx_w + 2;
                            if(tmpInx >=(Uint16)(RN_PW_BUF_MAX))
                            {
                              pw->Idx_tr = tmpInx - (Uint16)(RN_PW_BUF_MAX);
                              switch(pw->Idx_tr)
                              {
                              case 0:
                                {
                                  *((Uint32*)(&(pw->buf[pw->Idx_w])))	        = 0x5555AAAA;  
                                  pw->Idx_w                                     = 0;
                                  break;
                                }
                              case 1:
                                {
                                  pw->buf[pw->Idx_w]                            = 0xAAAA;
                                  pw->Idx_w                                     = 0; 
                                  pw->buf[pw->Idx_w++]                          = 0x5555;
                                  break;
                                }
                                                          
                              default:
                                break;
                              }
                              
                            }
                            else
                            {
                              *((Uint32*)(&(pw->buf[pw->Idx_w])))	            =	0x5555AAAA;     
                              pw->Idx_w += 2;
                            }
                            m_buf->frm_cnt = 0;
                         }
                        
                         for (i = 0 ; i < m_buf->prm.cmd.bit.NUM; i++)
                         {	
                            switch(m_buf->prm.inf[i].base)
                            {
                              case BASEADDR_GSEV:   baseAddr = (Uint32)(&gSevDrv); break;
                              default:break;                             
                            }
                            switch (m_buf->prm.inf[i].bytes)
                            {
                                case	2:
                                {	 
                                    tmpInx = pw->Idx_w + 1;
                                    pw->buf[pw->Idx_w]		                =	*((Uint16 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst)));
                                    pw->Idx_w = (tmpInx >=(Uint16)(RN_PW_BUF_MAX))? 0: (tmpInx);                                  
                                    break;
                                }
                                case	4:
                                {
                                    tmpInx = pw->Idx_w + 2;
                                    if(tmpInx >=(Uint16)(RN_PW_BUF_MAX))
                                    {
                                      pw->Idx_tr = tmpInx - (Uint16)(RN_PW_BUF_MAX);
                                      switch(pw->Idx_tr)
                                      {
                                      case 0:
                                        {
                                          *((Uint32*)(&(pw->buf[pw->Idx_w])))	=	(*((Uint32 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst))));  
                                          pw->Idx_w                             = 0;
                                          break;
                                        }
                                      case 1:
                                        {
                                          pw->buf[pw->Idx_w]                    = ((*((Uint32 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst))))&0x0000ffff);
                                          pw->Idx_w                             = 0; 
                                          pw->buf[pw->Idx_w++]                  = (((*((Uint32 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst))))>>16)&0x0000ffff);
                                          break;
                                        }
                                                                  
                                      default:
                                        break;
                                      }
                                      
                                    }
                                    else
                                    {
                                      *((Uint32*)(&(pw->buf[pw->Idx_w])))	        =	(*((Uint32 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst))));      
                                      pw->Idx_w += 2;
                                    }
                                    break;
                                }
                                case	8:
                                {
                                    tmpInx = pw->Idx_w + 4;
                                    if(tmpInx >=(Uint16)(RN_PW_BUF_MAX))
                                    {
                                      pw->Idx_tr = tmpInx - (Uint16)(RN_PW_BUF_MAX);
                                      switch(pw->Idx_tr)
                                      {
                                      case 0:
                                        {
											uutmp									=	((*((Uint64 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst)))));	
	 
                                        	pw->buf[pw->Idx_w++]                    = (uutmp & 0x0000ffff);
											pw->buf[pw->Idx_w++]                    = ((uutmp>>16)&0x0000ffff);
                                        	pw->buf[pw->Idx_w++]                    = ((uutmp>>32)&0x0000ffff);
                                        	pw->buf[pw->Idx_w]                    	= ((uutmp>>48)&0x0000ffff);		
											
                                          	pw->Idx_w                               = 0;
                                         	break;
                                        }
                                      case 1:
                                        {
                                          pw->buf[pw->Idx_w++]                    = ((*((Uint64 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst))))&0x0000ffff);
                                          pw->buf[pw->Idx_w++]                    = (((*((Uint64 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst))))>>16)&0x0000ffff);
                                          pw->buf[pw->Idx_w]                      = (((*((Uint64 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst))))>>32)&0x0000ffff);
                                          pw->Idx_w                               = 0; 
                                          pw->buf[pw->Idx_w++]                    = (((*((Uint64 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst))))>>48)&0x0000ffff);
                                          break;
                                        }
                                      case 2:
                                        {
                                          pw->buf[pw->Idx_w++]                    = ((*((Uint64 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst))))&0x0000ffff);
                                          pw->buf[pw->Idx_w]                      = (((*((Uint64 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst))))>>16)&0x0000ffff);
                                          pw->Idx_w                               = 0;  
                                          pw->buf[pw->Idx_w++]                    = (((*((Uint64 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst))))>>32)&0x0000ffff);
                                          pw->buf[pw->Idx_w++]                    = (((*((Uint64 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst))))>>48)&0x0000ffff);
                                          break;
                                        }
                                      case 3:
                                        {
                                          pw->buf[pw->Idx_w]                      = ((*((Uint64 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst))))&0x0000ffff);
                                          pw->Idx_w                               = 0;  
                                          pw->buf[pw->Idx_w++]                    = (((*((Uint64 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst))))>>16)&0x0000ffff);
                                          pw->buf[pw->Idx_w++]                    = (((*((Uint64 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst))))>>32)&0x0000ffff);
                                          pw->buf[pw->Idx_w++]                    = (((*((Uint64 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst))))>>48)&0x0000ffff);
                                          break;
                                        }
                                                                  
                                      default:
                                        break;
                                      }
                                      
                                    }
                                    else
                                    {
										uutmp									=	((*((Uint64 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst)))));	
	 
                                        pw->buf[pw->Idx_w++]                    = (uutmp & 0x0000ffff);
										pw->buf[pw->Idx_w++]                    = ((uutmp>>16)&0x0000ffff);
                                        pw->buf[pw->Idx_w++]                    = ((uutmp>>32)&0x0000ffff);
                                        pw->buf[pw->Idx_w++]                    = ((uutmp>>48)&0x0000ffff);	
                                    }  
                                    break;
                                }					
                                default:
                                {
                                    tmpInx = pw->Idx_w + 1;
                                    pw->buf[pw->Idx_w]		                =	*((Uint16 *)((Uint32)(baseAddr) + (Uint32)(m_buf->prm.inf[i].ofst)));
                                    pw->Idx_w = (tmpInx >=(Uint16)(RN_PW_BUF_MAX))? 0: (pw->Idx_w+1);                                  
                                    break;
                                }
                            }
                         }
                      }
                  }         
                  //updata how many space can be write
                   //if write index > read index            
                   if(pw->Idx_w > pw->Idx_r)
                   {                
                      pw->Can_w = ((int16)RN_PW_BUF_MAX - (pw->Idx_w - pw->Idx_r)-(int16)RN_PW_BUF_LFT);
                      if(pw->Can_w < 0)
                      {
                        pw->Can_w = 0;
                      }
                   }
                   else if(pw->Idx_w < pw->Idx_r)
                   {
                      pw->Can_w = ((pw->Idx_r - pw->Idx_w)-(int16)RN_PW_BUF_LFT);
                      if(pw->Can_w < 0)
                      {
                        pw->Can_w = 0;
                      }
                   }  
                   else
                   {
                      pw->Can_w = 0;
                   }
                 
            }
        }
   else if (gWaveRecord.prm.cfg.bit.EN != FALSE)
   {
      KpiFillWaveToRamBuf(&gWaveRecord);
   }
   else
   {
    	m_buf->tim_cnt		=	0;
        m_buf->frm_cnt		=	0;
    }

	return	TRUE;

}




int16   KpiInitWaveRecordModule(WAVE_RECORD * m_recd)
{
    int32 i;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// parameter initialization
    m_recd->prm.cfg.all                     =   0;
    m_recd->prm.delay_num                   =   0;
    m_recd->prm.frame_max_num               =   1000;
    m_recd->prm.frame_size                  =   20;

    for (i = 0; i < MAX_WAVE_RECORD_NUM; i++)
    {
        m_recd->prm.inf[i].base             =   0;
        m_recd->prm.inf[i].bytes            =   0;
        m_recd->prm.inf[i].ofst             =   0;
    }

    m_recd->prm.opera_cond                  =   MORE_THAN_WROC;
    m_recd->prm.and_or_data                 =   0;
    m_recd->prm.opera_data                  =   0;
    m_recd->prm.samp_div_num                =   8;
    m_recd->prm.wave_buff_lth               =   m_recd->prm.frame_max_num * m_recd->prm.frame_size;
    //clamp to RAM physical limit: sampling ISR must not write out of bounds
    if (m_recd->prm.wave_buff_lth > WAVE_RECORD_BUF_MAX_SIZE)
    {
        m_recd->prm.wave_buff_lth           =   WAVE_RECORD_BUF_MAX_SIZE;
    }
    m_recd->prm.wave_sel                    =   0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// variable initialization
    m_recd->flag.all                        =   0;
    m_recd->stop_num                        =   0;
    m_recd->trig_num                        =   0;
    m_recd->total_cnt                       =   0;
    m_recd->frame_cnt                       =   0;
    m_recd->div_cnt                         =   0;    
    m_recd->src_data                        =   0;
    m_recd->prev_src_data                   =   0;    // relative-mode baseline (rebuilt on first frame)
    m_recd->delay_cnt                       =   0;
    m_recd->frame_total                     =   0;    // absolute frame count since arm
    m_recd->fin_hours                       =   0;    // FINISH-moment snapshot (set at FINISH)
    m_recd->fin_minutes                     =   0;
    m_recd->fin_seconds                     =   0;
    m_recd->fin_unix                        =   0;

     m_recd->record_buf                     =   grecord_buf;
     
    for (i = 0; i < WAVE_RECORD_BUF_MAX_SIZE; i++)
    {
        m_recd->record_buf[i]               =   0;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}



//*********************************************************************************************************
//*									RE-ARM WAVE RECORD MODULE
//*
//* Description: Re-arm wave record for next capture WITHOUT clearing configuration.
//*              Only resets runtime capture state (flags/counters); preserves prm (cfg/EN/START/
//*              channels/trigger) and record_buf. Called from background FSM after a group is
//*              written to Flash so the next trigger captures a fresh group (multi-group).
//*              Race-safe vs ISR1: while FINISH is set, KpiFillWaveToRamBuf() early-returns and
//*              touches none of these fields, so counters are cleared first and flag (FINISH) last.
//*
//* Arguments  : m_recd		wave record object
//*
//* Returns    : TRUE
//*********************************************************************************************************
int16   KpiRearmWaveRecord(WAVE_RECORD * m_recd)
{
//---------------------------------------------------------------------------------------------------------
// clear runtime capture state first (ISR1 stays blocked while FINISH is still set)
	m_recd->total_cnt						=	0;
	m_recd->frame_cnt						=	0;
	m_recd->div_cnt							=	0;
	m_recd->delay_cnt						=	0;
	m_recd->trig_num						=	0;
	m_recd->stop_num						=	0;
	m_recd->src_data						=	0;
	m_recd->prev_src_data					=	0;		// relative-mode baseline (rebuilt on first frame)
	m_recd->frame_total						=	0;		// absolute frame count restarts each capture
	m_recd->fin_hours						=	0;		// FINISH snapshot refreshed at next FINISH
	m_recd->fin_minutes						=	0;
	m_recd->fin_seconds						=	0;
	m_recd->fin_unix						=	0;
//---------------------------------------------------------------------------------------------------------
// clear flags (FINISH + TRIGED) last -> ISR1 sampling gate re-opens with fresh counters
	m_recd->flag.all						=	0;
//---------------------------------------------------------------------------------------------------------
	return	TRUE;
}



//*********************************************************************************************************
//*									WAVE TRIG CONDITION EVAL
//*
//* Description: Evaluate one trigger condition against an arbitrary value. Extracted from the
//*              former 18-case switch so the relative mode (opera_cond bit15) can evaluate the
//*              same condition with a different right operand.
//*              Bit15 must be masked off by the caller (cond here is the base 0..17 condition).
//*              Returns TRUE when the condition holds for val.
//*********************************************************************************************************
static int16 KpiWaveTrigEval(tWaveRecordOperaCond cond, const WAVE_RECORD_PRM *m_prm, int64 val)
{
    int16 rtn = FALSE;

    switch (cond)
    {
        case    MORE_THAN_WROC:
            rtn = (val > m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    EQUAL_OR_MORE_THAN_WROC:
            rtn = (val >= m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    LESS_THAN_WROC:
            rtn = (val < m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    EQUAL_OR_LESS_THAN_WROC:
            rtn = (val <= m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    EQUAL_WROC:
            rtn = (val == m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    NOT_EQUAL_WROC:
            rtn = (val != m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    AND_MORE_THAN_WROC:
            rtn = (((Uint64)val & m_prm->and_or_data) > m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    AND_EQUAL_OR_MORE_THAN_WROC:
            rtn = (((Uint64)val & m_prm->and_or_data) >= m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    AND_LESS_THAN_WROC:
            rtn = (((Uint64)val & m_prm->and_or_data) < m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    AND_EQUAL_OR_LESS_THAN_WROC:
            rtn = (((Uint64)val & m_prm->and_or_data) <= m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    AND_EQUAL_WROC:
            rtn = (((Uint64)val & m_prm->and_or_data) == m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    AND_NOT_EQUAL_WROC:
            rtn = (((Uint64)val & m_prm->and_or_data) != m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    OR_MORE_THAN_WROC:
            rtn = (((Uint64)val | m_prm->and_or_data) > m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    OR_EQUAL_OR_MORE_THAN_WROC:
            rtn = (((Uint64)val | m_prm->and_or_data) >= m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    OR_LESS_THAN_WROC:
            rtn = (((Uint64)val | m_prm->and_or_data) < m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    OR_EQUAL_OR_LESS_THAN_WROC:
            rtn = (((Uint64)val | m_prm->and_or_data) <= m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    OR_EQUAL_WROC:
            rtn = (((Uint64)val | m_prm->and_or_data) == m_prm->opera_data) ? TRUE : FALSE;
            break;
        case    OR_NOT_EQUAL_WROC:
            rtn = (((Uint64)val | m_prm->and_or_data) != m_prm->opera_data) ? TRUE : FALSE;
            break;
        default:
            rtn = FALSE;
            break;
    }

    return  rtn;
}


int16   KpiFillWaveToRamBuf(WAVE_RECORD * m_recd)
{
    int16   i;
    Uint32  baseAddr = (Uint32)(&gSevDrv);
    Uint16  utmp;
    Uint32  lutmp;
    Uint64  uutmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if ((m_recd->prm.cfg.bit.START == TRUE) && (m_recd->flag.bit.FINISH != TRUE))
    {
        m_recd->div_cnt++;
        if (m_recd->div_cnt >= m_recd->prm.samp_div_num)
        {
            m_recd->div_cnt             =   0;
//----------------------------------------------------------------------------------------------------------
            for (i = 0; i < m_recd->prm.cfg.bit.NUM; i++)
            {
                switch (m_recd->prm.inf[i].bytes)
                {
                    case	2:
                    {
                        utmp = *((Uint16 *)((Uint32)(baseAddr)+(Uint32)(m_recd->prm.inf[i].ofst)));

                        m_recd->record_buf[m_recd->total_cnt++]    =   utmp;
                        if (m_recd->prm.wave_sel == i)
                        {
                            if (m_recd->prm.cfg.bit.SIGNED != 1)
                            {
                                m_recd->src_data = (Uint64)(utmp);
                            }
                            else
                            {
                                m_recd->src_data = (int16)(utmp);
                            }
                        }

                        break;
                    }
                    case	4:
                    {
                        //low at start , high at end
                        lutmp = (*((Uint32 *)((Uint32)(baseAddr)+(Uint32)(m_recd->prm.inf[i].ofst))));

                        m_recd->record_buf[m_recd->total_cnt++] = (lutmp & 0x0000ffff);
                        m_recd->record_buf[m_recd->total_cnt++] = ((lutmp >> 16) & 0x0000ffff);

                        if (m_recd->prm.wave_sel == i)
                        {
                            if (m_recd->prm.cfg.bit.SIGNED != 1)
                            {
                                m_recd->src_data = (Uint64)(lutmp);
                            }
                            else
                            {
                                m_recd->src_data = (int32)(lutmp);
                            }
                        }
                        break;
                    }
                    case	8:
                    {
                             //low at start , high at end
                        uutmp = ((*((Uint64 *)((Uint32)(baseAddr)+(Uint32)(m_recd->prm.inf[i].ofst)))));

                        m_recd->record_buf[m_recd->total_cnt++] = (uutmp & 0x0000ffff);
                        m_recd->record_buf[m_recd->total_cnt++] = ((uutmp >> 16) & 0x0000ffff);
                        m_recd->record_buf[m_recd->total_cnt++] = ((uutmp >> 32) & 0x0000ffff);
                        m_recd->record_buf[m_recd->total_cnt++] = ((uutmp >> 48) & 0x0000ffff);

                        if (m_recd->prm.wave_sel == i)
                        {
                            if (m_recd->prm.cfg.bit.SIGNED != 1)
                            {
                                m_recd->src_data = (Uint64)(uutmp);
                            }
                            else
                            {
                                m_recd->src_data = (int64)(uutmp);
                            }
                        }

                        break;
                    }
                    default:
                    {
                        m_recd->record_buf[m_recd->total_cnt++] = *((Uint16 *)((Uint32)(baseAddr)+(Uint32)(m_recd->prm.inf[i].ofst)));
                        break;
                    }
                }
            }
//----------------------------------------------------------------------------------------------------------
            if (m_recd->flag.bit.TRIGED != TRUE)
            {
                // trigger evaluation: level mode (bit15=0) compares against configured opera_data.
                // relative mode (bit15=1) keeps the same expression but replaces the right operand
                // (opera_data) with the PREVIOUS frame's src_data - a persistent alarm bit no longer
                // re-fires on every re-arm, only real transitions do. AND_/OR_ families still apply
                // and_or_data, masked on BOTH sides so a single-bit compare stays symmetric
                // ((cur & msk) != (prev & msk) = that bit toggled). Level mode judges from the first
                // frame as before; only relative mode needs a first-frame baseline (no previous yet).
                tWaveRecordOperaCond  base_cond = (tWaveRecordOperaCond)((Uint16)(m_recd->prm.opera_cond) & 0x7FFFu);
                int16                 prev_mode = (((Uint16)(m_recd->prm.opera_cond) & 0x8000u) != 0u) ? TRUE : FALSE;

                if ((prev_mode == TRUE) && (m_recd->flag.bit.HAVE_PREV != TRUE))
                {
                    m_recd->prev_src_data               =   m_recd->src_data;      // baseline only
                    m_recd->flag.bit.HAVE_PREV          =   TRUE;
                }
                else
                {
                    int16 fire;

                    if (prev_mode != TRUE)
                    {
                        fire = KpiWaveTrigEval(base_cond, &(m_recd->prm), m_recd->src_data);
                    }
                    else
                    {
                        // same expression as level mode, right operand = previous frame value
                        Uint64 cur_v    = (Uint64)(m_recd->src_data);
                        Uint64 prev_v   = (Uint64)(m_recd->prev_src_data);
                        Uint64 and_or   = (Uint64)(m_recd->prm.and_or_data);

                        switch (base_cond)
                        {
                            case    MORE_THAN_WROC:
                                fire = (cur_v > prev_v) ? TRUE : FALSE;
                                break;
                            case    EQUAL_OR_MORE_THAN_WROC:
                                fire = (cur_v >= prev_v) ? TRUE : FALSE;
                                break;
                            case    LESS_THAN_WROC:
                                fire = (cur_v < prev_v) ? TRUE : FALSE;
                                break;
                            case    EQUAL_OR_LESS_THAN_WROC:
                                fire = (cur_v <= prev_v) ? TRUE : FALSE;
                                break;
                            case    EQUAL_WROC:
                                fire = (cur_v == prev_v) ? TRUE : FALSE;
                                break;
                            case    NOT_EQUAL_WROC:
                                fire = (cur_v != prev_v) ? TRUE : FALSE;
                                break;
                            case    AND_MORE_THAN_WROC:
                                fire = ((cur_v & and_or) > (prev_v & and_or)) ? TRUE : FALSE;
                                break;
                            case    AND_EQUAL_OR_MORE_THAN_WROC:
                                fire = ((cur_v & and_or) >= (prev_v & and_or)) ? TRUE : FALSE;
                                break;
                            case    AND_LESS_THAN_WROC:
                                fire = ((cur_v & and_or) < (prev_v & and_or)) ? TRUE : FALSE;
                                break;
                            case    AND_EQUAL_OR_LESS_THAN_WROC:
                                fire = ((cur_v & and_or) <= (prev_v & and_or)) ? TRUE : FALSE;
                                break;
                            case    AND_EQUAL_WROC:
                                fire = ((cur_v & and_or) == (prev_v & and_or)) ? TRUE : FALSE;
                                break;
                            case    AND_NOT_EQUAL_WROC:
                                fire = ((cur_v & and_or) != (prev_v & and_or)) ? TRUE : FALSE;
                                break;
                            case    OR_MORE_THAN_WROC:
                                fire = ((cur_v | and_or) > (prev_v | and_or)) ? TRUE : FALSE;
                                break;
                            case    OR_EQUAL_OR_MORE_THAN_WROC:
                                fire = ((cur_v | and_or) >= (prev_v | and_or)) ? TRUE : FALSE;
                                break;
                            case    OR_LESS_THAN_WROC:
                                fire = ((cur_v | and_or) < (prev_v | and_or)) ? TRUE : FALSE;
                                break;
                            case    OR_EQUAL_OR_LESS_THAN_WROC:
                                fire = ((cur_v | and_or) <= (prev_v | and_or)) ? TRUE : FALSE;
                                break;
                            case    OR_EQUAL_WROC:
                                fire = ((cur_v | and_or) == (prev_v | and_or)) ? TRUE : FALSE;
                                break;
                            case    OR_NOT_EQUAL_WROC:
                                fire = ((cur_v | and_or) != (prev_v | and_or)) ? TRUE : FALSE;
                                break;
                            default:
                                fire = FALSE;
                                break;
                        }
                    }

                    if (fire == TRUE)
                    {
                        m_recd->flag.bit.TRIGED         =   TRUE;
                    }

                    m_recd->prev_src_data               =   m_recd->src_data;      // rolling update
                }
//----------------------------------------------------------------------------------------------------------
                if (m_recd->flag.bit.TRIGED == TRUE)
                {
                    m_recd->trig_num                =   m_recd->frame_cnt;
                }

            }
//----------------------------------------------------------------------------------------------------------
            if ((m_recd->flag.bit.TRIGED == TRUE) && (m_recd->flag.bit.FINISH != TRUE))
            {
                m_recd->delay_cnt++;
                if (m_recd->delay_cnt >= m_recd->prm.delay_num)
                {
                    m_recd->flag.bit.FINISH         =   TRUE;
                    m_recd->stop_num                =   m_recd->frame_cnt;
                    m_recd->fin_hours               =   gTimHms.hours;
                    m_recd->fin_minutes             =   gTimHms.minutes;
                    m_recd->fin_seconds             =   gTimHms.seconds;
                    m_recd->fin_unix                =   g_unix_time;
                }
            }
//----------------------------------------------------------------------------------------------------------
            m_recd->frame_cnt++;
            m_recd->frame_total++;                                                  // absolute count, survives buffer wrap

            //hard limit: no config may sweep past the physical buffer
            if ((m_recd->frame_cnt >= m_recd->prm.frame_max_num)
                    || (m_recd->total_cnt >= m_recd->prm.wave_buff_lth)
                    || (m_recd->total_cnt >= WAVE_RECORD_BUF_MAX_SIZE))
            {
                m_recd->frame_cnt               =   0;
                m_recd->total_cnt               =   0;    // frame_total NOT cleared: wrap vs fast-trigger is told apart by it
            }
//----------------------------------------------------------------------------------------------------------
        }
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}




///////////////////////////////////////////////////// no more //////////////////////////////////////////////////////
