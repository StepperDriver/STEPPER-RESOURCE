#ifndef EC_CIA402_HIER_H
#define EC_CIA402_HIER_H

#include <stdint.h>
#include "hsm_core.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------ CiA402 leaf states ------------------------ */
typedef enum {
    CIA402_ST_NOT_READY = 0,
    CIA402_ST_SWITCH_ON_DISABLED,
    CIA402_ST_READY_TO_SWITCH_ON,
    CIA402_ST_SWITCHED_ON,
    CIA402_ST_OPERATION_ENABLED,
    CIA402_ST_QUICK_STOP_ACTIVE,
    CIA402_ST_FAULT_REACTION_ACTIVE,
    CIA402_ST_FAULT
} Cia402StateId;

/* ------------------------ Signals (events) ------------------------ */
/* Use Q_USER_SIG as the base so we don't collide with core signals. */
enum {
    CIA402_SIG_CTRLWORD = Q_USER_SIG,
    CIA402_SIG_FAULT_SET,
    CIA402_SIG_FAULT_CLEAR
};

typedef struct {
    QHsm super;

    /* inputs */
    uint16_t controlword;
    uint8_t  fault_in;     /* 1 = fault asserted */

    /* outputs */
    uint16_t statusword;   /* minimal CiA402 statusword bits */
    Cia402StateId state_id;
} Cia402;

/* Lifecycle */
void Cia402_ctor(Cia402 *me);
void Cia402_init(Cia402 *me);

/* Drive inputs */
void Cia402_set_controlword(Cia402 *me, uint16_t cw);
void Cia402_set_fault(Cia402 *me, uint8_t fault_present);

/* Read outputs */
uint16_t Cia402_get_statusword(const Cia402 *me);
Cia402StateId Cia402_get_state(const Cia402 *me);

#ifdef __cplusplus
}
#endif

#endif /* CIA_DSP402_HIER_H */
