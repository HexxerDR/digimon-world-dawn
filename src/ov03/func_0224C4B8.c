#include "types.h"
#include "ov03_hb.h"

extern s32 data_02253BD0;
extern void sub_0224ab14(s32, u32 *);

void func_ov03_0224C4B8(u32 *p)
{
    s32 i;
    u32 base;
    *p = (*p & 0xc1fffcff) | 0x200;
    base = data_02253BD0;
    i = 0;
    if ((u32)p >= base + 0x400) {
        i = 1;
    }
    sub_0224ab14(*(s32 *)(base + i * 4 + 0x800), p);
}
