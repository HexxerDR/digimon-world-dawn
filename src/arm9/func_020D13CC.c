#include "types.h"
#include "arm9_ha.h"

void sub_0202c044(s32, s32, s32);
void sub_0202c064(s32, s32, s32);

void func_arm9_020D13CC(s32 a, s32 b, s32 c, s32 d)
{
    if (a != 0) {
        sub_0202c044(b, c, d);
    } else {
        sub_0202c064(b, c, d);
    }
}
