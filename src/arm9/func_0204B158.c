#include "types.h"
#include "arm9_j.h"

u16 *sub_0204B37C(void);
void sub_02005CE4(u16 *p, u32 n);

u16 *func_arm9_0204B158(void) {
    u16 *p = sub_0204B37C();
    if (p != 0) {
        sub_02005CE4(p + 2, (u32)p[0] * p[1]);
    }
    return p;
}
