#include "types.h"
#include "arm9_aa.h"

extern void func_arm9_0204F208(s32 a);
extern void sub_0204F25C(s32 a);
extern void sub_020cccac(s32, s32);
extern void sub_020d2a70(u32, s32);
extern void sub_020d1450(u8 *, s32);
extern void sub_020eb360(u8 *, u8 *, u8 *, s32);
extern s32 sub_020eb3ec(void);
extern void sub_0204edbc(s32 a, s32 b, s8 c);
extern void sub_0204ef08(s32, s32, s32);
extern u8 g_arm9_02135A50[];
extern u8 g_arm9_021391FC[];
extern u8 g_arm9_021393DC[];

void func_arm9_020D27B0(u8 *o)
{
    switch (*(s32 *)(o + 0x1c)) {
    case 0x2005:
        func_arm9_0204F208(2);
        sub_0204F25C(2);
        if (*(s32 *)(o + 0x38) >= 0) {
            sub_020cccac(1, *(s32 *)(o + 0x38));
            *(s32 *)(o + 0x38) = -1;
        }
        sub_020d2a70(1, 3);
        if (*(s32 *)(o + 0x3c) >= 0) {
            sub_020cccac(0, *(s32 *)(o + 0x3c));
            *(s32 *)(o + 0x3c) = -1;
        }
        sub_020d2a70(0, 3);
        sub_020d1450(o, 0x2006);
        return;
    case 0x2006:
        sub_020eb360(g_arm9_02135A50, g_arm9_021391FC, g_arm9_021393DC, 0);
        sub_020d1450(o, 0x2007);
        return;
    case 0x2007:
        if (sub_020eb3ec() != 0) {
            sub_020d1450(o, 0x2008);
        }
        return;
    case 0x2008:
        sub_0204edbc(2, -1, 0xf);
        sub_0204ef08(2, -1, 0xf);
        sub_020d1450(o, 0x2009);
        return;
    case 0x2009:
        sub_020d1450(o, 0x1000);
        return;
    }
}
