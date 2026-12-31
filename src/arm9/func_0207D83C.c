#include "types.h"
#include "arm9_j.h"

extern u8 data_0218A47C[];

void func_arm9_0202BD2C(s32 a, u8 *b);

void func_arm9_0207D83C(s32 a) {
    func_arm9_0202BD2C(a, (u8 *)&data_0218A47C);
}
