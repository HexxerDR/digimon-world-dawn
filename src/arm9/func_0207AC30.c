#include "types.h"
#include "arm9_j.h"

void sub_0205b38c(void);
void sub_0207ad14(s32 a);

void func_arm9_0207AC30(void) {
    s32 i;
    sub_0205b38c();
    i = 0;
    do {
        sub_0207ad14(i);
        i = i + 1;
    } while (i < 0x83);
}
