#ifndef FPGA_PROBE_REG_IF_H
#define FPGA_PROBE_REG_IF_H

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

/* FPGA AMB1 base address */
#define FPGA_AMB1_ADRR_BASE                 (0xF8000000)
#define pFPGA_AMB1_ADRR_BASE                ((vUint16 *)FPGA_AMB1_ADRR_BASE)

/* Probe/Trig register base offset shown in Table 7: Base Address is 0x0200 */
#define FPGA_PROBE_REG_BASE_OFFSET          (0x0200UL)
#define FPGA_PROBE_REG_BASE_ADDR            (FPGA_AMB1_ADRR_BASE + FPGA_PROBE_REG_BASE_OFFSET)
#define pFPGA_PROBE_REG_BASE                ((vUint16 *)FPGA_PROBE_REG_BASE_ADDR)

/* Register address helper */
#define FPGA_PROBE_REG16(offset)            ((vUint16 *)(FPGA_AMB1_ADRR_BASE + (uint32_t)(offset)))
#define FPGA_PROBE_REG32(offset)            ((vUint32 *)(FPGA_AMB1_ADRR_BASE + (uint32_t)(offset)))

/* =============================
 * Trig Config Registers
 * ============================= */
#define pFPGA_TRIG_1_CONFIG_A_REG           FPGA_PROBE_REG16(0x0200UL)
#define pFPGA_TRIG_1_CONFIG_B_REG           FPGA_PROBE_REG16(0x0202UL)

#define pFPGA_TRIG_2_CONFIG_A_REG           FPGA_PROBE_REG16(0x0204UL)
#define pFPGA_TRIG_2_CONFIG_B_REG           FPGA_PROBE_REG16(0x0206UL)

#define pFPGA_TRIG_3_CONFIG_A_REG           FPGA_PROBE_REG16(0x0208UL)
#define pFPGA_TRIG_3_CONFIG_B_REG           FPGA_PROBE_REG16(0x020AUL)

#define pFPGA_TRIG_4_CONFIG_A_REG           FPGA_PROBE_REG16(0x020CUL)
#define pFPGA_TRIG_4_CONFIG_B_REG           FPGA_PROBE_REG16(0x020EUL)

#define pFPGA_TRIG_5_CONFIG_A_REG           FPGA_PROBE_REG16(0x0210UL)
#define pFPGA_TRIG_5_CONFIG_B_REG           FPGA_PROBE_REG16(0x0212UL)

#define pFPGA_TRIG_6_CONFIG_A_REG           FPGA_PROBE_REG16(0x0214UL)
#define pFPGA_TRIG_6_CONFIG_B_REG           FPGA_PROBE_REG16(0x0216UL)

#define pFPGA_TRIG_7_CONFIG_A_REG           FPGA_PROBE_REG16(0x0218UL)
#define pFPGA_TRIG_7_CONFIG_B_REG           FPGA_PROBE_REG16(0x021AUL)

#define pFPGA_TRIG_8_CONFIG_A_REG           FPGA_PROBE_REG16(0x021CUL)
#define pFPGA_TRIG_8_CONFIG_B_REG           FPGA_PROBE_REG16(0x021EUL)

/* If the FPGA implements 8 channels with the same stride, keep these aliases. */
#define FPGA_TRIG_CONFIG_STRIDE             (0x0004UL)

