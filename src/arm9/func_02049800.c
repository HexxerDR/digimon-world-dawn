#include "types.h"

typedef struct {
    u8 pad0[0x18];
    s16 *pc;
    u8 pad1c[0x40];
    s16 regs[1];
} S_02049800;

extern s16 g_arm9_0214B048[];

s32 func_arm9_02049800(S_02049800 *s)
{
    s32 v = s->pc[0];
    if (v <= (s32)0xffff8008) {
        v = s->regs[v + 0x7fff];
    } else if (v <= (s32)0xffff8008 + 0x41) {
        v = g_arm9_0214B048[v + 0x7ff7];
    }
    s->pc = s->pc + 1;
    return v;
}
