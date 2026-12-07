#include "cur_motor_params.h"
//#include "std_servolib.h"
//#include "hal_interface.h"
#include "inter_memory_list.h"
#include "sev_fram_operate.h"

//***************************************************************************************
//*                                   PMSM PARAMETER INITIALIZATION
//*
//* Description: This function is used to initialize pmsm motor parameter in servo system
//*              
//*
//* Arguments  : m_mot		is a pointer to servo system pmsm parameter object
//*
//* Returns    : SERVO_NG/initialize Failure, else/success
//***************************************************************************************

int16_t motor_params_init(motor_params_t *m_mot ,int16_t m_axis)
{
    int32_t ltemp , ltemp1;
    int64_t lltemp , lltemp1;

    //DELETE:delete code if m_axis be used
    (void)m_axis;

    if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    {
        //DONE:please add read ac machinery parameters from external memory
		sev_param_read16(OBJ_MEM_2000_01_ADDR,&m_mot->Irat,m_axis);

		sev_param_read16(OBJ_MEM_2000_02_ADDR,&m_mot->Imax,m_axis);

		sev_param_read16(OBJ_MEM_2000_03_ADDR,&m_mot->Sct,m_axis);

		sev_param_read16(OBJ_MEM_2000_04_ADDR,&m_mot->Srat,m_axis);

		sev_param_read16(OBJ_MEM_2000_05_ADDR,&m_mot->Nos,m_axis);

		sev_param_read16(OBJ_MEM_2000_06_ADDR,&m_mot->Tqr,m_axis);

		sev_param_read16(OBJ_MEM_2000_07_ADDR,&m_mot->PPN,m_axis);

		sev_param_read16(OBJ_MEM_2000_08_ADDR,&m_mot->Vmax,m_axis);

		sev_param_read16(OBJ_MEM_2000_09_ADDR,&m_mot->PHIm,m_axis);

		sev_param_read16(OBJ_MEM_2000_0A_ADDR,&m_mot->Ldm,m_axis);

		sev_param_read16(OBJ_MEM_2000_0B_ADDR,&m_mot->Lqm,m_axis);

		sev_param_read16(OBJ_MEM_2000_0C_ADDR,&m_mot->Rm,m_axis);

		sev_param_read32(OBJ_MEM_2000_0D_ADDR,&m_mot->Jm,m_axis);

		sev_param_read16(OBJ_MEM_2000_0E_ADDR,&m_mot->Jrat,m_axis);

		sev_param_read16(OBJ_MEM_2000_0F_ADDR,&m_mot->Fm,m_axis);

		sev_param_read32(OBJ_MEM_2000_10_ADDR,&m_mot->TS,m_axis);

		sev_param_read16(OBJ_MEM_2000_11_ADDR,&m_mot->DT,m_axis);

        sev_param_read16(OBJ_MEM_2000_12_ADDR,&m_mot->Mtype,m_axis);

        sev_param_read16(OBJ_MEM_2000_13_ADDR,&m_mot->PPD,m_axis);

        sev_param_read32(OBJ_MEM_2000_14_ADDR,&m_mot->Mass,m_axis);

        sev_param_read16(OBJ_MEM_2000_15_ADDR,&m_mot->Sct_liner,m_axis);

        sev_param_read16(OBJ_MEM_2000_16_ADDR,&m_mot->Nos_liner,m_axis);

        sev_param_read16(OBJ_MEM_2000_17_ADDR,&m_mot->PHIm_liner,m_axis);

    }
    else
    {
#if     (SERVO_JOINT_TYPE == 11)
        m_mot->Irat = 38;
        m_mot->Imax = 56;

        m_mot->Sct  = 3000;
        m_mot->Srat = 200;
        m_mot->Nos  = 3500;

        m_mot->Tqr  = 2;
        m_mot->PPN  = 5;

        m_mot->Vmax = 28;
        m_mot->PHIm = 95;      // EMF constant [0.1mV/r/min]

        m_mot->Ldm  = 180;
        m_mot->Lqm  = 180;
        m_mot->Rm   = 2560;

        m_mot->Jm   = 15;
        m_mot->Jrat = 68;
        m_mot->Fm   = 0;
#elif     (SERVO_JOINT_TYPE == 14)
        m_mot->Irat = 40;
        m_mot->Imax = 119;

        m_mot->Sct  = 3000;
        m_mot->Srat = 200;
        m_mot->Nos  = 5000;

        m_mot->Tqr  = 3;
        m_mot->PPN  = 8;

        m_mot->Vmax = 28;
        m_mot->PHIm = 95;      // EMF constant [0.1mV/r/min]

        m_mot->Ldm  = 300;
        m_mot->Lqm  = 300;
        m_mot->Rm   = 1750;

        m_mot->Jm   = 15;
        m_mot->Jrat = 68;
        m_mot->Fm   = 0;
#elif   (SERVO_JOINT_TYPE == 17)
        m_mot->Irat = 68;
        m_mot->Imax = 136;

        m_mot->Sct  = 3000;
        m_mot->Srat = 200;
        m_mot->Nos  = 4000;

        m_mot->Tqr  = 5;
        m_mot->PPN  = 8;

        m_mot->Vmax = 28;
        m_mot->PHIm = 88;      // EMF constant [0.1mV/r/min]

        m_mot->Ldm  = 165;
        m_mot->Lqm  = 165;
        m_mot->Rm   = 790;

        m_mot->Jm   = 58;
        m_mot->Jrat = 10;
        m_mot->Fm   = 0;
#elif   (SERVO_JOINT_TYPE == 20)
        m_mot->Irat = 123;
        m_mot->Imax = 250;

        m_mot->Sct  = 2600;
        m_mot->Srat = 200;
        m_mot->Nos  = 4400;

        m_mot->Tqr  = 10;
        m_mot->PPN  = 8;

        m_mot->Vmax = 28;
        m_mot->PHIm = 53;      // EMF constant [0.1mV/r/min]

        m_mot->Ldm  = 90;
        m_mot->Lqm  = 90;
        m_mot->Rm   = 400;

        m_mot->Jm   = 91;
        m_mot->Jrat = 132;
        m_mot->Fm   = 0;
#elif     (SERVO_JOINT_TYPE == 25)
        m_mot->Irat = 198;
        m_mot->Imax = 396;

        m_mot->Sct  = 2500;
        m_mot->Srat = 200;
        m_mot->Nos  = 3500;

        m_mot->Tqr  = 16;
        m_mot->PPN  = 8;

        m_mot->Vmax = 28;
        m_mot->PHIm = 105;      // EMF constant [0.1mV/r/min]

        m_mot->Ldm  = 36;
        m_mot->Lqm  = 36;
        m_mot->Rm   = 130;

        m_mot->Jm   = 31;//31
        m_mot->Jrat = 200;
        m_mot->Fm   = 0;
#elif   (SERVO_JOINT_TYPE == 32)
        m_mot->Irat = 339;
        m_mot->Imax = 679;

        m_mot->Sct  = 2400;
        m_mot->Srat = 200;
        m_mot->Nos  = 3000;

        m_mot->Tqr  = 32;
        m_mot->PPN  = 8;

        m_mot->Vmax = 28;
        m_mot->PHIm = 100;      // EMF constant [0.1mV/r/min]

        m_mot->Ldm  = 39;
        m_mot->Lqm  = 39;
        m_mot->Rm   = 100;

        m_mot->Jm   = 72;//31
        m_mot->Jrat = 200;
        m_mot->Fm   = 0;
#elif   (SERVO_JOINT_TYPE == 40)
        m_mot->Irat = 450;
        m_mot->Imax = 905;

        m_mot->Sct  = 1800;
        m_mot->Srat = 200;
        m_mot->Nos  = 2400;

        m_mot->Tqr  = 60;
        m_mot->PPN  = 8;

        m_mot->Vmax = 28;
        m_mot->PHIm = 135;      // EMF constant [0.1mV/r/min]

        m_mot->Ldm  = 30;
        m_mot->Lqm  = 30;
        m_mot->Rm   = 74;

        m_mot->Jm   = 31;//31
        m_mot->Jrat = 200;
        m_mot->Fm   = 0;
#else
        m_mot->Irat = 25;
        m_mot->Imax = 100;

        m_mot->Sct  = 1200;
        m_mot->Srat = 200;
        m_mot->Nos  = 1500;

        m_mot->Tqr  = 443;
        m_mot->PPN  = 1;

        m_mot->Vmax = 14;
        m_mot->PHIm = 8;      // EMF constant [0.1mV/r/min]

        m_mot->Ldm  = 30;
        m_mot->Lqm  = 30;
        m_mot->Rm   = 74;

        m_mot->Jm   = 12;//31
        m_mot->Jrat = 0;
        m_mot->Fm   = 0;
#endif

        m_mot->Mtype = 0;
        m_mot->PPD   = 20;
        m_mot->Mass  = 12;
        m_mot->Sct_liner = 1000;
        m_mot->Nos_liner = 2000;
        m_mot->PHIm_liner = 146;

        m_mot->TS   = 31250;   //31.25us
        m_mot->DT   = 1000;    //1us


#if (AC_MACHINE_TYPE == IM)


        m_mot->Llr = 10;              
        m_mot->Rr  = 500;               

#endif
    }

    //liner motor convert to rotor Jm 
    if(m_mot->Mtype == PMLM)
    {
        //set as 2 ploe rotor
        m_mot->PPN = 1;
        
        //velocity
        m_mot->Sct = (uint16_t)(((int64_t)m_mot->Sct_liner * (int64_t)60) / m_mot->PPD);
        m_mot->Nos = (uint16_t)(((int64_t)m_mot->Nos_liner * (int64_t)60) / m_mot->PPD);

        //Jm 0.00253302959--->1/(40*pi^2)
        m_mot->Jm  = (uint32_t)(((int64_t)m_mot->Mass *  (int64_t)m_mot->PPD *  (int64_t)m_mot->PPD) * 0.00253302959);
        m_mot->Jm  = (m_mot->Jm == 0) ? 1 : m_mot->Jm;

        //PHIm
        m_mot->PHIm = (uint16_t)(((int64_t)m_mot->PHIm_liner * (int64_t)m_mot->PPD) / 60);
        
    }

    //kTI = 1.5 * flux_pmsm
    //-------------------------------------------------------------------------------
    //           60         3
    // Kti  = --------- * ------ * 10-4 * PHIm
    //         2*pai        2
    //-------------------------------------------------------------------------------
    m_mot->Kti = QMPY(m_mot->PHIm , Q20(0.0014324),10);  //Q10 = Q0 *Q20 >> 10

    //-------------------------------------------------------------------------------
    //           R*Imax       16384
    // Rc  = ------------- * ------ * 10-4 * Q15
    //           Vmax         15000
    //-------------------------------------------------------------------------------
    m_mot->Rc = (QMPY(m_mot->Imax , Q11(3.579),11) * m_mot->Rm) / m_mot->Vmax;
    
    //-------------------------------------------------------------------------------
    //          Lqm      Imax       16384      Nos       2*pai     
    // Lqc  = -------- *---------- *------- * ------- * -------- * Q40
    //         100000    15000*10    Vmax      2^24       60     
    //-------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------
    //          Ldm      Imax       16384      Nos       2*pai     
    // Ldc  = -------- *---------- *------- * ------- * -------- * Q40
    //         100000    15000*10    Vmax      2^24       60     
    //-------------------------------------------------------------------------------
    ltemp1 = QMPY(m_mot->Nos , m_mot->Imax , 3);
    ltemp  = QMPY(m_mot->Vmax , Q6(133.402), 9);
    m_mot->LQc = (m_mot->Lqm * ltemp1) / ltemp;
    m_mot->LDc = (m_mot->Ldm * ltemp1) / ltemp;

    //-------------------------------------------------------------------------------
    //          Ldm      Imax       16384         10^9
    // Ldt  = -------- *---------- *------- *----------------- *Q9
    //         100000    15000*10    Vmax      scantime[ns]
    //-------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------
    //          Lqm      Imax       16384         10^9
    // Lqt  = -------- *---------- *------- *----------------- *Q9
    //         100000    15000*10    Vmax      scantime[ns]
    //-------------------------------------------------------------------------------
    ltemp = m_mot->Ldm * m_mot->Imax;
    QMUL3232(ltemp , 16384,&lltemp);
    QMUL3232((15*m_mot->Vmax) , m_mot->TS , &lltemp1);
    m_mot->LDt = (uint32_t)(((int64_t)(lltemp * 512)) / lltemp1);
    
    ltemp = m_mot->Lqm * m_mot->Imax;
    QMUL3232(ltemp , 16384,&lltemp);
   
    m_mot->LQt = (uint32_t)(((int64_t)(lltemp * 512)) / lltemp1);

    //-------------------------------------------------------------------------------
    //           PHIm      16384      Nos
    // PHIc  = --------- *------- *-------- *Q15
    //           10000      Vmax      2^24    
    //-------------------------------------------------------------------------------
    ltemp = QMPY(m_mot->Nos , Q20(0.0032),20);
    m_mot->PHIc = (ltemp * (int32_t)m_mot->PHIm) / ((int32_t)m_mot->Vmax);



//function
    m_mot->func.fp_motor_params_init = motor_params_init;
    m_mot->func.fp_motor_var_init    = motor_var_init;
    return SERVO_OK;

}

