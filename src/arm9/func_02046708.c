#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u16 h0;
    u16 h2;
} S_02046708;

extern u8 *func_arm9_0203E4F4(void);
extern void func_arm9_0203E960(s32, s32);
extern s32 sub_020e05b8(s32, s32, u16);

void func_arm9_02046708(S_02046708 *s)
{
    u8 *o = func_arm9_0203E4F4();
    s32 a = func_arm9_02049800((s32)s);
    s32 b = func_arm9_02049800((s32)s);
    s32 v = sub_020e05b8(a, 0xf, b);
    if ((b & 1) != 0) {
        *(s32 *)(o + 0x24) = v;
    } else {
        *(s32 *)(o + 0x28) = v;
    }
    func_arm9_0203E960(s->h2 & 0xff, 1);
    func_arm9_0203EC50(s);
}
