#include "types.h"

typedef union OamAttr0207C4E4 {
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
} OamAttr0207C4E4;

typedef struct CellOam0207C4E4 {
    u16 attr0;
    u16 attr1;
    u16 attr2;
} CellOam0207C4E4;

typedef struct Cell0207C4E4 {
    u16 numOams;
    u16 attr;
    CellOam0207C4E4 *oams;
} Cell0207C4E4;

typedef struct CellAnm0207C4E4 {
    u8 pad0[0x2C];
    Cell0207C4E4 *cell;
} CellAnm0207C4E4;

typedef struct AnmSeq0207C4E4 {
    u16 numFrames;
    u16 loopStart;
    u32 type;
} AnmSeq0207C4E4;

typedef struct AnmBank0207C4E4 {
    u16 numSequences;
} AnmBank0207C4E4;

typedef struct AnmFrame0207C4E4 {
    void *content;
} AnmFrame0207C4E4;

typedef struct Srt0207C4E4 {
    u16 unk0;
    u16 rot;
    s32 scaleX;
    s32 scaleY;
    u16 x;
    u16 y;
} Srt0207C4E4;

typedef struct Sprite0207C4E4 {
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
    u8 pad8[0x1A - 8];
    u16 flags;
    u8 priority;
    u8 unk1D;
    u8 pad1E[0x24 - 0x1E];
    u16 charBase;
    u8 pad26[2];
    u8 palette;
    u8 pad29[3];
    s16 time;
    s16 frame;
    u8 seq;
    u8 pad31;
    s16 charScale;
    s16 loopMax;
    s16 loopCount;
    u16 rot;
    u8 pad3A[2];
    s32 scaleX;
    s32 scaleY;
    u8 pad44[0x4C - 0x44];
    CellAnm0207C4E4 *anim;
    AnmBank0207C4E4 *bank;
    u8 pad54[4];
} Sprite0207C4E4;

extern Sprite0207C4E4 g_arm9_02187770[];

void sub_0207afac(void);
AnmSeq0207C4E4 *sub_020c7658(AnmBank0207C4E4 *bank, u32 seq);
void sub_020c80b0(CellAnm0207C4E4 *anim, AnmSeq0207C4E4 *seq);
s32 sub_0207c47c(AnmBank0207C4E4 *bank, s32 seq, s32 time, AnmFrame0207C4E4 **frame);
void sub_020c8088(CellAnm0207C4E4 *anim, u16 frame);
s32 sub_02075acc(void *srt);
s32 sub_02075b94(void *srt);
void sub_020752f8(OamAttr0207C4E4 *oam, u16 a);

void func_arm9_0207C4E4(void)
{
    s32 i;
    s32 j;
    s32 affine;
    Sprite0207C4E4 *spr;
    Srt0207C4E4 srt;
    OamAttr0207C4E4 oam;
    AnmFrame0207C4E4 *frame;

    sub_0207afac();
    for (i = 0, spr = g_arm9_02187770; i < 0x83; i++, spr++) {
        Cell0207C4E4 *cell;
        AnmSeq0207C4E4 *seq;
        s32 hasAffine;
        s32 x;
        s32 y;

        affine = -1;
        hasAffine = 0;
        if (!(spr->flags & 1) || (spr->flags & 0x10)) {
            continue;
        }
        spr->time++;
        x = spr->x;
        y = spr->y;

        seq = sub_020c7658(spr->bank, spr->seq);
        if (seq == 0) {
            seq = sub_020c7658(spr->bank, 0);
        }
        sub_020c80b0(spr->anim, seq);
        if (spr->bank->numSequences <= spr->seq) {
            spr->seq = spr->bank->numSequences - 1;
        }
        spr->frame = sub_0207c47c(spr->bank, spr->seq, (u16)spr->time, &frame);
        if (spr->frame == -1) {
            if (spr->loopMax != -1) {
                spr->loopCount++;
                if (spr->loopCount < spr->loopMax) {
                    spr->time = 0;
                } else {
                    spr->loopCount = spr->loopMax;
                    spr->time--;
                }
            } else {
                spr->time = 0;
            }
            spr->frame = sub_0207c47c(spr->bank, spr->seq, (u16)spr->time, &frame);
        }
        sub_020c8088(spr->anim, spr->frame);

        cell = spr->anim->cell;
        for (j = cell->numOams - 1; j >= 0; j--) {
            s32 w;
            s32 h;
            s16 dx;
            s16 dy;
            s32 left;
            s32 top;
            CellOam0207C4E4 *src = &cell->oams[(u16)j];

            oam.h.attr0 = src->attr0;
            oam.h.attr1 = src->attr1;
            oam.h.attr2 = src->attr2;

            if (hasAffine == 0) {
                if (oam.f.rsMode != 0 && frame != 0) {
                    switch ((u16)seq->type) {
                    case 1:
                        affine = sub_02075acc(frame->content);
                        break;
                    case 2:
                        affine = sub_02075b94(frame->content);
                        break;
                    }
                    hasAffine = 1;
                } else if (spr->rot != 0 || spr->scaleX != 0x10000 || spr->scaleY != 0x10000) {
                    oam.f.rsMode = 3;
                    srt.unk0 = 0;
                    srt.x = 0;
                    srt.y = 0;
                    srt.rot = spr->rot;
                    srt.scaleX = spr->scaleX / 16;
                    srt.scaleY = spr->scaleY / 16;
                    affine = sub_02075acc(&srt);
                    hasAffine = 1;
                }
            }
            if (oam.f.rsMode != 0 && frame != 0) {
                oam.f.rsParam = affine;
            }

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
            if (spr->flags & 0x40) {
                continue;
            }

            oam.f.x = x + oam.f.x;
            oam.f.y = y + oam.f.y;
            if (spr->rot != 0 || spr->scaleX != 0x10000 || spr->scaleY != 0x10000) {
                s16 ox = -(w / 2);
                s16 oy = -(h / 2);

                ox += (-ox * (spr->scaleX - 0x10000) / 0x10000) / 2;
                oy += (-oy * (spr->scaleY - 0x10000) / 0x10000) / 2;
                oam.f.x += ox;
                oam.f.y += oy;
            }
            if (spr->flags & 0x20) {
                oam.f.objMode = 1;
            } else {
                oam.f.objMode = 0;
            }
            oam.f.charNo = (oam.f.charNo * spr->charScale) >> 7;
            oam.f.charNo += spr->charBase;
            if (oam.f.colorMode == 0) {
                oam.f.cParam += spr->palette;
            } else {
                oam.f.cParam = spr->palette;
            }
            oam.f.priority = spr->priority;
            sub_020752f8(&oam, spr->unk1D);
        }
    }
}