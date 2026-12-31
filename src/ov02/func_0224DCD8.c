#include "types.h"
#include "ov02_b.h"

/* 0x0224DCD8: battle result UI task main. */
void func_ov02_0224DCD8(void) {
    BattleTaskWork *work = GetCurrentTaskWork();
    u32 input;
    if (work->unk28 == 0 && (input = func_020D99EC()) != 0) {
        if (input & 1) {
            func_020D9A2C();
        }
        if (work->state == 2 || work->state == 3) {
            work->unk28 = 2;
            work->state = 4;
            work->substate = 2;
        } else if (work->state == 8 || work->state == 9) {
            work->unk28 = 2;
            work->state = 10;
            work->substate = 2;
        }
    }
    work->unk24 = func_ov02_0224DEA8(work);
    data_ov02_0225ED18.unk4 = 0;
    switch (work->state) {
    case 0:
        if (func_020D9A74()) {
            func_ov02_0224DFCC(work);
            data_ov02_0225538C = 0;
        }
        break;
    case 1:
        func_ov02_0224E72C(work);
        break;
    case 2:
        func_ov02_0224E8CC(work);
        break;
    case 3:
        func_ov02_0224F3C4(work);
        break;
    case 4:
        func_ov02_0224F444(work);
        break;
    case 5:
        func_ov02_0224F4EC(work);
        break;
    case 6:
        func_ov02_0224F7BC(work);
        break;
    case 7:
        func_ov02_0224FD80(work);
        break;
    case 8:
        func_ov02_0224FEC4(work);
        break;
    case 9:
        func_ov02_022500A0(work);
        break;
    case 10:
        func_ov02_02250120(work);
        break;
    case 11:
        func_ov02_022501C8(work);
        break;
    case 12:
        func_ov02_02250420(work);
        DestroyTask(GetCurrentTaskWork());
        break;
    }
    if (work->state <= 5) {
        func_ov02_0224F07C(work);
    }
    if (work->state <= 5) {
        func_020592D4();
    }
    func_02058908();
    func_ov02_0224DF1C(work);
}
