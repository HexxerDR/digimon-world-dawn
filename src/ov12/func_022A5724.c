#include "types.h"
#include "ov12_n.h"
#include "ov12_q.h"

extern s32 g_arm9_0218EA0C;
extern s32 g_arm9_022AB700;
extern s32 g_arm9_022AB740;
extern u8 *sub_0208245c(void);
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, s32);
extern void sub_020d9a9c(void);

void func_ov12_022A5724(void) {
    u8 *p;
    s32 t;
    p = sub_0208245c();
    t = *(s32 *)(p + 0x1C);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C, t);
    *(s32 *)(p + 0x1C) = 0;
    t = *(s32 *)(p + 0x20);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C, t);
    *(s32 *)(p + 0x20) = 0;
    t = *(s32 *)(p + 0x24);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C, t);
    *(s32 *)(p + 0x24) = 0;
    t = *(s32 *)(p + 0x28);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C, t);
    *(s32 *)(p + 0x28) = 0;
    t = *(s32 *)(p + 0x2C);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C, t);
    *(s32 *)(p + 0x2C) = 0;
    t = *(s32 *)(p + 0x34);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C, t);
    *(s32 *)(p + 0x34) = 0;
    t = *(s32 *)(p + 0x38);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C, t);
    *(s32 *)(p + 0x38) = 0;
    t = *(s32 *)(p + 0x4C);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C, t);
    *(s32 *)(p + 0x4C) = 0;
    t = *(s32 *)(p + 0x50);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C, t);
    *(s32 *)(p + 0x50) = 0;
    t = *(s32 *)(p + 0x54);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C, t);
    *(s32 *)(p + 0x54) = 0;
    t = *(s32 *)(p + 0x40);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C, t);
    *(s32 *)(p + 0x40) = 0;
    sub_020d9a9c();
    g_arm9_022AB700 = -1;
    g_arm9_022AB740 = 0;
}
