/* Merged source file: ov06 0x0228BBBC-0x0228C790, 15 functions, with the file's own data.
 * Written by hand from src/ov06/func_<ADDR>.c; functions and data are in ROM order.
 *   .text   0x0228BBBC-0x0228C790
 *   .rodata 0x02297E3C-0x02297E64   sPositions, then the title array of the last function
 *   .data   0x02298248-0x0229839C   sButtons, sButtonScript
 *   .bss    0x02298AE4-0x02298AE8   sPanelTask
 * The panel shows one Digimon (name, level, seven stats, picture) with buttons for paging, tabs and leaving. */
#include "types.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"

/* one button: picture, place, palette (relative to the panel's), ..., first frame */
typedef struct {
    u16 image;
    s16 x;
    s16 y;
    u8 d;
    u8 e;
    u8 f;
    u8 g;
    s16 h;
    s16 i;
    u16 padE;
} Button;

typedef struct Panel {
    void (*update)(void);
    u8 pad4[0xc];
    void (*end)(void);
    u8 pad14[8];
    s32 busy;               /* 0x1c */
    s32 active;             /* 0x20 */
    u32 flags;              /* 0x24: 1 = bottom screen, 2/4/8/0x10 = without a kind of button */
    u8 priority;            /* 0x28 */
    s8 textLayer;           /* 0x29: ldrsb for 0204E82C, ldrb for 0204A8E0 and 0204A984, here and in the next */
    s8 frameLayer;          /* 0x2a */
    u8 pad2b;
    s32 page;               /* 0x2c */
    s32 pages;              /* 0x30 */
    u8 frame[0x18];         /* 0x34 */
    s32 buttons;            /* 0x4c */
    s32 input;              /* 0x50 */
    s32 tab;                /* 0x54 */
    void *digimon;          /* 0x58 */
    void *bonus1;           /* 0x5c */
    void *bonus2;           /* 0x60 */
    s32 picture;            /* 0x64 */
    u8 pad68[0xa8];
} Panel;

Panel *func_ov06_0228BBBC(void);
void func_ov06_0228BDA8(Panel *o);
void func_ov06_0228BEB4(Panel *o);
void func_ov06_0228BF60(Panel *o);
void func_ov06_0228BFA8(void);
void func_ov06_0228BFF8(void);
void func_ov06_0228C278(Panel *o);

/* text blocks: stat names, stat values, level, level and maximum, name, tab buttons (touch) */
static const Box8 sPositions[6] = {
    { 0x0f, 0x05, 0x08, 0x02 },
    { 0x17, 0x05, 0x06, 0x02 },
    { 0x04, 0x0d, 0x03, 0x02 },
    { 0x03, 0x11, 0x05, 0x02 },
    { 0x01, 0x01, 0x09, 0x02 },
    { 0x0f, 0x05, 0x0e, 0x02 },
};

static Button sButtons[6] = {
    { 0x16e, 0x10, 0xc0, 4, 0, 0, 0, 0, -1, 0 },
    { 0x16f, 0x38, 0xc0, 4, 0, 0, 0, 0, -1, 0 },
    { 0x163, 0x02, 0x38, 2, 0, 0, 0, 0, -1, 0 },
    { 0x163, 0xee, 0x38, 2, 0, 0, 0, 1, -1, 0 },
    { 0x15f, 0x78, 0x28, 3, 0, 0, 0, 0, -1, 0 },
    { 0x15f, 0xe8, 0x28, 3, 0, 0, 0, 2, -1, 0 },
};

