#include "types.h"
#include "arm9_aa.h"

extern void sub_0204d444(s32);
extern void sub_0204d430(s32);
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, void *);
extern s32 g_arm9_0218EA0C[];

void func_arm9_02039E70(u8 *obj)
{
    s32 p;

    sub_0204d444(*(s32 *)(obj + 0x30));
    sub_0204d430(*(s32 *)(obj + 0x34));
    p = *(s32 *)(*(u8 **)(obj + 0x1c) + 0x0);
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
        *(s32 *)(*(u8 **)(obj + 0x1c) + 0x0) = 0;
    }
    p = *(s32 *)(*(u8 **)(obj + 0x1c) + 0x4);
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
        *(s32 *)(*(u8 **)(obj + 0x1c) + 0x4) = 0;
    }
    p = *(s32 *)(*(u8 **)(obj + 0x1c) + 0x8);
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
        *(s32 *)(*(u8 **)(obj + 0x1c) + 0x8) = 0;
    }
    p = *(s32 *)(*(u8 **)(obj + 0x1c) + 0x18);
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
        *(s32 *)(*(u8 **)(obj + 0x1c) + 0x18) = 0;
    }
    p = *(s32 *)(*(u8 **)(obj + 0x1c) + 0x1c);
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
        *(s32 *)(*(u8 **)(obj + 0x1c) + 0x1c) = 0;
    }
    p = *(s32 *)(*(u8 **)(obj + 0x1c) + 0x20);
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
        *(s32 *)(*(u8 **)(obj + 0x1c) + 0x20) = 0;
    }
}
