#include "types.h"

typedef struct Hc5Sub { u8 pad0[0x14]; s32 m14; u8 pad1[4]; s32 m1c; } Hc5Sub;
typedef struct Hc5Ctx { u8 pad0[8]; Hc5Sub *f8; u8 pad1[0x18]; s32 f24; u8 pad2[0x70]; s32 f98; } Hc5Ctx;
typedef void (*Hc5Fn)(Hc5Ctx *, s32, s32, s32, s32);

extern u8 g_arm9_0212CCE0[];
extern u8 data_0212CCD0[];

void sub_02019ad4(void *, void *, s32, s32);
s32 *sub_020b09b8(s32, s32);
void sub_020c1470(void *);

s32 func_arm9_020BE190(Hc5Ctx *a, s32 b, s32 c, s32 d, s32 e)
{
    s32 *ret;

    if (a == 0) {
        sub_02019ad4(g_arm9_0212CCE0, data_0212CCD0, 0, 0x101);
    }
    if (a == 0) {
        return 1;
    }
    ret = sub_020b09b8(a->f98, b);
    if (ret == 0) {
        return 1;
    }
    if (d == 0 || c == 0) {
        c = 0;
        d = 0;
    }
    a->f24++;
    a->f8->m1c++;
    ((Hc5Fn)(*ret))(a, b, c, d, e);
    a->f24--;
    a->f8->m1c--;
    if (a->f8->m14 != 0 && a->f8->m1c == 0) {
        sub_020c1470(a->f8);
        return 0;
    }
    return 1;
}
