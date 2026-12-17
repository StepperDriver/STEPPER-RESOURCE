\
#ifndef CIA402_ADAPTER_H
#define CIA402_ADAPTER_H

/*
 * CiA402 PDS Adapter
 * - Pull inputs from your project via cia402_pds_port.h
 * - Call project-agnostic cia402_pds_hsm
 * - Push outputs back via cia402_pds_port.h
 *
 * Result: ecatCia402.c can be reduced to ONE line for PDS:
 *     Cia402PdsAdapter_step(axis);
 */
  
#include "d_bsp_api.h"


#include "cia402_pds_hsm.h"
#include "cia402_port.h"

DRIVER_HEADER

void Cia402PdsInit(uint16_t axis);

/* Call every cycle for each axis */
void Cia402PdsAdapter_step(uint16_t axis);

/* Replace direct writes like pGS_Para->Cia_ServoMchSts=STATE_FAULT_REACTION_ACTIVE; */
void Cia402PdsAdapter_force_fault_reaction(uint16_t axis);
void Cia402PdsAdapter_force_switch_on_disabled(uint16_t axis);

/* Force a mode transition manually (bypasses HSM auto-detection) */
void Cia402PdsAdapter_force_mode_transition(uint16_t axis, int8_t from_mode, int8_t to_mode);

/* Optional debug helpers */
const Cia402PdsOutputs* Cia402PdsAdapter_last_outputs(uint16_t axis);


DRIVER_FOOTER

#endif /* CIA402_PDS_ADAPTER_H */
