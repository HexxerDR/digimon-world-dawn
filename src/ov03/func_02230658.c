#include "types.h"

// moveFocus (DWC utility UI software keyboard; pokebw2 dwcutilui/keyboard.c template)

typedef struct {
    u8 pad0[0x120];
    s8 lastPos;
    s8 cursorPos;
} DWCUtilKeyboard;

extern DWCUtilKeyboard *data_02253A3C;
extern s8 data_0224FA28[][4];

void func_ov03_02230ADC(void);
void sub_02244d90(s32);

void func_ov03_02230658(int direction)
{
    s8 previous = data_02253A3C->cursorPos;
    s8 next;

    data_02253A3C->cursorPos = data_0224FA28[previous][direction];
    next = data_02253A3C->cursorPos;
    if (next == 0x2e && direction == 3) {
        data_02253A3C->lastPos = previous;
    } else if (next == 0x33 && (direction == 1 || direction == 3)) {
        data_02253A3C->lastPos = previous;
    } else if (next == 0x34 && (direction == 1 || direction == 3)) {
        if (previous != 0x2e) {
            data_02253A3C->lastPos = previous;
        }
    } else if (next == -1) {
        if (data_02253A3C->lastPos == 0x23 || data_02253A3C->lastPos == 0x32) {
            data_02253A3C->cursorPos = 0x23;
        } else {
            data_02253A3C->cursorPos = 0x22;
        }
    } else if (next == -2) {
        switch (data_02253A3C->lastPos) {
        case 0:
        case 0x31:
            data_02253A3C->cursorPos = 0x31;
            break;
        case 1:
        case 0x24:
            data_02253A3C->cursorPos = 0x24;
            break;
        case 3:
        case 0x26:
            data_02253A3C->cursorPos = 0x26;
            break;
        case 4:
        case 0x27:
            data_02253A3C->cursorPos = 0x27;
            break;
        case 5:
        case 0x28:
            data_02253A3C->cursorPos = 0x28;
            break;
        default:
            data_02253A3C->cursorPos = 0x25;
            break;
        }
    } else if (next == -3) {
        switch (data_02253A3C->lastPos) {
        case 6:
        case 0x29:
            data_02253A3C->cursorPos = 0x29;
            break;
        case 7:
        case 0x2a:
            data_02253A3C->cursorPos = 0x2a;
            break;
        case 9:
        case 0x2c:
            data_02253A3C->cursorPos = 0x2c;
            break;
        case 10:
        case 0x2d:
            data_02253A3C->cursorPos = 0x2d;
            break;
        case 11:
        case 0x22:
        case 0x23:
        case 0x32:
            data_02253A3C->cursorPos = 0x2e;
            break;
        default:
            data_02253A3C->cursorPos = 0x2b;
            break;
        }
    } else if (next == -4) {
        switch (data_02253A3C->lastPos) {
        case 0:
        case 0x31:
            data_02253A3C->cursorPos = 0;
            break;
        case 1:
        case 0x24:
            data_02253A3C->cursorPos = 1;
            break;
        case 3:
        case 0x26:
            data_02253A3C->cursorPos = 3;
            break;
        case 4:
        case 0x27:
            data_02253A3C->cursorPos = 4;
            break;
        case 5:
        case 0x28:
            data_02253A3C->cursorPos = 5;
            break;
        default:
            data_02253A3C->cursorPos = 2;
            break;
        }
    } else if (next == -5) {
        switch (data_02253A3C->lastPos) {
        case 6:
        case 0x29:
            data_02253A3C->cursorPos = 6;
            break;
        case 7:
        case 0x2a:
            data_02253A3C->cursorPos = 7;
            break;
        case 9:
        case 0x2c:
            data_02253A3C->cursorPos = 9;
            break;
        case 10:
        case 0x2d:
            data_02253A3C->cursorPos = 0xa;
            break;
        case 11:
        case 0x22:
            data_02253A3C->cursorPos = 0xb;
            break;
        case 0x23:
        case 0x32:
            data_02253A3C->cursorPos = 0x32;
            break;
        default:
            data_02253A3C->cursorPos = 8;
            break;
        }
    }
    func_ov03_02230ADC();
    sub_02244d90(8);
}
