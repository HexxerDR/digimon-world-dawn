#include "types.h"

extern s32 func_arm9_02049800(s32);
extern s32 sub_020cd124(void);
extern s32 sub_020cd158(s32);
extern s32 sub_020cd5f4(void);
extern s32 func_arm9_020338C4(s32);
extern void sub_0203dbac(s16, s32, s32);
extern s32 sub_020304f4(void);
extern s32 sub_02033c1c(s32);

void func_arm9_02041A18(u8 *p)
{
    s32 k;
    s32 sum;
    s32 t;
    s32 i;
    s32 n;

    t = func_arm9_02049800((s32)p);
    k = func_arm9_02049800((s32)p);
    switch (t) {
    case 0:
        n = sub_020cd124();
        sum = 0;
        for (i = 0; i < n; i++) {
            sub_020cd158(i);
            sum = (s16)(sum + sub_020cd5f4());
        }
        *(s16 *)(p + k * 2 + 0x5c) = sum;
        break;
    case 1:
        sum = func_arm9_020338C4(0);
        if (sum > 0x2710) {
            sum = 0x2710;
        }
        sub_0203dbac(0, sum, 6);
        *(s16 *)(p + k * 2 + 0x5c) = sum;
        break;
    case 2:
        *(s16 *)(p + k * 2 + 0x5c) = sub_020304f4();
        break;
    case 3:
        *(s16 *)(p + k * 2 + 0x5c) = sub_02033c1c(func_arm9_02049800((s32)p));
        break;
    }
}
