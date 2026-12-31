#include "types.h"

s32 sub_020994f0(u8 *self, void *a, void *b);
s32 sub_0201de44(s32 a, void *b);
u32 sub_0201db5c(u8 *p);
void sub_020048ec(void *a, s32 b, void *c, u32 d);
extern s32 data_0212997C[];
extern s32 data_02129988[];
extern s32 data_021297B0[];
extern s32 data_02129990[];
extern s32 data_02129994[];

s32 func_arm9_02099DC8(u8 *self)
{
    s32 buf[2];
    u32 r;

    if (sub_020994f0(self, data_0212997C, data_02129988) != 0) {
        return 1;
    }
    r = sub_0201db5c((u8 *)sub_0201de44(*(s32 *)(self + 0x1000 + 0x9f4), data_021297B0) + 4);
    if (r != 0) {
        sub_020048ec(buf, 7, data_02129990, r);
        if (sub_020994f0(self, data_02129994, buf) != 0) {
            return 1;
        }
    }
    return 0;
}

