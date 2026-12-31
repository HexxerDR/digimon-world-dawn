#include "types.h"
#include "arm9_j.h"

extern u8 data_02139854[];

void sub_0205f974(s32 a, s32 b);

void func_arm9_0205F960(s32 a) {
    sub_0205f974(a, (s32)&data_02139854);
}
