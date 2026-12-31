#include "types.h"

// name in pokediamond's asm: ov13_0222FA2C (template procErase, shape 0.72, used as a guide)

s32 sub_022469e0(void);
void sub_02244d90(s32);
void sub_022443fc(s32);
s32 sub_0224a620(s32, s32);
void sub_0224a9d0(s32, s32, s32);
void sub_0224a3cc(s32, s32, s32, s32);
void sub_0224a358(s32, s32, s32);
void sub_0224a62c(s32);
void sub_022469f4(void);
void sub_02233b00(void *);

extern u8 data_02253B10;
typedef struct {
    u8 pad00[4];
    s32 buttons[3];
    s32 eraseButtons[3];
} ScreenApWork;

extern ScreenApWork *data_02253B14;
extern u8 data_0224FF1C[];
extern u16 data_0224FF48[][2];
extern u8 data_02240540[];

void func_ov03_02240570(void)
{
    s32 idx;

    idx = data_02253B10 - 4;

    switch (sub_022469e0()) {
    case 1:
        sub_02244d90(0xe);
        sub_022443fc(idx);
        sub_0224a9d0(0, data_0224FF1C[3], sub_0224a620(data_02253B14->buttons[idx], 0));
        sub_0224a3cc(data_02253B14->buttons[idx], -1,
                     data_0224FF48[idx][0], data_0224FF48[idx][1]);
        sub_0224a358(data_02253B14->buttons[idx], -1, 3);
        sub_0224a62c(data_02253B14->eraseButtons[idx]);
        data_02253B14->eraseButtons[idx] = 0;
        break;
    case 0:
        sub_02244d90(7);
        sub_0224a9d0(0, 0x11, sub_0224a620(data_02253B14->eraseButtons[idx], 0));
        sub_0224a3cc(data_02253B14->eraseButtons[idx], -1,
                     data_0224FF48[idx + 3][0], data_0224FF48[idx + 3][1]);
        sub_0224a358(data_02253B14->eraseButtons[idx], -1, 3);
        break;
    default:
        return;
    }
    sub_022469f4();
    sub_02233b00(data_02240540);
}
