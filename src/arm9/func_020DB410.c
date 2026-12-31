#include "types.h"
#include "arm9_ha.h"

void func_arm9_020DB410(u16 *p)
{
    if (p[1] != 0) {
        sub_020da294(10);
        return;
    }
    sub_020da294(0);
}
