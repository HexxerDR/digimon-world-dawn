#include "types.h"
#include "ov02_a.h"

extern u8 data_02251710[];

/* 0x0222F3EC: send the pending link-battle block selected by task->unk2A, then clear it */
void func_ov02_0222F3EC(BattleTask *task) {
    if (func_020D9A90() == 1) {
        return;
    }
    switch (task->unk2A) {
    case 1:
        func_020D9A84(g_Battle->randTbl, 0x3C, 1);
        task->unk2A = 0;
        return;
    case 2:
        func_020D9A84(g_Battle->unk3EB8, 0xE, 2);
        task->unk2A = 0;
        return;
    case 4:
        func_020D9A84(data_02251710, 4, 4);
        task->unk2A = 0;
        return;
    case 3:
        func_020D9A84(&g_Battle->unk74C6, 1, 3);
        task->unk2A = 0;
        return;
    case 6:
        func_020D9A84(data_02251710, 4, 5);
        task->unk2A = 0;
        return;
    case 7:
        func_020D9A84(data_02251710, 4, 6);
        task->unk2A = 0;
        return;
    case 8:
        func_020D9A84(data_02251710, 4, 7);
        task->unk2A = 0;
        return;
    case 5:
        func_020D9A84(data_02251710, 4, 8);
        task->unk2A = 0;
        return;
    }
}
