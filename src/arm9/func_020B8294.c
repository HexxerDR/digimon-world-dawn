#include "types.h"

s32 sub_020b8344(s32, s32, s32);
void sub_02019ad4(void *, void *, s32, s32);
void sub_020bc8a8(u32 *, void *);

extern u8 data_0212C250[];
extern u8 data_0212C20C[];
extern u8 data_0212C268[];

s32 func_arm9_020B8294(u32 *p0, s32 v, u32 *p2, u32 *p3, u32 *p4) {
    s32 a = (v >> 24) & 0xff;
    s32 b = (v >> 16) & 0xff;
    s32 c = v & 0xffff;

    if (sub_020b8344(a, b, c) == 0) {
        sub_02019ad4(data_0212C250, data_0212C20C, 0, 0xb7);
    }
    if (sub_020b8344(a, b, c) == 0) {
        sub_020bc8a8(p0, data_0212C268);
        return 2;
    }
    *p2 = a;
    *p3 = b;
    *p4 = c;
    return 0;
}
