#include "types.h"

extern s32 sub_02000d40(s32, s32);
extern u16 data_02253AD0;
typedef struct { u8 pad[0x10]; u32 *a[5]; u32 *b[5]; } S;
extern u8 *data_02253AD4;

void func_ov03_02238FD4(void)
{
    s32 x;
    s32 base;
    s32 n;
    s32 i;
    u32 *p;
    u32 *q;

    x = sub_02000d40(data_02253AD0, 0x1c);
    base = 0x36 - x;
    n = data_02253AD4[0x51];
    if (n > 5) {
        n = 5;
    }
    for (i = 0; i < n; i++) {
        p = ((S *)data_02253AD4)->a[i];
        *p = (*p & 0xfe00ff00) | (u32)((base - 2) & 0xff) | 0x00b30000;
        q = ((S *)data_02253AD4)->b[i];
        *q = (*q & 0xfe00ff00) | (u32)((base + 1) & 0xff) | 0x00d20000;
        base += 0x1c;
    }
    data_02253AD4[0x56] = 1;
}
