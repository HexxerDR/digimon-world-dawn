#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
void sub_020b173c(void *, s32);
void sub_020b1758(void *);
void sub_0209b9e0(u8 *);

extern u8 data_0212C2D4[];
extern u8 data_0212C2C4[];

void func_arm9_020B86A0(s32 **p0, s32 *p1) {
    s32 *obj = p0[0];
    s32 *q;

    if (p1[0] == 3) {
        s32 v = obj[0x84];
        q = (s32 *)p1[1];
        v = v - 1;
        obj[0x84] = v;
        if (obj[0x84] < 0) {
            sub_02019ad4(data_0212C2D4, data_0212C2C4, 0, 0xb6);
        }
        sub_020b173c((void *)q[1], 2);
        sub_020b1758((void *)q[1]);
        sub_0209b9e0((u8 *)q[6]);
        q[6] = 0;
        sub_0209b9e0((u8 *)q[2]);
        q[2] = 0;
    }
    sub_0209b9e0((u8 *)p1[1]);
    p1[1] = 0;
    sub_0209b9e0((u8 *)p1);
}
