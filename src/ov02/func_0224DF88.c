#include "types.h"
#include "ov02_b.h"

/* Builds a text object from a template. */
void func_ov02_0224DF88(TextTemplate *src, TextObj *dst) {
    dst->unk4 = src->unk8;
    dst->unkA = src->unkE;
    dst->unkC = src->unk10;
    dst->unk12 = src->unk16;
    dst->unk14 = src->unk18;
    dst->unk1C = src->unk20;
    dst->unk20 = src->unk24;
    dst->unk0 = src->unk4;
}
