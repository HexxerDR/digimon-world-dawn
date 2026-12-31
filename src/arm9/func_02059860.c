#include "types.h"
#include "arm9_j.h"

void sub_0205335c(u8 *p);

void func_arm9_02059860(u8 *param_1)
{
    if ((*param_1 & 0x80) == 0) {
        sub_0205335c(param_1 + 0x128);
    }
    sub_0205335c(param_1 + 0x84);
}
