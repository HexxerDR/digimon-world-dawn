#include "types.h"

// Template: drawSsid (newer dwcutilui, shape 0.96). Name in pokediamond's asm: ov13_02229A78.
// Draws the 32-character SSID grid as one character per DWCi_FNTlDrawRect call.

typedef struct {
    u32 text;
    u8 pad4[4];
    u8 str[32];
} Ov03Ctx;

extern Ov03Ctx *data_02253AD8;
extern u8 data_0224FD70[];
extern u16 data_0224FD74[];
extern u8 data_0224FD88[];

void sub_0224b01c(s32, s32);
void sub_0224b034(s32, s32, s32, s32, s32, s32, s32, u16 *);
void sub_0224af54(s32);

void func_ov03_0223A5BC(void) {
    u16 rect[4] = { 0, 0, 0, 0 };
    u16 str[2];
    int column;
    int i;
    u8 row1;

    rect[1] = data_0224FD70[0];
    rect[2] = data_0224FD74[0];
    rect[3] = data_0224FD74[1];
    sub_0224b01c(data_02253AD8->text, 0);
    row1 = data_0224FD70[1];
    str[1] = 0;
    for (i = 0, column = 0; i < 0x20; i++, column++) {
        if (i == 0x10) {
            rect[1] = row1;
            column = 0;
        }
        if (data_02253AD8->str[i] == ' ') {
            str[0] = 0xe01d;
        } else {
            str[0] = data_02253AD8->str[i];
        }
        rect[0] = data_0224FD88[column];
        sub_0224b034(data_02253AD8->text, rect[0], rect[1], rect[2], rect[3], 2, 0x480, str);
    }
    sub_0224af54(data_02253AD8->text);
}
