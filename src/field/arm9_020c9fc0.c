/* arm9 0x020C9FC0-0x020CB754, 16 functions: the map on which the player chooses a destination.
 * Written by hand from src\arm9\func_<ADDR>.c; functions are in ROM order.
 *   .rodata 0x0211BDB4-0x0211C03C, .data 0x0212CDCC-0x0212CE80, .bss 0x021F7C20-0x021F7C24 */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_game_h.h"
#include "shared/arm9_game_i.h"
#include "shared/globals_d.h"
#include "shared/structs_e.h"
#include "shared/structs_h.h"
#include "shared/arm9_tables.h"

#define PLACES 21

/* one place on the map, 0x18 bytes */
typedef struct {
    s16 x;                  /* in tiles */
    s16 y;
    u8 species;             /* 0x04: bit n = species n of 020CCE24 lives there */
    u8 pad5;
    s16 picture;            /* 0x06 */
    s16 name;               /* 0x08: text of 020F0DAC */
    s16 flagOpen;           /* 0x0a: numbers of 0202EAFC */
    s16 flagVisited;        /* 0x0c */
    s16 unkE;
    s16 unk10;              /* 0x10: 020CB6BC */
    s16 unk12;
    s16 unk14;
    s16 unk16;
} MapPlace;

/* texts for 0203D714 */
typedef struct {
    u32 offset[4];
    u16 text[0x40];
} MapTexts;

typedef struct {
    s8 graphic;             /* -1 = none */
    u8 id;                  /* 0xff = none */
} PanelWindow;

/* the upper screen: name, picture and species of the place under the cursor */
typedef struct {
    s32 picture;            /* 0x00: sprite or -1 */
    s16 place;              /* 0x04 */
    s16 shown;              /* 0x06 */
    u8 species;             /* 0x08 */
    u8 isNew;               /* 0x09 */
    u8 pada[2];
    PanelWindow windows[2]; /* 0x0c */
    s32 sprites;            /* 0x10: list of 020CF314 */
} MapPanel;

typedef struct {
    s16 x;
    s16 y;
} Pos16;

/* the lower screen, 0xa0 bytes */
typedef struct {
    s16 scroll;             /* 0x00 */
    s16 scrollMin;          /* 0x02 */
    s16 scrollMax;          /* 0x04 */
    u8 pad6[2];
    s32 nodeObj[PLACES];    /* 0x08: sprites */
    u8 nodeOn[PLACES];      /* 0x5c */
    u8 pad71[3];
    s32 cursorObj;          /* 0x74 */
    Pos16 cursor;           /* 0x78 */
    s32 arrowObj[2];        /* 0x7c */
    s32 markObj[2];         /* 0x84 */
    s32 waitObj;            /* 0x8c */
    s32 goalObj;            /* 0x90 */
    s16 goal;               /* 0x94 */
    s16 hover;              /* 0x96: place under the cursor, -1 = none */
    s16 snapped;            /* 0x98 */
    s16 moveTo;             /* 0x9a */
    s32 silent;             /* 0x9c */
} MapView;

typedef struct {
    void (*update)(void);
    u8 pad4[0xc];
    void (*end)(void);      /* 0x10 */
    u8 pad14[8];
    s32 step;               /* 0x1c */
    s32 goal;               /* 0x20 */
    MapPanel panel;         /* 0x24 */
    MapView view;           /* 0x38 */
} MapTask;

/* generated from the ROM: "choose your destination", "return to ... Dawn?" and so on in the game's letters */
static const MapTexts data_0211BDB4 = {
    { 16, 64, 90, 112 },
    {
        34, 65, 72, 72, 76, 62, 0, 82, 72, 78, 75, 0, 61, 62, 76, 77, 66, 71, 58, 77, 66, 72, 71, 0xffff,
        49, 62, 77, 78, 75, 71, 0, 77, 72, 0, 0xfff0, 20, 0xffff,
        44, 72, 79, 62, 0, 77, 72, 0, 0xfff0, 20, 0xffff,
        50, 73, 62, 60, 66, 62, 76, 0, 69, 66, 79, 66, 71, 64, 0xffff
    }
};