/* button groups: 0-3 = shown at the start, 10-16 = the two tab marks at one of the seven stats */
static u16 sButtonScript[122] = {
    1, 0,  3, 2, 0,  3, 3, 0,  2,
    1, 1,  3, 0, 0,  2,
    1, 2,  3, 1, 0,  2,
    1, 3,  3, 4, 0,  3, 5, 0,  2,
    1, 10,  5, 4, 0x28, 1, 0,  5, 5, 0x28, 1, 0,  2,
    1, 11,  5, 4, 0x38, 1, 0,  5, 5, 0x38, 1, 0,  2,
    1, 12,  5, 4, 0x48, 1, 0,  5, 5, 0x48, 1, 0,  2,
    1, 13,  5, 4, 0x58, 1, 0,  5, 5, 0x58, 1, 0,  2,
    1, 14,  5, 4, 0x68, 1, 0,  5, 5, 0x68, 1, 0,  2,
    1, 15,  5, 4, 0x78, 1, 0,  5, 5, 0x78, 1, 0,  2,
    1, 16,  5, 4, 0x88, 1, 0,  5, 5, 0x88, 1, 0,  2,
    0,
};

static s32 sPanelTask = 0;

Panel *func_ov06_0228BBBC(void)
{
    if (sPanelTask != 0) {
        return sub_02082478(sPanelTask);
    }
    return NULL;
}

void func_ov06_0228BBE0(u32 flags, u8 priority)
{
    Panel *o = sub_02082320(func_ov06_0228BFF8, sizeof(Panel));
    o->end = func_ov06_0228BFA8;
    o->update = func_ov06_0228BFF8;
    o->flags = flags;
    o->priority = priority;
    if ((o->flags & 1) != 0) {
        sub_0204e864(&o->textLayer, &o->frameLayer);
    } else {
        sub_0204e880(&o->textLayer, &o->frameLayer);
    }
    o->digimon = NULL;
    o->bonus1 = NULL;
    o->bonus2 = NULL;
    o->picture = -1;
    o->page = 0;
    o->pages = 0;
    func_ov06_0228BF60(o);
    sPanelTask = sub_020824b8(o);
}

void func_ov06_0228BC7C(void *digimon, void *bonus1, void *bonus2)
{
    Panel *o = func_ov06_0228BBBC();
    if (o->digimon == digimon && o->bonus1 == bonus1 && o->bonus2 == bonus2) {
        return;
    }
    o->digimon = digimon;
    o->bonus1 = bonus1;
    o->bonus2 = bonus2;
    func_ov06_0228C278(o);
}

void func_ov06_0228BCC0(s32 page, s32 pages)
{
    Panel *o = func_ov06_0228BBBC();
    o->page = page;
    o->pages = pages;
}

s32 func_ov06_0228BCDC(void)
{
    return func_ov06_0228BBBC()->tab;
}

void func_ov06_0228BCEC(void)
{
    Panel *o;
    if (sPanelTask == 0) {
        return;
    }
    o = sub_02082478(sPanelTask);
    if (o->picture >= 0) {
        sub_020d0f7c((o->flags & 1) != 0, o->picture);
        o->picture = -1;
    }
    func_ov06_0228BEB4(o);
    sub_020823e8(sPanelTask);
}

s32 func_ov06_0228BD4C(void)
{
    return sPanelTask == 0;
}

s32 func_ov06_0228BD68(void)
{
    return func_ov06_0228BBBC()->input;
}

void func_ov06_0228BD78(s32 k)
{
    Panel *o = func_ov06_0228BBBC();
    switch (k) {
    case 0x64:
        o->active = 0;
        break;
    case 0x65:
        o->active = 1;
        break;
    }
}

void func_ov06_0228BDA8(Panel *o)
{
    typedef enum { TOP, BOTTOM } Screen;
    Screen screen;

    sub_020d13f8((o->flags & 1) != 0, o->frame, 0x97, o->frameLayer, o->priority + 8);
    o->buttons = -1;
    sButtons[0].image = 0x16e;
    if (o->flags & 0x20) {
        sButtons[0].image = 0x170;
    }
    if (o->flags & 1) {
        screen = TOP;
    } else {
        screen = BOTTOM;
    }
    o->buttons = sub_020cf314(sButtons, 6, o->priority, screen);
    sub_020cf668(o->buttons, sButtonScript);
    if (!(o->flags & 2)) {
        sub_020cf7c0(o->buttons, 1);
    }
    if (!(o->flags & 4)) {
        sub_020cf7c0(o->buttons, 2);
    }
    if (!(o->flags & 8)) {
        sub_020cf7c0(o->buttons, 0);
    }
    if (o->flags & 0x10) {
        return;
    }
    sub_020cf7c0(o->buttons, 3);
}

