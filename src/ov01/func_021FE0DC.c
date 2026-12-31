#include "types.h"

typedef union OamAttr021FE0DC {
    struct {
        u16 attr0;
        u16 attr1;
        u16 attr2;
        u16 attr3;
    } h;
    struct {
        u32 attr01;
        u32 attr23;
    } w;
    struct {
        u32 y : 8;
        u32 rsMode : 2;
        u32 objMode : 2;
        u32 mosaic : 1;
        u32 colorMode : 1;
        u32 shape : 2;
        u32 x : 9;
        u32 rsParam : 5;
        u32 size : 2;
        u32 charNo : 10;
        u32 priority : 2;
        u32 cParam : 4;
        u32 pad : 16;
    } f;
} OamAttr021FE0DC;

typedef struct CellOam021FE0DC {
    u16 attr0;
    u16 attr1;
    u16 attr2;
} CellOam021FE0DC;

typedef struct Cell021FE0DC {
    u16 numOams;
    u16 attr;
    CellOam021FE0DC *oams;
} Cell021FE0DC;

typedef struct CellAnm021FE0DC {
    u8 pad0[0x2C];
    Cell021FE0DC *cell;
} CellAnm021FE0DC;

typedef struct AnmSeq021FE0DC {
    u16 numFrames;
    u16 loopStart;
    u32 type;
} AnmSeq021FE0DC;

typedef struct AnmBank021FE0DC {
    u16 numSequences;
} AnmBank021FE0DC;

typedef struct Request021FE0DC {
    u16 flags;
    u16 unk2;
    u8 *src;                /* 0x04 */
    u32 dst;                /* 0x08 */
    s32 unkC;
    s32 unk10;
    u16 size;               /* 0x14 */
    u16 unk16;
} Request021FE0DC;

typedef struct CharData021FE0DC {
    u8 pad0[0x14];
    u8 *data;               /* 0x14 */
} CharData021FE0DC;

typedef struct CellBank021FE0DC {
    u16 numCells;
    u16 attr;
    Cell021FE0DC *cells;    /* 0x04 */
} CellBank021FE0DC;

typedef struct Sprite021FE0DC {
    u8 pad0[2];
    s16 x;                  /* 0x02 */
    u8 pad4[2];
    s16 y;                  /* 0x06 */
    u8 pad8[0x1A];
    u16 id;                 /* 0x22 */
    u8 pad24[4];
    u32 flags;              /* 0x28 */
    s16 cell;               /* 0x2C */
    s16 shownCell;          /* 0x2E */
    s16 time;               /* 0x30 */
    u16 seq;                /* 0x32 */
    u16 frame;              /* 0x34 */
    u16 charBase;           /* 0x36 */
    u16 palette;            /* 0x38 */
    u16 priority;           /* 0x3A */
    s16 loopMax;            /* 0x3C */
    s16 loopCount;          /* 0x3E */
    s16 charScale;          /* 0x40 */
    u16 shadow;             /* 0x42 */
    CharData021FE0DC *chars;        /* 0x44 */
    CellBank021FE0DC *cellBank;     /* 0x48 */
    CellAnm021FE0DC *anim;          /* 0x4C */
    AnmBank021FE0DC *anmBank;       /* 0x50 */
    u16 *charSize;                  /* 0x54 */
    u8 pad58[8];
    u8 finished;            /* 0x60 */
} Sprite021FE0DC;

extern Sprite021FE0DC *g_ov01_0221A978[];
extern u8 g_ov01_0221A950;
extern u8 g_ov01_02227234[];
extern s16 g_ov01_022074C0[];

void sub_021fe71c(void);
void sub_0207c3c8(s32 id, s32 x, s32 y);
void sub_0207c250(s32 id, s32 mask);
void sub_0207c2bc(s32 id, s32 mask);
void sub_0207d4b0(s32 id);
void sub_0207d518(s32 id);
s32 sub_021fda1c(Sprite021FE0DC *spr);
void sub_02049f5c(Request021FE0DC *req);
AnmSeq021FE0DC *sub_020c7658(AnmBank021FE0DC *bank, u32 seq);
void sub_020c80b0(CellAnm021FE0DC *anim, AnmSeq021FE0DC *seq);
void sub_020c8088(CellAnm021FE0DC *anim, u16 frame);
void sub_020754a4(OamAttr021FE0DC *oam, u16 a);

