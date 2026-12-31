#include "types.h"
#include "ov12_n.h"

extern void sub_0204EDBC(s32, s32, s8);
extern void sub_0204EF08(s32, s32, s8);

void func_ov12_022A69B4(void) {
    sub_0204EDBC(2, 0, 0xE);
    sub_0204EDBC(1, 1, 0xE);
    sub_0204EDBC(4, 3, 0xE);
    sub_0204EDBC(5, 2, 0xE);
    sub_0204EF08(2, 4, 0xE);
    sub_0204EF08(1, 5, 0xE);
    sub_0204EF08(5, 6, 0xE);
    sub_0204EF08(0, 7, 0xF);
    sub_0204EF08(4, 8, 0xF);
}
