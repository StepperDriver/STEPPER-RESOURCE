#ifndef INC_D_SHM_API_H_
#define INC_D_SHM_API_H_

#include "d_common_api.h"
#include "d_shm_struct.h"
#include  "drv_core_com.h"
DRIVER_HEADER

#ifndef SHM_AXIS_MAX
#define SHM_AXIS_MAX 2u
#endif


//protocol core software version: protocol core(COMM) writes it at init,
//servo core reads it for sdo 0x2071:04-06, offset must match both projects
typedef struct st_proto_core_ver
{
    uint16_t main_ver;
    uint16_t mini_ver;
    uint16_t tiny_ver;
}proto_core_ver_t;

struct st_shm
{
    direct_access_cfg_data_t cfg_region[SHM_AXIS_MAX];
    dirct_access_data_t     region[SHM_AXIS_MAX];
    proto_core_ver_t        proto_ver;

    uint8_t tx_pdo_buffer[320];
    uint8_t rx_pdo_buffer[320];
};


/* Legacy single-axis aliases */
#define cfg_region1  cfg_region[0]
#define region1      region[0]


/*******************************************************************************
Exported global variables and functions (to be accessed by other files)
*******************************************************************************/
#define pGS_SHMDATA     ((volatile struct st_shm *)__share_mem1data_end__)          // Shared memory is mapped at the top of Data RAM

#define TX_PDO_BUFFER_ADDR  (uintptr_t)(&pGS_SHMDATA->tx_pdo_buffer[0])
#define RX_PDO_BUFFER_ADDR  (uintptr_t)(&pGS_SHMDATA->rx_pdo_buffer[0])

DRIVER_FOOTER

#endif
