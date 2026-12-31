#include "types.h"
#include "ov02_b.h"

/* 0x0224FEC4: cursor over 4 entries (touch / up / down), A confirms, B cancels. */
void func_ov02_0224FEC4(BattleTaskWork *work) {
    s32 action;
    u8 prev;
    u8 touched;
    TextObj text;
    if (work->substate != 0) {
        return;
    }
    prev = work->cursor;
    action = 0;
    if ((func_02055D70(&data_ov02_0225538E, 1) >> 8) != 0xFF) {
        action = 1;
    }
    if (func_02080ABC() & 1) {
        action = 1;
    } else if (func_02080ABC() & 2) {
        action = 2;
    } else {
        touched = func_02055D70(&data_ov02_022553E8, 4);
        if (touched != 0xFF) {
            work->cursor = touched;
        }
        if ((func_02080ABC() & 0x40) && work->cursor != 0) {
            work->cursor--;
        }
        if ((func_02080ABC() & 0x80) && work->cursor < 3) {
            work->cursor++;
        }
    }
    if (action == 1) {
        func_0204BFA4(1);
        func_0202C1A8(0xB7, 0, -1, 0xE, 0xF, 6);
        *(u8 *)work->unk80 = work->cursor;
        work->unk21 = 2;
        work->state = 9;
        work->substate = 0;
        return;
    }
    if (action != 2 && prev != work->cursor) {
        func_0204BFA4(0);
        func_020590CC(prev + 3, prev * 2);
        func_020590CC(work->cursor + 3, work->cursor * 2 + 1);
        func_0204A984(0, 9, 0xD, 0xE, 4, 0);
        func_ov02_0224DF88(&data_ov02_022554B0, &text);
        func_02051330(&text);
        func_02052A0C(&text, func_0203D40C(work->cursor + 0x40), 0, 9999);
        func_02052474(data_ov02_0225548C.x, data_ov02_0225548C.y, &text);
        func_02051BC4(&text);
    }
}