/* aligned(4) as in src (020CA5F8, 020CA918, 020CAEAC, 020CB628): the ROM enters every loop of these functions with a jump to
 * its test (020CB628+0x14, 020CA918+0x18) and keeps the offset of the field out of the literal (020CB73C+0x8, +0xc) */
static const MapPlace data_0211BE44[PLACES] __attribute__((aligned(4))) = {
    { 32, 6, 85, 0, 402, 0, 3250, 3271, 3292, 248, 19, 306, 0 },
    { 34, 6, 170, 0, 403, 1, 3251, 3272, 3293, 306, 1, 270, 19 },
    { 23, 4, 255, 0, 404, 2, 3252, 3273, 3294, 283, 3, 283, 3 },
    { 30, 18, 171, 0, 405, 3, 3253, 3274, 3295, 306, 0, 306, 0 },
    { 23, 20, 96, 0, 407, 4, 3254, 3275, 3296, 323, 0, 323, 0 },
    { 43, 4, 63, 0, 420, 5, 3255, 3276, 3297, 454, 2, 462, 2 },
    { 36, 19, 171, 0, 422, 6, 3256, 3277, 3298, 485, 1, 485, 1 },
    { 39, 11, 60, 0, 406, 7, 3257, 3278, 3299, 314, 4, 318, 0 },
    { 49, 13, 42, 0, 410, 8, 3258, 3279, 3300, 347, 0, 347, 0 },
    { 25, 11, 157, 0, 409, 9, 3259, 3280, 3301, 339, 0, 339, 0 },
    { 21, 15, 136, 0, 408, 10, 3260, 3281, 3302, 331, 0, 333, 0 },
    { 16, 19, 21, 0, 413, 11, 3261, 3282, 3303, 377, 0, 377, 0 },
    { 44, 16, 221, 0, 412, 12, 3262, 3283, 3304, 367, 0, 367, 0 },
    { 42, 20, 194, 0, 411, 13, 3263, 3284, 3305, 358, 0, 358, 0 },
    { 50, 19, 38, 0, 414, 14, 3264, 3285, 3306, 388, 0, 388, 0 },
    { 59, 13, 253, 0, 418, 15, 3265, 3286, 3307, 418, 0, 418, 0 },
    { 9, 5, 21, 0, 417, 16, 3266, 3287, 3308, 431, 2, 431, 2 },
    { 6, 19, 109, 0, 415, 17, 3267, 3288, 3309, 399, 0, 403, 0 },
    { 10, 16, 64, 0, 416, 18, 3268, 3289, 3310, 411, 0, 411, 0 },
    { 57, 20, 6, 0, 419, 19, 3269, 3290, 3311, 441, 0, 441, 0 },
    { 57, 5, 255, 0, 421, 20, 3270, 3291, 3312, 468, 4, 468, 4 }
};

static s32 data_0212CDCC = -1;                  /* the place that was chosen, -1 = none */

/* aligned(4) as in src: 020CA41C+0x18 enters its loop with a jump to the test, +0xf0 works out 0 + 0x40 at run time */
static SpriteEntry data_0212CDD0[11] __attribute__((aligned(4))) = {
    { 444, 0, 0, 2, 0, 1, 0, 0, -1, 0 },
    { 445, 128, 96, 3, 0, 0, 0, 0, -1, 0 },
    { 400, 184, 104, 0, 0, 3, 0, 0, -1, 0 },
    { 147, 34, 106, 1, 0, 2, 0, 8, -1, 0 },
    { 147, 54, 106, 1, 0, 2, 0, 8, -1, 0 },
    { 147, 74, 106, 1, 0, 2, 0, 8, -1, 0 },
    { 147, 94, 106, 1, 0, 2, 0, 8, -1, 0 },
    { 147, 50, 122, 1, 0, 2, 0, 8, -1, 0 },
    { 147, 70, 122, 1, 0, 2, 0, 8, -1, 0 },
    { 147, 90, 122, 1, 0, 2, 0, 8, -1, 0 },
    { 147, 110, 122, 1, 0, 2, 0, 8, -1, 0 }
};

static s32 data_021F7C20;                       /* number of the task, 0 = none */

