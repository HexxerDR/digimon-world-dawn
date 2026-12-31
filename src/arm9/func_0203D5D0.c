#include "types.h"
#include "arm9_ca.h"

void sub_0203D43C(void);
void func_arm9_0203D524(void);
extern s32 sub_0203d4a0(s16, s16);

s32 func_arm9_0203D5D0(s32 id) {
    s32 r = 0;
    sub_0203D43C();
    if (id >= 0x56 && id < 0x8f) {
        r = sub_0203d4a0(10, id - 0x56);
    } else if (id >= 0x8f && id < 0x121) {
        r = sub_0203d4a0(11, id - 0x8f);
    } else if (id >= 0x121 && id < 0x1a4) {
        r = sub_0203d4a0(12, id - 0x121);
    }
    func_arm9_0203D524();
    return r;
}
