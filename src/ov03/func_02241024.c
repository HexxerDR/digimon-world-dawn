#include "types.h"

// initObj (DWC utility, access point screen; pokebw2 scenesetselectap.c template): the buttons of the
// connections, and the erase buttons of those in use

typedef struct {
    u8 pad00[4];
    s32 buttons[3];         // 0x04
    s32 eraseButtons[3];    // 0x10
} ScreenApWork;

s32 sub_02244850(s32);
s32 sub_0224a950(s32, s32, s32);
void sub_0224a3cc(s32, s32, s32, s32);
void sub_0224a358(s32, s32, s32);

extern ScreenApWork *data_02253B14;
extern u16 data_0224FF48[][2];
extern u8 data_0224FF1C[];

void func_ov03_02241024(void)
{
    s32 status;
    s32 i;

    for (i = 0; i < 3; i++) {
        status = sub_02244850(i);
        if (status == 0xff) {
            status = 3;
        } else {
            s32 pos = i + 3;

            data_02253B14->eraseButtons[i] = sub_0224a950(0, 0x11, 1);
            sub_0224a3cc(data_02253B14->eraseButtons[i], -1, data_0224FF48[pos][0], data_0224FF48[pos][1]);
            sub_0224a358(data_02253B14->eraseButtons[i], -1, 3);
        }
        data_02253B14->buttons[i] = sub_0224a950(0, data_0224FF1C[status], 1);
        sub_0224a3cc(data_02253B14->buttons[i], -1, data_0224FF48[i][0], data_0224FF48[i][1]);
        sub_0224a358(data_02253B14->buttons[i], -1, 3);
    }
}
