#include "types.h"
#include "arm9_ha.h"

void func_arm9_020DA928(u16 *p)
{
    if (p[1] != 0) {
        sub_020da2f8(p[1]);
    } else {
        sub_020da294(1);
    }
}
