#include "types.h"
typedef struct {
    u16 h0;
    s16 h2;
    s16 h4;
    u16 h6;
    u16 h8;
    u16 ha;
    u16 hc;
    u16 he;
} It020CC81C;
typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[6];
    u32 count;
    It020CC81C *list;
} Hdr020CC81C;
typedef struct {
    s32 p;
    u8 pad4[8];
} Ent020CC81C;
extern Hdr020CC81C g_arm9_021F7C24;
extern Ent020CC81C g_arm9_021F7CE0[];
extern void sub_0207c37c_r(s32, u16, u16);
extern void sub_0207c3c8_r(s32, u16, u16);
void func_arm9_020CC81C(s32 idx, s32 a, s32 b)
{
    if (g_arm9_021F7C24.list[idx].he == 0) {
        sub_0207c37c_r(g_arm9_021F7CE0[idx].p, a, b);
    } else {
        sub_0207c3c8_r(g_arm9_021F7CE0[idx].p, a, b);
    }
}
