#include "types.h"
#include "arm9_j.h"

void sub_0205b380(void);
void sub_0207ac54(s32 a);

void func_arm9_0207AC0C(void) {
    s32 i;
    sub_0205b380();
    i = 0;
    do {
        sub_0207ac54(i);
        i = i + 1;
    } while (i < 0x83);
}
