#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02062370(void);
void sub_02065074(void);

void func_arm9_020650A4(void) {
    s32 *p = (s32 *)func_arm9_02062370();
    if (p == 0) {
        return;
    }
    if (p[0xec / 4] != 5) {
        return;
    }
    p[0xec / 4] = 0;
    sub_02065074();
}
