#include "types.h"
#include "ov11_y.h"

extern s32 g_0218EA0C;

void sub_0204d444(s32);
void sub_0204d430(s32);
void sub_020807cc(void);
void sub_020c6d28(s32, s32);

void func_ov11_022A6DF0(u8 *obj)
{
    s32 r;

    sub_0204d444(*(s32 *)(obj + 0xa0));
    sub_0204d430(*(s32 *)(obj + 0xa4));
    r = *(s32 *)(*(s32 *)(obj + 0x28) + 0x18);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x18) = 0;
    }
    r = *(s32 *)(*(s32 *)(obj + 0x28) + 0x1c);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x1c) = 0;
    }
    r = *(s32 *)(*(s32 *)(obj + 0x28) + 0x20);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x20) = 0;
    }
    r = *(s32 *)(*(s32 *)(obj + 0x28) + 0x0);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x0) = 0;
    }
    r = *(s32 *)(*(s32 *)(obj + 0x28) + 0x4);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x4) = 0;
    }
    r = *(s32 *)(*(s32 *)(obj + 0x28) + 0x8);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x8) = 0;
    }
    r = *(s32 *)(*(s32 *)(obj + 0x28) + 0x60);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x60) = 0;
    }
    r = *(s32 *)(*(s32 *)(obj + 0x28) + 0x64);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x64) = 0;
    }
    r = *(s32 *)(*(s32 *)(obj + 0x28) + 0x68);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x68) = 0;
    }
}