#define pFPGA_TRIG_2_CONFIG_A_REG           FPGA_PROBE_REG16(0x0204UL)
#define pFPGA_TRIG_2_CONFIG_B_REG           FPGA_PROBE_REG16(0x0206UL)
#define pFPGA_TRIG_3_CONFIG_A_REG           FPGA_PROBE_REG16(0x0208UL)
#define pFPGA_TRIG_3_CONFIG_B_REG           FPGA_PROBE_REG16(0x020AUL)
#define pFPGA_TRIG_4_CONFIG_A_REG           FPGA_PROBE_REG16(0x020CUL)
#define pFPGA_TRIG_4_CONFIG_B_REG           FPGA_PROBE_REG16(0x020EUL)
#define pFPGA_TRIG_5_CONFIG_A_REG           FPGA_PROBE_REG16(0x0210UL)
#define pFPGA_TRIG_5_CONFIG_B_REG           FPGA_PROBE_REG16(0x0212UL)
#define pFPGA_TRIG_6_CONFIG_A_REG           FPGA_PROBE_REG16(0x0214UL)
#define pFPGA_TRIG_6_CONFIG_B_REG           FPGA_PROBE_REG16(0x0216UL)
#define pFPGA_TRIG_7_CONFIG_A_REG           FPGA_PROBE_REG16(0x0218UL)
#define pFPGA_TRIG_7_CONFIG_B_REG           FPGA_PROBE_REG16(0x021AUL)
#define pFPGA_TRIG_8_CONFIG_A_REG           FPGA_PROBE_REG16(0x021CUL)
#define pFPGA_TRIG_8_CONFIG_B_REG           FPGA_PROBE_REG16(0x021EUL)

/* Indexed access: trig_index = 0..7 */
#define pFPGA_TRIG_CONFIG_A_REG(trig_index) \
    FPGA_PROBE_REG16(0x0200UL + ((uint32_t)(trig_index) * FPGA_TRIG_CONFIG_STRIDE))

#define pFPGA_TRIG_CONFIG_B_REG(trig_index) \
    FPGA_PROBE_REG16(0x0202UL + ((uint32_t)(trig_index) * FPGA_TRIG_CONFIG_STRIDE))

/* =============================
 * Trig Offset Registers, 32bit
 * Address range: 0x0220~0x023E
 * ============================= */
#define pFPGA_TRIG_1_OFFSET_REG             FPGA_PROBE_REG32(0x0220UL)
#define pFPGA_TRIG_2_OFFSET_REG             FPGA_PROBE_REG32(0x0224UL)
#define pFPGA_TRIG_3_OFFSET_REG             FPGA_PROBE_REG32(0x0228UL)
#define pFPGA_TRIG_4_OFFSET_REG             FPGA_PROBE_REG32(0x022CUL)
#define pFPGA_TRIG_5_OFFSET_REG             FPGA_PROBE_REG32(0x0230UL)
#define pFPGA_TRIG_6_OFFSET_REG             FPGA_PROBE_REG32(0x0234UL)
#define pFPGA_TRIG_7_OFFSET_REG             FPGA_PROBE_REG32(0x0238UL)
#define pFPGA_TRIG_8_OFFSET_REG             FPGA_PROBE_REG32(0x023CUL)

#define pFPGA_TRIG_OFFSET_REG(trig_index) \
    FPGA_PROBE_REG32(0x0220UL + ((uint32_t)(trig_index) * 0x0004UL))

/* =============================
 * Trig Record Count Registers, 16bit
 * Address range: 0x0240~0x024E
 * ============================= */
#define pFPGA_TRIG_1_RECORD_COUNT_REG       FPGA_PROBE_REG16(0x0240UL)
#define pFPGA_TRIG_2_RECORD_COUNT_REG       FPGA_PROBE_REG16(0x0242UL)
#define pFPGA_TRIG_3_RECORD_COUNT_REG       FPGA_PROBE_REG16(0x0244UL)
#define pFPGA_TRIG_4_RECORD_COUNT_REG       FPGA_PROBE_REG16(0x0246UL)
#define pFPGA_TRIG_5_RECORD_COUNT_REG       FPGA_PROBE_REG16(0x0248UL)
#define pFPGA_TRIG_6_RECORD_COUNT_REG       FPGA_PROBE_REG16(0x024AUL)
#define pFPGA_TRIG_7_RECORD_COUNT_REG       FPGA_PROBE_REG16(0x024CUL)
#define pFPGA_TRIG_8_RECORD_COUNT_REG       FPGA_PROBE_REG16(0x024EUL)

