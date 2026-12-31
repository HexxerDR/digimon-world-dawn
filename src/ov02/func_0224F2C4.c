#include "types.h"
#include "ov02_b.h"

void func_ov02_0224F2C4(BattleTaskWork *work) {
    u8 count = work->unk45;
    s32 i;
    u8 n;
    u16 x;
    if (count == 0xFF) {
        return;
    }
    n = 0;
    for (i = 0; i < count; i++) {
        if (work->unk48[i] != 0) {
            n++;
        }
    }
    x = (n + 5) * 16 + 0x900;
    if (work->unk46 == 0) {
        work->unk45 = 0xFF;
        func_0204C8AC(x, 16, 0);
    } else {
        func_0204C8AC(x, 16, 14 - (work->fade & ~0x80) / 2);
    }
    func_0204C1FC();
    if (work->fade & 0x80) {
        work->fade -= 2;
        if ((work->fade & ~0x80) == 0) {
            work->fade &= ~0x80;
        }
    } else {
        work->fade += 2;
        if (work->fade >= 0x20) {
            work->fade = 0x9C;
        }
    }
}
