#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad0[0x18];
    u16 *pc;
} S_02041F4C;

extern s32 sub_020497b0(u8 *, s16);
extern s16 g_arm9_0214B048[];

void func_arm9_02041F4C(S_02041F4C *s)
{
    s16 op = s->pc[1] & 0xfff;
    s32 r = sub_020497b0((u8 *)s, (s16)s->pc[2]);
    if ((r & g_arm9_0214B048[op + 0x7ff7]) != 0) {
        s->pc = (u16 *)((u8 *)s->pc + 6);
    } else {
        s->pc = s->pc + s->pc[0];
    }
}
