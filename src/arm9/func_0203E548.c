#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_0203E4F4(void);
void sub_0202A610(s32 a);

void func_arm9_0203E548(void) {
    u32 *p = (u32 *)func_arm9_0203E4F4();
    if (p == 0) {
        return;
    }
    if (p[0x1c / 4] != 0x1f4) {
        return;
    }
    sub_0202A610(0x13);
    p[0x1c / 4] = 0x12c;
}
