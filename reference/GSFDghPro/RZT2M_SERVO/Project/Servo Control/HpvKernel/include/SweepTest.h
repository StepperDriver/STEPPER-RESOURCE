//=========================================================================================================
// project		:	servo system sweep frequency test sequence control
// File			:	SweepTest.h
// discription	:	use in sweep frequency test sequence control
//	
//---------------------------------------------------------------------------------------------------------	
// date		:	2016/03/17
// copyright(C)	:	googoltech	(2016-2020)	
//=========================================================================================================

#ifndef		__SWEEPTEST_H__
#define		__SWEEPTEST_H__

//-------------------------------------------------------------------------------------
#include	"SeqCtlKernel.h"
#include    "StatePredictEst.h"
//-------------------------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// sweep frequency test sequence state define | request by host object 2306H(swq_req)
// 2306H write value: 0/none or cancel, 1/start sweep test sequence(auto clear on finish)
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
typedef	enum
{
    IDLE_SWP_SEQ             =   0,                                                 // idle state of sweep frequency test sequence
    WAIT_OFF_SWP_SEQ         =   1,                                                 // wait servo off state after sweep request
    SWEEP_ON_SWP_SEQ         =   2,                                                 // wait servo on state in torque discharge mode
    SWEEP_RUN_SWP_SEQ        =   3,                                                 // sweep frequency test running state
    SWEEP_DONE_OFF_SWP_SEQ   =   4,                                                 // wait servo off state after sweep finished
    REV_SWP_SEQ              =   0x8000
}tSeqSweepTest;

// sweep sequence timeout define | unit[cycle of background task, about 1ms]
#define             SWP_WAIT_OFF_TIM         5000                                                   // wait servo off timeout
#define             SWP_WAIT_ON_TIM          5000                                                   // wait servo on timeout
#define             SWP_RUN_TIM              60000                                                  // sweep run timeout

//-------------------------------------------------------------------------------------
//									SWEEP FREQUENCY TEST MODULE
//-------------------------------------------------------------------------------------
typedef	struct	sweep_test
{
// sweep sequence state & status variable define
    tSeqSweepTest       swp_state;                                                  // sweep frequency test sequence state
    int16               swp_req;                                                    // sweep test request flag map to object 2306H | 0/none or cancel,1/init sweep,2/auto start sweep,auto clear on finish,4/recover para
    int16               swp_sts;                                                    // sweep test sequence result status | 0/none,>0/running state,-1/reject,-2/alarm abort,-3/timeout,-4/host cancel,-5/host cmd change
    int32               swp_tmo_cnt;                                                // sweep sequence state timeout count variable
    // int16               swp_exci_prev;                                              // previous exci_state(0x325B) for sweep finish edge detect
    int32               swp_curr_bias;                                              // sweep current bias
// backup variable define for restore after sweep test finished
    Uint16              cmd_src_bk;                                                 // backup of cmd_src_sel
    tSeqWorkMode        swp_usr_mode_bk;                                            // backup of user work mode before sweep test
    tSeqCcmdSel         swp_csrc_sel_bk;                                            // backup of current command source before sweep test
    tSeqWorkMode        swp_task_out_bk;                                            // backup of apio task mode output before sweep test
    int16               swp_act_on_bk;                                              // backup of apio servo act on before sweep test | TRUE/servo on,FALSE/servo off
    Uint16              swp_lpf_mask_bk;                                            // backup of cur.lpf.prm.mask_flag.all before sweep | obj 0x206D
    int16               swp_trf_fit_sel_bk[6];                                      // backup of vel.trf.prm.prmf[0..5].fit_sel before sweep | obj 0x20A6/AE/B6/BE/C6/CE
    tSeqPcmdSel         swp_psrc_sel_bk;                                            // backup of pos.seq.prm.psrc_sel before sweep | obj 0x213A
    tSeqVcmdSel         swp_vsrc_sel_bk;                                            // backup of pos.seq.prm.vsrc_sel before sweep
    tDobMaskFlag        swp_dob_mask_bk;                                            // backup of dob.prm.mask_flag.all before sweep
    int32               swp_curr_bias_bk;                                           // backup of dob.prm.iqr_gra before sweep
}SWEEP_TEST;

//-------------------------------------------------------------------------------------
//						SWEEP FREQUENCY TEST FUNCTION DECLARE
//-------------------------------------------------------------------------------------
int16	KpiInitSweepTestModule(SWEEP_TEST * m_swp);                                 // initialization of sweep frequency test module variable
int16	KpiSeqSweepTestRout(SWEEP_TEST * m_swp, void * m_sev, void * m_schd);       // sweep frequency test sequence routine call by seq background

//---------------------------------------------------------------------------------------------------------
#endif		//__SWEEPTEST_H__
