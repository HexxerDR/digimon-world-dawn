#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[2];
    u16 h2;
    s32 w4;
    s32 w8;
} S_02075ACC;

extern s8 g_arm9_02181004;
extern void sub_02075984(u8, s16, s16, u8);

s32 func_arm9_02075ACC(S_02075ACC *p)
{
    s8 c = g_arm9_02181004;
    sub_02075984(c, p->w4 >> 4, p->w8 >> 4, p->h2 >> 8);
    g_arm9_02181004 = g_arm9_02181004 - 1;
    if (g_arm9_02181004 < 0) {
        g_arm9_02181004 = 0;
    }
    return c;
}
