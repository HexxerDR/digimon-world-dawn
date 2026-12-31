#include "types.h"
#include "arm9_d.h"

typedef struct {
    u32 lo : 20;
    u32 val : 10;
    u32 hi : 2;
} F02078DE8;

extern F02078DE8 *sub_02033c34(void);
extern void sub_0207a7f0(u16, s32, s32, u16, u16, s32);
extern void sub_0207c078(s32, s8, s32);

void func_arm9_02078DE8(s32 unused, s32 x, s32 y)
{
    F02078DE8 *p;
    s32 n;

    p = sub_02033c34();
    n = p->val;
    sub_0207a7f0(0x253, x, y, 6, 0, 0);
    sub_0207a7f0(0x253, x + 0x16, y, 6, 0, 1);
    sub_0207a7f0(0x253, x + 0x2c, y, 6, 0, 2);
    sub_0207a7f0(0x252, x + 0x42, y, 6, 0, 3);
    sub_0207c078(2, (s8)(n % 10), -1);
    sub_0207c078(1, (s8)((n % 100) / 10), -1);
    sub_0207c078(0, (s8)((n % 1000) / 100), -1);
}
