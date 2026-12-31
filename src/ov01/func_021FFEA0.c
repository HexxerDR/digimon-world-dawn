#include "types.h"
#include "ov01_w.h"

extern u8 DAT_02227C20[];
extern u8 DAT_02227C28[];
extern u8 DAT_02227C1C[];

void sub_0207ad14(u32);

void func_ov01_021FFEA0(s32 i)
{
    u32 n;
    u8 *p;
    if ((*(u32 *)(DAT_02227C20 + i * 16) & 1) == 0) {
        return;
    }
    sub_0207ad14(*(u32 *)(DAT_02227C28 + i * 16));
    n = 4;
    p = DAT_02227C1C + i * 16;
    do {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p += 4;
    } while (--n != 0);
}
