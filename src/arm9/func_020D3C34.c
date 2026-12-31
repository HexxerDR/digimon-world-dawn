#include "types.h"
#include "arm9_cb.h"
#include "nitro_hwreg.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    u8 pad20[4];
    u16 h24[13];
    u16 h3e[6];
} O020D3C34;

extern void sub_0202eb88(s32);
extern void sub_0204b62c(s32, s16, s16);
extern void sub_0204b64c(s32, s16, s16);
extern void sub_0204e82c(s32, s32);
extern void sub_0204e848(s32, s32);
extern s32 sub_0204ef08(s32, s32, s32);

void func_arm9_020D3C34(O020D3C34 *o)
{
    s32 i;
    s32 a;
    s32 b;
    s32 j;
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    i = 0;
    a = i;
    b = i;
    do {
        sub_0204b62c(i, a, a);
        sub_0204b64c(i, b, b);
        i++;
    } while (i < 4);
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_0204ef08(2, -1, 0xf);
    j = 0;
    do {
        o->h24[j] = 0xffff;
        j++;
    } while (j < 13);
    j = 0;
    do {
        o->h3e[j] = 0xffff;
        j++;
    } while (j < 6);
    o->w1c = 0;
}
