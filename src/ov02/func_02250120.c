#include "types.h"
#include "ov02_b.h"

void func_ov02_02250120(BattleTaskWork *work) {
    switch (work->substate) {
    case 0:
        func_0202C1A8(0xB9, 0, -1, 0xE, 0xF, 6);
        work->substate++;
        break;
    case 1:
        if (func_02080ABC() & 1) {
            func_0202CB34();
            work->substate++;
        }
        break;
    case 2:
        work->state = 0xB;
        work->substate = 0;
        break;
    }
}
