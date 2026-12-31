#include "types.h"
#include "arm9_j.h"
#include "nitro_hwreg.h"
typedef struct { u32 m : 3; u32 r : 29; } DC;
s32 func_arm9_0205AEEC(void)
{
    DC d;
    d = *(volatile DC *)REG_DB_DISPCNT_ADDR;
    return (s32)((d.m - 1) <= 4);
}