void func_ov06_0228BEB4(Panel *o)
{
    if (o->buttons < 0) {
        return;
    }
    sub_020cf6bc(o->buttons);
    o->buttons = -1;
    sub_0207f990(o->frame);
    if ((o->flags & 1) != 0) {
        sub_0204a8e0((u8)o->textLayer, 0, 0, 0x20, 0x18, 0);
        sub_0204a8e0((u8)o->frameLayer, 0, 0, 0x20, 0x18, 0);
    } else {
        sub_0204a984((u8)o->textLayer, 0, 0, 0x20, 0x18, 0);
        sub_0204a984((u8)o->frameLayer, 0, 0, 0x20, 0x18, 0);
    }
}

void func_ov06_0228BF60(Panel *o)
{
    if (o->flags & 1) {
        sub_0204e82c(o->textLayer, o->frameLayer);
    } else {
        sub_0204e848(o->textLayer, o->frameLayer);
    }
    o->busy = 0;
    o->active = 1;
    o->tab = 0;
    func_ov06_0228BDA8(o);
}

void func_ov06_0228BFA8(void)
{
    Panel *o = sub_0208245c();
    if (o->picture >= 0) {
        sub_020d0f7c((o->flags & 1) != 0, o->picture);
        o->picture = -1;
    }
    func_ov06_0228BEB4(o);
    sPanelTask = 0;
}

void func_ov06_0228BFF8(void)
{
    Panel *o = func_ov06_0228BBBC();
    s32 s;
    s32 r;
    s32 d;

    o->input = 0;
    if (o->active == 0) {
        return;
    }
    if (o->busy != 0) {
        return;
    }
    if (sub_0208113c() != 0) {
        if (sub_020cc8e4((o->flags & 1) == 0) != 0 && sub_0208114c() != 0) {
            s32 x = sub_0208118c();
            switch (sub_020cfb40(o->buttons, -1, x, sub_0208119c())) {
            case 0:
                o->input = 3;
                break;
            case 1:
                o->input = 4;
                break;
            case 2:
                o->input = 1;
                break;
            case 3:
                o->input = 2;
                break;
            }
        }
    } else {
        if (sub_02080abc() & 0x20) {
            o->input = 1;
        }
        if (sub_02080abc() & 0x10) {
            o->input = 2;
        }
        if (sub_02080abc() & 1) {
            o->input = 4;
        }
        if (sub_02080abc() & 2) {
            o->input = 3;
        }
    }
    if ((o->flags & 8) == 0 && (u32)(o->input - 1) <= 1) {
        o->input = 0;
    }
    if ((o->flags & 4) == 0 && o->input == 4) {
        o->input = 0;
    }
    if ((o->flags & 2) == 0 && o->input == 3) {
        o->input = 0;
    }
    if ((o->flags & 0x10) == 0) {
        return;
    }
    s = o->tab;
    if (sub_0208113c() != 0) {
        s32 x = sub_0208118c();
        s32 y = sub_0208119c();
        r = sub_020ccd2c(sPositions[5], 7, x, y);
        if (r != -1 && r != o->tab) {
            s = 0;
            s += r;
        }
    } else {
        d = 0;
        if (sub_020ccbdc(0x40, o->tab == 0) != 0) {
            d = -1;
        }
        if (sub_020ccbdc(0x80, o->tab == 6) != 0) {
            d = 1;
        }
        if (d != 0) {
            s = (o->tab + 7 + d) % 7;
        }
    }
    if (s == o->tab) {
        return;
    }
    o->tab = s;
    sub_020cf7c0(o->buttons, s + 10);
    sub_0204bfa4(0);
}