void func_arm9_020CA028(void);
void func_arm9_020CA054(void);
void func_arm9_020CA114(void);
void func_arm9_020CA154(void);
void func_arm9_020CA41C(MapPanel *o);
void func_arm9_020CA5F8(MapPanel *o);
void func_arm9_020CA88C(MapPanel *o);
void func_arm9_020CA918(MapView *self, s32 p);
s32 func_arm9_020CAEAC(MapView *map);
void func_arm9_020CB4FC(MapView *p);
s32 func_arm9_020CB5E0(s32 a, s32 b, s32 c);
s16 func_arm9_020CB628(MapView *o, s16 x, s16 y);

/* 0x020C9FC0 */
void func_arm9_020C9FC0(s32 a0) {
    MapTask *p = sub_02082320(func_arm9_020CA028, 0x400);
    data_021F7C20 = sub_020824b8(p);
    data_0212CDCC = -1;
    p->goal = a0;
}

/* 0x020CA004 */
s32 func_arm9_020CA004(void) {
    if (data_021F7C20 != 0) {
        return -1;
    }
    return data_0212CDCC;
}

/* 0x020CA028 */
void func_arm9_020CA028(void)
{
    MapTask *o = sub_0208245c();
    func_arm9_020CA054();
    o->end = func_arm9_020CA114;
    o->update = func_arm9_020CA154;
}

/* 0x020CA054 */
void func_arm9_020CA054(void)
{
    sub_0208245c();
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
    sub_02049d94(3, 2, 1, 0);
    sub_0204e82c(2, 1);
    sub_0204b6bc(0, 1, 1, 1, 1);
    sub_0204e848(0, 1);
    sub_0204b738(1, 0, 1, 1, 1);
    sub_0204b464();
    sub_0204ef08(2, -1, 0xe);
    sub_0204ef08(0, -1, 0xf);
    sub_0204edbc(2, -1, 0xf);
}

/* 0x020CA114 */
void func_arm9_020CA114(void)
{
    sub_0208245c();
    sub_0204b464();
    sub_0204f25c(2);
    sub_0204f25c(0);
    sub_0204f208(2);
    sub_0202de5c();
    sub_0202de40();
    data_021F7C20 = 0;
}

/* 0x020CA154. The text and the place are variables of their own: in the ROM the constant 4 of the call of 0202C1EC stands in ip (+0x184)
 * and not in r5, so r5 is free there; one variable for all of it would hold r5 through the function */
void func_arm9_020CA154(void)
{
    MapTask *o;
    s32 r;
    s32 text;
    s32 place;

    o = sub_0208245c();
    switch (o->step) {
    case 0:
        sub_020d2ee8(6, 0, 0);
        func_arm9_020CA41C(&o->panel);
        func_arm9_020CA918(&o->view, o->goal);
        sub_0204becc(0x23);
        sub_020cc960(1, 0, 1);
        sub_020cc960(0, 0, 1);
        o->step = 5;
        break;
    case 5:
        func_arm9_020CAEAC(&o->view);
        if (sub_020ccba0(1) == 1) return;
        if (sub_020ccba0(0) != 1) {
            o->step = 10;
        }
        break;
    case 10:
        r = func_arm9_020CAEAC(&o->view);
        o->panel.place = o->view.hover;
        func_arm9_020CA5F8(&o->panel);
        if (r == 1) {
            o->step = 20;
        }
        break;
    case 20:
        text = 2;
        switch (o->view.hover) {
        case 0:
            text = 1;
            break;
        case 1:
            text = 1;
            break;
        }
        sub_0203db5c();
        if (o->view.hover >= 0 && o->view.hover < 0x15) {
            sub_0203db84(0, sub_0203de9c(o->view.hover));
        }
        sub_0202c1ec(sub_0203d714(&data_0211BDB4, text), 1, 13, 3, 4);
        o->step = 30;
        break;
    case 30:
        if (sub_0202cbf8() != 0) return;
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) return;
        sub_0202cb34();
        if (r == 0) {
            o->step = 40;
        } else {
            o->step = 10;
        }
        break;
    case 40:
        sub_020cca80(1, 0, 1);
        sub_020cca80(0, 0, 1);
        o->step = 50;
        break;
    case 50:
        if (sub_020ccba0(1) == 1) return;
        if (sub_020ccba0(0) == 1) return;
        sub_0204bf00();
        sub_020d2f58();
        o->step = 60;
        break;
    case 60:
        if (sub_0204bf88() != -1) return;
        if (sub_020d2f78() != 1) return;
        place = o->view.hover;
        func_arm9_020CA88C(&o->panel);
        func_arm9_020CB4FC(&o->view);
        sub_0202ea00(data_0211BE44[place].flagVisited);
        data_0212CDCC = place;
        sub_020823e8(data_021F7C20);
        break;
    }
}

