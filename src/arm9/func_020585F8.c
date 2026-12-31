#include "types.h"
#include "arm9_j.h"

s32 sub_0202cbc4(void);
void sub_0202cb34(void);

void func_arm9_020585F8(u8 *p) {
    s32 r = sub_0202cbc4();
    if (r != 0) {
        return;
    }
    sub_0202cb34();
    p[0x1D] = 5;
}
