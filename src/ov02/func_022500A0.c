#include "types.h"
#include "ov02_b.h"

void func_ov02_022500A0(BattleTaskWork *work) {
    switch (work->substate) {
    case 0:
        if (work->unk22 != 2) {
            return;
        }
        func_0202CC2C(0xB8, -1, 2);
        work->timer = 0xB4;
        work->substate++;
        break;
    case 1:
        if (--work->timer > 0) {
            return;
        }
        func_0202CB34();
        work->state = 0xB;
        work->substate = 0;
        break;
    }
}