void func_ov01_021FE0DC(void)
{
    Request021FE0DC req = { 0 };
    OamAttr021FE0DC oam;
    OamAttr021FE0DC pos;
    s32 i;
    s32 j;

    sub_021fe71c();
    for (i = 0; i < 5; i++) {
        Sprite021FE0DC *spr = g_ov01_0221A978[i];
        Cell021FE0DC *cell;
        AnmSeq021FE0DC *seq;
        u8 *data;
        s16 x;
        s16 y;

        if (!(spr->flags & 1)) {
            continue;
        }
        if (g_ov01_0221A950 != 0) {
            spr->time++;
        }
        spr->finished = 0;
        x = spr->x;
        y = spr->y;
        if (spr->shadow != 0xffff) {
            sub_0207c3c8(spr->shadow, x, y + 0x60);
            if (spr->flags & 0x10) {
                sub_0207c250(spr->shadow, 0x10);
            } else {
                sub_0207c2bc(spr->shadow, 0x10);
            }
            if (spr->flags & 0x20) {
                sub_0207d4b0(spr->shadow);
            } else {
                sub_0207d518(spr->shadow);
            }
        }
        if (spr->flags & 0x10) {
            continue;
        }

        data = spr->chars->data;
        spr->cell = sub_021fda1c(spr);
        if (spr->cell == -1) {
            spr->loopCount++;
            if (spr->loopMax == -1) {
                spr->loopCount = 0;
                spr->time = 0;
                spr->frame = 0;
                spr->cell = sub_021fda1c(spr);
            } else if (spr->loopCount >= spr->loopMax) {
                spr->time--;
                spr->frame = 0;
                spr->cell = sub_021fda1c(spr);
                spr->finished = 1;
            } else {
                spr->time = 0;
                spr->frame = 0;
                spr->cell = sub_021fda1c(spr);
            }
        }

        cell = spr->cellBank->cells;
        if (spr->cell != spr->shownCell || g_ov01_02227234[spr->id] != 0) {
            req.src = data + spr->cell * *spr->charSize * 64;
            req.dst = (spr->charBase + g_ov01_022074C0[1]) * 128 + 0x6600000;
            req.size = *spr->charSize * 64;
            sub_02049f5c(&req);
            g_ov01_02227234[spr->id] = 0;
        }
        seq = sub_020c7658(spr->anmBank, spr->seq);
        if (seq == 0) {
            seq = sub_020c7658(spr->anmBank, 0);
        }
        sub_020c80b0(spr->anim, seq);
        sub_020c8088(spr->anim, spr->frame);

        for (j = cell->numOams - 1; j >= 0; j--) {
            s32 w;
            s32 h;
            s16 dx;
            s16 dy;
            s32 left;
            s32 top;
            CellOam021FE0DC *src;

            pos.h.attr0 = spr->anim->cell->oams[(u16)j].attr0;
            pos.h.attr1 = spr->anim->cell->oams[(u16)j].attr1;
            pos.h.attr2 = spr->anim->cell->oams[(u16)j].attr2;
            src = &cell->oams[(u16)j];
            oam.h.attr0 = src->attr0;
            oam.h.attr1 = src->attr1;
            oam.h.attr2 = src->attr2;

            dx = oam.f.x - (oam.f.x >= 0x100 ? 0x200 : 0);
            dy = oam.f.y - (oam.f.y >= 0x80 ? 0x100 : 0);
            switch (oam.w.attr01 & 0xC000C000) {
            case 0x00000000:
                w = 8;
                h = 8;
                break;
            case 0x40000000:
                w = 0x10;
                h = 0x10;
                break;
            case 0x80000000:
                w = 0x20;
                h = 0x20;
                break;
            case 0xC0000000:
                w = 0x40;
                h = 0x40;
                break;
            case 0x00004000:
                w = 0x10;
                h = 8;
                break;
            case 0x40004000:
                w = 0x20;
                h = 8;
                break;
            case 0x80004000:
                w = 0x20;
                h = 0x10;
                break;
            case 0xC0004000:
                w = 0x40;
                h = 0x20;
                break;
            case 0x00008000:
                w = 8;
                h = 0x10;
                break;
            case 0x40008000:
                w = 8;
                h = 0x20;
                break;
            case 0x80008000:
                w = 0x10;
                h = 0x20;
                break;
            case 0xC0008000:
                w = 0x20;
                h = 0x40;
                break;
            }

            left = x + dx;
            if (left >= 0x100 || w + left <= 0) {
                continue;
            }
            top = y + dy;
            if (top >= 0xC0 || h + top <= 0) {
                continue;
            }

            oam.f.x = x + pos.f.x;
            oam.f.y = y + pos.f.y;
            oam.f.charNo = (oam.f.charNo * spr->charScale) >> 7;
            oam.f.charNo = spr->charBase + g_ov01_022074C0[1] + oam.f.charNo;
            oam.f.cParam = spr->palette;
            oam.f.priority = spr->priority;
            if (spr->flags & 0x20) {
                oam.f.objMode = 1;
            } else {
                oam.f.objMode = 0;
            }
            sub_020754a4(&oam, 8);
        }
        spr->shownCell = spr->cell;
    }
}


