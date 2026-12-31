#include "types.h"
#include "arm9_cb.h"

typedef struct { u16 a; u16 b; } P_020DF920;
extern P_020DF920 g_arm9_cb_0211C09C[];

u16 func_arm9_020DF920(u16 v)
{
    s32 i = 0;
    do {
        if (v == g_arm9_cb_0211C09C[i].b) {
            return g_arm9_cb_0211C09C[i].a;
        }
        i++;
    } while (g_arm9_cb_0211C09C[i].b != 0xffff);
    return 0x10;
}
