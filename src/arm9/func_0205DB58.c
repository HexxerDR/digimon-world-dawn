#include "types.h"
#include "arm9_cb.h"

void func_arm9_0205DB58(s32 *p)
{
    sub_0207ac54(1);
    sub_0207ac54(2);
    sub_0207ac54(3);
    sub_0207ac54(4);
    sub_0207ac54(5);
    if (p[0x13] == -1) {
        return;
    }
    sub_0202b404(p[0x13]);
    p[0x13] = -1;
}
