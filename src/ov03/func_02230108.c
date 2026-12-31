#include "types.h"
#include "nitro_hwreg.h"

typedef struct Ov03S
{
    u32 *w;
    u8 pad[4];
    s8 mode;
} Ov03S;

extern s32 sub_020110c0(void);
extern s32 sub_02011018(void);
extern void sub_0224a9d0(s32, s32, u32 *);
extern Ov03S *data_02253A38;
extern u8 data_0224F828[][4];
extern u16 data_0224F824[];

void func_ov03_02230108(void)
{
    s32 r;
    u16 ime;

    r = 0;
    ime = reg_OS_IME;
    reg_OS_IME = r;
    if (sub_020110c0() != 0x8000)
    {
        r = sub_02011018();
    }
    (void)reg_OS_IME;
    reg_OS_IME = ime;
    sub_0224a9d0(0, data_0224F828[data_02253A38->mode][r], data_02253A38->w);
    *data_02253A38->w = (*data_02253A38->w & 0xfe00ff00) | (data_0224F824[1] & 0xff) | ((data_0224F824[0] & 0x1ff) << 16);
    ((u16 *)data_02253A38->w)[2] = (((u16 *)data_02253A38->w)[2] & ~0x0c00) | 0x0800;
}
