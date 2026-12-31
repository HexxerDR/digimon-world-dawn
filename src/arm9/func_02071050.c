#include "types.h"
extern void sub_0207ad14(s32);
extern void sub_0207ac54(s32);

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[6];
    s32 w8[6];
    s32 w20;
    s32 w24[6];
    u8 pad3c[0x12];
    u16 h4e;
    u8 pad50[0x390];
} O02071050;

extern O02071050 g_arm9_0217F5C0[];

void func_arm9_02071050(s16 idx)
{
    O02071050 *o = &g_arm9_0217F5C0[idx];
    s32 i;
    if ((o->b1 & 1) == 0) return;
    i = 0;
    if (o->h4e & 1) {
        do {
            sub_0207ad14(o->w8[i]);
            sub_0207ad14(o->w24[i]);
            i++;
        } while (i < 6);
    } else {
        do {
            sub_0207ac54(o->w8[i]);
            sub_0207ac54(o->w24[i]);
            i++;
        } while (i < 6);
    }
}

