#include "types.h"

s32 sub_02008e30(s32, s32, s32);
void func_arm9_0200043C(s32);

void func_arm9_020189CC(s32 a) {
    if (sub_02008e30(0xd, a, 0) != 0) {
        do {
            func_arm9_0200043C(1);
        } while (sub_02008e30(0xd, a, 0) != 0);
    }
}
