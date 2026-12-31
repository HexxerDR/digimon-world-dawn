#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad0[0x18];
    s16 *pc;
} S_02041D24;

extern s32 sub_020497b0(u8 *, s16);
extern s16 g_arm9_0214B048[];

void func_arm9_02041D24(S_02041D24 *s)
{
    s16 op = s->pc[0];
    s32 r = sub_020497b0((u8 *)s, s->pc[1]);
    if (r == g_arm9_0214B048[op + 0x7ff7]) {
        s->pc += 2;
        return;
    }
    s->pc -= 1;
    func_arm9_0203EC50(s);
}