#define pFPGA_TRIG_RECORD_COUNT_REG(trig_index) \
    FPGA_PROBE_REG16(0x0240UL + ((uint32_t)(trig_index) * 0x0002UL))

/* =============================
 * Trig Capture Result Registers, 16bit
 * Address range: 0x0250~0x025E
 * ============================= */
#define pFPGA_TRIG_1_CAPTURE_RESULT_REG     FPGA_PROBE_REG16(0x0280UL)
#define pFPGA_TRIG_2_CAPTURE_RESULT_REG     FPGA_PROBE_REG16(0x0288UL)
#define pFPGA_TRIG_3_CAPTURE_RESULT_REG     FPGA_PROBE_REG16(0x0290UL)
#define pFPGA_TRIG_4_CAPTURE_RESULT_REG     FPGA_PROBE_REG16(0x0298UL)
#define pFPGA_TRIG_5_CAPTURE_RESULT_REG     FPGA_PROBE_REG16(0x02A0UL)
#define pFPGA_TRIG_6_CAPTURE_RESULT_REG     FPGA_PROBE_REG16(0x02A8UL)
#define pFPGA_TRIG_7_CAPTURE_RESULT_REG     FPGA_PROBE_REG16(0x02B0UL)
#define pFPGA_TRIG_8_CAPTURE_RESULT_REG     FPGA_PROBE_REG16(0x02B8UL)

#define pFPGA_TRIG_CAPTURE_RESULT_REG(trig_index) \
    FPGA_PROBE_REG16(0x0250UL + ((uint32_t)(trig_index) * 0x0002UL))

/* =============================
 * Trig Status / Config Register, 16bit
 * Same address 0x0260: read status, write config
 * ============================= */
#define pFPGA_TRIG_STATUS_REG               FPGA_PROBE_REG16(0x0260UL)
#define pFPGA_TRIG_CONFIG_REG               FPGA_PROBE_REG16(0x0260UL)


#define		pFPGA_FIELDBUS_CYCLETIME		((vUint32 *)(FPGA_AMB1_ADRR_BASE + 0x2302))
#define		pFPGA_FIELDBUS_TYPY		((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x2300))

#define pFPGA_TRIG_CONFIG_AXIS1_POS1_OFFSER_REG               FPGA_PROBE_REG32(0x0820UL)
#define pFPGA_TRIG_CONFIG_AXIS1_POS2_OFFSER_REG               FPGA_PROBE_REG32(0x0824UL)

#define pFPGA_TRIG_CONFIG_AXIS2_POS1_OFFSER_REG               FPGA_PROBE_REG32(0x0828UL)
#define pFPGA_TRIG_CONFIG_AXIS2_POS2_OFFSER_REG               FPGA_PROBE_REG32(0x082CUL)


#define pFPGA_POS_CMP_CTL_REG                   FPGA_PROBE_REG16(0x0A00UL)
#define pFPGA_POS_CMP_EXT_CTL_REG               FPGA_PROBE_REG16(0x0A02UL)
#define pFPGA_POS_CMP_POS_NUM_REG                   FPGA_PROBE_REG16(0x0A04UL)
#define pFPGA_POS_CMP_PULSE_CTRL_REG                   FPGA_PROBE_REG16(0x0A06UL)
#define pFPGA_POS_CMP_POS_START_REG                   FPGA_PROBE_REG16(0x0A08UL)

#define pFPGA_POS_CMP_POS_RAM_ADDR_REG                   FPGA_PROBE_REG16(0x0A1CUL)
#define pFPGA_POS_CMP_POS_RAM_DATA_REG                   FPGA_PROBE_REG16(0x0A1EUL)
#define pFPGA_POS_CMP_POS_INIT_REG                   FPGA_PROBE_REG16(0x0A0CUL)


#ifdef __cplusplus
}
#endif

#endif /* FPGA_PROBE_REG_IF_H */
