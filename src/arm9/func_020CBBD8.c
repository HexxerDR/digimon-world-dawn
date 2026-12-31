#include "types.h"
#include "arm9_d.h"

extern s32 sub_02030698(s32);
extern u16 sub_02060a74(u16, s16, s16, s32);
extern u16 sub_02060560(u16, s16, s16, s32);
extern u8 *func_arm9_02062370(s32);
extern u8 *func_arm9_02062338(u32);
extern void sub_02061a00(u16, s32);
extern void sub_02061958(u16, s32);
extern void sub_02066c44(u16);
extern void sub_02066c34(u16);
extern void sub_02062b9c(u8 *, s32);
extern u16 g_arm9_021F7C24[];
extern u16 g_arm9_021F7C40[];

void func_arm9_020CBBD8(s32 a, s16 b, s16 c, u16 d, s16 e, s32 idx, u8 f, u8 g)
{
    u8 *o;

    if ((g_arm9_021F7C24[3] & 2) != 0) {
        g_arm9_021F7C40[idx] = sub_02060a74(sub_02030698(a), b, c, idx);
        o = func_arm9_02062370(g_arm9_021F7C40[idx]);
        *(u16 *)(o + 0x84) = g;
        *(u16 *)(o + 0x12) = d;
        *(s16 *)(o + 0x16) = e;
        sub_02061a00(g_arm9_021F7C40[idx], 0x70);
        sub_02066c44(g_arm9_021F7C40[idx]);
        sub_02062b9c(o, f);
    } else {
        g_arm9_021F7C40[idx] = sub_02060560(sub_02030698(a), b, c, idx);
        o = func_arm9_02062338(g_arm9_021F7C40[idx]);
        *(u16 *)(o + 0x84) = g;
        *(u16 *)(o + 0x12) = d;
        *(s16 *)(o + 0x16) = e;
        sub_02061958(g_arm9_021F7C40[idx], 0x70);
        sub_02066c34(g_arm9_021F7C40[idx]);
        sub_02062b9c(o, f);
    }
}
