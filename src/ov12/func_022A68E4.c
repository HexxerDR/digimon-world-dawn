#include "types.h"
#include "ov12_n.h"

extern void sub_02033208(s32);
extern void sub_02030C64(s32);
extern s32 *sub_02032B4C(void);
extern void sub_0201A0E8(void *, void *, s32);
extern s32 sub_0205B330(void);
extern void sub_02030B7C(void *, s32);
extern void sub_020CD744(s32);
extern void sub_020D9AC4(void);

void func_ov12_022A68E4(s32 *p1, u8 *p2) {
    s32 *q;
    s32 t;
    sub_02033208(*(s32 *)(p2 + 4));
    sub_02030C64(*(s32 *)(p2 + 4));
    q = sub_02032B4C();
    t = *q;
    sub_0201A0E8(q, p2, 0x164);
    *q = t;
    q[0x4A] = *(s32 *)(p2 + 0x128);
    q[0x49] = sub_0205B330();
    sub_02030B7C(q, 2);
    sub_02030B7C(p1, 4);
    sub_020CD744(p1[0]);
    sub_020D9AC4();
}
