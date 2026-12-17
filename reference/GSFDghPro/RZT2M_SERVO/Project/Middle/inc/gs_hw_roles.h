
#pragma once
#ifndef GS_HW_ROLES_H
#define GS_HW_ROLES_H

/* Generic role flags describing how a resource is used by a device instance */

#define GS_ROLE_NONE              0u

/* Encoder roles */
#define GS_ROLE_ENC_A             (1u << 0)
#define GS_ROLE_ENC_B             (1u << 1)
#define GS_ROLE_ENC_Z             (1u << 2)
#define GS_ROLE_ENC_CAPTURE       (1u << 3)

/* Digital IO roles */
#define GS_ROLE_DI                (1u << 8)
#define GS_ROLE_DO                (1u << 9)

/* Analog roles */
#define GS_ROLE_AI                (1u << 16)

#endif
