#include "types.h"
#include "ov02_b.h"

s32 func_ov02_0224DEA8(BattleTaskWork *p) {
    switch (data_ov02_0225ED18.unk4) {
    case 1:
        break;
    case 2:
        func_020075BC(func_020D9AA8(), p->unk7C, 0x454);
        p->unk22 = 1;
        break;
    case 3:
        func_020075BC(func_020D9AA8(), p->unk84, 1);
        p->unk22 = 2;
        break;
    }
    return data_ov02_0225ED18.unk4;
}
