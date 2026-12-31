#include "types.h"

typedef struct Ov03Ent
{
    u16 cnt;
    u16 pad;
    s32 off;
} Ov03Ent;

extern u8 *data_02253B98[];
extern void sub_02007478(s32, s32, s32);
extern void sub_0200745c(void *, void *, s32);
extern void sub_0200748c(void *, void *, s32);

void func_ov03_0224A9D0(s32 idx, s32 n, u8 *dst)
{
    s32 cnt;
    u8 *base;
    s32 buf[2];
    u8 *sl;
    s32 i;

    base = data_02253B98[idx];
    sl = base + (((Ov03Ent *)base) + n)->off;
    cnt = *(u16 *)(base + n * 8);
    sub_02007478(0, (s32)buf, 8);
    i = 0;
    if (cnt <= 0)
    {
        return;
    }
    do
    {
        sub_0200745c(sl, buf, 6);
        sub_0200748c(buf, dst, 8);
        i++;
        sl += 6;
        dst += 8;
    } while (i < cnt);
}



