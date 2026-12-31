#include "types.h"
#include "arm9_ca.h"

void func_arm9_02044514(u16 *p)
{
    if (p[0x10] != 0xffff) {
        sub_0207ac54(p[0x10]);
        p[0x10] = 0xffff;
    }
    if (p[0x11] != 0xffff) {
        sub_0207ad14(p[0x11]);
        p[0x11] = 0xffff;
    }
    p[0] &= ~0x308;
}
