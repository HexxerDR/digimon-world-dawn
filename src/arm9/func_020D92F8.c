#include "types.h"

extern u8 g_arm9_021357E8[];
extern s32 g_arm9_021F8190[];

void *sub_0208245c(void);
void sub_020d2ee8(s32, s32, s32);
void sub_020cc960(s32, s32, s32);
s32 sub_020ccba0(s32);
s32 sub_020d99ec(void);
void sub_020d9a2c(void);
s32 sub_020d9a74(void);
void sub_020d9a84(u8 *, s32, s32);
s32 sub_020d9a90(void);
u8 *sub_0204a05c(u32);
u16 *sub_020df8c8(u8 *, u8 *, u8);
void sub_0203db84(s16, u8 *);
void sub_020d3ab4(u16, s32);
void sub_020d3b34(void);
s32 sub_020d3ae4(s32);
typedef struct { s32 a; s32 b; s32 c; } S12;
s32 sub_020dcbb0(u8 *, S12, u8 *);
void sub_020cca80(s32, s32, s32);
void sub_020d2f58(void);
s32 sub_020d2f78(void);
void sub_020823e8(s32);

void func_arm9_020D92F8(void)
{
    u8 *p;
    s32 st;
    s32 r;
    u8 *q;
    u16 *w;

    p = sub_0208245c();
    st = *(s32 *)(p + 0x1c);
    switch (st) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        *(s32 *)(p + 0x1c) = 0x64;
        return;
    case 0x64:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        if (sub_020d99ec() != 0) {
            sub_020d9a2c();
            *(s32 *)(p + 0x1c) = 0x1f4;
            return;
        }
        if (sub_020d9a74() == 0) return;
        sub_020d9a84(p + 0x20, 0x1c, 1);
        *(s32 *)(p + 0x1c) = 0x65;
        return;
    case 0x65:
        if (sub_020d9a90() != 0) {
            *(s32 *)(p + 0x1c) = 0x66;
        }
        return;
    case 0x66:
        if (sub_020d99ec() != 0) {
            sub_020d9a2c();
            *(s32 *)(p + 0x1c) = 0x1f4;
            return;
        }
        if (*(s32 *)(p + 0x3c) != 0) {
            *(s32 *)(p + 0x1c) = 0xc8;
        }
        return;
    case 0xc8:
        q = sub_0204a05c(0x14);
        w = sub_020df8c8(p + 0x42, q, p[0x41]);
        *w = 0xffff;
        sub_0203db84(0, q);
        sub_020d3ab4(0x33, 0);
        *(s32 *)(p + 0x1c) = 0xc9;
        return;
    case 0xc9:
        if (sub_020d99ec() & 1) {
            sub_020d3b34();
            sub_020d9a2c();
            *(s32 *)(p + 0x1c) = 0x1f4;
            return;
        }
        r = sub_020d3ae4(1);
        if (r == -1) return;
        sub_020d3b34();
        if (r == 0) {
            *(s32 *)(p + 0x1c) = 0x12c;
            return;
        }
        *(s32 *)(p + 0x1c) = 0xca;
        return;
    case 0xca:
        sub_020d3ab4(0x34, -1);
        *(s32 *)(p + 0x1c) = 0xcb;
        return;
    case 0xcb:
        if (sub_020d99ec() & 1) {
            sub_020d3b34();
            sub_020d9a2c();
            *(s32 *)(p + 0x1c) = 0x1f4;
            return;
        }
        if (sub_020d3ae4(0) == -1) return;
        sub_020d3b34();
        *(s32 *)(p + 0x1c) = 0x1f4;
        return;
    case 0x12c:
        r = sub_020dcbb0(g_arm9_021357E8, *(S12 *)(p + 0x50), p + 0x40);
        if (r < 0) {
            if (r != -1) {
                *(s32 *)(p + 0x1c) = 0x12e;
                return;
            }
            q = sub_0204a05c(0x14);
            w = sub_020df8c8(p + 0x42, q, p[0x41]);
            *w = 0xffff;
            sub_0203db84(0, q);
            *(s32 *)(p + 0x1c) = 0x12d;
            return;
        }
        sub_020d3ab4(0x35, -1);
        *(s32 *)(p + 0x1c) = 0x12f;
        return;
    case 0x12d:
        sub_020d3ab4(0x36, -1);
        *(s32 *)(p + 0x1c) = 0x12f;
        return;
    case 0x12e:
        sub_020d3ab4(0x37, -1);
        *(s32 *)(p + 0x1c) = 0x12f;
        return;
    case 0x12f:
        if (sub_020d99ec() & 1) {
            sub_020d3b34();
            sub_020d9a2c();
            *(s32 *)(p + 0x1c) = 0x1f4;
            return;
        }
        if (sub_020d3ae4(1) == -1) return;
        sub_020d3b34();
        *(s32 *)(p + 0x1c) = 0x1f4;
        return;
    case 0x1f4:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        *(s32 *)(p + 0x1c) = 0x1f5;
        return;
    case 0x1f5:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        sub_020d2f58();
        *(s32 *)(p + 0x1c) = 0x1f6;
        return;
    case 0x1f6:
        if (sub_020d2f78() == 0) return;
        sub_020823e8(g_arm9_021F8190[0]);
        return;
    default:
        return;
    }
}
