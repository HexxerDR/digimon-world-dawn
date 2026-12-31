#include "types.h"
#include "arm9_d.h"

extern u16 sub_02010cec(void);
extern void sub_02007528(void *, s32, s32);
extern void sub_02006d84(void *);
extern void sub_020075bc(u8 *, void *, s32);
extern void sub_020dd0f8(void *, void *);
extern void sub_020df0dc(s32, u8 *, u8);
extern void sub_020df518(s32);
extern u8 *sub_020de570(s32);
extern void sub_020df7ec(void);
extern void sub_020df7f8(void);
extern u8 *g_arm9_021FA888;
extern u8 g_arm9_021FA828[];
extern u8 g_arm9_021FA82A[];
extern u8 g_arm9_021FA820[];
extern u8 g_arm9_021FA838[];

void func_arm9_020DF67C(void)
{
    u8 buf[0x50];
    u8 *o;
    u8 *q;
    s32 i;

    o = g_arm9_021FA888;
    *(u16 *)o = sub_02010cec();
    sub_02007528(o + 0x20, 0, 0x60);
    if (g_arm9_021FA828[1] == 0) {
        sub_02006d84(buf);
        sub_02007528(g_arm9_021FA828, 0, 0x10);
        g_arm9_021FA828[1] = *(u16 *)(buf + 0x18);
        if ((u32)(*(u16 *)(buf + 0x18) & 0xff) > 7) {
            g_arm9_021FA828[1] = 7;
        }
        sub_020075bc(buf + 4, g_arm9_021FA82A, g_arm9_021FA828[1] << 1);
    }
    sub_020dd0f8(g_arm9_021FA828, g_arm9_021FA888 + 0x20);
    if (g_arm9_021FA820[0] == 0) {
        sub_02007528(g_arm9_021FA838, 0, 0x40);
    }
    sub_020df0dc(0, g_arm9_021FA838, g_arm9_021FA820[0]);
    o[0x31] = 0xff;
    o[0x32] = 0xff;
    sub_020df518(-1);
    *(s32 *)(o + 0x3c0) = 1;
    *(s32 *)(o + 0x3c4) = -1;
    sub_02007528(o + 0x3e0, 0, 0x100);
    sub_02007528(o + 0x4e0, 0, 0x100);
    i = 0;
    goto test;
body:
    q = sub_020de570(i);
    if (q != 0) {
        *(s32 *)(q + 4) = -1;
    }
    ((s32 *)(o + 0x5e0))[i] = 0;
    i++;
test:
    if (i < 0x10) goto body;
    *(s32 *)(o + 0x620) = 0;
    sub_020df7ec();
    sub_020df7f8();
}
