#include "types.h"
#include "arm9_ca.h"

void func_arm9_0205855C(u8 *p) {
    switch (sub_0202cbc4()) {
    case 0:
        sub_0204bfa4(1);
        sub_0202cb34();
        p[0x1D] = 5;
        break;
    case 1:
    case 0x270f:
        sub_0202cb34();
        if (p[0x29] == 0) {
            sub_020590cc(*(u16 *)(p + 0x3a), 10);
        } else if (p[0x29] == 1) {
            sub_020590cc(*(u16 *)(p + 0x3c), 11);
        } else if (p[0x29] == 2) {
            sub_020590cc(*(u16 *)(p + 0x3e), 12);
        }
        p[0x1D] = 2;
        break;
    }
}
