/* ov00 0x02200578-0x02203EE8: the maps of the main and the sub screen: load, scroll, palette animations, free (build with
 * -str noreuse). .data 0x0220EE80, .bss 0x022172D4. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/overlays.h"
#include "shared/ov00.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/arm9_args.h"

/* The map's file tables by map number; defined in ov00_data_0220930c.c */
extern const u16 D_0220ABE4[265][16];     /* sprites of the sub screen's map, 0xffff = none */
extern char *const *D_0221353C[265];       /* first layer: palette, characters, screen */
extern char *const *D_02213118[265];       /* second layer, the same */
extern char *D_02213960[265];              /* scroll settings (MapConfig) */

/* A palette or character file: size in bytes, then the data */
typedef struct MapFile {
    u32 size;
    u8 data[1];
} MapFile;
/* A screen file: size in pixels (the loaders divide it by 8 = tiles), then the cells */
typedef struct MapScreen {
    u16 w;
    u16 h;
    u8 cells[1];
} MapScreen;
/* The files of a map's background layer (DWDS struct MapLayerFiles) */
typedef struct MapLayerFiles {
    MapFile *palette;
    MapFile *chars;
    MapScreen *screen;
} MapLayerFiles;
/* Copy request of 02049F5C */
typedef struct Req {
    s32 unk0;
    void *src; /* 0x04 */
    void *dst; /* 0x08 */
    s32 unkC;
    s32 unk10;
    u16 size; /* 0x14 */
    u16 unk16;
} Req;
/* Task object of 02082320, only the field used here */
typedef struct Task {
    u8 unk0[0x10];
    void (*atEnd)(void); /* 0x10 */
} Task;
/* The record of 020623A8 and 020623F4 (0x130 bytes): the character that the map follows */
typedef struct MapObj {
    Split32 x;
    Split32 y;
    u8 unk8[8];
    s32 dx; /* 0x10 */
    s32 dy; /* 0x14 */
} MapObj;

void func_ov00_02200578(void);
void func_ov00_022005D0(void);
void func_ov00_0220062C(void);
void func_ov00_022006A8(void);
void func_ov00_02200BEC(void);
void func_ov00_02200C28(void);
void func_ov00_02200CD0(s32 idx);
void func_ov00_0220112C(s32 idx);
void func_ov00_02201588(void);
void func_ov00_022017B4(void);
void func_ov00_022019E0(void);
void func_ov00_02201AC0(void);
void func_ov00_02201BA0(void);
void func_ov00_02202324(void);

/* .data 0x0220EE80 to 0x0220EF28: the string literals of 02200CD0 and 0220112C (-str noreuse) */

/* .bss 0x022172D4. The ROM reaches all of them from the one literal 0x022172D4, sizes ascending (docs/RECIPES.md): they have a
 * start value. The definition order gives the ROM's order in memory. */
u16 data_ov00_022172D4 = 0;             /* main screen: the backdrop, stays 0: 02203660 loads it as colour 0 of the background palette */
s16 data_ov00_022172DC = 0;             /* main screen: how far the view runs ahead of the character, x */
u16 data_ov00_022172DA = 0;             /* sub screen: the same (02203688) */
s16 data_ov00_022172D6 = 0;             /* sub screen: view ahead, y */
s16 data_ov00_022172DE = 0;             /* sub screen: view ahead, x */
s16 data_ov00_022172D8 = 0;             /* main screen: view ahead, y */
MapScreen *data_ov00_02217308 = 0;      /* sub screen: second layer's screen */
MapFile *data_ov00_0221730C = 0;        /* main screen: second layer's palette */
MapFile *data_ov00_022172FC = 0;        /* sub screen: second layer's characters */
MapFile *data_ov00_022172F8 = 0;        /* sub screen: second layer's palette */
MapScreen *data_ov00_022172F4 = 0;      /* sub screen: first layer's screen */
MapFile *data_ov00_022172E4 = 0;        /* sub screen: first layer's characters */
MapFile *data_ov00_022172EC = 0;        /* sub screen: first layer's palette */
MapScreen *data_ov00_022172F0 = 0;      /* main screen: second layer's screen */
MapFile *data_ov00_02217304 = 0;        /* main screen: second layer's characters */
void *data_ov00_02217310 = 0;           /* no user found; the ROM has these 4 bytes here */
MapScreen *data_ov00_022172E0 = 0;      /* main screen: first layer's screen */
MapFile *data_ov00_022172E8 = 0;        /* main screen: first layer's characters */
MapFile *data_ov00_02217300 = 0;        /* main screen: first layer's palette */
MapLayerFiles data_ov00_02217320 = {0}; /* sub screen: second layer's files */
MapLayerFiles data_ov00_02217314 = {0}; /* sub screen: first layer's files */
MapLayerFiles data_ov00_0221732C = {0}; /* main screen: second layer's files */
MapLayerFiles data_ov00_02217338 = {0}; /* main screen: first layer's files */

static inline void Pre(void *p)
{
    if (p != 0) {
        sub_020807cc();
    }
}

