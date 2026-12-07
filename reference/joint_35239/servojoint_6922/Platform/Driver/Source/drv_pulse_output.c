#include "drv_pulse_output.h"
#include "hpm_trgm_soc_drv.h"
#include "hpm_qeov2_drv.h"
//#include "hpm_synt_drv.h"
#include "misc_config.h"
#include "drv_encoder.h"
#include "hpm_synt_drv.h"


static drv_pulout_data_t pul_driver_data[] = 
{

    {

        .index = 0,
        .base  = HPM_QEO1,
        .clock_name = clock_mot0,
        .dest  = trgm_pos_matrix_output_to_qeo0,
        .src   = trgm_pos_matrix_in_from_qei0,

        .trgm_base = HPM_TRGM0,
            

    }


};

static const char* pul_dev_name[MISC_ARRAY_NUM(pul_driver_data)] = 
{
	DEV_NAME_PULOUT_FIRST,


};


static int16_t _config(struct hal_pulse_output * const me,hal_pulout_cfg_t *m_cfg);

static hal_pulout_ops_t _ops = 
{


    .config = _config,

};


static hal_pulse_output_t pulout_dev[MISC_ARRAY_NUM(pul_driver_data)];



int16_t drv_pulout_init(void)
{

    int16_t rtn = SERVO_OK;

	for (uint16_t i = 0; i < MISC_ARRAY_NUM(pul_driver_data); i++) 
	{


        rtn = hal_pulout_register(&pulout_dev[i],pul_dev_name[i], &_ops, &pul_driver_data[i]);
    }

    return rtn;

}


static int16_t _config_abz_out(drv_pulout_data_t *drv_data)
{

    drv_encdata_t *m_enc_data = ((hal_encoder_t *)drv_data->cfg.src_sel)->base.driver_data;


    qeo_abz_mode_t config;

    switch (drv_data->index) 
    {
        case 0:

            //HPM_IOC->PAD[IOC_PAD_PA23].FUNC_CTL = IOC_PA23_FUNC_CTL_QEO0_A;
            //HPM_IOC->PAD[IOC_PAD_PA22].FUNC_CTL = IOC_PA22_FUNC_CTL_QEO0_B;
            //HPM_IOC->PAD[IOC_PAD_PA21].FUNC_CTL = IOC_PA21_FUNC_CTL_QEO0_Z;


            HPM_IOC->PAD[IOC_PAD_PA16].FUNC_CTL = IOC_PA16_FUNC_CTL_QEO1_A;
            HPM_IOC->PAD[IOC_PAD_PA17].FUNC_CTL = IOC_PA17_FUNC_CTL_QEO1_B;
            HPM_IOC->PAD[IOC_PAD_PA18].FUNC_CTL = IOC_PA18_FUNC_CTL_QEO1_Z;


        break;
    
        default:
            return SERVO_NG;
        break;
    }

    /* Initialize QEO with default ABZ mode configuration */
    qeo_abz_get_default_mode_config(drv_data->base, &config);
    qeo_abz_config_mode(drv_data->base, &config);

    /* Configure resolution and maximum frequency */
    qeo_abz_set_resolution_lines(drv_data->base, drv_data->cfg.ABZ.res_line);
    /* TEST_QEO_ABZ_LINES * 1s / TEST_QEO_ABZ_MAX_FREQ = 4000us, speed should less than 1s / 4000us = 250 r/s */
    if (status_success != qeo_abz_set_max_frequency(drv_data->base, clock_get_frequency(drv_data->clock_name), drv_data->cfg.ABZ.fre))
    {
        printf("config QEO abz max frequency failed\n");
        return SERVO_NG;
    }


    //get pos src
    switch (m_enc_data->config.enc_type) 
    {
        case HAL_ENC_TYPE_BISSC:

        break;

        case HAL_ENC_TYPE_ABZ:
            if(m_enc_data->qei_base == HPM_QEI0)
            {
                drv_data->src = trgm_pos_matrix_in_from_qei0;
            }
            else if (m_enc_data->qei_base == HPM_QEI1) 
            {
                drv_data->src = trgm_pos_matrix_in_from_qei1;
            }
            else if (m_enc_data->qei_base == HPM_QEI2) 
            {
                drv_data->src = trgm_pos_matrix_in_from_qei2;
            }
            else if (m_enc_data->qei_base == HPM_QEI3) 
            {
                drv_data->src = trgm_pos_matrix_in_from_qei3;
            }
            else 
            {
                return SERVO_NG;
            }
        break;

        default:
            return SERVO_NG;
        break;
    
    }

    //get pos out
    if(drv_data->base == HPM_QEO0)
    {
        drv_data->dest = trgm_pos_matrix_output_to_qeo0;
    }
    else if (drv_data->base == HPM_QEO1) 
    {
        drv_data->dest = trgm_pos_matrix_output_to_qeo1;
    }
    else if (drv_data->base == HPM_QEO2) 
    {
        drv_data->dest = trgm_pos_matrix_output_to_qeo2;
    }
    else if (drv_data->base == HPM_QEO3) 
    {
        drv_data->dest = trgm_pos_matrix_output_to_qeo3;
    }
    else 
    {
        return SERVO_NG;
    }

    /* Enable ABZ signal output */
    qeo_abz_enable_output(drv_data->base);


    trgm_pos_matrix_config(drv_data->trgm_base, drv_data->dest, drv_data->src, false);

        /* First enable MOTOR peripheral devices, such as MMC, and then enable timestamp for MOTOR */
    synt_enable_timestamp(HPM_SYNT, true);
    synt_enable_timestamp_debug_stop(HPM_SYNT, true);

    return SERVO_OK;
}


static int16_t _config(struct hal_pulse_output * const me,hal_pulout_cfg_t *m_cfg)
{
    int16_t rtn = SERVO_OK;

    drv_pulout_data_t *drv_data = (drv_pulout_data_t *)me->base.driver_data;
    memcpy(&drv_data->cfg,m_cfg,sizeof(drv_data->cfg));

    switch (drv_data->cfg.type) 
    {
        case HAL_PULOUT_TYPE_ABZ:

            rtn = _config_abz_out(drv_data);

        break;

        default:
            rtn = SERVO_NG;
        break;
    
    }


    return rtn;
}
















