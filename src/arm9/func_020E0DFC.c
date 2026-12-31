#include "types.h"
#include "arm9_ha.h"

u8 *sub_020e0dd8(void);
void *func_arm9_020DC3AC(void);
extern void sub_020075bc(u8 *, void *, s32);

void func_arm9_020E0DFC(void)
{
    u8 *p = sub_020e0dd8();
    u8 *q;

    if (p == NULL) {
        return;
    }
    q = (u8 *)func_arm9_020DC3AC();
    if (q == NULL) {
        return;
    }
    sub_020075bc(q, p + 0x58, 0x30);
    *(s32 *)(p + 0x54) = 1;
}
