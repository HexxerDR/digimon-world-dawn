#include "types.h"
#include "arm9_cb.h"

typedef struct { u8 b[4]; } S4_020D28EC;
typedef struct { u8 b[2]; } S2_020D28EC;

extern S4_020D28EC g_arm9_0211C050;
extern void sub_020d2948(s32, s32, s32, s32, S4_020D28EC, S2_020D28EC);

void func_arm9_020D28EC(s32 a, s32 b, s32 c, s32 d)
{
    S2_020D28EC z = {{0, 0}};
    sub_020d2948(a, b, c, d, g_arm9_0211C050, z);
}
