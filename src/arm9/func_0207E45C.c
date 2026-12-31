#include "types.h"
#include "arm9_j.h"

u32 sub_0208245c(void);
void sub_0207e478(u8 *, u16);

void func_arm9_0207E45C(void)
{
    u8 *p = (u8 *)sub_0208245c();
    if (*(u16 *)(p + 0x1C) == 0) {
        sub_0207e478(p, *(u16 *)(p + 0x1C));
    }
}
