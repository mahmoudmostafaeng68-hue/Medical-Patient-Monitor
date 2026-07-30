/*
 * std_types.h - Standard Type Definitions
 */

#ifndef STD_TYPES_H
#define STD_TYPES_H

#include <stdint.h>
#include <stdbool.h>

typedef uint8_t   u8;
typedef uint16_t  u16;
typedef uint32_t  u32;
typedef uint64_t  u64;

typedef int8_t    s8;
typedef int16_t   s16;
typedef int32_t   s32;
typedef int64_t   s64;

typedef enum {
    E_OK = 0,
    E_NOK = 1,
    E_BUSY = 2,
    E_TIMEOUT = 3,
    E_RANGE = 4,
    E_CRC = 5
} STD_ReturnType;

typedef enum {
    PRI_NONE = 0,
    PRI_LOW = 1,
    PRI_MEDIUM = 2,
    PRI_HIGH = 3
} Priority_t;

typedef enum {
    CLASS_PHYSIO = 0,
    CLASS_TECHNICAL = 1
} AlarmClass_t;

typedef enum {
    MON_INIT = 0,
    MON_STANDBY,
    MON_MONITORING,
    MON_ALARM,
    MON_SILENCED,
    MON_MENU,
    MON_ADMIT
} MonState_t;

typedef enum {
    PROF_ADULT = 0,
    PROF_PAED,
    PROF_NEONATAL
} Profile_t;

#endif /* STD_TYPES_H */