#include "types.h"
#include "arm9_j.h"

void sub_02061d5c(s32 a);

void func_arm9_02061C88(void) {
    s32 i = 0;
    do {
        sub_02061d5c(i);
        i = i + 1;
    } while (i < 0x30);
}
