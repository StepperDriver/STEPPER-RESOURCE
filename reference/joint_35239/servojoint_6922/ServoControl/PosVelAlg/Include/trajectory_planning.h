#ifndef __TRAJECTORY_PLANNING_H
#define __TRAJECTORY_PLANNING_H

#include "misc_basic.h"
#include "misc_config.h"

#ifdef __cplusplus
extern "C"{
#endif // DEBUG

enum traj_mode
{

	TRAJ_MODE_TARPEZPIDAL = 0,
	TRAJ_MODE_DOUBLES     = 1,

	TRAJ_MODE_RSVD        = 0x8000,

};

/*------------------[trajectory with trapezoidal velocity profile]---------------------*/
typedef struct traj_trap_param
{
    double Ts;                   //s/us

    double Vmax;                 //r/s
    double Acc;                  //r/s^2
    double Dec;                  //r/s^2


}traj_trap_param_t;

typedef struct traj_trap_var
{
    bool update;                //input position update
    bool finish;                //calculate finish

    double T;                    //time
    double Tf;                   //total time
    double Ta;                   //acc time
    double Tv;                   //uniform motion
    double Td;                   //dec time

    double Accr;
    double Decr;
    double Velr;


    double pos_intial;           //pos initial
    double pos_goal;             //pos goal
    double vel_intial;           //pos initial
    double pos_acc;              //position acc
    double pos_last;             //position last
    double pos_out;              //position output
    double vel_out;              //velocity output
    double trq_out;              //torque output
   
   
}traj_trap_var_t;

typedef struct traj_trapezoidal
{
    traj_trap_param_t param;

    traj_trap_var_t   var;

    struct
    {

        int16_t(*fp_traj_trapezoidal_module_init)(struct traj_trapezoidal *m_trape,int16_t m_axis);
        int16_t(*fp_traj_trapezoidal_var_reset)(struct traj_trapezoidal *m_trape);

        int16_t(*fp_traj_trapezoidal_plan)(struct traj_trapezoidal *m_trape,
                                double *m_pos,double *m_posi,double *m_veli,\
                                double *m_vmax,double *m_acc,double *m_dec);
        int16_t(*fp_traj_trapezoidal_calculate)(struct traj_trapezoidal *m_trape,\
                                            double *m_pos,double *m_vel,double *m_trq);

    }func;

}traj_trapezoidal_t;

/*--------------------[trajectory with double s velocity profile]----------------------*/
typedef struct traj_dbs_param
{
    double Ts;                   //[unit :s]

    double Vmax;                 //[unit :r/s]
    double Amax;                 //[unit :r/s^2]
    double Jmax;                 //[unit :r/s^3]
   
}traj_dbs_param_t;

typedef struct traj_dbs_var
{
    //sign
    double sign;
    //flag
    bool update;                //input position update
    bool finish;                //calculate finish   
    //initial parameters
    double V0;                   //initila velocity [unit :r/s]
    double V1;                   //end velocity     [unit :r/s]
    double P0;                   //initial position [unit :r]
    double P1;                   //end position     [unit :r]
    
    //times
    double T;                    //timing
    double Ta;                   //acceleration time                 [unit :s]
    double Tj1;                  //acceleration acceleration time    [unit :s]
    double Tv;                   //uniform motion time               [unit :s]
    double Td;                   //deceleration time                 [unit :s]
    double Tj2;                  //deceleration deceleration time    [unit :s]
    double Tf;                   //total                             [unit :s]

    //coefficient
    double alpha;                //default [0~1]

    //limitation
    double Alima;
    double Alimd;
    double Vlim;


    //output
    double pos_acc;
    double pos_dec;
    double pos_last;
    double pos_out;
    double vel_out;
    double acc_out;
    double jerk_out;
	double pos_delta;


}traj_dbs_var_t;

typedef struct traj_dbs
{
    traj_dbs_param_t param;
    traj_dbs_var_t   var;

    struct
    {
        int16_t(*fp_traj_doubles_module_init)(struct traj_dbs *m_dbs,int16_t m_axis);
        int16_t(*fp_traj_doubles_var_reset)(struct traj_dbs *m_dbs);
        int16_t(*fp_traj_doubles_plan)(struct traj_dbs *m_dbs,\
                                        double *m_pos0,double *m_pos1,double *m_vel0,double *m_vel1,\
                                        double *m_vmax,double *m_amax,double *m_jmax);
        int16_t(*fp_traj_doubles_calculate)(struct traj_dbs *m_dbs,\
                                            double *m_pos,double *m_vel,double *m_trq,double *m_jerk);        
    }func;

}traj_dbs_t;

/*------------------[TRAJECTORY WITH TRAPEZOIDAL VELOCITY PROFILE]---------------------*/
int16_t traj_trapezoidal_module_init(struct traj_trapezoidal *m_trape,int16_t m_axis);
int16_t traj_trapezoidal_var_reset(struct traj_trapezoidal *m_trape);
int16_t traj_trapezoidal_plan(struct traj_trapezoidal *m_trape,
                                double *m_pos,double *m_posi,double *m_veli,\
                                double *m_vmax,double *m_acc,double *m_dec);
int16_t traj_trapezoidal_calculate(struct traj_trapezoidal *m_trape,\
                                            double *m_pos,double *m_vel,double *m_trq);

/*--------------------[TRAJECTORY WITH DOUBLE S VELOCITY PROFILE]----------------------*/

int16_t traj_doubles_module_init(struct traj_dbs *m_dbs,int16_t m_axis);
int16_t traj_doubles_var_reset(struct traj_dbs *m_dbs);
int16_t traj_doubles_plan(struct traj_dbs *m_dbs,\
                                        double *m_pos0,double *m_pos1,double *m_vel0,double *m_vel1,\
                                        double *m_vmax,double *m_amax,double *m_jmax);
int16_t traj_doubles_calculate(struct traj_dbs *m_dbs,\
                                            double *m_pos,double *m_vel,double *m_trq,double *m_jerk); 



typedef struct traj_plan_param
{

    double Ts;                   //s/us

    double Vmax;                 //[unit :r/s]
    double Acc;                  //[unit :r/s^2]
    double Dec;                  //[unit :r/s^2]
	double Jmax;                 //[unit :r/s^3]

	int32_t p_ctrl_num;			//pulse
	int32_t Kspd_coff;			//100%
	int32_t Ktrq_coff;			//100%
	int32_t Kspd;				//pulse/s-->NOS/2^24
	int32_t Kt;					//pulse/ss-->Tmax/2^24
		
	uint16_t unit;				//0x0F r 0x00 pulse
	uint16_t mode;	//mode

}traj_plan_param_t;

typedef struct traj_plan_var
{
	//for flag
	bool finish;
	//for planning
	double pos_curr;			//
	double pos_stop;
	double vel_curr;
	double vel_stop;
	double pos_acc;
	double trq_curr;
	double jerk_curr;
	
	double pos_start;	//for DS402 the postion is abs or relative
	double vel_start;

	
}traj_plan_var_t;


typedef struct traj_plan
{

	traj_plan_param_t    param;
	traj_plan_var_t      var;

	traj_trapezoidal_t   trape;
	traj_dbs_t           doubles;

	struct
	{
		int16_t (*module_init)(struct traj_plan *m_traj,void *m_obj,int16_t m_axis);
		int16_t (*var_reset)(struct traj_plan *m_traj);
		int16_t (*plan)(struct traj_plan *m_traj,\
					double *m_pos0,double *m_pos1,double *m_vel0,double *m_vel1,\
					double *m_vmax,double *m_amax,double *m_jmax);
		int16_t (*calculate)(struct traj_plan *m_traj,int64_t *m_pos,int64_t *m_vel,int64_t *m_trq);
	}func;



}traj_plan_t;

int16_t traj_module_init(struct traj_plan *m_traj,void *m_obj,int16_t m_axis);
int16_t traj_var_reset(struct traj_plan *m_traj);
int16_t traj_plan(struct traj_plan *m_traj,\
					double *m_pos0,double *m_pos1,double *m_vel0,double *m_vel1,\
					double *m_vmax,double *m_amax,double *m_jmax);
int16_t traj_calculate(struct traj_plan *m_traj,int64_t *m_pos,int64_t *m_vel,int64_t *m_trq);


#ifdef __cplusplus
}
#endif // DEBUG

#endif // !__TRAJECTORY_PLANNING_H