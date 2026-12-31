#include "types.h"
#include "arm9_d.h"

extern s32 sub_020cd5dc(s32 *);
extern u8 *sub_020cdc34(u8 *, s32);
extern void sub_0205f204(s32, s32);
extern u16 sub_02030528(s32);
extern void sub_020309B4(s32);
extern void sub_020CD744(s32);
extern s32 sub_0202e610(s32, s32, s32);
extern void sub_0202e5d4(s32, s32);
extern void sub_0203383c(s32, s32);
extern u8 g_arm9_02135A50[];

s32 func_arm9_020CD630(s32 *p, s32 obj)
{
    u8 *e;
    s32 i;
    s32 n;
    s32 t;

    if (p == 0 || *p == 0 || obj == 0) {
        return 0;
    }
    for (i = 0; i < 8 && p[i + 0x14] != 0; i++) {
    }
    if (i == 8) {
        return 0;
    }
    n = sub_020cd5dc(p);
    if (i >= n) {
        return 0;
    }
    e = sub_020cdc34(g_arm9_02135A50, obj);
    sub_0205f204(obj, 2);
    sub_0205f204(obj, 1);
    sub_0205f204(obj, 0);
    t = sub_02030528(obj);
    switch (t) {
    case 1:
        sub_020309B4(obj);
        break;
    case 0:
        sub_020CD744(obj);
        break;
    }
    (p + i)[0x14] = obj;
    if (sub_0202e610(*p, obj, 0x20) != 0) {
        p[0x1c] = obj;
    }
    *(u32 *)(e + 0x11c) = *(u32 *)(e + 0x11c) & 0x400;
    sub_0202e5d4(obj, 2);
    sub_0203383c(obj, 0);
    return 1;
}
