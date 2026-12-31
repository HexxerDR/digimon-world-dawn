#include "types.h"

extern void *sub_0208245C(void);
extern void sub_020D2EE8(s32, s32, s32);
extern void sub_020CC960(s32, s32, s32);
extern s32 sub_020CCBA0(s32);
extern s32 sub_020D99EC(void);
extern void sub_020D9A2C(void);
extern s32 sub_020D9A74(void);
extern void sub_020D9A84(s32, s32, s32);
extern s32 sub_020D9A90(void);
extern void sub_020D9AD8(s32);
extern void *sub_0204A05C(u32);
extern void sub_0203DB84(s16, u8 *);
extern s32 sub_0203DF14(s32);
extern void sub_02033FB8(u32, void *, void *, void *);
extern u16 *sub_0203DA18(u32, u32, s32);
extern u16 *sub_0203D86C(u32, u32, u8 *, s32);
extern void sub_020D3AD4(s32, s32);
extern void sub_020D3B34(void);
extern void sub_020CCA80(s32, s32, s32);
extern void sub_020D2F58(void);
extern s32 sub_020D2F78(void);
extern s32 sub_020D9A54(void);
extern void sub_020E1470(void *);
extern void sub_020823E8(s32);
extern s32 g_arm9_021FA898;

void func_arm9_020E101C(void)
{
    u8 *obj;
    s32 st;
    s32 r5;
    s32 v;
    u32 t0;
    u32 t1;
    u32 t2;
    u16 *p;
    u16 *q;

    obj = sub_0208245C();
    st = *(s32 *)(obj + 0x1c);

    switch (st) {
    case 0:
        sub_020D2EE8(0, 0, 0);
        sub_020CC960(1, 0, 4);
        sub_020CC960(0, 0, 4);
        *(s32 *)(obj + 0x1c) = 0x64;
        return;

    case 0x64:
        if (sub_020CCBA0(0) == 1) {
            return;
        }
        if (sub_020CCBA0(1) == 1) {
            return;
        }
        if (sub_020D99EC() != 0) {
            sub_020D9A2C();
            *(s32 *)(obj + 0x1c) = 0x1f4;
            return;
        }
        if (sub_020D9A74() == 0) {
            return;
        }
        sub_020D9A84((s32)(obj + 0x24), 0x30, 1);
        *(s32 *)(obj + 0x1c) = 0x65;
        return;

    case 0x65:
        if (sub_020D9A90() != 0) {
            *(s32 *)(obj + 0x1c) = 0x66;
        }
        return;

    case 0x66:
        if (sub_020D99EC() != 0) {
            sub_020D9A2C();
            *(s32 *)(obj + 0x1c) = 0x1f4;
            return;
        }
        if (*(s32 *)(obj + 0x54) == 0) {
            return;
        }
        sub_020D9AD8((s32)(obj + 0x58));
        *(s32 *)(obj + 0x1c) = 0xc8;
        return;

    case 0xc8:
        r5 = (s32)sub_0204A05C(0x20);
        sub_0203DB84(0, (u8 *)(obj + 0x5c));
        v = *(u16 *)(obj + 0x68) & 0xf;
        if (v == 0) {
            sub_0203DB84(1, (u8 *)sub_0203DF14(0x3a));
        } else if (v == 1) {
            sub_0203DB84(1, (u8 *)sub_0203DF14(0x3b));
        } else {
            sub_0203DB84(1, (u8 *)sub_0203DF14(0x3c));
        }
        sub_02033FB8(*(u32 *)(obj + 0x70), &t0, &t1, &t2);
        p = sub_0203DA18(t0, (u32)r5, 0);
        *p = 0xd;
        q = sub_0203D86C(t1, 2, (u8 *)(p + 1), 1);
        *q = 0xd;
        q = sub_0203D86C(t2, 2, (u8 *)(q + 1), 1);
        *q = 0xffff;
        sub_0203DB84(2, (u8 *)r5);
        p = sub_0203DA18(*(u32 *)(obj + 0x74), (u32)r5, 0);
        *p = 0xffff;
        sub_0203DB84(3, (u8 *)r5);
        p = sub_0203DA18(*(u16 *)(obj + 0x7c), (u32)r5, 0);
        *p = 0xffff;
        sub_0203DB84(4, (u8 *)r5);
        p = sub_0203DA18(*(u16 *)(obj + 0x7e), (u32)r5, 0);
        *p = 0xffff;
        sub_0203DB84(5, (u8 *)r5);
        p = sub_0203DA18(*(u16 *)(obj + 0x80), (u32)r5, 0);
        *p = 0xffff;
        sub_0203DB84(6, (u8 *)r5);
        sub_020D3AD4(0x40, -1);
        *(s32 *)(obj + 0x20) = 0x12c;
        *(s32 *)(obj + 0x1c) = 0xc9;
        return;

    case 0xc9:
        if (sub_020D99EC() != 0) {
            sub_020D9A2C();
            sub_020D3B34();
            *(s32 *)(obj + 0x1c) = 0x1f4;
            return;
        }
        v = *(s32 *)(obj + 0x20);
        if (v > 0) {
            *(s32 *)(obj + 0x20) = v - 1;
            return;
        }
        sub_020D3B34();
        *(s32 *)(obj + 0x1c) = 0x1f4;
        return;

    case 0x1f4:
        sub_020CCA80(1, 0, 4);
        sub_020CCA80(0, 0, 4);
        *(s32 *)(obj + 0x1c) = 0x1f5;
        return;

    case 0x1f5:
        if (sub_020CCBA0(0) == 1) {
            return;
        }
        if (sub_020CCBA0(1) == 1) {
            return;
        }
        sub_020D2F58();
        *(s32 *)(obj + 0x1c) = 0x1f6;
        return;

    case 0x1f6:
        if (sub_020D2F78() == 0) {
            return;
        }
        if (sub_020D9A54() == 0) {
            sub_020E1470(obj);
        }
        sub_020823E8(g_arm9_021FA898);
        return;

    default:
        return;
    }
}
