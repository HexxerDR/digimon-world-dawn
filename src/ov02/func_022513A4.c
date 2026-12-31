#include "types.h"
#include "ov02_b.h"

void func_ov02_022513A4(void) {
    u32 x;
    u32 y;
    if (data_ov02_0218A478 == 0) {
        return;
    }
    if (func_0208113C() == 0) {
        return;
    }
    x = func_0208118C();
    y = func_0208119C();
    if (x < 0x78) {
        data_ov02_0218A870.unk0.h.hi -= 2;
    } else if (x > 0x88) {
        data_ov02_0218A870.unk0.h.hi += 2;
    }
    if (y < 0x5A) {
        data_ov02_0218A870.unk8.h.hi -= 2;
    } else if (y > 0x66) {
        data_ov02_0218A870.unk8.h.hi += 2;
    }
}
