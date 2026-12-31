#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B94;
extern void sub_0224c408(u8 *);
extern void sub_0224ab14(s32, s32);

void func_ov03_0224A62C(u8 *o)
{
    u8 *q;
    s32 i;
    s32 k;
    u8 *g;

    k = 0;
    i = k;
    q = *(u8 **)(o + 8);
    if ((s32)o[0xc] > 0) {
        do {
            *(u32 *)q = (*(u32 *)q & 0xc1fffcff) | 0x200;
            i++;
            q += 8;
        } while (i < (s32)o[0xc]);
    }
    sub_0224c408(o);
    g = data_02253B94;
    if ((u32)o >= (u32)(g + 0x228)) {
        k = 1;
    }
    sub_0224ab14(*(s32 *)(g + k * 0x228 + 0x224), (s32)o);
}
