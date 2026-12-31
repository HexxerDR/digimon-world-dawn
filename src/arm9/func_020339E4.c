#include "types.h"
#include "arm9_j.h"

void func_arm9_0202EA00(s32 a);
void func_arm9_0202EA98(s32 a);

void func_arm9_020339E4(s32 a) {
    if (a != 0) {
        func_arm9_0202EA00(0xBBF);
    } else {
        func_arm9_0202EA98(0xBBF);
    }
}
