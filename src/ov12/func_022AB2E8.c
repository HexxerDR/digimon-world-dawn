#include "types.h"
#include "ov12_n.h"

extern void sub_0204F99C(s32);

void func_ov12_022AB2E8(u8 *p) {
    if (p[0x68] != 0xFF) {
        sub_0204F99C(p[0x68]);
        p[0x68] = 0xFF;
    }
    if (p[0x69] != 0xFF) {
        sub_0204F99C(p[0x69]);
        p[0x69] = 0xFF;
    }
    if (p[0x6A] != 0xFF) {
        sub_0204F99C(p[0x6A]);
        p[0x6A] = 0xFF;
    }
    if (p[0x6B] != 0xFF) {
        sub_0204F99C(p[0x6B]);
        p[0x6B] = 0xFF;
    }
}
