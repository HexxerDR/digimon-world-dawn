#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
void sub_0201c50c(void *, void *, s32, s32, s32, s32);
void sub_020b4614(void *, void *, void *);

extern u8 data_0212C370[];
extern u8 data_0212C350[];
extern u8 data_0212C37C[];

void func_arm9_020B8C28(void *p0, void *p1, s32 p2, s32 *p3) {
    s32 buf[16];
    s32 t1 = p3[1];
    s32 t0 = p3[0];
    s32 t2 = p3[2];

    if (p3 == NULL) {
        sub_02019ad4(data_0212C370, data_0212C350, 0, 0x376);
    }
    sub_0201c50c(buf, data_0212C37C, p2, t0, t1, t2);
    sub_020b4614(p0, p1, buf);
}
