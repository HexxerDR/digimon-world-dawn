#include "types.h"

typedef struct {
    u16 f0;
    u16 pad2;
    s32 f4;
    s32 f8;
    s8 fc;
    u8 padd[3];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u16 pad2a;
    s32 f2c;
} Cfg;

extern s32 sub_0204f510(Cfg *);
extern u8 g_0213D914[];
extern s16 g_arm9_02101E50[];

s32 func_arm9_0203AB88(s32 idx, s32 a, s32 b, s32 c)
{
    Cfg s;
    s32 m = a & 1;

    if (m != 0) {
        if (*(s8 *)(g_0213D914 + 1) == -1) return 0xff;
    } else {
        if (*(s8 *)g_0213D914 == -1) return 0xff;
    }
    s.f0 = a;
    s.f4 = b;
    s.f8 = c;
    s.fc = (m != 0) ? g_0213D914[1] : g_0213D914[0];
    s.f10 = g_arm9_02101E50[idx * 4];
    s.f14 = g_arm9_02101E50[idx * 4 + 1];
    s.f18 = g_arm9_02101E50[idx * 4 + 2];
    s.f1c = g_arm9_02101E50[idx * 4 + 3];
    s.f20 = 0;
    s.f22 = 0;
    s.f24 = 0xffff;
    s.f26 = 0xffff;
    s.f28 = 0xffff;
    s.f2c = 0;
    return sub_0204f510(&s);
}
