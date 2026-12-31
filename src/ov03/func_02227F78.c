#include "types.h"

s32 SOC_Socket(s32 pf, s32 type, s32 protocol);

/* Thumb: passes its arguments straight to SOC_Socket. */
s32 func_ov03_02227F78(s32 pf, s32 type, s32 protocol)
{
    return SOC_Socket(pf, type, protocol);
}