/* 0x020CA41C */
void func_arm9_020CA41C(MapPanel *o)
{
    WindowDesc a;
    WindowDesc b;
    s32 i;
    s32 x;
    u16 *t;

    for (i = 0; i < 2; i++) {
        o->windows[i].id = 0xff;
        o->windows[i].graphic = -1;
    }
    o->sprites = -1;
    x = 0;
    o->windows[0].graphic = sub_0204e95c(0x10c, -1, 1);
    a.unk0 = 1;
    a.unk4 = 0;
    a.unk8 = 0;
    a.unkC = o->windows[0].graphic;
    a.unk10 = 0;
    a.unk14 = 0;
    a.unk18 = 0x20;
    a.unk1C = 0x18;
    a.unk20 = 0;
    a.unk22 = 0;
    a.unk24 = 0x52;
    a.unk26 = 0xffff;
    a.unk28 = 0xffff;
    a.unk2C = 0;
    o->windows[0].id = sub_0204f510(&a);
    t = sub_0203d714(&data_0211BDB4, 0);
    sub_02051724(o->windows[0].id, 0, 0x12, 0x20, 2, t, x, 2, 0x84);
    x += 0x40;
    t = sub_0203d714(&data_0211BDB4, 3);
    sub_02051724(o->windows[0].id, 7, 9, 9, 2, t, x, 2, 0x84);
    o->sprites = sub_020cf314(data_0212CDD0, 0xb, 0, 1);
    sub_020cfd94(o->sprites, 2);
    o->windows[1].graphic = -1;
    b.unk0 = 5;
    b.unk4 = 1;
    b.unk8 = 6;
    b.unkC = 0;
    b.unk10 = 1;
    b.unk14 = 6;
    b.unk18 = 0xe;
    b.unk1C = 2;
    b.unk20 = 0;
    b.unk22 = 0;
    b.unk24 = 0x1c;
    b.unk26 = 0xffff;
    b.unk28 = 0xffff;
    b.unk2C = 0;
    o->windows[1].id = sub_0204f510(&b);
    o->picture = -1;
    o->isNew = 0;
    o->place = -1;
    o->shown = -2;
}

/* 0x020CA5F8 */
void func_arm9_020CA5F8(MapPanel *o)
{
    s32 i;
    s16 k;
    s32 s;
    s32 t;
    u16 *p;
    const MapPlace *e;
    const MapPlace *e2;

    if (sub_020ccba0(0) == 1 || o->shown == o->place) {
        return;
    }
    if (o->place < 0 || o->place >= 0x15) {
        o->place = -1;
    }
    k = o->place;
    e = &data_0211BE44[k];
    if (sub_0202eafc(e->flagVisited) != 0) {
        o->isNew = 0;
    } else {
        o->isNew = 1;
    }
    if (o->place >= 0 && o->place < 0x15) {
        e = &data_0211BE44[o->place];
        o->species = e->species;
    }
    if (o->place == -1) {
        sub_020cfd94(o->sprites, 2);
        for (i = 0; i < 8; i++) {
            sub_020cfc44(o->sprites, i + 3, sub_020cce24(-1), -1);
        }
        sub_0204fe74(o->windows[1].id, -1, -1, -1, -1, 0xffff);
        sub_0204ff40(o->windows[1].id);
        if (o->picture >= 0) {
            sub_0207ad14(o->picture);
            o->picture = -1;
        }
    } else {
        if (o->isNew == 0) {
            sub_020cfd94(o->sprites, 2);
        } else {
            sub_020cfd04(o->sprites, 2);
        }
        for (i = 0; i < 8; i++) {
            if (o->species & (1 << i)) {
                sub_020cfc44(o->sprites, i + 3, sub_020cce24(i), -1);
            } else {
                sub_020cfc44(o->sprites, i + 3, sub_020cce24(-1), -1);
            }
        }
        k = o->place;
        e2 = &data_0211BE44[k];
        p = sub_0203d714(&g_020F0DAC, e2->name);
        sub_02051724(o->windows[1].id, 0, 0, 0xe, 2, p, 0, 0, 0x84);
        s = data_0211BE44[o->place].picture;
        if (s != data_0211BE44[o->shown].picture) {
            if (o->picture >= 0) {
                sub_0207ad14(o->picture);
                o->picture = -1;
            }
            if (s >= 0) {
                t = sub_0207aaa8(s, 0x88, 0x38, 0, 0);
                o->picture = t;
                sub_0207c078(t, 0, -1);
                sub_0207d298(o->picture, 0);
                sub_0207d358(o->picture, 4);
            }
        }
    }
    o->shown = o->place;
}

