#include "types.h"
#include "arm9_ca.h"

extern u8 *sub_02032BA4(s32 a);
extern s32 sub_02033124(void);

void func_arm9_0203315C(s32 a)
{
    if (a >= 0x41 && a < 0x1f5) {
        if (sub_02032BA4(a)[0x3b] != 0) {
            func_arm9_0202EA00(a + 0x983);
        }
    }
    if (sub_02033124() == 0x18c) {
        func_arm9_0202EA00(0xd59);
    }
    if (sub_02033124() != 0x18d) {
        return;
    }
    func_arm9_0202EA00(0xd58);
}
