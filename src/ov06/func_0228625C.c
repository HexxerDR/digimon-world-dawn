#include "types.h"

typedef struct Work0228625C {
    u8 pad0[0x1C];
    s32 state;          /* 0x1C */
    u8 pad20[4];
    s32 slot;           /* 0x24 */
    u8 pad28[4];
    u8 palBase;         /* 0x2C */
    u8 resBase;         /* 0x2D */
    u8 pad2E[2];
    u8 winLeft;         /* 0x30 */
    u8 winRight;        /* 0x31 */
    s8 font;            /* 0x32 */
    u8 pad33;
    void *party;        /* 0x34 */
} Work0228625C;

typedef struct Window0228625C {
    u8 pad0[2];
    s8 layer;           /* 0x02 */
    u8 pad3[5];
    u16 unk8;           /* 0x08 */
    u8 padA[4];
    s16 x;              /* 0x0E: tiles */
    s16 y;              /* 0x10 */
    u8 pad12[0x1C];
    u8 sprites[9];      /* 0x2E */
} Window0228625C;

typedef struct WindowParam0228625C {
    s16 unk0;           /* 0x00 */
    s32 x;              /* 0x04 */
    s32 y;              /* 0x08 */
    s8 font;            /* 0x0C */
    s32 w;              /* 0x10 */
    s32 h;              /* 0x14 */
    s32 unk18;          /* 0x18 */
    s32 unk1C;          /* 0x1C */
    s16 unk20;          /* 0x20 */
    s16 unk22;          /* 0x22 */
    s16 unk24;          /* 0x24 */
    u16 unk26;          /* 0x26 */
    u16 unk28;          /* 0x28 */
    s32 unk2C;          /* 0x2C */
} WindowParam0228625C;

typedef struct PanelParam0228625C {
    u8 bg;              /* 0x00 */
    u8 pad1;
    s16 x;              /* 0x02 */
    s16 y;              /* 0x04 */
    s16 w;              /* 0x06 */
    s16 h;              /* 0x08 */
    u8 padA[2];
    void *mon;          /* 0x0C */
    u16 palFrame;       /* 0x10 */
    u16 palIcon;        /* 0x12 */
    u16 palMon;         /* 0x14 */
    u16 palGauge;       /* 0x16 */
    u16 unk18[5];       /* 0x18 */
    s16 priority;       /* 0x22 */
    s16 objX;           /* 0x24 */
    s16 objY;           /* 0x26 */
    u16 unk28;          /* 0x28 */
    u16 flags;          /* 0x2A */
    u8 showStats;       /* 0x2C */
} PanelParam0228625C;

Work0228625C *sub_0208245c(void);
s8 sub_0204e8d4(s32 a, s32 b, u8 c);
void sub_02067828(void);
s32 sub_02069dc0(s32 a);
s8 sub_0204f510(WindowParam0228625C *param);
Window0228625C *sub_0204fbdc(u8 win);
void *sub_020cdc34(void *list, s32 idx);
void sub_02069768(s16 idx, PanelParam0228625C *param);
u8 sub_0202e4a0(s32 res, s16 x, s16 y, s32 pal, s32 a, s32 b, s32 c, s32 d);
void sub_02286834(s32 slot);
void sub_022867b8(void);
extern u8 g_02135a50[];

void func_ov06_0228625C(void)
{
    Work0228625C *work = sub_0208245c();

    switch (work->state) {
    case 0:
        work->font = sub_0204e8d4(0x9b, -1, work->palBase);
        sub_02067828();
        work->state = 200;
        break;
    case 200: {
        PanelParam0228625C panel;
        WindowParam0228625C win;
        Window0228625C *window;

        win.x = 0;
        win.y = 5;
        win.w = 0xf;
        win.h = 0x15;
        win.unk18 = 0x10;
        win.unk1C = 0x12;
        win.unk24 = sub_02069dc0(0) + 0x40;
        win.unk0 = 0;
        win.font = work->font;
        win.unk20 = 0;
        win.unk22 = 0;
        win.unk26 = 0xffff;
        win.unk28 = 0xffff;
        win.unk2C = 0;
        work->winLeft = sub_0204f510(&win);
        win.x += 0x10;
        win.w = 0x10;
        work->winRight = sub_0204f510(&win);

        window = sub_0204fbdc(work->winLeft);
        panel.bg = work->winLeft;
        panel.x = 2;
        panel.y = 6;
        panel.w = 2;
        panel.h = 2;
        panel.mon = sub_020cdc34(work->party, work->slot);
        panel.palFrame = work->resBase;
        panel.palIcon = work->resBase + 1;
        panel.palMon = work->resBase + 2;
        panel.palGauge = work->palBase + 4;
        panel.priority = 0;
        panel.unk18[0] = 0;
        panel.unk18[1] = 0;
        panel.unk18[2] = 0;
        panel.unk18[3] = 0;
        panel.unk18[4] = 0;
        panel.objX = window->layer;
        panel.objY = window->unk8;
        panel.unk28 = 2;
        panel.flags = 0;
        panel.showStats = 1;
        sub_02069768(0, &panel);

        window = sub_0204fbdc(work->winRight);
        panel.bg = work->winRight;
        panel.x = 1;
        panel.y = 6;
        panel.w = 1;
        panel.h = 2;
        panel.mon = sub_020cdc34(g_02135a50, work->slot);
        panel.palFrame = work->resBase;
        panel.palIcon = work->resBase + 1;
        panel.palMon = work->resBase + 2;
        panel.palGauge = work->palBase + 4;
        panel.unk18[0] = 0;
        panel.unk18[1] = 0;
        panel.unk18[2] = 0;
        panel.unk18[3] = 0;
        panel.unk18[4] = 0;
        panel.priority = 0;
        panel.objX = window->layer;
        panel.objY = window->unk8;
        panel.unk28 = 2;
        panel.flags = 0;
        panel.showStats = 1;
        sub_02069768(1, &panel);

        window->sprites[0] = sub_0202e4a0(0x167, (window->x - 1) * 8, (window->y + 8) * 8, 9, 0, 0, 0, 0);
        window->sprites[1] = sub_0202e4a0(0x166, (window->x + 9) * 8, (window->y + 6) * 8 + 0xfe, 9, 0, 0, 0, 0);
        window->sprites[2] = sub_0202e4a0(0x166, (window->x + 9) * 8, (window->y + 8) * 8 + 0xfe, 9, 0, 0, 0, 0);
        window->sprites[3] = sub_0202e4a0(0x166, (window->x + 9) * 8, (window->y + 10) * 8 + 0xfe, 9, 0, 0, 0, 0);
        window->sprites[4] = sub_0202e4a0(0x166, (window->x + 9) * 8, (window->y + 12) * 8 + 0xfe, 9, 0, 0, 0, 0);
        window->sprites[5] = sub_0202e4a0(0x166, (window->x + 9) * 8, (window->y + 14) * 8 + 0xfe, 9, 0, 0, 0, 0);
        window->sprites[6] = sub_0202e4a0(0x166, window->x * 8, window->y * 8 + 0x100, 9, 0, 0, 0, 0);
        window->sprites[7] = sub_0202e4a0(0x166, window->x * 8, window->y * 8 + 0x100, 9, 0, 0, 0, 0);
        window->sprites[8] = sub_0202e4a0(0x166, window->x * 8, window->y * 8 + 0x100, 9, 0, 0, 0, 0);
        work->state++;
        break;
    }
    case 201:
        sub_02286834(work->slot);
        work->state = 300;
        break;
    case 300:
        break;
    case 10000:
        sub_022867b8();
        break;
    }
}