#include "types.h"
#include "arm9_j.h"

extern u8 data_0218A47C[];

void func_arm9_0202BD68(s32 a, u8 *b);

void func_arm9_0207D850(s32 a) {
    func_arm9_0202BD68(a, (u8 *)&data_0218A47C);
}
