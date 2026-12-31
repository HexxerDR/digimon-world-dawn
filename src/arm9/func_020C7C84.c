#include "types.h"

extern void sub_020C7C6C(u32 *);

void func_arm9_020C7C84(u32 *p) {
    sub_020C7C6C(&p[7]);
    p[0] = 0;
    p[1] = 0;
    p[2] = 1;
    p[3] = 0;
    p[4] = 0x1000;
    p[5] = 0;
    p[6] = 0;
    return;
}
