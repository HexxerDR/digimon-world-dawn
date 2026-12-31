#include "types.h"
#include "arm9_j.h"

u8 *sub_02082320(void *p, s32 n);
void sub_0207e194(void);

void func_arm9_0207E16C(void)
{
    u32 *p;

    p = (u32 *)sub_02082320((void *)sub_0207e194, 0x101);
    p[4] = 0;
    sub_0207e194();
}
