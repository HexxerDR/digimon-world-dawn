#include "types.h"
#include "arm9_j.h"

void sub_02061ca8(s32 a);

void func_arm9_02061C68(void) {
    s32 i = 0;
    do {
        sub_02061ca8(i);
        i = i + 1;
    } while (i < 0x30);
}
