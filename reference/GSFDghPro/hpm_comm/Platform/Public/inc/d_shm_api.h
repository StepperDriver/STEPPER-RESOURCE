#ifndef INC_D_SHM_API_H_
#define INC_D_SHM_API_H_

#include "d_common_api.h"
#include "d_shm_struct.h"
#include  "drv_core_com.h"

#include "hpm_common.h"

DRIVER_HEADER

#ifndef SHM_AXIS_MAX
#define SHM_AXIS_MAX 2u
#endif


struct __attribute__((packed, aligned(4))) st_shm
{
    direct_access_cfg_data_t cfg_region[SHM_AXIS_MAX];
    direct_access_data_t     region[SHM_AXIS_MAX];
    uint8_t tx_pdo_buffer[320];
    uint8_t rx_pdo_buffer[320];

    ST_RNMAILBOX_HDL Rx_MbxData;
    ST_RNMAILBOX_HDL Tx_MbxData;
    
    ST_RNPDU_HDL MC_TxPduData;
    uint32_t shm_end_var[8];

    /* 设备级总线状态：通讯核写，其它核读。
       放在最末尾是为了不扰动前面任何字段的 offset。 */
    fieldbus_shm_status_t fieldbus_status;
};


/* Legacy single-axis aliases */
#define cfg_region1  cfg_region[0]
#define region1      region[0]


/*******************************************************************************
Exported global variables and functions (to be accessed by other files)
*******************************************************************************/
//#define pGS_SHMDATA     ((volatile struct st_shm *)__share_mem_user_start__)          // Shared memory is mapped at the top of Data RAM

extern volatile struct st_shm *pGS_SHMDATA;

#define TX_PDO_BUFFER_ADDR  (uintptr_t)(&pGS_SHMDATA->tx_pdo_buffer[0])
#define RX_PDO_BUFFER_ADDR  (uintptr_t)(&pGS_SHMDATA->rx_pdo_buffer[0])


DRIVER_FOOTER

#endif