/* 0x02200578 */
void func_ov00_02200578(void)
{
    sub_020074a4(0, (void *)0x6000000, 0x80000); /* video memory of the main screen: BG, OBJ, OAM */
    sub_020074a4(0, (void *)0x6400000, 0x40000);
    sub_020074a4(0, (void *)0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    reg_G2_BLDCNT = 0;
}

/* 0x022005D0 */
void func_ov00_022005D0(void)
{
    sub_020074a4(0, (void *)0x6200000, 0x20000); /* the same of the sub screen */
    sub_020074a4(0, (void *)0x6600000, 0x20000);
    sub_020074a4(0, (void *)0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    reg_G2S_DB_BLDCNT = 0;
}

/* 0x0220062C */
void func_ov00_0220062C(void)
{
    sub_0207d83c(0);
    __clear(&D_0218A4A0, sizeof(D_0218A4A0));
    D_0218A4A0.id = 0xFFFF;
    D_0218A4A0.task = -1;
    data_ov00_022172DC = 0;
    data_ov00_022172D8 = 0;
    sub_0201a154(D_0218A8AC, -1, 0x20);
}

/* 0x022006A8 */
void func_ov00_022006A8(void)
{
    sub_0207d83c(1);
    __clear(&D_0218A504, sizeof(D_0218A504));
    D_0218A504.id = 0xFFFF;
    D_0218A504.task = -1;
    data_ov00_022172DE = 0;
    data_ov00_022172D6 = 0;
    sub_0201a154(D_0218A8EC, -1, 0x20);
}

/* 0x02200724 */
void func_ov00_02200724(void)
{
    data_ov00_022172DC = 0;
    data_ov00_022172D8 = 0;
}

/* 0x0220073C */
void func_ov00_0220073C(void)
{
    data_ov00_022172DE = 0;
    data_ov00_022172D6 = 0;
}

/* 0x02200754 */
void func_ov00_02200754(void)
{
    func_ov00_0220062C();
    func_ov00_02200BEC();
    sub_0202eb88(1);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
}

/* 0x022007AC */
void func_ov00_022007AC(void)
{
    func_ov00_022006A8();
    func_ov00_02200C28();
    sub_0202eb88(2);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
    func_ov00_021FE6DC();
}

/* 0x02200808 */
void func_ov00_02200808(u16 id, s16 x, s16 y)
{
    MapConfig *c;
    MapScreen *q;
    const MapSpawn *p;
    s32 i;
    func_ov00_02200CD0(id);
    func_ov00_02204B48(id);
    func_ov00_02203F28(id);
    c = D_0218A868;
    D_0218A4A0.map = id;
    if (c->layers[0].scroll == 0 && c->layers[0].speedX == 100 && c->layers[0].speedY == 100 && data_ov00_022172E0 != 0) {
        q = data_ov00_022172E0;
        D_0218A4A0.w = q->w;
        D_0218A4A0.h = q->h;
    } else if (c->layers[1].scroll == 0 && c->layers[1].speedX == 100 && c->layers[1].speedY == 100 && data_ov00_022172F0 != 0) {
        q = data_ov00_022172F0;
        D_0218A4A0.w = q->w;
        D_0218A4A0.h = q->h;
    }
    q = data_ov00_022172E0;
    if (q != 0) {
        D_0218A4A0.layerW[0] = q->w;
        D_0218A4A0.layerH[0] = q->h;
    } else {
        D_0218A4A0.layerW[0] = 0;
        D_0218A4A0.layerH[0] = 0;
    }
    q = data_ov00_022172F0;
    if (q != 0) {
        D_0218A4A0.layerW[1] = q->w;
        D_0218A4A0.layerH[1] = q->h;
    } else {
        D_0218A4A0.layerW[1] = 0;
        D_0218A4A0.layerH[1] = 0;
    }
    D_0218A4A0.x.w = 0;
    D_0218A4A0.y.w = 0;
    D_0218A4A0.x.h.hi = x;
    D_0218A4A0.y.h.hi = y;
    D_0218A4A0.layerX[0].w = 0;
    D_0218A4A0.layerY[0].w = 0;
    D_0218A4A0.layerX[0].h.hi = x;
    D_0218A4A0.layerY[0].h.hi = y;
    D_0218A4A0.layerX[1].w = 0;
    D_0218A4A0.layerY[1].w = 0;
    D_0218A4A0.layerX[1].h.hi = x;
    D_0218A4A0.layerY[1].h.hi = y;
    func_ov00_02201588();
    p = D_0211D54C[id];
    i = 0;
    do {
        s32 r;
        if (p->id == 0xffff) {
            return;
        }
        r = sub_02060560(p->id, p->a, p->b, p->f);
        sub_02064050(r);
        sub_02062b9c(sub_02062338(r), p->c);
        sub_02066f3c(r, p->d);
        sub_02066dcc(r, p->e);
        i++;
        p++;
    } while (i < 0x10);
}

/* 0x022009DC */
void func_ov00_022009DC(u16 id, s16 x, s16 y)
{
    MapConfig *c;
    MapScreen *q;
    const MapSpawn *p;
    s32 i;
    const u16 *tp;
    func_ov00_0220112C(id);
    func_ov00_02204C34(id);
    func_ov00_02203FB0(id);
    c = D_0218A86C;
    D_0218A504.map = id;
    if (c->layers[0].scroll == 0 && c->layers[0].speedX == 100 && c->layers[0].speedY == 100 && data_ov00_022172F4 != 0) {
        q = data_ov00_022172F4;
        D_0218A504.w = q->w;
        D_0218A504.h = q->h;
    } else if (c->layers[1].scroll == 0 && c->layers[1].speedX == 100 && c->layers[1].speedY == 100 && data_ov00_02217308 != 0) {
        q = data_ov00_02217308;
        D_0218A504.w = q->w;
        D_0218A504.h = q->h;
    }
    q = data_ov00_022172F4;
    if (q != 0) {
        D_0218A504.layerW[0] = q->w;
        D_0218A504.layerH[0] = q->h;
    } else {
        D_0218A504.layerW[0] = 0;
        D_0218A504.layerH[0] = 0;
    }
    q = data_ov00_02217308;
    if (q != 0) {
        D_0218A504.layerW[1] = q->w;
        D_0218A504.layerH[1] = q->h;
    } else {
        D_0218A504.layerW[1] = 0;
        D_0218A504.layerH[1] = 0;
    }
    D_0218A504.x.w = 0;
    D_0218A504.y.w = 0;
    D_0218A504.x.h.hi = x;
    D_0218A504.y.h.hi = y;
    D_0218A504.layerX[0].w = 0;
    D_0218A504.layerY[0].w = 0;
    D_0218A504.layerX[0].h.hi = x;
    D_0218A504.layerY[0].h.hi = y;
    D_0218A504.layerX[1].w = 0;
    D_0218A504.layerY[1].w = 0;
    D_0218A504.layerX[1].h.hi = x;
    D_0218A504.layerY[1].h.hi = y;
    func_ov00_022017B4();
    tp = D_0220ABE4[id];
    for (i = 0; i < 0x10; i++) {
        if (tp[i] != 0xffff) {
            func_ov00_02203EE8(i, tp[i]);
        }
    }
    p = D_0211D54C[id];
    i = 0;
    do {
        s32 r;
        if (p->id == 0xffff) {
            return;
        }
        r = sub_02060a74(p->id, p->a, p->b, p->f);
        sub_020640d8(r);
        sub_02062b9c(sub_02062370(r), p->c);
        sub_02066f54(r, p->d);
        sub_02066e84(r, p->e);
        i++;
        p++;
    } while (i < 0x10);
}

/* 0x02200BEC */
void func_ov00_02200BEC(void)
{
    Task *e = sub_02082320(func_ov00_02202AD0, 0x117);
    D_0218A4A0.task = sub_020824b8(e);
    e->atEnd = func_ov00_022019E0;
}

/* 0x02200C28 */
void func_ov00_02200C28(void)
{
    Task *e = sub_02082320(func_ov00_02202F40, 0x117);
    D_0218A504.task = sub_020824b8(e);
    e->atEnd = func_ov00_02201AC0;
}

/* 0x02200C64 */
void func_ov00_02200C64(void)
{
    if (D_0218A4A0.task != -1) {
        sub_020823e8(D_0218A4A0.task);
        D_0218A4A0.task = -1;
    }
}

/* 0x02200C94 */
void func_02200C94(void)
{
    if (D_0218A504.task != -1) {
        func_ov00_021FEC4C();
        sub_020823e8(D_0218A504.task);
        D_0218A504.task = -1;
    }
}

/* 0x02200CD0 */
/* Loads the main screen's map: scroll settings, blending, background control and the two layers' files. */
void func_ov00_02200CD0(s32 idx)
{
    char path[0x40];
    char *const *files0 = D_0221353C[idx];
    char *const *files1 = D_02213118[idx];
    s32 plane1;
    s32 plane2;

    data_ov00_02217338.palette = 0;
    data_ov00_02217338.chars = 0;
    data_ov00_02217338.screen = 0;
    data_ov00_0221732C.palette = 0;
    data_ov00_0221732C.chars = 0;
    data_ov00_0221732C.screen = 0;
    data_ov00_02217300 = 0;
    data_ov00_022172E8 = 0;
    data_ov00_022172E0 = 0;
    data_ov00_0221730C = 0;
    data_ov00_02217304 = 0;
    data_ov00_022172F0 = 0;
    D_0218A868 = 0;
    sub_0207df58(path, "/dat/map/", D_02213960[idx]);
    sub_0207dd30(&D_0218A868, path);

    if (D_0218A868->layers[0].blend != 0 || D_0218A868->layers[1].blend != 0 || D_0218A868->layers[2].blend != 0) {
        plane2 = 0x20;
        if (D_0218A868->layers[0].blend == 0) {
            plane1 = 0;
            plane2 |= 4;
            if (D_0218A868->layers[1].blend == 0) {
                plane2 |= 8;
                if (D_0218A868->layers[2].blend == 0) {
                    plane2 |= 2;
                } else {
                    plane1 = 2;
                    if (D_0218A868->flags >= 2) {
                        plane2 |= 0x10;
                    }
                }
            } else {
                plane1 = 8;
                if (D_0218A868->flags >= 3) {
                    plane2 |= 0x10;
                }
            }
        } else {
            plane1 = 4;
        }
        sub_02002860(REG_BLDCNT_ADDR, plane1, plane2, D_0218A868->eva, D_0218A868->evb);
    } else {
        reg_G2_BLDCNT = 0;
    }

    if (D_0218A868->layers[0].scale == 0x400) {
        reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x4004;
        reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x420c;
        reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x4410;
        reg_G2_BG0CNT = (reg_G2_BG0CNT & 0x43) | 0x4614;
    } else if (D_0218A868->layers[1].scale == 0x400) {
        reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x4004;
        reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x4208;
        reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x4410;
        reg_G2_BG0CNT = (reg_G2_BG0CNT & 0x43) | 0x4614;
    } else if (D_0218A868->layers[2].scale == 0x400) {
        reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x4004;
        reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x4208;
        reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x440c;
        reg_G2_BG0CNT = (reg_G2_BG0CNT & 0x43) | 0x4614;
    }

    if (files0 != 0) {
        if (files0[0] != 0) {
            sub_0207df58(path, "/dat/map/", files0[0]);
            sub_0207de44(&data_ov00_02217338.palette, path);
            data_ov00_02217300 = data_ov00_02217338.palette;
        }
        if (files0[1] != 0) {
            sub_0207df58(path, "/dat/map/", files0[1]);
            sub_0207de44(&data_ov00_02217338.chars, path);
            data_ov00_022172E8 = data_ov00_02217338.chars;
        }
        if (files0[2] != 0) {
            sub_0207df58(path, "/dat/map/", files0[2]);
            sub_0207dd30(&data_ov00_02217338.screen, path);
            data_ov00_022172E0 = data_ov00_02217338.screen;
            data_ov00_022172E0->w = data_ov00_022172E0->w / 8u;
            data_ov00_022172E0->h = data_ov00_022172E0->h / 8u;
        }
    }
    if (files1 != 0) {
        if (files1[0] != 0) {
            sub_0207df58(path, "/dat/map/", files1[0]);
            sub_0207de44(&data_ov00_0221732C.palette, path);
            data_ov00_0221730C = data_ov00_0221732C.palette;
        }
        if (files1[1] != 0) {
            sub_0207df58(path, "/dat/map/", files1[1]);
            sub_0207de44(&data_ov00_0221732C.chars, path);
            data_ov00_02217304 = data_ov00_0221732C.chars;
        }
        if (files1[2] != 0) {
            sub_0207df58(path, "/dat/map/", files1[2]);
            sub_0207dd30(&data_ov00_0221732C.screen, path);
            data_ov00_022172F0 = data_ov00_0221732C.screen;
            data_ov00_022172F0->w = data_ov00_022172F0->w / 8u;
            data_ov00_022172F0->h = data_ov00_022172F0->h / 8u;
        }
    }
}

/* 0x0220112C */
/* Loads the sub screen's map: scroll settings, blending, background control and the two layers' files. */
void func_ov00_0220112C(s32 idx)
{
    char path[0x40];
    char *const *files0 = D_0221353C[idx];
    char *const *files1 = D_02213118[idx];
    s32 plane1;
    s32 plane2;

    data_ov00_02217314.palette = 0;
    data_ov00_02217314.chars = 0;
    data_ov00_02217314.screen = 0;
    data_ov00_02217320.palette = 0;
    data_ov00_02217320.chars = 0;
    data_ov00_02217320.screen = 0;
    data_ov00_022172EC = 0;
    data_ov00_022172E4 = 0;
    data_ov00_022172F4 = 0;
    data_ov00_022172F8 = 0;
    data_ov00_022172FC = 0;
    data_ov00_02217308 = 0;
    D_0218A86C = 0;
    sub_0207df58(path, "/dat/map/", D_02213960[idx]);
    sub_0207dd30(&D_0218A86C, path);

    if (D_0218A86C->layers[0].blend != 0 || D_0218A86C->layers[1].blend != 0 || D_0218A86C->layers[2].blend != 0) {
        plane2 = 0x20;
        if (D_0218A86C->layers[0].blend == 0) {
            plane1 = 0;
            plane2 |= 4;
            if (D_0218A86C->layers[1].blend == 0) {
                plane2 |= 8;
                if (D_0218A86C->layers[2].blend == 0) {
                    plane2 |= 2;
                } else {
                    plane1 = 2;
                    if (D_0218A86C->flags >= 2) {
                        plane2 |= 0x10;
                    }
                }
            } else {
                plane1 = 8;
                if (D_0218A86C->flags >= 3) {
                    plane2 |= 0x10;
                }
            }
        } else {
            plane1 = 4;
        }
        sub_02002860(REG_DB_BLDCNT_ADDR, plane1, plane2, D_0218A86C->eva, D_0218A86C->evb);
    } else {
        reg_G2S_DB_BLDCNT = 0;
    }

    if (D_0218A86C->layers[0].scale == 0x400) {
        reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x4004;
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x420c;
        reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x4410;
        reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4614;
    } else if (D_0218A86C->layers[1].scale == 0x400) {
        reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x4004;
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x4208;
        reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x4410;
        reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4614;
    } else if (D_0218A86C->layers[2].scale == 0x400) {
        reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x4004;
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x4208;
        reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x440c;
        reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4614;
    }

    if (files0 != 0) {
        if (files0[0] != 0) {
            sub_0207df58(path, "/dat/map/", files0[0]);
            sub_0207de44(&data_ov00_02217314.palette, path);
            data_ov00_022172EC = data_ov00_02217314.palette;
        }
        if (files0[1] != 0) {
            sub_0207df58(path, "/dat/map/", files0[1]);
            sub_0207de44(&data_ov00_02217314.chars, path);
            data_ov00_022172E4 = data_ov00_02217314.chars;
        }
        if (files0[2] != 0) {
            sub_0207df58(path, "/dat/map/", files0[2]);
            sub_0207dd30(&data_ov00_02217314.screen, path);
            data_ov00_022172F4 = data_ov00_02217314.screen;
            data_ov00_022172F4->w = data_ov00_022172F4->w / 8u;
            data_ov00_022172F4->h = data_ov00_022172F4->h / 8u;
        }
    }
    if (files1 != 0) {
        if (files1[0] != 0) {
            sub_0207df58(path, "/dat/map/", files1[0]);
            sub_0207de44(&data_ov00_02217320.palette, path);
            data_ov00_022172F8 = data_ov00_02217320.palette;
        }
        if (files1[1] != 0) {
            sub_0207df58(path, "/dat/map/", files1[1]);
            sub_0207de44(&data_ov00_02217320.chars, path);
            data_ov00_022172FC = data_ov00_02217320.chars;
        }
        if (files1[2] != 0) {
            sub_0207df58(path, "/dat/map/", files1[2]);
            sub_0207dd30(&data_ov00_02217320.screen, path);
            data_ov00_02217308 = data_ov00_02217320.screen;
            data_ov00_02217308->w = data_ov00_02217308->w / 8u;
            data_ov00_02217308->h = data_ov00_02217308->h / 8u;
        }
    }
}

/* 0x02201588 */
void func_ov00_02201588(void)
{
    Req r = {0, 0, 0, 0, 0, 0, 0};
    if (data_ov00_022172E8 != 0) {
        r.src = data_ov00_022172E8->data;
        r.dst = sub_02002434();
        r.size = data_ov00_022172E8->size;
        sub_02049f5c(&r);
    }
    if (data_ov00_02217304 != 0) {
        r.src = data_ov00_02217304->data;
        r.dst = sub_0200238c();
        r.size = data_ov00_02217304->size;
        sub_02049f5c(&r);
    }
    if (data_ov00_02217300 != 0) {
        sub_0204cba0(0, data_ov00_02217300->size >> 1, data_ov00_02217300->data);
    }
    if (data_ov00_0221730C != 0) {
        sub_0204cba0(0, data_ov00_0221730C->size >> 1, data_ov00_0221730C->data);
    }
    if (data_ov00_022172E0 != 0) {
        sub_0207ec20(data_ov00_022172E0->cells, data_0218CA0C[0], 0, 0, D_0218A4A0.layerW[0], D_0218A4A0.layerH[0]);
        r.src = data_0218CA0C[0];
        r.dst = sub_020026c0();
        r.size = 0x1000;
        sub_02049f5c(&r);
    }
    if (data_ov00_022172F0 != 0) {
        sub_0207ec20(data_ov00_022172F0->cells, data_0218CA0C[1], 0, 0, D_0218A4A0.layerW[1], D_0218A4A0.layerH[1]);
        r.src = data_0218CA0C[1];
        r.dst = sub_020025b4();
        r.size = 0x1000;
        sub_02049f5c(&r);
    }
    if (data_ov00_02217338.palette != 0) {
        sub_0207ee30(data_ov00_02217338.palette);
        data_ov00_02217338.palette = 0;
    }
    if (data_ov00_02217338.chars != 0) {
        sub_0207ee30(data_ov00_02217338.chars);
        data_ov00_02217338.chars = 0;
    }
    if (data_ov00_0221732C.palette != 0) {
        sub_0207ee30(data_ov00_0221732C.palette);
        data_ov00_0221732C.palette = 0;
    }
    if (data_ov00_0221732C.chars != 0) {
        sub_0207ee30(data_ov00_0221732C.chars);
        data_ov00_0221732C.chars = 0;
    }
}

/* 0x022017B4 */
void func_ov00_022017B4(void)
{
    Req r = {0, 0, 0, 0, 0, 0, 0};
    if (data_ov00_022172E4 != 0) {
        r.src = data_ov00_022172E4->data;
        r.dst = sub_020023ec();
        r.size = data_ov00_022172E4->size;
        sub_02049f5c(&r);
    }
    if (data_ov00_022172FC != 0) {
        r.src = data_ov00_022172FC->data;
        r.dst = sub_0200233c();
        r.size = data_ov00_022172FC->size;
        sub_02049f5c(&r);
    }
    if (data_ov00_022172EC != 0) {
        sub_0204cbb4(0, data_ov00_022172EC->size >> 1, data_ov00_022172EC->data);
    }
    if (data_ov00_022172F8 != 0) {
        sub_0204cbb4(0, data_ov00_022172F8->size >> 1, data_ov00_022172F8->data);
    }
    if (data_ov00_022172F4 != 0) {
        sub_0207ec20(data_ov00_022172F4->cells, D_0218AA0C[0], 0, 0, D_0218A504.layerW[0], D_0218A504.layerH[0]);
        r.src = D_0218AA0C[0];
        r.dst = sub_02002640();
        r.size = 0x1000;
        sub_02049f5c(&r);
    }
    if (data_ov00_02217308 != 0) {
        sub_0207ec20(data_ov00_02217308->cells, D_0218AA0C[1], 0, 0, D_0218A504.layerW[1], D_0218A504.layerH[1]);
        r.src = D_0218AA0C[1];
        r.dst = sub_02002534();
        r.size = 0x1000;
        sub_02049f5c(&r);
    }
    if (data_ov00_02217314.palette != 0) {
        sub_0207ee30(data_ov00_02217314.palette);
        data_ov00_02217314.palette = 0;
    }
    if (data_ov00_02217314.chars != 0) {
        sub_0207ee30(data_ov00_02217314.chars);
        data_ov00_02217314.chars = 0;
    }
    if (data_ov00_02217320.palette != 0) {
        sub_0207ee30(data_ov00_02217320.palette);
        data_ov00_02217320.palette = 0;
    }
    if (data_ov00_02217320.chars != 0) {
        sub_0207ee30(data_ov00_02217320.chars);
        data_ov00_02217320.chars = 0;
    }
}

/* 0x022019E0 */
void func_ov00_022019E0(void)
{
    void *p;
    func_ov00_022035F0();
    p = data_ov00_02217338.screen;
    if (p != 0) {
        Pre(p);
        sub_020c6d28(g_0218EA0C, p);
        data_ov00_02217338.screen = 0;
    }
    p = data_ov00_0221732C.screen;
    if (p != 0) {
        Pre(p);
        sub_020c6d28(g_0218EA0C, p);
        data_ov00_0221732C.screen = 0;
    }
    p = D_0218A868;
    if (p != 0) {
        Pre(p);
        sub_020c6d28(g_0218EA0C, p);
        D_0218A868 = 0;
    }
    reg_G2_BLDCNT = 0;
    func_ov00_0220572C();
    func_ov00_02204038();
    sub_02061c68();
    func_ov00_021FF580();
    sub_0207ac0c();
    func_ov00_02200578();
    func_ov00_0220062C();
}

/* 0x02201AC0 */
void func_ov00_02201AC0(void)
{
    void *p;
    func_ov00_02203628();
    p = data_ov00_02217314.screen;
    if (p != 0) {
        Pre(p);
        sub_020c6d28(g_0218EA0C, p);
        data_ov00_02217314.screen = 0;
    }
    p = data_ov00_02217320.screen;
    if (p != 0) {
        Pre(p);
        sub_020c6d28(g_0218EA0C, p);
        data_ov00_02217320.screen = 0;
    }
    p = D_0218A86C;
    if (p != 0) {
        Pre(p);
        sub_020c6d28(g_0218EA0C, p);
        D_0218A86C = 0;
    }
    reg_G2S_DB_BLDCNT = 0;
    func_ov00_022057B4();
    func_ov00_022040F0();
    sub_02061c88();
    func_ov00_021FF5A0();
    sub_0207ac30();
    func_ov00_022005D0();
    func_ov00_022006A8();
}

#define PERCENT_TO_FX_X(v) ((((v) / 100) << 16) - ((((v) % 100) << 16) / 100))
#define PERCENT_TO_FX_Y(v) ((((v) / 100) << 16) + ((((v) % 100) << 16) / 100))
/* 0x02201BA0 */
void func_ov00_02201BA0(void)
{
    MapObj *o = sub_020623a8(2);

    if (o != 0) {
        D_0218A4A0.shakeX.w -= D_0218A4A0.stepX;
        D_0218A4A0.shakeY.w -= D_0218A4A0.stepY;
        if (D_0218A4A0.dirX < 0) {
            if (D_0218A4A0.shakeX.w <= 0) {
                D_0218A4A0.shakeX.w = 0;
                D_0218A4A0.stepX = 0;
            }
        } else if (D_0218A4A0.dirX > 0) {
            if (D_0218A4A0.shakeX.w >= 0) {
                D_0218A4A0.shakeX.w = 0;
                D_0218A4A0.stepX = 0;
            }
        }
        if (D_0218A4A0.dirY < 0) {
            if (D_0218A4A0.shakeY.w <= 0) {
                D_0218A4A0.shakeY.w = 0;
                D_0218A4A0.stepY = 0;
            }
        } else if (D_0218A4A0.dirY > 0) {
            if (D_0218A4A0.shakeY.w >= 0) {
                D_0218A4A0.shakeY.w = 0;
                D_0218A4A0.stepY = 0;
            }
        }

        D_0218A4A0.x.h.hi = data_ov00_022172DC + (o->x.h.hi - 0x80 - D_0218A4A0.shakeX.h.hi);
        D_0218A4A0.y.h.hi = data_ov00_022172D8 + (o->y.h.hi - 0x60 - D_0218A4A0.shakeY.h.hi);
        if (D_0218A868->layers[0].scroll == 0) {
            D_0218A4A0.layerX[0].h.hi = data_ov00_022172DC + (o->x.h.hi - 0x80 - D_0218A4A0.shakeX.h.hi);
            D_0218A4A0.layerY[0].h.hi = data_ov00_022172D8 + (o->y.h.hi - 0x60 - D_0218A4A0.shakeY.h.hi);
        } else {
            s32 speedX = D_0218A868->layers[0].speedX;
            s32 speedY = D_0218A868->layers[0].speedY;

            D_0218A4A0.layerX[0].w += PERCENT_TO_FX_X(speedX);
            D_0218A4A0.layerY[0].w += PERCENT_TO_FX_Y(speedY);
        }
        if (D_0218A868->layers[1].scroll == 0) {
            D_0218A4A0.layerX[1].h.hi = data_ov00_022172DC + (o->x.h.hi - 0x80 - D_0218A4A0.shakeX.h.hi);
            D_0218A4A0.layerY[1].h.hi = data_ov00_022172D8 + (o->y.h.hi - 0x60 - D_0218A4A0.shakeY.h.hi);
        } else {
            s32 speedX = D_0218A868->layers[1].speedX;
            s32 speedY = D_0218A868->layers[1].speedY;

            D_0218A4A0.layerX[1].w += PERCENT_TO_FX_X(speedX);
            D_0218A4A0.layerY[1].w += PERCENT_TO_FX_Y(speedY);
        }
        if (D_0218A868->layers[2].scroll == 0) {
            D_0218A4A0.layerX[2].h.hi = data_ov00_022172DC + (o->x.h.hi - 0x80 - D_0218A4A0.shakeX.h.hi);
            D_0218A4A0.layerY[2].h.hi = data_ov00_022172D8 + (o->y.h.hi - 0x60 - D_0218A4A0.shakeY.h.hi);
        } else {
            s32 speedX = D_0218A868->layers[2].speedX;
            s32 speedY = D_0218A868->layers[2].speedY;

            D_0218A4A0.layerX[2].w += PERCENT_TO_FX_X(speedX);
            D_0218A4A0.layerY[2].w += PERCENT_TO_FX_Y(speedY);
        }

        if (o->dx > 0) {
            data_ov00_022172DC++;
        } else if (o->dx < 0) {
            data_ov00_022172DC--;
        }
        if (o->dy > 0) {
            data_ov00_022172D8++;
        } else if (o->dy < 0) {
            data_ov00_022172D8--;
        }
        if (data_ov00_022172DC >= 30) {
            data_ov00_022172DC = 30;
        } else if (data_ov00_022172DC <= -30) {
            data_ov00_022172DC = -30;
        }
        if (data_ov00_022172D8 >= 0) {
            data_ov00_022172D8 = 0;
        } else if (data_ov00_022172D8 <= -15) {
            data_ov00_022172D8 = -15;
        }
        D_0218A4A0.baseX.w = 0;
        D_0218A4A0.baseY.w = 0;
        D_0218A4A0.baseX.h.hi = D_0218A4A0.x.h.hi;
        D_0218A4A0.baseY.h.hi = D_0218A4A0.y.h.hi;
    } else {
        D_0218A4A0.shakeX.w -= D_0218A4A0.stepX;
        D_0218A4A0.shakeY.w -= D_0218A4A0.stepY;
        if (D_0218A4A0.dirX < 0) {
            if (D_0218A4A0.shakeX.w <= 0) {
                D_0218A4A0.shakeX.w = 0;
                D_0218A4A0.stepX = 0;
            }
        } else if (D_0218A4A0.dirX > 0) {
            if (D_0218A4A0.shakeX.w >= 0) {
                D_0218A4A0.shakeX.w = 0;
                D_0218A4A0.stepX = 0;
            }
        } else {
            D_0218A4A0.shakeX.w = 0;
            D_0218A4A0.stepX = 0;
        }
        if (D_0218A4A0.dirY < 0) {
            if (D_0218A4A0.shakeY.w <= 0) {
                D_0218A4A0.shakeY.w = 0;
                D_0218A4A0.stepY = 0;
            }
        } else if (D_0218A4A0.dirY > 0) {
            if (D_0218A4A0.shakeY.w >= 0) {
                D_0218A4A0.shakeY.w = 0;
                D_0218A4A0.stepY = 0;
            }
        } else {
            D_0218A4A0.shakeY.w = 0;
            D_0218A4A0.stepY = 0;
        }

        D_0218A4A0.x.h.hi = D_0218A4A0.baseX.h.hi - D_0218A4A0.shakeX.h.hi;
        D_0218A4A0.y.h.hi = D_0218A4A0.baseY.h.hi - D_0218A4A0.shakeY.h.hi;
        if (D_0218A868->layers[0].scroll == 0) {
            D_0218A4A0.layerX[0].h.hi = D_0218A4A0.baseX.h.hi - D_0218A4A0.shakeX.h.hi;
            D_0218A4A0.layerY[0].h.hi = D_0218A4A0.baseY.h.hi - D_0218A4A0.shakeY.h.hi;
        } else {
            s32 speedX = D_0218A868->layers[0].speedX;
            s32 speedY = D_0218A868->layers[0].speedY;

            D_0218A4A0.layerX[0].w += PERCENT_TO_FX_X(speedX);
            D_0218A4A0.layerY[0].w += PERCENT_TO_FX_Y(speedY);
        }
        if (D_0218A868->layers[1].scroll == 0) {
            D_0218A4A0.layerX[1].h.hi = D_0218A4A0.baseX.h.hi - D_0218A4A0.shakeX.h.hi;
            D_0218A4A0.layerY[1].h.hi = D_0218A4A0.baseY.h.hi - D_0218A4A0.shakeY.h.hi;
        } else {
            s32 speedX = D_0218A868->layers[1].speedX;
            s32 speedY = D_0218A868->layers[1].speedY;

            D_0218A4A0.layerX[1].w += PERCENT_TO_FX_X(speedX);
            D_0218A4A0.layerY[1].w += PERCENT_TO_FX_Y(speedY);
        }
        if (D_0218A868->layers[2].scroll == 0) {
            D_0218A4A0.layerX[2].h.hi = D_0218A4A0.baseX.h.hi - D_0218A4A0.shakeX.h.hi;
            D_0218A4A0.layerY[2].h.hi = D_0218A4A0.baseY.h.hi - D_0218A4A0.shakeY.h.hi;
        } else {
            s32 speedX = D_0218A868->layers[2].speedX;
            s32 speedY = D_0218A868->layers[2].speedY;

            D_0218A4A0.layerX[2].w += PERCENT_TO_FX_X(speedX);
            D_0218A4A0.layerY[2].w += PERCENT_TO_FX_Y(speedY);
        }
    }
}

/* 0x02202324 */
void func_ov00_02202324(void)
{
    MapObj *o = sub_020623f4(2);

    if (o != 0) {
        D_0218A504.shakeX.w -= D_0218A504.stepX;
        D_0218A504.shakeY.w -= D_0218A504.stepY;
        if (D_0218A504.dirX < 0) {
            if (D_0218A504.shakeX.w <= 0) {
                D_0218A504.shakeX.w = 0;
                D_0218A504.stepX = 0;
            }
        } else if (D_0218A504.dirX > 0) {
            if (D_0218A504.shakeX.w >= 0) {
                D_0218A504.shakeX.w = 0;
                D_0218A504.stepX = 0;
            }
        } else {
            D_0218A504.shakeX.w = 0;
            D_0218A504.stepX = 0;
        }
        if (D_0218A504.dirY < 0) {
            if (D_0218A504.shakeY.w <= 0) {
                D_0218A504.shakeY.w = 0;
                D_0218A504.stepY = 0;
            }
        } else if (D_0218A504.dirY > 0) {
            if (D_0218A504.shakeY.w >= 0) {
                D_0218A504.shakeY.w = 0;
                D_0218A504.stepY = 0;
            }
        } else {
            D_0218A504.shakeY.w = 0;
            D_0218A504.stepY = 0;
        }

        D_0218A504.x.h.hi = data_ov00_022172DE + (o->x.h.hi - 0x80 - D_0218A504.shakeX.h.hi);
        D_0218A504.y.h.hi = data_ov00_022172D6 + (o->y.h.hi - 0x60 - D_0218A504.shakeY.h.hi);
        if (D_0218A86C->layers[0].scroll == 0) {
            D_0218A504.layerX[0].h.hi = data_ov00_022172DE + (o->x.h.hi - 0x80 - D_0218A504.shakeX.h.hi);
            D_0218A504.layerY[0].h.hi = data_ov00_022172D6 + (o->y.h.hi - 0x60 - D_0218A504.shakeY.h.hi);
        } else {
            s32 speedX = D_0218A86C->layers[0].speedX;
            s32 speedY = D_0218A86C->layers[0].speedY;

            D_0218A504.layerX[0].w += PERCENT_TO_FX_X(speedX);
            D_0218A504.layerY[0].w += PERCENT_TO_FX_Y(speedY);
        }
        if (D_0218A86C->layers[1].scroll == 0) {
            D_0218A504.layerX[1].h.hi = data_ov00_022172DE + (o->x.h.hi - 0x80 - D_0218A504.shakeX.h.hi);
            D_0218A504.layerY[1].h.hi = data_ov00_022172D6 + (o->y.h.hi - 0x60 - D_0218A504.shakeY.h.hi);
        } else {
            s32 speedX = D_0218A86C->layers[1].speedX;
            s32 speedY = D_0218A86C->layers[1].speedY;

            D_0218A504.layerX[1].w += PERCENT_TO_FX_X(speedX);
            D_0218A504.layerY[1].w += PERCENT_TO_FX_Y(speedY);
        }
        if (D_0218A86C->layers[2].scroll == 0) {
            D_0218A504.layerX[2].h.hi = data_ov00_022172DE + (o->x.h.hi - 0x80 - D_0218A504.shakeX.h.hi);
            D_0218A504.layerY[2].h.hi = data_ov00_022172D6 + (o->y.h.hi - 0x60 - D_0218A504.shakeY.h.hi);
        } else {
            s32 speedX = D_0218A86C->layers[2].speedX;
            s32 speedY = D_0218A86C->layers[2].speedY;

            D_0218A504.layerX[2].w += PERCENT_TO_FX_X(speedX);
            D_0218A504.layerY[2].w += PERCENT_TO_FX_Y(speedY);
        }

        if (o->dx > 0) {
            data_ov00_022172DE++;
        } else if (o->dx < 0) {
            data_ov00_022172DE--;
        }
        if (o->dy > 0) {
            data_ov00_022172D6++;
        } else if (o->dy < 0) {
            data_ov00_022172D6--;
        }
        if (data_ov00_022172DE >= 30) {
            data_ov00_022172DE = 30;
        } else if (data_ov00_022172DE <= -30) {
            data_ov00_022172DE = -30;
        }
        if (data_ov00_022172D6 >= 0) {
            data_ov00_022172D6 = 0;
        } else if (data_ov00_022172D6 <= -15) {
            data_ov00_022172D6 = -15;
        }
        D_0218A504.baseX.w = 0;
        D_0218A504.baseY.w = 0;
        D_0218A504.baseX.h.hi = D_0218A504.x.h.hi;
        D_0218A504.baseY.h.hi = D_0218A504.y.h.hi;
    } else {
        D_0218A504.shakeX.w -= D_0218A504.stepX;
        D_0218A504.shakeY.w -= D_0218A504.stepY;
        if (D_0218A504.dirX < 0) {
            if (D_0218A504.shakeX.w <= 0) {
                D_0218A504.shakeX.w = 0;
                D_0218A504.stepX = 0;
            }
        } else if (D_0218A504.dirX > 0) {
            if (D_0218A504.shakeX.w >= 0) {
                D_0218A504.shakeX.w = 0;
                D_0218A504.stepX = 0;
            }
        } else {
            D_0218A504.shakeX.w = 0;
            D_0218A504.stepX = 0;
        }
        if (D_0218A504.dirY < 0) {
            if (D_0218A504.shakeY.w <= 0) {
                D_0218A504.shakeY.w = 0;
                D_0218A504.stepY = 0;
            }
        } else if (D_0218A504.dirY > 0) {
            if (D_0218A504.shakeY.w >= 0) {
                D_0218A504.shakeY.w = 0;
                D_0218A504.stepY = 0;
            }
        } else {
            D_0218A504.shakeY.w = 0;
            D_0218A504.stepY = 0;
        }

        D_0218A504.x.h.hi = D_0218A504.baseX.h.hi - D_0218A504.shakeX.h.hi;
        D_0218A504.y.h.hi = D_0218A504.baseY.h.hi - D_0218A504.shakeY.h.hi;
        if (D_0218A86C->layers[0].scroll == 0) {
            D_0218A504.layerX[0].h.hi = D_0218A504.baseX.h.hi - D_0218A504.shakeX.h.hi;
            D_0218A504.layerY[0].h.hi = D_0218A504.baseY.h.hi - D_0218A504.shakeY.h.hi;
        } else {
            s32 speedX = D_0218A86C->layers[0].speedX;
            s32 speedY = D_0218A86C->layers[0].speedY;

            D_0218A504.layerX[0].w += PERCENT_TO_FX_X(speedX);
            D_0218A504.layerY[0].w += PERCENT_TO_FX_Y(speedY);
        }
        if (D_0218A86C->layers[1].scroll == 0) {
            D_0218A504.layerX[1].h.hi = D_0218A504.baseX.h.hi - D_0218A504.shakeX.h.hi;
            D_0218A504.layerY[1].h.hi = D_0218A504.baseY.h.hi - D_0218A504.shakeY.h.hi;
        } else {
            s32 speedX = D_0218A86C->layers[1].speedX;
            s32 speedY = D_0218A86C->layers[1].speedY;

            D_0218A504.layerX[1].w += PERCENT_TO_FX_X(speedX);
            D_0218A504.layerY[1].w += PERCENT_TO_FX_Y(speedY);
        }
        if (D_0218A86C->layers[2].scroll == 0) {
            D_0218A504.layerX[2].h.hi = D_0218A504.baseX.h.hi - D_0218A504.shakeX.h.hi;
            D_0218A504.layerY[2].h.hi = D_0218A504.baseY.h.hi - D_0218A504.shakeY.h.hi;
        } else {
            s32 speedX = D_0218A86C->layers[2].speedX;
            s32 speedY = D_0218A86C->layers[2].speedY;

            D_0218A504.layerX[2].w += PERCENT_TO_FX_X(speedX);
            D_0218A504.layerY[2].w += PERCENT_TO_FX_Y(speedY);
        }
    }
}

/* 0x02202AD0 */
void func_ov00_02202AD0(void)
{
    Req load;
    s16 *x0;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    s16 *x2;
    s16 *y2;
    s16 *x;
    s16 *y;

    sub_0208245c();
    __clear(&load, sizeof(load));
    if (D_0218A868 == 0) {
        return;
    }
    func_ov00_02201BA0();

    x0 = &D_0218A4A0.layerX[0].h.hi;
    y0 = &D_0218A4A0.layerY[0].h.hi;
    x1 = &D_0218A4A0.layerX[1].h.hi;
    y1 = &D_0218A4A0.layerY[1].h.hi;
    x2 = &D_0218A4A0.layerX[2].h.hi;
    y2 = &D_0218A4A0.layerY[2].h.hi;
    x = &D_0218A4A0.x.h.hi;
    y = &D_0218A4A0.y.h.hi;

    if (*x < 0) {
        *x = 0;
    }
    if (*y < 0) {
        *y = 0;
    }
    if (*x > D_0218A4A0.w * 8 - 0x100) {
        *x = D_0218A4A0.w * 8 - 0x100;
    }
    if (*y > D_0218A4A0.h * 8 - 0xc0) {
        *y = D_0218A4A0.h * 8 - 0xc0;
    }
    if (D_0218A868->layers[0].scroll != 0) {
        if (*x0 < 0) {
            *x0 = D_0218A4A0.layerW[0] * 8;
        }
        if (*y0 < 0) {
            *y0 = D_0218A4A0.layerH[0] * 8;
        }
        if (*x0 > D_0218A4A0.layerW[0] * 8) {
            *x0 = 0;
        }
        if (*y0 > D_0218A4A0.layerH[0] * 8) {
            *y0 = 0;
        }
    } else {
        if (*x0 < 0) {
            *x0 = 0;
        }
        if (*y0 < 0) {
            *y0 = 0;
        }
        if (*x0 > D_0218A4A0.layerW[0] * 8 - 0x100) {
            *x0 = D_0218A4A0.layerW[0] * 8 - 0x100;
        }
        if (*y0 > D_0218A4A0.layerH[0] * 8 - 0xc0) {
            *y0 = D_0218A4A0.layerH[0] * 8 - 0xc0;
        }
    }
    if (D_0218A868->layers[1].scroll != 0) {
        if (*x1 < 0) {
            *x1 = D_0218A4A0.layerW[1] * 8;
        }
        if (*y1 < 0) {
            *y1 = D_0218A4A0.layerH[1] * 8;
        }
        if (*x1 > D_0218A4A0.layerW[1] * 8) {
            *x1 = 0;
        }
        if (*y1 > D_0218A4A0.layerH[1] * 8) {
            *y1 = 0;
        }
    } else {
        if (*x1 < 0) {
            *x1 = 0;
        }
        if (*y1 < 0) {
            *y1 = 0;
        }
        if (*x1 > D_0218A4A0.layerW[1] * 8 - 0x100) {
            *x1 = D_0218A4A0.layerW[1] * 8 - 0x100;
        }
        if (*y1 > D_0218A4A0.layerH[1] * 8 - 0xc0) {
            *y1 = D_0218A4A0.layerH[1] * 8 - 0xc0;
        }
    }
    if (D_0218A868->layers[2].scroll != 0) {
        if (*x2 < 0) {
            *x2 = D_0218A4A0.layerW[2] * 8;
        }
        if (*y2 < 0) {
            *y2 = D_0218A4A0.layerH[2] * 8;
        }
        if (*x2 > D_0218A4A0.layerW[2] * 8) {
            *x2 = 0;
        }
        if (*y2 > D_0218A4A0.layerH[2] * 8) {
            *y2 = 0;
        }
    } else {
        if (*x2 < 0) {
            *x2 = 0;
        }
        if (*y2 < 0) {
            *y2 = 0;
        }
        if (*x2 > D_0218A4A0.layerW[2] * 8 - 0x100) {
            *x2 = D_0218A4A0.layerW[2] * 8 - 0x100;
        }
        if (*y2 > D_0218A4A0.layerH[2] * 8 - 0xc0) {
            *y2 = D_0218A4A0.layerH[2] * 8 - 0xc0;
        }
    }
    if (data_ov00_022172E0 != 0) {
        sub_0207ec20(data_ov00_022172E0->cells, data_0218CA0C[0], D_0218A4A0.layerX[0].h.hi >> 3, D_0218A4A0.layerY[0].h.hi >> 3, D_0218A4A0.layerW[0], D_0218A4A0.layerH[0]);
        load.src = data_0218CA0C[0];
        load.dst = sub_020026c0();
        load.size = 0x1000;
        sub_02049f5c(&load);
        sub_0204b62c(2, D_0218A4A0.layerX[0].h.hi & 7, D_0218A4A0.layerY[0].h.hi & 7);
    }
    if (data_ov00_022172F0 != 0) {
        sub_0207ec20(data_ov00_022172F0->cells, data_0218CA0C[1], D_0218A4A0.layerX[1].h.hi >> 3, D_0218A4A0.layerY[1].h.hi >> 3, D_0218A4A0.layerW[1], D_0218A4A0.layerH[1]);
        load.src = data_0218CA0C[1];
        load.dst = sub_020025b4();
        load.size = 0x1000;
        sub_02049f5c(&load);
        sub_0204b62c(3, D_0218A4A0.layerX[1].h.hi & 7, D_0218A4A0.layerY[1].h.hi & 7);
    }
}

/* 0x02202F40 */
void func_ov00_02202F40(void)
{
    Req load;
    s16 *x0;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    s16 *x2;
    s16 *y2;
    s16 *x;
    s16 *y;

    sub_0208245c();
    __clear(&load, sizeof(load));
    if (D_0218A86C == 0) {
        return;
    }
    func_ov00_02202324();

    x0 = &D_0218A504.layerX[0].h.hi;
    y0 = &D_0218A504.layerY[0].h.hi;
    x1 = &D_0218A504.layerX[1].h.hi;
    y1 = &D_0218A504.layerY[1].h.hi;
    x2 = &D_0218A504.layerX[2].h.hi;
    y2 = &D_0218A504.layerY[2].h.hi;
    x = &D_0218A504.x.h.hi;
    y = &D_0218A504.y.h.hi;

    if (*x < 0) {
        *x = 0;
    }
    if (*y < 0) {
        *y = 0;
    }
    if (*x > D_0218A504.w * 8 - 0x100) {
        *x = D_0218A504.w * 8 - 0x100;
    }
    if (*y > D_0218A504.h * 8 - 0xc0) {
        *y = D_0218A504.h * 8 - 0xc0;
    }
    if (D_0218A86C->layers[0].scroll != 0) {
        if (*x0 < 0) {
            *x0 = D_0218A504.layerW[0] * 8;
        }
        if (*y0 < 0) {
            *y0 = D_0218A504.layerH[0] * 8;
        }
        if (*x0 > D_0218A504.layerW[0] * 8) {
            *x0 = 0;
        }
        if (*y0 > D_0218A504.layerH[0] * 8) {
            *y0 = 0;
        }
    } else {
        if (*x0 < 0) {
            *x0 = 0;
        }
        if (*y0 < 0) {
            *y0 = 0;
        }
        if (*x0 > D_0218A504.layerW[0] * 8 - 0x100) {
            *x0 = D_0218A504.layerW[0] * 8 - 0x100;
        }
        if (*y0 > D_0218A504.layerH[0] * 8 - 0xc0) {
            *y0 = D_0218A504.layerH[0] * 8 - 0xc0;
        }
    }
    if (D_0218A86C->layers[1].scroll != 0) {
        if (*x1 < 0) {
            *x1 = D_0218A504.layerW[1] * 8;
        }
        if (*y1 < 0) {
            *y1 = D_0218A504.layerH[1] * 8;
        }
        if (*x1 > D_0218A504.layerW[1] * 8) {
            *x1 = 0;
        }
        if (*y1 > D_0218A504.layerH[1] * 8) {
            *y1 = 0;
        }
    } else {
        if (*x1 < 0) {
            *x1 = 0;
        }
        if (*y1 < 0) {
            *y1 = 0;
        }
        if (*x1 > D_0218A504.layerW[1] * 8 - 0x100) {
            *x1 = D_0218A504.layerW[1] * 8 - 0x100;
        }
        if (*y1 > D_0218A504.layerH[1] * 8 - 0xc0) {
            *y1 = D_0218A504.layerH[1] * 8 - 0xc0;
        }
    }
    if (D_0218A86C->layers[2].scroll != 0) {
        if (*x2 < 0) {
            *x2 = D_0218A504.layerW[2] * 8;
        }
        if (*y2 < 0) {
            *y2 = D_0218A504.layerH[2] * 8;
        }
        if (*x2 > D_0218A504.layerW[2] * 8) {
            *x2 = 0;
        }
        if (*y2 > D_0218A504.layerH[2] * 8) {
            *y2 = 0;
        }
    } else {
        if (*x2 < 0) {
            *x2 = 0;
        }
        if (*y2 < 0) {
            *y2 = 0;
        }
        if (*x2 > D_0218A504.layerW[2] * 8 - 0x100) {
            *x2 = D_0218A504.layerW[2] * 8 - 0x100;
        }
        if (*y2 > D_0218A504.layerH[2] * 8 - 0xc0) {
            *y2 = D_0218A504.layerH[2] * 8 - 0xc0;
        }
    }
    if (data_ov00_022172F4 != 0) {
        sub_0207ec20(data_ov00_022172F4->cells, D_0218AA0C[0], D_0218A504.layerX[0].h.hi >> 3, D_0218A504.layerY[0].h.hi >> 3, D_0218A504.layerW[0], D_0218A504.layerH[0]);
        load.src = D_0218AA0C[0];
        load.dst = sub_02002640();
        load.size = 0x1000;
        sub_02049f5c(&load);
        sub_0204b64c(2, D_0218A504.layerX[0].h.hi & 7, D_0218A504.layerY[0].h.hi & 7);
    }
    if (data_ov00_02217308 != 0) {
        sub_0207ec20(data_ov00_02217308->cells, D_0218AA0C[1], D_0218A504.layerX[1].h.hi >> 3, D_0218A504.layerY[1].h.hi >> 3, D_0218A504.layerW[1], D_0218A504.layerH[1]);
        load.src = D_0218AA0C[1];
        load.dst = sub_02002534();
        load.size = 0x1000;
        sub_02049f5c(&load);
        sub_0204b64c(3, D_0218A504.layerX[1].h.hi & 7, D_0218A504.layerY[1].h.hi & 7);
    }
}

/* 0x022033B0 */
void func_ov00_022033B0(void)
{
    s32 i;
    s16 m = -1;
    MapPalAnim *p;
    if (D_0218A868 == 0) {
        return;
    }
    p = D_0218A868->anims;
    for (i = 0; i < 8; i++) {
        if (p->id != 0xffff) {
            s16 dx = p->b - p->a;
            s16 lim = 10000;
            s16 base = p->a;
            s16 n;
            if (dx < 0) {
                dx *= -1;
                lim *= -1;
                base = p->b;
            }
            n = dx + 1;
            switch (p->type) {
            case 0:
                if (D_0218A8AC[i] == m) {
                    D_0218A8AC[i] = sub_0204d180(base + p->id * 16, n, p->d, p->c, lim);
                }
                break;
            case 1:
                if (D_0218A8AC[i] == m) {
                    D_0218A8AC[i] = sub_0204d4a0(base + p->id * 16, n, p->d, p->c, lim);
                }
                break;
            }
        }
        p++;
    }
}

/* 0x022034D0 */
void func_ov00_022034D0(void)
{
    s32 i;
    s16 m = -1;
    MapPalAnim *p;
    if (D_0218A86C == 0) {
        return;
    }
    p = D_0218A86C->anims;
    for (i = 0; i < 8; i++) {
        if (p->id != 0xffff) {
            s16 dx = p->b - p->a;
            s16 lim = 10000;
            s16 base = p->a;
            s16 n;
            if (dx < 0) {
                dx *= -1;
                lim *= -1;
                base = p->b;
            }
            n = dx + 1;
            switch (p->type) {
            case 0:
                if (D_0218A8EC[i] == m) {
                    D_0218A8EC[i] = sub_0204d1b0(base + p->id * 16, n, p->d, p->c, lim);
                }
                break;
            case 1:
                if (D_0218A8EC[i] == m) {
                    D_0218A8EC[i] = sub_0204d4d0(base + p->id * 16, n, p->d, p->c, lim);
                }
                break;
            }
        }
        p++;
    }
}

/* 0x022035F0 */
void func_ov00_022035F0(void)
{
    s32 i = 0;
    do {
        if (D_0218A8AC[i] != -1) {
            sub_0204d430(D_0218A8AC[i]);
            D_0218A8AC[i] = -1;
        }
        i++;
    } while (i < 8);
}

/* 0x02203628 */
void func_ov00_02203628(void)
{
    s32 i = 0;
    do {
        if (D_0218A8EC[i] != -1) {
            sub_0204d444(D_0218A8EC[i]);
            D_0218A8EC[i] = -1;
        }
        i++;
    } while (i < 8);
}

/* 0x02203660 */
void func_ov00_02203660(void)
{
    sub_020604e8();
    func_ov00_021FEE60();
    func_ov00_02200C64();
    sub_0204cba0(0x4000, 1, &data_ov00_022172D4);
}

/* 0x02203688 */
void func_ov00_02203688(void)
{
    sub_02060524();
    func_ov00_021FEE9C();
    func_02200C94();
    sub_0204cbb4(0x4000, 1, &data_ov00_022172DA);
}

/* 0x022036B0 */
void func_ov00_022036B0(s32 v)
{
    g_021357C8.map.unk0 = sub_0203e58c(v);
}

/* 0x022036C8 */
void func_022036C8(void)
{
    /* the field .scroll; written as an offset because the ROM loads the start 0213AC20 and adds 0x2530 (with the field: one
       literal, 6 words off) */
    sub_0201a0e8((void *)((u32)&g_021357C8.map + 0x2530), &D_0218A504, 0x64);
    func_ov00_02204AC8();
}

/* 0x022036F4 */
void func_ov00_022036F4(void)
{
    MapScroll *p = &g_021357C8.map.scroll;
    s32 saved;
    reg_GX_POWCNT |= 0x8000;
    func_ov00_022007AC();
    sub_020603f0();
    func_ov00_021FEE14();
    func_ov00_022009DC(p->map, p->x.h.hi, p->y.h.hi);
    saved = D_0218A504.task;
    sub_0204cbb4(0xc000, 1, &p->unk5C);
    sub_0204c1b4();
    sub_0201a0e8(&D_0218A504, p, 0x64);
    D_0218A504.task = saved;
    func_ov00_02204AF0();
    sub_0206659c();
    sub_020667a8();
}

/* 0x02203778 */
void func_ov00_02203778(void *a)
{
    func_ov00_022036F4();
    sub_0203e5c8(a, sub_0203e5b4(g_021357C8.map.unk0));
}

/* 0x022037A4 */
void func_ov00_022037A4(void)
{
    sub_0202ea98(0xc1d);
}

/* 0x022037B8 */
void func_ov00_022037B8(u16 v)
{
    D_0218A4A0.id = v;
}

/* 0x022037C8 */
void func_ov00_022037C8(u16 v)
{
    D_0218A504.id = v;
}

/* 0x022037D8 */
void func_ov00_022037D8(s32 v)
{
    D_0218A504.unk5E = v;
}

/* 0x022037E8 */
s16 func_ov00_022037E8(void)
{
    return D_0218A504.unk5E;
}

/* 0x022037F8 */
void func_ov00_022037F8(s32 v)
{
    D_0218A504.unk52 = v;
}

/* 0x02203808 */
u16 func_ov00_02203808(void)
{
    return D_0218A504.unk52;
}

/* 0x02203818 */
void func_ov00_02203818(s16 x, s16 y, s32 sp)
{
    Split32 a, b;
    s16 len;
    s32 dx, dy;
    MapConfig *c;
    D_0218A4A0.baseX.w = 0;
    D_0218A4A0.baseY.w = 0;
    D_0218A4A0.baseX.h.hi = x;
    D_0218A4A0.baseY.h.hi = y;
    if (sp != -1) {
        c = D_0218A868;
        if (c->layers[0].scroll == 0) {
            dx = x - D_0218A4A0.layerX[0].h.hi;
            dy = y - D_0218A4A0.layerY[0].h.hi;
            a.h.hi = dx;
            b.h.hi = dy;
            len = (s16)sub_020287b0((float)(dx * dx + dy * dy));
        } else if (c->layers[1].scroll == 0) {
            dx = x - D_0218A4A0.layerX[1].h.hi;
            dy = y - D_0218A4A0.layerY[1].h.hi;
            a.h.hi = dx;
            b.h.hi = dy;
            len = (s16)sub_020287b0((float)(dx * dx + dy * dy));
        } else if (c->layers[2].scroll == 0) {
            dx = x - D_0218A4A0.layerX[2].h.hi;
            dy = y - D_0218A4A0.layerY[2].h.hi;
            a.h.hi = dx;
            b.h.hi = dy;
            len = (s16)sub_020287b0((float)(dx * dx + dy * dy));
        }
        if (len == 0) {
            len = 1;
        }
        D_0218A4A0.stepX = sp * (a.w / len);
        D_0218A4A0.stepY = sp * (b.w / len);
        D_0218A4A0.shakeX.w = a.w;
        D_0218A4A0.shakeY.w = b.w;
        D_0218A4A0.dirX = 0;
        D_0218A4A0.dirY = 0;
        if (a.h.hi > 0) {
            D_0218A4A0.dirX = -1;
        } else if (a.h.hi < 0) {
            D_0218A4A0.dirX = 1;
        }
        if (b.h.hi > 0) {
            D_0218A4A0.dirY = -1;
        } else if (b.h.hi < 0) {
            D_0218A4A0.dirY = 1;
        }
    } else {
        D_0218A4A0.shakeX.w = 0;
        D_0218A4A0.shakeY.w = 0;
        D_0218A4A0.stepX = 0;
        D_0218A4A0.stepY = 0;
        D_0218A4A0.dirX = 0;
        D_0218A4A0.dirY = 0;
    }
}

/* 0x022039EC */
void func_ov00_022039EC(s16 x, s16 y, s32 sp)
{
    Split32 a, b;
    s16 len;
    s32 dx, dy;
    MapConfig *c;
    D_0218A504.baseX.w = 0;
    D_0218A504.baseY.w = 0;
    D_0218A504.baseX.h.hi = x;
    D_0218A504.baseY.h.hi = y;
    if (sp != -1) {
        c = D_0218A86C;
        if (c->layers[0].scroll == 0) {
            dx = x - D_0218A504.layerX[0].h.hi;
            dy = y - D_0218A504.layerY[0].h.hi;
            a.h.hi = dx;
            b.h.hi = dy;
            len = (s16)sub_020287b0((float)(dx * dx + dy * dy));
        } else if (c->layers[1].scroll == 0) {
            dx = x - D_0218A504.layerX[1].h.hi;
            dy = y - D_0218A504.layerY[1].h.hi;
            a.h.hi = dx;
            b.h.hi = dy;
            len = (s16)sub_020287b0((float)(dx * dx + dy * dy));
        } else if (c->layers[2].scroll == 0) {
            dx = x - D_0218A504.layerX[2].h.hi;
            dy = y - D_0218A504.layerY[2].h.hi;
            a.h.hi = dx;
            b.h.hi = dy;
            len = (s16)sub_020287b0((float)(dx * dx + dy * dy));
        }
        if (len == 0) {
            len = 1;
        }
        D_0218A504.stepX = sp * (a.w / len);
        D_0218A504.stepY = sp * (b.w / len);
        D_0218A504.shakeX.w = a.w;
        D_0218A504.shakeY.w = b.w;
        D_0218A504.dirX = 0;
        D_0218A504.dirY = 0;
        if (a.h.hi > 0) {
            D_0218A504.dirX = -1;
        } else if (a.h.hi < 0) {
            D_0218A504.dirX = 1;
        }
        if (b.h.hi > 0) {
            D_0218A504.dirY = -1;
        } else if (b.h.hi < 0) {
            D_0218A504.dirY = 1;
        }
    } else {
        D_0218A504.shakeX.w = 0;
        D_0218A504.shakeY.w = 0;
        D_0218A504.stepX = 0;
        D_0218A504.stepY = 0;
        D_0218A504.dirX = 0;
        D_0218A504.dirY = 0;
    }
}

/* 0x02203BC0 */
void func_ov00_02203BC0(s16 x, s16 y, s32 sp)
{
    Split32 a, b;
    s16 len;
    D_0218A4A0.baseX.w = 0;
    D_0218A4A0.baseY.w = 0;
    D_0218A4A0.baseX.h.hi = D_0218A4A0.layerX[0].h.hi + x;
    D_0218A4A0.baseY.h.hi = D_0218A4A0.layerY[0].h.hi + y;
    if (sp != -1) {
        a.h.hi = x;
        b.h.hi = y;
        len = (s16)sub_020287b0((float)(x * x + y * y));
        if (len == 0) {
            len = 1;
        }
        D_0218A4A0.stepX = sp * (a.w / len);
        D_0218A4A0.stepY = sp * (b.w / len);
        D_0218A4A0.shakeX.w = a.w;
        D_0218A4A0.shakeY.w = b.w;
        D_0218A4A0.dirX = 0;
        D_0218A4A0.dirY = 0;
        if (a.h.hi > 0) {
            D_0218A4A0.dirX = -1;
        } else if (a.h.hi < 0) {
            D_0218A4A0.dirX = 1;
        }
        if (b.h.hi > 0) {
            D_0218A4A0.dirY = -1;
        } else if (b.h.hi < 0) {
            D_0218A4A0.dirY = 1;
        }
    } else {
        D_0218A4A0.shakeX.w = 0;
        D_0218A4A0.shakeY.w = 0;
        D_0218A4A0.stepX = 0;
        D_0218A4A0.stepY = 0;
        D_0218A4A0.dirX = 0;
        D_0218A4A0.dirY = 0;
    }
}

/* 0x02203CF0 */
void func_ov00_02203CF0(s16 x, s16 y, s32 sp)
{
    Split32 a, b;
    s16 len;
    D_0218A504.baseX.w = 0;
    D_0218A504.baseY.w = 0;
    D_0218A504.baseX.h.hi = D_0218A504.layerX[0].h.hi + x;
    D_0218A504.baseY.h.hi = D_0218A504.layerY[0].h.hi + y;
    if (sp != -1) {
        a.h.hi = x;
        b.h.hi = y;
        len = (s16)sub_020287b0((float)(x * x + y * y));
        if (len == 0) {
            len = 1;
        }
        D_0218A504.stepX = sp * (a.w / len);
        D_0218A504.stepY = sp * (b.w / len);
        D_0218A504.shakeX.w = a.w;
        D_0218A504.shakeY.w = b.w;
        D_0218A504.dirX = 0;
        D_0218A504.dirY = 0;
        if (a.h.hi > 0) {
            D_0218A504.dirX = -1;
        } else if (a.h.hi < 0) {
            D_0218A504.dirX = 1;
        }
        if (b.h.hi > 0) {
            D_0218A504.dirY = -1;
        } else if (b.h.hi < 0) {
            D_0218A504.dirY = 1;
        }
    } else {
        D_0218A504.shakeX.w = 0;
        D_0218A504.shakeY.w = 0;
        D_0218A504.stepX = 0;
        D_0218A504.stepY = 0;
        D_0218A504.dirX = 0;
        D_0218A504.dirY = 0;
    }
}

/* The next four had no C in src; written from the ROM. Main and sub screen: stop the scrolling where the view
 * is now; 1 when no scrolling is left. */
/* 0x02203E20 */
void func_ov00_02203E20(void)
{
    D_0218A4A0.baseX.w = 0;
    D_0218A4A0.baseY.w = 0;
    D_0218A4A0.baseX.h.hi = D_0218A4A0.x.h.hi;
    D_0218A4A0.baseY.h.hi = D_0218A4A0.y.h.hi;
    D_0218A4A0.shakeX.w = 0;
    D_0218A4A0.shakeY.w = 0;
    D_0218A4A0.stepX = 0;
    D_0218A4A0.stepY = 0;
    D_0218A4A0.dirX = 0;
    D_0218A4A0.dirY = 0;
}

/* 0x02203E60 */
void func_ov00_02203E60(void)
{
    D_0218A504.baseX.w = 0;
    D_0218A504.baseY.w = 0;
    D_0218A504.baseX.h.hi = D_0218A504.x.h.hi;
    D_0218A504.baseY.h.hi = D_0218A504.y.h.hi;
    D_0218A504.shakeX.w = 0;
    D_0218A504.shakeY.w = 0;
    D_0218A504.stepX = 0;
    D_0218A504.stepY = 0;
    D_0218A504.dirX = 0;
    D_0218A504.dirY = 0;
}

/* 0x02203EA0 */
s32 func_ov00_02203EA0(void)
{
    return D_0218A4A0.shakeX.w == 0 && D_0218A4A0.shakeY.w == 0;
}

/* 0x02203EC4 */
s32 func_ov00_02203EC4(void)
{
    return D_0218A504.shakeX.w == 0 && D_0218A504.shakeY.w == 0;
}
