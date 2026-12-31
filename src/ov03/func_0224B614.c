#include "types.h"

typedef struct B { u8 pad[0x788]; s32 x; s32 h[2]; } B;
extern B *data_02253BA4;
extern s32 data_022514E8[];
extern void *sub_0224bb48(s32, s32);
extern s32 sub_0224ab98(s32, s32, s32);
extern void *sub_02249f1c(s32, void *, s32);
extern void sub_020c850c(void *, s32, s32);

void func_ov03_0224B614(void)
{
    s32 i;
    s32 j;
    B *d;
    s32 r;

    d = (B *)sub_0224bb48(0x798, 4);
    data_02253BA4 = d;
    r = sub_0224ab98(0x20, (s32)d + 0x18, 0x38);
    data_02253BA4->x = r;
    i = 0;
    j = i;
    for (; i < 2; i++) {
        data_02253BA4->h[i] = (s32)sub_02249f1c(data_022514E8[i], (void *)0, 4);
        sub_020c850c((u8 *)data_02253BA4 + j, data_02253BA4->h[i], (s32)data_02253BA4);
        j += 0xc;
    }
}
