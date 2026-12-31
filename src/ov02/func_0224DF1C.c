#include "types.h"
#include "ov02_b.h"

void func_ov02_0224DF1C(BattleTaskWork *p) {
    if (func_020D9A90() != 0) {
        return;
    }
    if (p->unk21 == 0) {
        return;
    }
    if (p->unk21 == 1) {
        func_020D9A84(p->unk78, 0x454, 2);
        p->unk21 = 0;
    } else if (p->unk21 == 2) {
        func_020D9A84(p->unk80, 1, 3);
        p->unk21 = 0;
    }
}
