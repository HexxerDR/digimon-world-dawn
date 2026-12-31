#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
u32 sub_0201db5c(u8 *);
void sub_0201c50c(void *, void *, s32);
s32 sub_020b4614(void *, void *, void *);
s32 sub_020b4644(void *, void *, u8 *, s32);
s32 sub_020b4748(void *, void *, s32);
s32 sub_020b1484(s32);

extern u8 data_0212C340[];
extern u8 data_0212C350[];
extern u8 data_0212C35C[];
extern u8 data_0212C360[];

s32 func_arm9_020B8B40(void *p0, s32 *p1, u8 *a, s32 b) {
    s32 buf[8];
    s32 r;

    if (p1 == NULL) {
        sub_02019ad4(data_0212C340, data_0212C350, 0, 0x389);
    }
    if (a == NULL) {
        a = data_0212C35C;
    }
    if (b == -1) {
        b = sub_0201db5c(a);
    }
    sub_0201c50c(buf, data_0212C360, b);
    r = sub_020b4614(p0, p1, buf);
    if (r != 0) {
        return r;
    }
    r = sub_020b4644(p0, p1, a, b);
    if (r != 0) {
        return r;
    }
    r = sub_020b4748(p0, p1, 0);
    if (r != 0) {
        return r;
    }
    p1[4] = sub_020b1484(0) + 0x12c;
    return 0;
}
