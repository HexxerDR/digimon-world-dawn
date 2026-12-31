#include "types.h"

extern u8 *sub_02093BB0(s32 a);

void func_arm9_02093D28(s32 mask, s32 x, s32 y) {
    u8 *o;
    u8 fl;
    void (*fn)(s32, s32, s32);
    o = sub_02093BB0(1);
    fl = o[8];
    if ((fl & mask) == 0) {
        return;
    }
    o[8] = fl & ~mask;
    fn = *(void (**)(s32, s32, s32))(o + 4);
    fn(mask, x, y);
}
