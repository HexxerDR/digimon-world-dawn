#ifndef SHARED_STRUCTS_B_H
#define SHARED_STRUCTS_B_H
/* More types that several files use. Neutral names, only fields that the matched code uses. */
#include "types.h"

/* Four bytes by value: 020CCD2C reads them with ldrb from its pushed r0: a box in units of 8 pixels (left, top, width,
   height: compared as x < left, x >= left + width). */
typedef struct Box8 {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
} Box8;

/* 32-bit fixed-point value whose integer half is also read and written alone (ldrsh / strh at +2). */
typedef union Split32 {
    s32 w;
    struct {
        u16 lo;
        s16 hi;
    } h;
} Split32;

#endif
