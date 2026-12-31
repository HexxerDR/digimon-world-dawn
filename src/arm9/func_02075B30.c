#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[2];
    u16 h2;
    s32 w4;
    s32 w8;
} S_02075B30;

extern s8 g_arm9_02181004[];
extern void sub_02075a28(u8, s16, s16, u8);

s32 func_arm9_02075B30(S_02075B30 *p)
{
    s8 c = g_arm9_02181004[2];
    sub_02075a28(c, p->w4 >> 4, p->w8 >> 4, p->h2 >> 8);
    g_arm9_02181004[2] = g_arm9_02181004[2] - 1;
    if (g_arm9_02181004[2] < 0) {
        g_arm9_02181004[2] = 0;
    }
    return c;
}