/* 0x020CA88C */
void func_arm9_020CA88C(MapPanel *o)
{
    s32 i;
    if (o->picture >= 0) {
        sub_0207ad14(o->picture);
        o->picture = -1;
    }
    if (o->sprites >= 0) {
        sub_020cf6bc(o->sprites);
        o->sprites = -1;
    }
    for (i = 0; i < 2; i++) {
        if (o->windows[i].id != 0xff) {
            sub_0204f99c(o->windows[i].id);
            o->windows[i].id = 0xff;
        }
        if (o->windows[i].graphic >= 0) {
            sub_0204f384(o->windows[i].graphic);
            o->windows[i].graphic = -1;
        }
    }
}

/* 0x020CA918 */
void func_arm9_020CA918(MapView *self, s32 p)
{
    s32 i;
    s32 minA;
    s32 maxB;
    s32 a3;
    s32 a4;
    s32 sb;

    for (i = 0; i < 21; i++) {
        self->nodeObj[i] = -1;
    }
    self->scroll = 0;
    self->cursorObj = -1;
    self->cursor.x = 0;
    self->cursor.y = 0;
    self->hover = -1;
    self->snapped = -1;
    self->moveTo = -1;
    self->silent = 1;
    for (i = 0; i < 2; i++) {
        self->arrowObj[i] = -1;
    }
    self->goalObj = -1;
    self->goal = -1;
    for (i = 0; i < 2; i++) {
        self->markObj[i] = -1;
    }
    self->waitObj = -1;

    /* the ROM asks for the version both times and stores the same values */
    if (sub_020cc8c4()) {
        self->scroll = -128;
    } else {
        self->scroll = -128;
    }
    if (sub_020cc8c4()) {
        self->scrollMin = -128;
        self->scrollMax = -128;
    } else {
        self->scrollMin = -128;
        self->scrollMax = -128;
    }

    minA = 99999;
    maxB = -minA;
    for (i = 0; i < 21; i++) {
        s16 x = self->scroll + (data_0211BE44[i].x << 3);
        s16 y = data_0211BE44[i].y << 3;

        self->nodeObj[i] = sub_0207a944(0x1b9, x, y, 1, 0);
        sub_0207c034(self->nodeObj[i], 0, -1);
        sub_0207d260(self->nodeObj[i], 3);
        sub_0207d320(self->nodeObj[i], 3);
        self->nodeOn[i] = sub_0202eafc(data_0211BE44[i].flagOpen) != 0;
        if (self->nodeOn[i] == 0) {
            sub_0207c1b4(self->nodeObj[i], 0x40);
        } else {
            sb = data_0211BE44[i].x << 3;
            sub_0207c284(self->nodeObj[i], 0x40);
            if (minA > sb) {
                minA = sb;
            }
            if (sb > maxB) {
                maxB = sb;
            }
        }
    }

    a3 = 0x80;
    a4 = 0x180;
    minA -= 0x20;
    maxB += 0x20;
    if (minA < a3) {
        a3 = minA;
    }
    if (maxB > a4) {
        a4 = maxB;
    }
    a4 -= 0x100;
    if (a4 < a3) {
        a4 = a3;
    }
    self->scrollMin = a4 * -1;
    self->scrollMax = a3 * -1;
    if (self->scrollMin >= 0) {
        self->scrollMin = 0;
    } else if (self->scrollMin <= -256) {
        self->scrollMin = -256;
    }
    if (self->scrollMax >= 0) {
        self->scrollMax = 0;
    } else if (self->scrollMax <= -256) {
        self->scrollMax = -256;
    }

    sub_0204b62c(0, self->scroll * -1, 0);

    if (sub_020cc8c4() != 0) {
        self->cursor.x = data_0211BE44[1].x << 3;
        self->cursor.y = data_0211BE44[1].y << 3;
    } else {
        self->cursor.x = data_0211BE44[0].x << 3;
        self->cursor.y = data_0211BE44[0].y << 3;
    }

    self->cursorObj = sub_0207a944(0x1bb, self->cursor.x + self->scroll, self->cursor.y, 0, 0);
    sub_0207c034(self->cursorObj, 0, -1);
    sub_0207d260(self->cursorObj, 3);
    sub_0207d320(self->cursorObj, 0);
    self->hover = func_arm9_020CB628(self, self->cursor.x + self->scroll, self->cursor.y);

    self->arrowObj[0] = sub_0207a944(0x1b8, 0x10, 0x10, 1, 0);
    sub_0207c034(self->arrowObj[0], 1, -1);
    sub_0207d260(self->arrowObj[0], 3);
    sub_0207d320(self->arrowObj[0], 1);
    sub_0207c1b4(self->arrowObj[0], 0x40);

    self->arrowObj[1] = sub_0207a944(0x1b8, 0xf0, 0x10, 1, 0);
    sub_0207c034(self->arrowObj[1], 3, -1);
    sub_0207d260(self->arrowObj[1], 3);
    sub_0207d320(self->arrowObj[1], 1);
    sub_0207c1b4(self->arrowObj[1], 0x40);

    if (p >= 0 && p < 0x15) {
        self->goalObj = sub_0207a944(0xec, (s16)(data_0211BE44[p].x << 3), (s16)(data_0211BE44[p].y << 3), 2, 0);
        sub_0207c034(self->goalObj, 1, -1);
        sub_0207d260(self->goalObj, 3);
        sub_0207d320(self->goalObj, 4);
        self->goal = (s16)p;
    } else {
        self->goal = -1;
    }

    if (self->nodeOn[5] == 1) {
        self->markObj[0] = sub_0207a944(0x1ba, (s16)(data_0211BE44[5].x << 3), (s16)(data_0211BE44[5].y << 3), 4, 0);
        sub_0207c034(self->markObj[0], 0, -1);
        sub_0207d260(self->markObj[0], 3);
        sub_0207d320(self->markObj[0], 6);
    }
    if (self->nodeOn[20] == 1) {
        self->markObj[1] = sub_0207a944(0x1ba, (s16)(data_0211BE44[20].x << 3), (s16)(data_0211BE44[20].y << 3), 4, 0);
        sub_0207c034(self->markObj[1], 1, -1);
        sub_0207d260(self->markObj[1], 3);
        sub_0207d320(self->markObj[1], 6);
    }

    self->waitObj = sub_0207a944(0x1bf, 0x80, 0x60, 5, 0);
    sub_0207c034(self->waitObj, 0, -1);
    sub_0207d260(self->waitObj, 3);
    sub_0207d320(self->waitObj, 5);
    sub_0207d47c(self->waitObj);

    sub_0202e268(0, 0x23);
}

