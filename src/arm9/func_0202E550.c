#include "types.h"
#include "arm9_j.h"

void sub_0204f99c(s32 a);

void func_arm9_0202E550(u8 *p) {
    if (*p == 0xFF) {
        return;
    }
    sub_0204f99c(*p);
    *p = 0xFF;
}
