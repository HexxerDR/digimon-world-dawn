#include "types.h"
#include "ov02_a.h"

typedef struct CopySrc {
    u8 unk0[4];
    s32 unk4;    /* 0x04 */
    u16 unk8;    /* 0x08 */
    u8 unkA[4];
    u16 unkE;    /* 0x0E */
    u16 unk10;   /* 0x10 */
    u8 unk12[4];
    s16 unk16;   /* 0x16 */
    s16 unk18;   /* 0x18 */
    u8 unk1A[6];
    s32 unk20;   /* 0x20 */
    s32 unk24;   /* 0x24 */
} CopySrc;

typedef struct CopyDst {
    s32 unk0;    /* 0x00 */
    u16 unk4;    /* 0x04 */
    u8 unk6[4];
    u16 unkA;    /* 0x0A */
    u16 unkC;    /* 0x0C */
    u8 unkE[4];
    s16 unk12;   /* 0x12 */
    s16 unk14;   /* 0x14 */
    u8 unk16[6];
    s32 unk1C;   /* 0x1C */
    s32 unk20;   /* 0x20 */
} CopyDst;

/* 0x0222CB8C */
void func_ov02_0222CB8C(CopySrc *src, CopyDst *dst) {
    dst->unk4 = src->unk8;
    dst->unkA = src->unkE;
    dst->unkC = src->unk10;
    dst->unk12 = src->unk16;
    dst->unk14 = src->unk18;
    dst->unk1C = src->unk20;
    dst->unk20 = src->unk24;
    dst->unk0 = src->unk4;
}
