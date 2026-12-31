#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad0[0x20];
    u16 h20;
    u16 h22;
} S_0204470C;

void func_arm9_0204470C(S_0204470C *s)
{
    u16 a = func_arm9_02049800((s32)s);
    s32 b = func_arm9_02049800((s32)s);
    if (s->h20 != 0xffff) {
        sub_0207c034(s->h20, a, b);
    }
    if (s->h22 == 0xffff) {
        return;
    }
    sub_0207c078(s->h22, a, b);
}
