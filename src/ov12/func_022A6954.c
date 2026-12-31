#include "types.h"
#include "ov12_n.h"

extern s32 *sub_02032AE4(s32);
extern void sub_0201A0E8(void *, void *, s32);
extern void sub_02030BB0(void *, s32);
extern void sub_02030D14(s32);
extern void sub_020D9AC4(void);

void func_ov12_022A6954(s32 *p1, u8 *p2) {
    s32 *q;
    q = sub_02032AE4(*(s32 *)(p2 + 0x128));
    sub_0201A0E8(q, p2, 0x164);
    q[0] = *(s32 *)(p2 + 0x128);
    q[0x4A] = 0;
    q[0x49] = 0;
    sub_02030BB0(q, 4);
    sub_02030BB0(q, 2);
    sub_02030D14(p1[0]);
    sub_020D9AC4();
}
