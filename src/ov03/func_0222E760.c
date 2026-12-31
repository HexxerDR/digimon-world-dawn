#include "types.h"

void func_ov03_0222E76C(s32 a, s32 b);

/* thunk: r1 = 0, tail-jump (ldr r3, =0x0222E76C; bx r3) */
void func_ov03_0222E760(s32 a)
{
    func_ov03_0222E76C(a, 0);
}
