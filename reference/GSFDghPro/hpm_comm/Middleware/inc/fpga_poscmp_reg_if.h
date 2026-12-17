#ifndef FPGA_POSCMP_REG_IF_H
#define FPGA_POSCMP_REG_IF_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#ifndef vUint16
typedef volatile uint16_t vUint16;
#endif

#ifndef vUint32
typedef volatile uint32_t vUint32;
#endif

/* FPGA AMB1 base address, same window as fpga_probe_reg_if.h */
#ifndef FPGA_AMB1_ADRR_BASE
#define FPGA_AMB1_ADRR_BASE                 (0xF8000000)
#endif
#ifndef pFPGA_AMB1_ADRR_BASE
#define pFPGA_AMB1_ADRR_BASE                ((vUint16 *)FPGA_AMB1_ADRR_BASE)
#endif

/* Position compare register base offset: Base Address is 0x0A00 */
#define FPGA_POSCMP_REG_BASE_OFFSET         (0x0A00UL)
#define FPGA_POSCMP_REG_BASE_ADDR           (FPGA_AMB1_ADRR_BASE + FPGA_POSCMP_REG_BASE_OFFSET)
#define pFPGA_POSCMP_REG_BASE               ((vUint16 *)FPGA_POSCMP_REG_BASE_ADDR)

/* Register address helper */
#define FPGA_POSCMP_REG16(offset)           ((vUint16 *)(FPGA_AMB1_ADRR_BASE + (uint32_t)(offset)))
#define FPGA_POSCMP_REG32(offset)           ((vUint32 *)(FPGA_AMB1_ADRR_BASE + (uint32_t)(offset)))

/* Channel 1 base 0x0A00, channel 2 base 0x0A20 */
#define FPGA_POSCMP_CHANNEL_NUM             (2u)
#define FPGA_POSCMP_CHANNEL_STRIDE          (0x0020UL)
#define FPGA_POSCMP_CH_BASE(cmp_index) \
    (FPGA_POSCMP_REG_BASE_OFFSET + ((uint32_t)(cmp_index) * FPGA_POSCMP_CHANNEL_STRIDE))

/* =============================
 * Position Compare 1 registers
 * Address range: 0x0A00~0x0A1E
 * ============================= */
#define pFPGA_POSCMP_1_CTRL_REG             FPGA_POSCMP_REG16(0x0A00UL)  /* reg_ctrl            */
#define pFPGA_POSCMP_1_CTRL_EXT_REG         FPGA_POSCMP_REG16(0x0A02UL)  /* reg_ctrl_ext, rsvd  */
#define pFPGA_POSCMP_1_POS_NUM_REG          FPGA_POSCMP_REG16(0x0A04UL)  /* cmp_pos_num         */
#define pFPGA_POSCMP_1_PULSE_CTRL_REG       FPGA_POSCMP_REG16(0x0A06UL)  /* pulse_ctrl          */
#define pFPGA_POSCMP_1_POS_START_L_REG      FPGA_POSCMP_REG16(0x0A08UL)  /* cmp_pos_start[15:0] */
#define pFPGA_POSCMP_1_POS_START_H_REG      FPGA_POSCMP_REG16(0x0A0AUL)  /* cmp_pos_start[31:16]*/
#define pFPGA_POSCMP_1_POS_INIT_L_REG       FPGA_POSCMP_REG16(0x0A0CUL)  /* pos_init[15:0]      */
#define pFPGA_POSCMP_1_POS_INIT_H_REG       FPGA_POSCMP_REG16(0x0A0EUL)  /* pos_init[31:16]     */
#define pFPGA_POSCMP_1_RAM_ADDR_REG         FPGA_POSCMP_REG16(0x0A1CUL)  /* ram_addr            */
#define pFPGA_POSCMP_1_RAM_DATA_REG         FPGA_POSCMP_REG16(0x0A1EUL)  /* ram_data            */

/* =============================
 * Position Compare 2 registers
 * Address range: 0x0A20~0x0A3E
 * ============================= */
#define pFPGA_POSCMP_2_CTRL_REG             FPGA_POSCMP_REG16(0x0A20UL)
#define pFPGA_POSCMP_2_CTRL_EXT_REG         FPGA_POSCMP_REG16(0x0A22UL)
#define pFPGA_POSCMP_2_POS_NUM_REG          FPGA_POSCMP_REG16(0x0A24UL)
#define pFPGA_POSCMP_2_PULSE_CTRL_REG       FPGA_POSCMP_REG16(0x0A26UL)
#define pFPGA_POSCMP_2_POS_START_L_REG      FPGA_POSCMP_REG16(0x0A28UL)
#define pFPGA_POSCMP_2_POS_START_H_REG      FPGA_POSCMP_REG16(0x0A2AUL)
#define pFPGA_POSCMP_2_POS_INIT_L_REG       FPGA_POSCMP_REG16(0x0A2CUL)
#define pFPGA_POSCMP_2_POS_INIT_H_REG       FPGA_POSCMP_REG16(0x0A2EUL)
#define pFPGA_POSCMP_2_RAM_ADDR_REG         FPGA_POSCMP_REG16(0x0A3CUL)
#define pFPGA_POSCMP_2_RAM_DATA_REG         FPGA_POSCMP_REG16(0x0A3EUL)

/* Indexed access: cmp_index = 0..1 */
#define pFPGA_POSCMP_CTRL_REG(cmp_index)        FPGA_POSCMP_REG16(FPGA_POSCMP_CH_BASE(cmp_index) + 0x00UL)
#define pFPGA_POSCMP_CTRL_EXT_REG(cmp_index)    FPGA_POSCMP_REG16(FPGA_POSCMP_CH_BASE(cmp_index) + 0x02UL)
#define pFPGA_POSCMP_POS_NUM_REG(cmp_index)     FPGA_POSCMP_REG16(FPGA_POSCMP_CH_BASE(cmp_index) + 0x04UL)
#define pFPGA_POSCMP_PULSE_CTRL_REG(cmp_index)  FPGA_POSCMP_REG16(FPGA_POSCMP_CH_BASE(cmp_index) + 0x06UL)
#define pFPGA_POSCMP_POS_START_REG(cmp_index)   FPGA_POSCMP_REG16(FPGA_POSCMP_CH_BASE(cmp_index) + 0x08UL)
#define pFPGA_POSCMP_POS_INIT_REG(cmp_index)    FPGA_POSCMP_REG16(FPGA_POSCMP_CH_BASE(cmp_index) + 0x0CUL)
#define pFPGA_POSCMP_RAM_ADDR_REG(cmp_index)    FPGA_POSCMP_REG16(FPGA_POSCMP_CH_BASE(cmp_index) + 0x1CUL)
#define pFPGA_POSCMP_RAM_DATA_REG(cmp_index)    FPGA_POSCMP_REG16(FPGA_POSCMP_CH_BASE(cmp_index) + 0x1EUL)

#ifdef __cplusplus
}
#endif

#endif /* FPGA_POSCMP_REG_IF_H */
