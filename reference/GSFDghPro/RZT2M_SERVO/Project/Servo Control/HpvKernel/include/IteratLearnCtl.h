//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	summary                 :	Servo system iterative learning control algorithm                               //
//	file                    :	IteratLearnCtl.h                                                                //
//	Description             :	use for SERVO system iterative learning control algorithm desig                 //
//	lib                     :	none                                                                            //
//                                                                                                              //
//==============================================================================================================//
//		programmer:         |	date:               |	Corporation:            |		copyright(C):           //
//--------------------------------------------------------------------------------------------------------------//
//		liu.g(1487)         |	2021/07/20          |	googoltech              |		2022 - 2030             //
//--------------------------------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef     __ITERATLEARNCTL_H__
#define     __ITERATLEARNCTL_H__


#define     ILC_DATA_BUF_NUM_MAX                            8000

#define		ILC_FUNCTION_MODULE_EN							DISABLE

typedef	enum
{
    INIT_STAGE_ILC      =	0,
    RECORD_STAGE_ILC	=	1,
    LPF2_STAGE_ILC		=	2,
    OUT_STAGE_ILC       =   3,
    REV_STAGE_ILC		=	0x8000
}tIlcStateMode;

//---------------------------------------------------------------------------------------------------------------
//					   		encoder output module
//---------------------------------------------------------------------------------------------------------------
typedef		struct	ilc_ffd_prm
{
    int16       iter_num;                                                                               // iterative learning times

    int16       kpve;                                                                                   // kp coefficient for velocity error iterative learning
    int16       nqve;                                                                                   // leading delay times for velocity error calculate
    int16       kppe;                                                                                   // kp coefficient for position error iterative learning
    int16       nqpe;                                                                                   // leading delay times for position error calculate

    int32		fn2;                                                                                    // second low pass filter corner frequency | unit[0.1Hz]
    int32		qx2;                                                                                    // second low pass filter Attenuation coefficient | unit[0.001]

    int16		un_sel;                                                                                 // input select(0x0ZYX) | [X:tf/fn select，Y：us/ns select,Z:Qx/Dx select]
    int32		ts;                                                                                     // filter sample time | unit us/ns

    int32		kf2[2];                                                                                 // second order low pass filter coefficient
//---------------------------------------------------------------------------------------------------------------
}ILC_CPS_PRM;



typedef		struct	ilc_ffd
{
// parameter define
    ILC_CPS_PRM         prm;
// variable define
    int16               learn_flag;                                                                     // flag of iterative learning control | 0/disable ,1/enable
    int16               learn_finish_flag;                                                              // iterative learning control finish control | 1/finished,0/not finished
    tIlcStateMode       learn_state;                                                                    // learn state

    int16               spd_err_rt;                                                                     // real time speed control error
    int16               pos_err_rt;                                                                     // real time position control error

    int16               iter_cnt;                                                                       // iterative count variable
    int16               data_inx;                                                                       // the index of data to record
    int16               data_lth;                                                                       // the data length of iterative learning control

    int32               x2[3];                                                                          // second order low pass filter variable
}ILC_CPS;



int16   KpiInitIteratLearnCtlModule(ILC_CPS * m_ilc, int16 n_axis);                                     // initialize iterative learn control module
int16   KpiInitIteratLearnCtlVar(ILC_CPS * m_ilc);                                                      // initialize iterative learn control variable
int16   KpiIteratLearnCcontrol(ILC_CPS * m_ilc, void * m_sev, void * m_schd);                           // iterative learn control relization



#endif



/////////////////////////////////////////////////////////////// NO MORE ////////////////////////////////////////////////////////////////
