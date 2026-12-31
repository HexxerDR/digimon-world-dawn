#include "types.h"

extern s32 func_arm9_02049800(s32);
extern s32 sub_0204cd00(s32, s32, u16, s32, s32);
extern void func_arm9_0203E960(u8, s16);
extern void func_arm9_0203EC50(void *);

void func_arm9_02048BF8(u8 *p)
{
    s32 a = func_arm9_02049800((s32)p);
    s32 b = func_arm9_02049800((s32)p);
    s32 c = func_arm9_02049800((s32)p);
    s32 d = func_arm9_02049800((s32)p);
    s32 e = func_arm9_02049800((s32)p);
    s32 f;
    s16 v;

    f = func_arm9_02049800((s32)p);
    v = sub_0204cd00(a, b, c, d, e);
    if (f != -1) {
        *(s16 *)(p + f * 2 + 0x5c) = v;
        func_arm9_0203E960(*(u16 *)(p + 2), (d << 5) / e + 1);
        func_arm9_0203EC50(p);
    }
}