void func_ov06_0228C278(Panel *o)
{
    s32 bottom;
    s32 value4;
    s32 value5;
    s32 value6;
    s32 mode;
    s32 line;
    s32 i;
    s32 msg;
    s32 num;
    s32 a;
    s32 b;
    u16 *buf;
    u16 *p;

    bottom = (o->flags & 1) ? 1 : 0;
    if (bottom) {
        mode = 0;
        sub_0204a8e0((u8)o->textLayer, 0, 0, 0x20, 0x18, 0);
    } else {
        mode = 1;
        sub_0204a984((u8)o->textLayer, 0, 0, 0x20, 0x18, 0);
    }
    mode |= 2;
    if (o->picture >= 0) {
        sub_020d0f7c(bottom, o->picture);
        o->picture = -1;
    }
    if (o->digimon != 0) {
        u16 title[7] = { 0xea, 0xeb, 0xec, 0xed, 0xee, 0xef, 0xf0 };
        u16 text[8];
        u16 left[8];
        u16 right[8];
        Box8 pos;

        line = sub_020d2b48(title, 7, mode & ~2, sPositions[0], 0);

        pos = sPositions[1];
        value4 = sub_020cdf4c(o->digimon, o->bonus2);
        buf = sub_0204a05c(0x20);
        value5 = sub_020ce180(o->digimon, o->bonus1, o->bonus2, buf);
        value6 = sub_020ce3c0(o->digimon, o->bonus2, buf);
        sub_0203dbac(0, 1, 1);
        mode |= 8;
        for (i = 0; i < 7; i++) {
            num = -1;
            switch (i) {
            case 0:
                sub_0203dbac(0, sub_020cd5f4(o->digimon), 1);
                msg = 0xf1;
                break;
            case 1:
                sub_0203dbac(7, sub_020cdad8(o->digimon), 1);
                msg = 0xf2;
                break;
            case 2:
                sub_0203dbac(0, sub_020cd5a0(o->digimon), 2);
                msg = 0xf7;
                break;
            case 3:
                sub_0203dbac(0, sub_020cd524(o->digimon), 2);
                msg = 0xf7;
                break;
            case 4:
                sub_0203dbac(0, value4, 5);
                msg = 0xf5;
                break;
            case 5:
                sub_0203dbac(0, value5, 3);
                msg = 0xf6;
                break;
            case 6:
                num = value6;
                break;
            }
            if (num >= 0) {
                p = sub_0203da18(num, text, 0);
                *p = 0xffff;
                line = sub_020d2c94(text, mode, pos, line);
            } else {
                line = sub_020d2c94(sub_0203c5e8(sub_0203deb4(msg)), mode, pos, line);
            }
            pos.y += pos.h;
        }
        mode &= ~8;

        line = sub_020d2c94(sub_020cd308(o->digimon), (mode | 4) & ~2, sPositions[4], line);

        a = sub_020cd5f4(o->digimon);
        b = sub_020cd5dc(o->digimon);
        p = sub_0203d86c(a, 1, left, 0);
        *p++ = 0xb;
        p = sub_0203d86c(b, 1, p, 0);
        *p = 0xffff;
        line = sub_020d2c94(left, mode, sPositions[2], line);

        a = sub_020cda84(o->digimon, o->bonus2);
        b = sub_020cda6c(o->digimon);
        p = sub_0203d86c(a, 2, right, 0);
        *p++ = 0xb;
        p = sub_0203d86c(b, 2, p, 0);
        *p = 0xffff;
        sub_020d2c94(right, mode, sPositions[3], line);

        o->picture = sub_020d0f38(bottom, sub_020ccfbc(sub_020cd588(o->digimon)), 0xc, 0x1c, 0, 0);
        sub_020d10c4(bottom, o->picture, 1);
        sub_020d10a0(bottom, o->picture, 1);
    }
}
