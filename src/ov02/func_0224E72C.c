#include "types.h"
#include "ov02_b.h"

void func_ov02_0224E72C(BattleTaskWork *work) {
    switch (work->substate) {
    case 0:
        func_0204C1CC();
        func_0204C1E4();
        func_02049C54(0x1F);
        func_02049CA0(0x1F);
        work->timer = 30;
        func_0204CCA4(0, 0x100, 0, 0, 4);
        func_0204CCA4(0x100, 0x800, 0, 0, 4);
        func_0204CCA4(0x900, 0x100, 0, 0, 4);
        func_0204CCA4(0xA00, 0x800, 0, 0, 4);
        func_0204CD00(0, 0x100, 0, 0, 4);
        func_0204CD00(0x100, 0x800, 0, 0, 4);
        func_0204CD00(0x900, 0x100, 0, 0, 4);
        func_0204CD00(0xA00, 0x800, 0, 0, 4);
        work->substate++;
        break;
    case 1:
        if (--work->timer > 0) {
            return;
        }
        if (func_0204CF24()) {
            return;
        }
        if (func_0204CF34()) {
            return;
        }
        work->state = 2;
        work->substate = 0;
        break;
    }
}
