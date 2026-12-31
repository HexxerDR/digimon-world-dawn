#include "types.h"

extern void *sub_0208245C(void);
extern void sub_020D2EE8(s32, s32, s32);
extern void sub_020CC960(s32, s32, s32);
extern void func_arm9_0204BECC(s32);
extern s32 sub_020DCA74(u8 *);
extern void sub_020D49EC(void);
extern void sub_020D4AD0(s32);
extern s32 sub_020D4AC0(void);
extern s32 sub_020D4A80(void);
extern s32 sub_020D4A44(void);
extern s32 sub_020D4A64(void);
extern s32 sub_020D4A90(void);
extern s32 sub_020CCBA0(s32);
extern void sub_020CCA80(s32, s32, s32);
extern void sub_0203DB84(s16, u8 *);
extern s32 sub_0203DF14(s32);
extern void sub_0202C1EC(void *, s16, s8, s8, u16);
extern s32 sub_0202CBC4(void);
extern s32 sub_0202CBF8(void);
extern u32 sub_02080ABC(void);
extern void sub_0202CB34(void);
extern void sub_020DCDE4(u8 *, s32);
extern void sub_020DC9B0(s32);
extern void sub_020D3598(s32, s32, s32, s32);
extern s32 sub_020D3618(void);
extern void sub_0204BF00(void);
extern s32 sub_020D2F58(void);
extern s32 sub_020D2F78(void);
extern u32 sub_0204BF88(void);
extern void sub_020823E8(s32);
extern u8 g_arm9_021357E8[];
extern s32 g_arm9_021F815C;

void func_arm9_020D4534(void)
{
    u8 *obj;
    s32 st;
    s32 r;
    s32 r5;
    void *p;

    obj = sub_0208245C();
    st = *(s32 *)(obj + 0x1c);

    switch (st) {
    case 0:
        sub_020D2EE8(0, 0, 0);
        sub_020CC960(1, 0, 4);
        sub_020CC960(0, 0, 4);
        func_arm9_0204BECC(0x1c);
        *(s32 *)(obj + 0x1c) = 1;
    case 1:
        r = sub_020DCA74(g_arm9_021357E8);
        if (r == 0) {
            *(s32 *)(obj + 0x1c) = 0xc8;
            return;
        }
        *(s32 *)(obj + 0x1c) = 0x64;
        return;

    case 0x64:
        sub_020D49EC();
        sub_020D4AD0(1);
        *(s32 *)(obj + 0x1c) = 0x65;
        return;

    case 0x65:
        if (sub_020CCBA0(0) == 1) {
            return;
        }
        if (sub_020CCBA0(1) == 1) {
            return;
        }
        sub_020D4AD0(2);
        *(s32 *)(obj + 0x1c) = 0x66;
        return;

    case 0x66:
        r = sub_020D4AC0();
        if (r == 0) {
            return;
        }
        if (r == 2) {
            sub_020D4AD0(1);
            sub_020CCA80(1, 0, 4);
            sub_020CCA80(0, 0, 4);
            *(s32 *)(obj + 0x1c) = 0x67;
            return;
        }
        *(s32 *)(obj + 0x20) = sub_020D4A80();
        if (*(s32 *)(obj + 0x20) < 0) {
            return;
        }
        sub_020D4AD0(1);
        *(s32 *)(obj + 0x1c) = 0x12c;
        return;

    case 0x67:
        if (sub_020CCBA0(0) == 1) {
            return;
        }
        if (sub_020CCBA0(1) == 1) {
            return;
        }
        sub_020D4A44();
        *(s32 *)(obj + 0x1c) = 0x68;
        return;

    case 0x68:
        if (sub_020D4A64() != 0) {
            *(s32 *)(obj + 0x1c) = 0x190;
        }
        return;

    case 0x12c:
        sub_0203DB84(0, (u8 *)sub_020D4A90());
        p = (void *)sub_0203DF14(3);
        sub_0202C1EC(p, 1, 6, 5, 0x4000);
        *(s32 *)(obj + 0x1c) = 0x12d;
        return;

    case 0x12d:
        r5 = sub_0202CBC4();
        if (sub_0202CBF8() == 0) {
            if (sub_02080ABC() & 2) {
                r5 = 1;
            }
        }
        if (r5 == -1) {
            return;
        }
        sub_0202CB34();
        if (r5 == 1) {
            *(s32 *)(obj + 0x1c) = 0x65;
            return;
        }
        sub_020D4A44();
        *(s32 *)(obj + 0x1c) = 0x12e;
        return;

    case 0x12e:
        if (sub_020D4A64() == 0) {
            return;
        }
        sub_020DCDE4(g_arm9_021357E8, *(s32 *)(obj + 0x20));
        p = (void *)sub_0203DF14(4);
        sub_0202C1EC(p, 1, 6, 5, 2);
        *(s32 *)(obj + 0x1c) = 0x12f;
        return;

    case 0x12f:
        if (sub_0202CBC4() == -1) {
            return;
        }
        sub_0202CB34();
        *(s32 *)(obj + 0x1c) = 0x130;
        return;

    case 0x130:
        sub_020DC9B0((s32)g_arm9_021357E8);
        sub_020D3598(1, 5, 6, 0);
        *(s32 *)(obj + 0x1c) = 0x131;
        return;

    case 0x131:
        *(s32 *)(obj + 0x24) = sub_020D3618();
        if (*(s32 *)(obj + 0x24) != -1) {
            *(s32 *)(obj + 0x1c) = 1;
        }
        return;

    case 0xc8:
        if (sub_020CCBA0(0) == 1) {
            return;
        }
        if (sub_020CCBA0(1) == 1) {
            return;
        }
        p = (void *)sub_0203DF14(2);
        sub_0202C1EC(p, 0, 6, 5, 2);
        *(s32 *)(obj + 0x1c) = 0xc9;
        return;

    case 0xc9:
        if (sub_0202CBC4() == -1) {
            return;
        }
        sub_0202CB34();
        sub_020CCA80(1, 0, 4);
        sub_020CCA80(0, 0, 4);
        *(s32 *)(obj + 0x1c) = 0x190;
        return;

    case 0x190:
        if (sub_020CCBA0(0) == 1) {
            return;
        }
        if (sub_020CCBA0(1) == 1) {
            return;
        }
        sub_0204BF00();
        sub_020D2F58();
        *(s32 *)(obj + 0x1c) = 0x191;
        return;

    case 0x191:
        if (sub_020D2F78() == 0) {
            return;
        }
        if (sub_0204BF88() != 0xffffffff) {
            return;
        }
        sub_020823E8(g_arm9_021F815C);
        return;

    default:
        return;
    }
}
