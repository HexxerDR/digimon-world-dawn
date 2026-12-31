#include "types.h"
#include "arm9_j.h"

typedef struct {
    u8 pad0[0x18];
    s32 w18;
    u8 pad1c[0x4c - 0x1c];
    s32 hist[4];
} S02049774;

extern u8 g_arm9_0214AFF8[];

void func_arm9_02049774(S02049774 *s, s32 v)
{
    s32 i;
    for (i = 3; i > 0; i--) {
        s->hist[i] = s->hist[i - 1];
    }
    s->hist[0] = s->w18;
    s->w18 = v + *(s32 *)(g_arm9_0214AFF8 + 0x1c);
}
