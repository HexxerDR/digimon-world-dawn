#include "types.h"

// DWCUtilAddressSettings_DrawRowMarks (DWC utility scenesetlist.c; pokebw2 template): the marks of a row

typedef struct {
    u8 pad[4];
    u8 lit[4];
} AddressSettingsWork;

typedef struct {
    u8 pad[0xf5];
    u8 autoAddress; // 0xf5
    u8 autoDns;     // 0xf6
} DWCUtilSettingsEdit;

extern AddressSettingsWork *data_02253AF4;

DWCUtilSettingsEdit *sub_02244ca8(void);
BOOL sub_0223d54c(s32 item);
void sub_0223d428(s32 mark, s32 frame, s32 row);

void func_ov03_0223D5E0(s32 index, s32 row)
{
    DWCUtilSettingsEdit *edit = sub_02244ca8();
    s32 mark;
    s32 frame;
    s32 other;
    BOOL lit;

    switch (index) {
    case 0:
    case 1:
        mark = 0;
        frame = 0;
        if (sub_0223d54c(0)) {
            break;
        }
        frame = 2;
        break;
    case 2:
        lit = FALSE;
        frame = 0;
        if (edit->autoAddress) {
            mark = 1;
            other = 4;
        } else {
            mark = 2;
            other = 3;
        }
        if (data_02253AF4->lit[0] != 0) {
            frame = 1;
        }
        if (data_02253AF4->lit[1] != 0) {
            lit = TRUE;
        }
        sub_0223d428(other, lit, row);
        break;
    case 3:
    case 4:
    case 5:
        mark = 0;
        if (edit->autoAddress) {
            frame = 2;
        } else {
            frame = mark;
        }
        break;
    case 6:
        lit = FALSE;
        frame = 0;
        if (edit->autoDns) {
            mark = 1;
            other = 4;
        } else {
            if (!edit->autoAddress) {
                frame = 2;
            }
            mark = 2;
            other = 3;
        }
        if (data_02253AF4->lit[2] != 0) {
            frame = 1;
        }
        if (data_02253AF4->lit[3] != 0) {
            lit = TRUE;
        }
        sub_0223d428(other, lit, row);
        break;
    case 7:
    case 8:
        mark = 0;
        if (edit->autoDns) {
            frame = 2;
        } else {
            frame = mark;
        }
        break;
    default:
        mark = 0;
        frame = 2;
        break;
    }
    sub_0223d428(mark, frame, row);
}
