#include "types.h"
#include "ov02_a.h"

/* 0x0222F2E4: handle the pending link-battle request in g_Ov02State.unk4, then clear it */
void func_ov02_0222F2E4(BattleTask *task) {
    switch (g_Ov02State.unk4) {
    case 0:
        break;
    case 1:
        func_020075BC(func_020D9AA8(), g_Battle->randTbl, 0x3C);
        task->unk2B = 1;
        break;
    case 2:
        func_020075BC(func_020D9AA8(), g_Battle->unk3EB8, 0xE);
        task->unk2B = 2;
        break;
    case 4:
        task->unk2B = 4;
        break;
    case 3:
        func_020075BC(func_020D9AA8(), &g_Battle->unk74C7, 1);
        task->unk2B = 3;
        break;
    case 5:
        task->unk2B = 5;
        break;
    case 6:
        task->unk2B = 6;
        break;
    case 7:
        task->unk2B = 7;
        break;
    case 8:
        task->unk2F = 1;
        break;
    }
    g_Ov02State.unk4 = 0;
}
