#include "types.h"
#include "arm9_j.h"

void sub_0203D86C(u32 a, u32 b, u8 *c);
void sub_0203DB84(s16 a, u8 *b);

void func_arm9_0203DC1C(s16 a, u32 b, u32 c) {
    u8 buf[64];
    sub_0203D86C(b, c, buf);
    sub_0203DB84(a, buf);
}
