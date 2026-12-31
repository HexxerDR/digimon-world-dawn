#include "types.h"
#include "arm9_cb.h"

typedef struct { u16 a; u16 b; } P_020DF96C;
extern P_020DF96C g_arm9_cb_0211C09C[];
extern u16 g_arm9_0211C09E[];

u16 func_arm9_020DF96C(u16 v)
{
    s32 i = 0;
    do {
        if (v == g_arm9_cb_0211C09C[i].a) {
            return ((P_020DF96C *)g_arm9_0211C09E)[i].a;
        }
        i++;
    } while (g_arm9_cb_0211C09C[i].a != 0xffff);
    return 0x30fb;
}
