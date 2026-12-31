#include "types.h"
#include "arm9_d.h"

extern u32 func_arm9_02082478(s32);
extern void sub_020824b8(s32);
extern void sub_0208118c(void);
extern void sub_0208119c(void);
extern void sub_0204c8ac(s32, s32, s32);
extern u8 *sub_02032BA4(s32 a);
extern void sub_0206bd38(s32, s32);
extern u32 sub_02080abc(void);
extern s32 sub_020801a8(s32, s32, s32, s32);
extern void sub_0206d49c(s32, s32);
extern s32 g_arm9_02170ED8[];

void func_arm9_0205E860(s32 a, s32 b, s32 c)
{
    u8 *o = (u8 *)func_arm9_02082478(g_arm9_02170ED8[0]);
    s32 chg;

    sub_020824b8(c);
    chg = 0;
    sub_0208118c();
    sub_0208119c();
    switch (a) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (*(s16 *)(o + 0x52) != a) {
            *(s16 *)(o + 0x52) = a;
            chg = 1;
        }
        break;
    default:
        break;
    }
    if (chg == 1) {
        sub_0204c8ac(0x31, 6, 0);
        sub_0204c8ac(*(s16 *)(o + 0x52) + 0x31, 1, 8);
        if (*(s16 *)(o + 0x52) == 5) {
            sub_0206bd38(0, *(u16 *)(sub_02032BA4(*(s32 *)(*(u8 **)(o + 0x34) + 4)) + 0x2e));
        } else {
            sub_0206bd38(0, *(u16 *)(*(u8 **)(o + 0x34) + *(s16 *)(o + 0x52) * 2 + 0x54));
        }
    }
    if ((sub_02080abc() & 0x800) == 0 && sub_020801a8(0xa0, 0x84, 0x4c, 0x10) == 0) return;
    sub_0206d49c(0, *(s32 *)(o + 0x34));
}