/* 0x020CAEAC */
s32 func_arm9_020CAEAC(MapView *map)
{
    s32 flags;
    s32 i;
    s16 next;
    s16 x;
    s16 y;
    Pos16 target;
    Pos16 cur;
    s32 ret;

    flags = 0;
    ret = 0;
    cur.x = map->cursor.x + map->scroll;
    cur.y = map->cursor.y;

    if (map->moveTo >= 0) {
        target.x = map->scroll + (data_0211BE44[map->moveTo].x << 3);
        target.y = data_0211BE44[map->moveTo].y << 3;
        flags |= 3;
    } else if (sub_020ccba0(1) != 1) {
        if (sub_0208113c()) {
            target.x = sub_0208118c();
            target.y = sub_0208119c();
            flags |= 1;
            if (sub_0208114c() == 0) {
                flags |= 2;
            } else {
                s32 hit = func_arm9_020CB628(map, target.x, target.y);

                if (hit == map->hover) {
                    flags |= 4;
                }
            }
        } else {
            target.x = cur.x;
            target.y = cur.y;
            if (sub_020cccd4(2)) {
                flags |= 1;
                if (sub_02080aac() & 0x40) {
                    target.y -= 4;
                }
                if (sub_02080aac() & 0x80) {
                    target.y += 4;
                }
                if (sub_02080aac() & 0x20) {
                    target.x -= 4;
                    if (target.x < 0xe0) {
                        flags |= 2;
                    }
                }
                if (sub_02080aac() & 0x10) {
                    target.x += 4;
                    if (target.x > 0x20) {
                        flags |= 2;
                    }
                }
            } else if (sub_02080abc() & 1) {
                flags |= 4;
            } else if (sub_02080abc() & 2) {
                next = sub_020cc8c4() ? 1 : 0;
                if (map->hover != next) {
                    map->moveTo = next;
                    return 0;
                }
            }
        }
        if (target.x >= 0xf8) {
            target.x = 0xf8;
        } else if (target.x <= 8) {
            target.x = 8;
        }
        if (target.y >= 0xb8) {
            target.y = 0xb8;
        } else if (target.y <= 8) {
            target.y = 8;
        }
    }

    if ((flags & 4) && map->hover != -1 && map->moveTo == -1) {
        sub_0204bfa4(1);
        map->snapped = -1;
        ret = 1;
        map->silent = 1;
    }

    if (flags & 1) {
        Pos16 mid;
        Pos16 from;
        Pos16 to;

        from.x = map->cursor.x;
        from.y = map->cursor.y;
        to.x = target.x - map->scroll;
        to.y = target.y;
        mid.x = (from.x + to.x) / 2;
        mid.y = (from.y + to.y) / 2;
        if (map->snapped == -1 || map->moveTo != -1) {
            sub_0207c37c(map->cursorObj, (u16)(mid.x + map->scroll), (u16)mid.y);
        }
        map->cursor.x = mid.x;
        map->cursor.y = mid.y;
    }

    if (flags & 2) {
        if (cur.x <= 0x20) {
            map->scroll += 2;
            if (map->moveTo >= 0) {
                map->scroll += 2;
            }
        }
        if (cur.x >= 0xe0) {
            map->scroll -= 2;
            if (map->moveTo >= 0) {
                map->scroll -= 2;
            }
        }
    }

    if (map->scroll >= map->scrollMax) {
        map->scroll = map->scrollMax;
    } else if (map->scroll <= map->scrollMin) {
        map->scroll = map->scrollMin;
    }

    map->hover = func_arm9_020CB628(map, map->cursor.x + map->scroll, map->cursor.y);

    if (map->moveTo >= 0 && map->cursor.x > -map->scroll + 0x20 && map->cursor.x < -map->scroll + 0xe0
        && map->moveTo == map->hover) {
        map->moveTo = -1;
        map->snapped = -1;
    }

    if (map->hover != -1) {
        if (map->nodeOn[map->hover] == 1 && map->snapped != map->hover) {
            map->cursor.x = data_0211BE44[map->hover].x << 3;
            map->cursor.y = data_0211BE44[map->hover].y << 3;
            sub_0207c37c(map->cursorObj, (u16)(map->cursor.x + map->scroll), (u16)map->cursor.y);
            map->snapped = map->hover;
            if (map->moveTo == -1 && map->silent == 0) {
                sub_0204bfa4(0);
            }
            map->silent = 0;
        }
    } else {
        map->snapped = -1;
    }

    if (map->hover == -1) {
        func_arm9_020CB5E0(map->cursorObj, 0, 0);
        sub_0207d320(map->cursorObj, 0);
    } else {
        func_arm9_020CB5E0(map->cursorObj, 1, 0);
        sub_0207d320(map->cursorObj, 2);
    }

    for (i = 0; i < 21; i++) {
        if (map->nodeOn[i]) {
            if (map->hover == i) {
                sub_0207c1b4(map->nodeObj[i], 0x40);
            } else {
                sub_0207c284(map->nodeObj[i], 0x40);
            }
        }
    }

    if (map->scroll >= map->scrollMax) {
        sub_0207c1b4(map->arrowObj[0], 0x40);
    } else {
        sub_0207c284(map->arrowObj[0], 0x40);
    }
    if (map->scroll <= map->scrollMin) {
        sub_0207c1b4(map->arrowObj[1], 0x40);
    } else {
        sub_0207c284(map->arrowObj[1], 0x40);
    }

    for (i = 0; i < 21; i++) {
        x = map->scroll + (data_0211BE44[i].x << 3);
        y = data_0211BE44[i].y << 3;
        sub_0207c37c(map->nodeObj[i], x, y);
        if (i == 5 && map->markObj[0] >= 0) {
            sub_0207c37c(map->markObj[0], x, y);
        }
        if (i == 20 && map->markObj[1] >= 0) {
            sub_0207c37c(map->markObj[1], x, y);
        }
    }

    if (map->goal >= 0) {
        sub_0207c37c(map->goalObj, (s16)(map->scroll + (data_0211BE44[map->goal].x << 3)),
                     (s16)(data_0211BE44[map->goal].y << 3));
    }
    sub_0204b62c(0, map->scroll * -1, 0);
    return ret;
}

