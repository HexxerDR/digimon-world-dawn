#include "types.h"

// Relative: DWCUtilAddressSettings_DrawString (newer dwcutilui, shape 0.91).
// Draws a string as up to two lines of 16 characters; a space is drawn as its own character.

typedef struct {
    u8 pad[0x14];
    void *text;
} Ov03Work;

extern Ov03Work *data_02253AF4;

void sub_02007528(u8 *, s32, s32);
u8 sub_0224c8e8(u8 *, s32);
void sub_0224b06c(void *, s32, s32, s32, s32, void *, s32);

void func_ov03_0223D2CC(u8 *str, s32 row) {
    u16 line[17];
    s32 length;
    s32 count;
    s32 i;
    s32 y;

    sub_02007528((u8 *)line, 0, 0x22);
    length = sub_0224c8e8(str, 0x20);
    count = (length <= 16) ? length : 16;
    for (i = 0; i < count; i++) {
        if (str[i] == 0x20) {
            line[i] = 0xe01d;
        } else {
            line[i] = str[i];
        }
    }
    y = row * 0x1d + 2;
    if (length <= 16) {
        y += 5;
    }
    sub_0224b06c(data_02253AF4->text, 0x48, y, 2, 8, line, 1);
    if (length > 16) {
        sub_02007528((u8 *)line, 0, 0x22);
        count = length - 16;
        for (i = 0; i < count; i++) {
            if (str[16 + i] == 0x20) {
                line[i] = 0xe01d;
            } else {
                line[i] = str[16 + i];
            }
        }
        sub_0224b06c(data_02253AF4->text, 0x48, y + 12, 2, 8, line, 1);
    }
}
