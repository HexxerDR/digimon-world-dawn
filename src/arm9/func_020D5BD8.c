#include "types.h"
#include "arm9_ha.h"

void sub_020e7614(void);

void func_arm9_020D5BD8(void)
{
    if (sub_0203eba0() == 0x270f) {
        sub_020e7614();
        return;
    }
    sub_020e7614();
}
