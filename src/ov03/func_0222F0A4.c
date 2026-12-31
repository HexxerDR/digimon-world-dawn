#include "types.h"

typedef struct Ov03P
{
    u8 pad[4];
    u8 *f4;
    u8 f8;
    u8 f9;
} Ov03P;

extern Ov03P *data_022539E4;
extern s32 sub_02000d40(s32, s32);
extern s32 sub_02000d98(s32, s32);
extern void sub_0224a9d0(s32, s32, s32);
extern u8 data_0224F78C[];
extern u16 data_0224F790[];

void func_ov03_0222F0A4(void)
{
    s32 e;
    u16 *h;
    u32 *w;
    u32 tv;
    u8 *x2;

    data_022539E4->f9 = (u8)sub_02000d40(data_022539E4->f9 + 1, 0x28);
    e = sub_02000d98(data_022539E4->f9, 5);
    sub_0224a9d0(0, e + 0x47, (s32)data_022539E4->f4);
    h = (u16 *)(data_022539E4->f4 + 4);
    *h = (u16)((*h & ~0xc00) | 0x400);
    tv = data_0224F78C[data_022539E4->f8];
    x2 = data_022539E4->f4;
    w = (u32 *)x2;
    *w = *w & ~0xc00;
    h = (u16 *)(x2 + 4);
    *h = (u16)((*h & ~0xf000) | (tv << 12));
    w = (u32 *)data_022539E4->f4;
    *w = (*w & 0xfe00ff00) | (data_0224F790[1] & 0xff) | ((data_0224F790[0] & 0x1ff) << 16);
}
