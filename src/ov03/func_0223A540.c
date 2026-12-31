#include "types.h"

typedef struct S { s32 a; u32 *b; } S;
extern S *data_02253AD8;
extern u8 data_0224FD88[];
extern u8 data_0224FD70[];

void func_ov03_0223A540(void)
{
    s32 x;
    s32 i;
    s32 hi;
    u32 *p;
    u32 ip;
    u32 r2;

    x = ((u8 *)data_02253AD8)[0x29];
    p = data_02253AD8->b;
    i = x & 0xf;
    hi = x >> 4;
    if ((u32)x >= 0x20) {
        i = 0xf;
        hi = 1;
    }
    ip = data_0224FD88[i];
    r2 = data_0224FD70[hi];
    r2 &= 0xff;
    *p = (*p & 0xfe00ff00) | r2 | ((ip & 0x1ff) << 16);
}
