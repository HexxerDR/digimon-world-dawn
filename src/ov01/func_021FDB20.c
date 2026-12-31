#include "types.h"

typedef union OamAttr021FDB20 {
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
} OamAttr021FDB20;

typedef struct CellOam021FDB20 {
    u16 attr0;
    u16 attr1;
    u16 attr2;
} CellOam021FDB20;

typedef struct Cell021FDB20 {
    u16 numOams;
    u16 attr;
    CellOam021FDB20 *oams;
} Cell021FDB20;

typedef struct CellAnm021FDB20 {
    u8 pad0[0x2C];
    Cell021FDB20 *cell;
} CellAnm021FDB20;

typedef struct AnmSeq021FDB20 {
    u16 numFrames;
    u16 loopStart;
    u32 type;
} AnmSeq021FDB20;

typedef struct AnmBank021FDB20 {
    u16 numSequences;
} AnmBank021FDB20;

typedef struct Request021FDB20 {
    u16 flags;
    u16 unk2;
    u8 *src;                /* 0x04 */
    u32 dst;                /* 0x08 */
    s32 unkC;
    s32 unk10;
    u16 size;               /* 0x14 */
    u16 unk16;
} Request021FDB20;

typedef struct CharData021FDB20 {
    u8 pad0[0x14];
    u8 *data;               /* 0x14 */
} CharData021FDB20;

typedef struct CellBank021FDB20 {
    u16 numCells;
    u16 attr;
    Cell021FDB20 *cells;    /* 0x04 */
} CellBank021FDB20;

typedef struct Sprite021FDB20 {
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
    CharData021FDB20 *chars;        /* 0x44 */
    CellBank021FDB20 *cellBank;     /* 0x48 */
    CellAnm021FDB20 *anim;          /* 0x4C */
    AnmBank021FDB20 *anmBank;       /* 0x50 */
    u16 *charSize;                  /* 0x54 */
    u8 pad58[8];
    u8 finished;            /* 0x60 */
} Sprite021FDB20;

typedef struct Camera021FDB20 {
    u8 pad0[2];
    s16 x;                  /* 0x02 */
    u8 pad4[6];
    s16 y;                  /* 0x0A */
} Camera021FDB20;

extern Sprite021FDB20 *g_ov01_0221A964[];
extern u8 g_ov01_0221A950;
extern Camera021FDB20 g_arm9_0218A870;
extern u8 g_ov01_022273D4[];
extern s16 g_ov01_022074C0[];

void sub_021fe670(void);
void sub_0207c37c(s32 id, s32 x, s32 y);
void sub_0207c21c(s32 id, s32 mask);
void sub_0207c284(s32 id, s32 mask);
void sub_0207d4b0(s32 id);
void sub_0207d518(s32 id);
s32 sub_021fda1c(Sprite021FDB20 *spr);
void sub_02049f5c(Request021FDB20 *req);
AnmSeq021FDB20 *sub_020c7658(AnmBank021FDB20 *bank, u32 seq);
void sub_020c80b0(CellAnm021FDB20 *anim, AnmSeq021FDB20 *seq);
void sub_020c8088(CellAnm021FDB20 *anim, u16 frame);
void sub_020752f8(OamAttr021FDB20 *oam, u16 a);

void func_ov01_021FDB20(void)
{
    Request021FDB20 req = { 0 };
    OamAttr021FDB20 oam;
    OamAttr021FDB20 pos;
    s32 i;
    s32 j;

    sub_021fe670();
    for (i = 0; i < 5; i++) {
        Sprite021FDB20 *spr = g_ov01_0221A964[i];
        Cell021FDB20 *cell;
        AnmSeq021FDB20 *seq;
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
        x = spr->x - g_arm9_0218A870.x;
        y = spr->y - g_arm9_0218A870.y;
        if (spr->shadow != 0xffff) {
            sub_0207c37c(spr->shadow, x, y + 0x60);
            if (spr->flags & 0x10) {
                sub_0207c21c(spr->shadow, 0x10);
            } else {
                sub_0207c284(spr->shadow, 0x10);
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
        if (spr->cell != spr->shownCell || g_ov01_022273D4[spr->id] != 0) {
            req.src = data + spr->cell * *spr->charSize * 64;
            req.dst = (spr->charBase + g_ov01_022074C0[0]) * 128 + 0x6400000;
            req.size = *spr->charSize * 64;
            sub_02049f5c(&req);
            g_ov01_022273D4[spr->id] = 0;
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
            CellOam021FDB20 *src;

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
            oam.f.charNo = spr->charBase + g_ov01_022074C0[0] + oam.f.charNo;
            oam.f.cParam = spr->palette;
            oam.f.priority = spr->priority;
            if (spr->flags & 0x20) {
                oam.f.objMode = 1;
            } else {
                oam.f.objMode = 0;
            }
            sub_020752f8(&oam, 8);
        }
        spr->shownCell = spr->cell;
    }
}

