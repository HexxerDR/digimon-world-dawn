#include "types.h"

// name in pokediamond's asm: ov13_0222DD4C (template DWCUtilAddressSettings_Init, shape 0.73, used as a guide)

u8 *sub_02244ca8(void);
void *sub_0224bb24(s32, s32);
void sub_0223e620(void);
void sub_0223e678(void);
s32 sub_02233a78(void);
void sub_0222f9dc(s32, s32, s32);
void sub_0222fc68(s32);
void sub_0222ffd0(void);
void sub_02243afc(s32, s32, s32, s32, s32);
s32 sub_0224b334(s32, s32);
s32 sub_0224a998(s32, s32);
s32 sub_0224cd08(s32, void *, s32, s32);
void sub_0223d8d0(void);
void sub_0223ca04(void);
void sub_02233b00(void *);

typedef struct {
    s32 task;
    u8 pad04[0x10];
    s32 text;
    s32 marks[7];
    s32 setupIcon;
    u8 pad38[4];
    s32 vblankTask;
    u8 pad40[2];
    u8 lastButton;
    u8 savedAutoDns;
    u8 pad44[4];
} Work;

extern Work *data_02253AF4;
extern u8 data_02253AE8;
extern s8 data_0224FE14[];
extern u16 data_02253AF0;
extern const u8 data_0224FE68[];
extern u8 data_0223CAEC[];
extern u8 data_0223C520[];
extern u8 data_0223E5C4[];

void func_ov03_0223E890(void)
{
    u8 *edit;
    s32 i;
    s32 icon;
    s32 lang;
    u16 scroll;

    edit = sub_02244ca8();
    data_02253AF4 = (Work *)sub_0224bb24(0x48, 4);
    data_02253AF4->savedAutoDns = edit[0xf6];
    data_02253AF4->lastButton = 0xc;

    sub_0223e620();
    sub_0223e678();

    if (data_02253AE8 == 0) {
        lang = sub_02233a78();
        sub_0222f9dc(0x30, data_0224FE14[lang], edit[0xf4] + 1);
    } else {
        sub_0222f9dc(0x45, -1, 0);
    }

    sub_0222fc68(1);
    sub_0222ffd0();

    scroll = data_02253AF0;
    sub_02243afc(2, 0x55, 0xf1, 0x41, (scroll * 0x37) / 0x91);

    data_02253AF4->text = sub_0224b334(0, 1);
    for (i = 0; i < 7; i++) {
        data_02253AF4->marks[i] = sub_0224a998(0, data_0224FE68[1]);
    }

    switch (edit[0xe7]) {
    case 1:
        data_02253AF4->setupIcon = sub_0224a998(0, 0x50);
        icon = data_02253AF4->setupIcon;
        *(u16 *)((u8 *)icon + 4) = (*(u16 *)((u8 *)icon + 4) & ~0xc00) | 0xc00;
        break;
    case 2:
        data_02253AF4->setupIcon = sub_0224a998(0, 0x51);
        icon = data_02253AF4->setupIcon;
        *(u16 *)((u8 *)icon + 4) = (*(u16 *)((u8 *)icon + 4) & ~0xc00) | 0xc00;
        break;
    }

    data_02253AF4->vblankTask = sub_0224cd08(1, data_0223CAEC, 0, 0x6e);
    data_02253AF4->task = sub_0224cd08(0, data_0223C520, 0, 0x78);

    sub_0223d8d0();
    sub_0223ca04();
    sub_02233b00(data_0223E5C4);
}
