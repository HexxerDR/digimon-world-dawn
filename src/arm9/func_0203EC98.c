#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad0[0x18];
    u16 *pc;
    u8 pad1c[0x40];
    s16 regs[1];
} S_0203EC98;

extern s32 sub_020497b0(u8 *, s16);

void func_arm9_0203EC98(S_0203EC98 *s)
{
    s32 a = sub_020497b0((u8 *)s, (s16)s->pc[1]);
    s32 b = sub_020497b0((u8 *)s, (s16)s->pc[2]);
    if (b == s->regs[a]) {
        s->pc += s->pc[0];
        func_arm9_0203EC50(s);
        return;
    }
    s->pc += 3;
}
