#include "types.h"
#include "arm9_ha.h"

void sub_020df35c(s32);
void sub_020df4e8(void *);

void func_arm9_020DEC1C(u8 *p)
{
    u8 b = p[2];
    if (b == 0) {
        return;
    }
    sub_020df35c(b);
    sub_020df4e8(p);
}