//***************************************************************************************
//*                                   PMSM VARIABLE INITIALIZATION
//*
//* Description: This function is used to initialize pmsm motor variable in servo system
//*              
//*
//* Arguments  : m_pmsm		is a pointer to servo system pmsm variable object
//*
//* Returns    : SERVO_NG/initialize Failure, else/success
//***************************************************************************************
int16_t motor_var_init(motor_params_t *m_mot)
{
    
    int32_t ltemp , ltemp1;
    int64_t lltemp , lltemp1;

    //kTI = 1.5 * flux_pmsm
    //-------------------------------------------------------------------------------
    //           60         3
    // Kti  = --------- * ------ * e-4 * PHIm
    //         2*pai        2
    //-------------------------------------------------------------------------------
    m_mot->Kti = QMPY(m_mot->PHIm , Q20(0.0014324),10);  //Q10 = Q0 *Q20 >> 10

    //-------------------------------------------------------------------------------
    //          Rm*Imax       16384
    // Rc  = ------------- * ------ * e-4 * Q15
    //           Vmax         15000
    //-------------------------------------------------------------------------------
    m_mot->Rc = (QMPY(m_mot->Imax , Q11(3.579),11) * m_mot->Rm) / m_mot->Vmax;
    
    //-------------------------------------------------------------------------------
    //          Lqm      Imax       16384      Nos       2*pai     
    // Lqc  = -------- *---------- *------- * ------- * -------- * Q40
    //         100000    15000*10    Vmax      2^24       60     
    //-------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------
    //          Ldm      Imax       16384      Nos       2*pai     
    // Ldc  = -------- *---------- *------- * ------- * -------- * Q40
    //         100000    15000*10    Vmax      2^24       60     
    //-------------------------------------------------------------------------------
    ltemp1 = QMPY(m_mot->Nos , m_mot->Imax , 3);
    ltemp  = QMPY(m_mot->Vmax , Q6(133.402), 9);
    m_mot->LQc = (m_mot->Lqm * ltemp1) / ltemp;
    m_mot->LDc = (m_mot->Ldm * ltemp1) / ltemp;

    //-------------------------------------------------------------------------------
    //          Ldm      Imax       16384         10^9
    // Ldt  = -------- *---------- *------- *----------------- *Q9
    //         100000    15000*10    Vmax      scantime[ns]
    //-------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------
    //          Lqm      Imax        16384         10^9
    // Lqt  = -------- *---------- *------- *----------------- *Q9
    //         100000    15000*10    Vmax      scantime[ns]
    //-------------------------------------------------------------------------------
    ltemp = m_mot->Ldm * m_mot->Imax;
    QMUL3232(ltemp , 16384,&lltemp);
    QMUL3232((15*m_mot->Vmax) , m_mot->TS , &lltemp1);
    m_mot->LDt = (uint32_t)(((int64_t)(lltemp * 512)) / lltemp1);
    
    ltemp = m_mot->Lqm * m_mot->Imax;
    QMUL3232(ltemp , 16384,&lltemp);

    m_mot->LQt = (uint32_t)(((int64_t)(lltemp * 512)) / lltemp1);
    
    //-------------------------------------------------------------------------------
    //           PHIm      16384      Nos
    // PHIc  = --------- *------- *-------- *Q15
    //           10000      Vmax      2^24    
    //-------------------------------------------------------------------------------
    ltemp = QMPY(m_mot->Nos , Q20(0.0032),20);
    m_mot->PHIc = (ltemp * (int32_t)m_mot->PHIm) / ((int32_t)m_mot->Vmax);



    return SERVO_OK;
}

