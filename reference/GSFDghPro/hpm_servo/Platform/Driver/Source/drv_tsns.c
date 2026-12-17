#include "drv_tsns.h"
#include "hpm_tsns_drv.h"
#include "hpm_otp_drv.h"
#include "board.h"
#include "hal_chip_temp.h"
#include "misc_config.h"

#define OTP_SHADOW_TSNS (21U)
#define OTP_SHADOW_TSNS_BASE_MASK ((1 << 12) - 1)
#define OTP_SHADOW_TSNS_BASE_EN_MASK (1 << 24)
#define OTP_TSNS_25C_BASE (0x956U)
#define OTP_TSNS_RATIO (0x870 << 12)


static hal_ctemp_t ctemp_dev;

static const char *ctemp_dev_name = DEV_NAME_CHIP_TEMP;

static int16_t _read_chip_temp(hal_ctemp_t * const me,int32_t *data);
static hal_ctemp_ops_t _ops = 
{
	.read = _read_chip_temp,

};

int16_t calibrate_tsns(void)
{
    volatile float temp;
    uint32_t i = 0;
    i = otp_read_from_shadow(OTP_SHADOW_TSNS) & OTP_SHADOW_TSNS_BASE_MASK;

    if (i) {
        return SERVO_OK;
    }

    i = OTP_TSNS_25C_BASE;
    while (1) 
	{
        temp = tsns_get_current_temp(CHIP_TSNS);
        if (temp > 25.1) {
            i -= 1;
        } else if (temp < 24.9) {

            i += 1;
        } else {
            break;
        }
        if (status_success != otp_write_shadow_register(OTP_SHADOW_TSNS, OTP_SHADOW_TSNS_BASE_EN_MASK
                                                                       | OTP_TSNS_RATIO
                                                                       | (i & OTP_SHADOW_TSNS_BASE_MASK))) 
		{
            return SERVO_NG;
        }

        board_delay_ms(1000);
    }
	
	return SERVO_OK;
}

int16_t drv_tsns_init(void)
{
	int16_t rtn = SERVO_OK;
	clock_add_to_group(clock_tsns, 0);
    tsns_enable_continuous_mode(CHIP_TSNS);
    tsns_enable(CHIP_TSNS);

	rtn = calibrate_tsns();

	hal_ctemp_register(&ctemp_dev,ctemp_dev_name,&_ops,NULL);


	return rtn;
}


static int16_t _read_chip_temp(hal_ctemp_t * const me,int32_t *data)
{
	(void)me;

	*data = tsns_get_current_temp(CHIP_TSNS);

	return SERVO_OK;
	
}
