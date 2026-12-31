#include "types.h"
#include "arm9_ca.h"

typedef struct { u8 pad[0x40]; s16 v; } S021359E0;
extern S021359E0 g_arm9_021359E0;
extern void sub_0202e6c8(s32);

s32 func_arm9_02033994(s16 d)
{
    g_arm9_021359E0.v += d;
    if (g_arm9_021359E0.v < 0) {
        g_arm9_021359E0.v = 0;
    } else if (g_arm9_021359E0.v > 999) {
        g_arm9_021359E0.v = 999;
    }
    sub_0202e6c8(0x1780);
    return g_arm9_021359E0.v;
}
