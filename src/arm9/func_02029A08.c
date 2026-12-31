#include "types.h"

u32 sub_0200f37c(void);
s32 sub_0200f354(void);
extern s32 data_02134984[];

s32 func_arm9_02029A08(s32 a, s32 b) {
    s32 r5;
    u32 r6;
    u32 x;
    u32 y;
    if (data_02134984[0] != 1) {
        return 0;
    }
    r6 = sub_0200f37c();
    r5 = sub_0200f354();
    if ((a & 3) != 0) {
        data_02134984[0] = -1;
        data_02134984[1] = 3;
        return 0;
    }
    if ((b & (r5 - 1)) != 0) {
        data_02134984[0] = -1;
        data_02134984[1] = 3;
        return 0;
    }
    data_02134984[7] = a;
    data_02134984[8] = b;
    x = (u32)b / (u32)r5;
    y = r6 / (u32)r5;
    if (x > y) {
        data_02134984[0] = -1;
        data_02134984[1] = 8;
        return 0;
    }
    data_02134984[13] = y / x;
    data_02134984[0] = 2;
    data_02134984[1] = 0;
    return 1;
}