/* 0x020CB4FC */
void func_arm9_020CB4FC(MapView *p)
{
    s32 i;

    for (i = 0; i < 21; i++) {
        if (p->nodeObj[i] >= 0) {
            sub_0207ac54(p->nodeObj[i]);
            p->nodeObj[i] = -1;
        }
    }
    if (p->cursorObj >= 0) {
        sub_0207ac54(p->cursorObj);
        p->cursorObj = -1;
    }
    for (i = 0; i < 2; i++) {
        if (p->arrowObj[i] >= 0) {
            sub_0207ac54(p->arrowObj[i]);
            p->arrowObj[i] = -1;
        }
    }
    if (p->goalObj >= 0) {
        sub_0207ac54(p->goalObj);
        p->goalObj = -1;
    }
    for (i = 0; i < 2; i++) {
        if (p->markObj[i] >= 0) {
            sub_0207ac54(p->markObj[i]);
            p->markObj[i] = -1;
        }
    }
    if (p->waitObj >= 0) {
        sub_0207ac54(p->waitObj);
        p->waitObj = -1;
    }
}

/* 0x020CB5E0 */
s32 func_arm9_020CB5E0(s32 a, s32 b, s32 c)
{
    if (c != 0 || b != sub_0207c0bc(a)) {
        sub_0207c034((s16)a, (s16)b, -1);
        return 1;
    }
    return 0;
}

/* 0x020CB628 */
s16 func_arm9_020CB628(MapView *o, s16 x, s16 y)
{
    Pos16 pt;
    s32 i;
    for (i = 0; i < 0x15; i++) {
        if (o->nodeOn[i] == 0) {
            continue;
        }
        pt.y = data_0211BE44[i].y << 3;
        pt.x = o->scroll + data_0211BE44[i].x * 8;
        if ((pt.x - x) * (pt.x - x) + (pt.y - y) * (pt.y - y) < 100) {
            return i;
        }
    }
    return -1;
}

/* 0x020CB6BC */
void func_arm9_020CB6BC(s32 i, s16 *a, s16 *b, s16 *c, s16 *d)
{
    if (a != 0) { const MapPlace *e = &data_0211BE44[i]; *a = e->unk10; }
    if (b != 0) { const MapPlace *e = &data_0211BE44[i]; *b = e->unk12; }
    if (c != 0) { const MapPlace *e = &data_0211BE44[i]; *c = e->unk14; }
    if (d != 0) { const MapPlace *e = &data_0211BE44[i]; *d = e->unk16; }
}

/* 0x020CB73C: the sprite that shows the place */
s16 func_arm9_020CB73C(s32 i)
{
    return data_0211BE44[i].picture;
}
