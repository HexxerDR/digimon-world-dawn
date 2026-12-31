#include "types.h"
#include "arm9_aa.h"

extern s32 sub_020d0f38(s32, s32, s16, s16, u16, u16);
extern void sub_020d10a0(s32, s32, s32);
extern void sub_020d10c4(s32, s32, s32);
extern void sub_020d0f9c(s32, s32, s16, s16);
extern s32 g_arm9_021F8188;
typedef struct { s16 v; s16 pad; } E020D8F24;
extern E020D8F24 g_arm9_0212ED10[];
extern E020D8F24 g_arm9_0212ED12[];

void func_arm9_020D8F24(u8 *o)
{
    u32 fl = *(u32 *)(o + 0x1c);
    s32 v = *(s32 *)(o + 0x24);
    u16 hi = v / 16;
    u16 lo = v % 16;
    s32 sel;

    if ((fl & 8) != 0) {
        if (g_arm9_021F8188 == 0) {
            sel = 0x211;
        } else {
            sel = 0x215;
        }
    } else {
        if ((fl & 4) != 0) {
            sel = 0x211;
        } else {
            sel = 0x215;
        }
    }
    if (sel == 0x211) {
        g_arm9_021F8188 = 0;
    } else {
        g_arm9_021F8188 = 1;
    }
    *(s32 *)(o + 0x30) = sub_020d0f38((*(u32 *)(o + 0x1c) & 1) == 0, sel, g_arm9_0212ED10[*(s32 *)(o + 0x20)].v, g_arm9_0212ED12[*(s32 *)(o + 0x20)].v, hi, lo);
    sub_020d10a0((*(u32 *)(o + 0x1c) & 1) == 0, *(s32 *)(o + 0x30), 0);
    sub_020d10c4((*(u32 *)(o + 0x1c) & 1) == 0, *(s32 *)(o + 0x30), 0);
    sub_020d0f9c((*(u32 *)(o + 0x1c) & 1) == 0, *(s32 *)(o + 0x30), 0, -1);
}
