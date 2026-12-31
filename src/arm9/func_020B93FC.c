#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b9a44(void *, s32 *);
s32 sub_020b97f8(void *, s32 *);
s32 sub_020b94a0(void *, s32 *);

extern u8 data_0212C47C[];
extern u8 data_0212C350[];

s32 func_arm9_020B93FC(void *p0, s32 *p1) {
    s32 r4 = 0;

    if (p1[0] == 0x64) {
        sub_02019ad4(data_0212C47C, data_0212C350, 0, 0x1d9);
    }
    if (p1[0] != 0x69) {
        if (p1[1] != 0) {
            r4 = sub_020b9a44(p0, p1);
        } else {
            r4 = sub_020b97f8(p0, p1);
        }
    }
    if (r4 == 0 && p1[0] == 0x69) {
        r4 = sub_020b94a0(p0, p1);
    }
    return r4;
}
