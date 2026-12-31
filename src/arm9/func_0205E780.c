#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} E0205E780;

typedef struct {
    u8 pad0[0x20];
    s32 w20;
    u8 pad24[0x28];
    s32 w4c;
    u8 pad50[2];
    s16 h52;
} O0205E780;

extern s16 g_arm9_021191A8[];
extern void sub_0205e860(void);
extern u32 func_arm9_02082478_r(s32);

void func_arm9_0205E780(O0205E780 *o)
{
    s32 i;
    s32 j;
    s32 z;

    o->h52 = 0;
    o->w4c = sub_0202a7c4(0x32, 0, sub_0205e860);
    i = 0;
    j = i;
    z = i;
    for (; i < 6; i++) {
        sub_0202b93c(g_arm9_021191A8[j], g_arm9_021191A8[j + 1], g_arm9_021191A8[j + 2], g_arm9_021191A8[j + 3], z, o->w4c);
        j += 4;
    }
    func_arm9_02082478_r(o->w4c);
    sub_0204c8ac(o->h52 + 0x31, 1, 8);
    sub_0207c034(o->w20, 2, -1);
}

