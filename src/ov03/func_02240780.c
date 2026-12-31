#include "types.h"

// name in pokediamond's asm: not listed (state machine on data_02253B10, used no template)

void sub_02244d90(s32);
void sub_022409a0(void);

extern u8 data_02253B10;
extern u8 *data_02253B14;

void func_ov03_02240780(s32 p)
{
    u8 wv; s32 nx;
    s32 flag = 1;

    switch (data_02253B10) {
    case 0:
        data_02253B14[0x1c] = 0;
        if (p == 0) {
            data_02253B10 = 2;
        } else if (p == 2) {
            data_02253B10 = 1;
        } else if (p == 1) {
            data_02253B10 = 3;
        } else {
            data_02253B10 = 4;
        }
        break;
    case 1:
        data_02253B14[0x1c] = 1;
        if (p == 0) {
            data_02253B10 = 0;
        } else if (p == 2) {
            data_02253B10 = 2;
        } else if (p == 1) {
            data_02253B10 = 3;
        } else {
            data_02253B10 = 5;
        }
        break;
    case 2:
        data_02253B14[0x1c] = 2;
        if (p == 0) {
            data_02253B10 = 1;
        } else if (p == 2) {
            data_02253B10 = 0;
        } else if (p == 1) {
            data_02253B10 = 3;
        } else {
            data_02253B10 = 6;
        }
        break;
    case 3:
        wv = data_02253B14[0x1c]; nx = wv + 4;
        if (p == 1) {
            data_02253B10 = nx;
        } else if (p == 3) {
            data_02253B10 = wv;
        } else {
            flag = 0;
        }
        break;
    case 4:
        data_02253B14[0x1c] = 0;
        if (p == 0) {
            data_02253B10 = 6;
        } else if (p == 2) {
            data_02253B10 = 5;
        } else if (p == 1) {
            data_02253B10 = 0;
        } else {
            data_02253B10 = 3;
        }
        break;
    case 5:
        data_02253B14[0x1c] = 1;
        if (p == 0) {
            data_02253B10 = 4;
        } else if (p == 2) {
            data_02253B10 = 6;
        } else if (p == 1) {
            data_02253B10 = 1;
        } else {
            data_02253B10 = 3;
        }
        break;
    case 6:
        data_02253B14[0x1c] = 2;
        if (p == 0) {
            data_02253B10 = 5;
        } else if (p == 2) {
            data_02253B10 = 4;
        } else if (p == 1) {
            data_02253B10 = 2;
        } else {
            data_02253B10 = 3;
        }
        break;
    }

    if (flag != 0) {
        sub_02244d90(8);
        sub_022409a0();
    }
}
