#include "types.h"

typedef struct Name022852FC {
    u8 text[18];
} Name022852FC;

typedef struct Species022852FC {
    u8 pad0[2];
    s8 unk2;
    u8 unk3;
    u8 pad4[0xe];
    s16 unk12;
    u8 pad14[2];
    s16 resist[8];          /* 0x16 */
    u8 unk26;
    u8 pad27;
    u8 skills[4];           /* 0x28 */
    u8 pad2c;
    u8 unk2d;
} Species022852FC;

typedef struct Digimon022852FC {
    u32 unk0;
    s32 species;            /* 0x004 */
    Name022852FC name;      /* 0x008 */
    u8 unk1a;
    u8 pad1b;
    u8 unk1c;
    u8 pad1d;
    u8 unk1e;
    u8 pad1f[3];
    s16 skills[4];          /* 0x022 */
    u8 pad2a[0x12];
    s32 hp;                 /* 0x03C */
    s32 maxHp;              /* 0x040 */
    s16 mp;                 /* 0x044 */
    s16 maxMp;              /* 0x046 */
    s16 stat48;
    s16 stat4a;
    s16 stat4c;
    s16 stat4e;
    s16 stat50;
    s16 stat52;
    u8 pad54[0x22];
    s16 unk76;
    s32 exp[8];             /* 0x078 */
    u8 pad98[4];
    s32 unk9c;
    u8 padA0[0x10];
    u8 unkB0[0x58];
    s16 resist[8];          /* 0x108 */
    u8 pad118[0xa];
    u8 unk122;
} Digimon022852FC;

extern Species022852FC *sub_02032BA4(s32);
extern s32 func_02030714(s32);
extern s32 sub_02055810(Digimon022852FC *, s16);
extern void sub_02030F78(u8 *, s32);
extern Name022852FC *func_0203D720(s16);

void func_ov08_022852FC(Digimon022852FC *dst, Digimon022852FC *src, s32 id)
{
    Species022852FC *base = sub_02032BA4(id);
    s32 i;
    s32 v;

    v = dst->maxHp * 0x50 / 100 + src->maxHp * 0x1E / 100;
    if (v > 9999) {
        v = 9999;
    }
    dst->maxHp = v;

    v = dst->maxMp * 0x50 / 100 + src->maxMp * 0x1E / 100;
    if (v > 9999) {
        v = 9999;
    }
    dst->maxMp = v;

    v = dst->stat48 * 0x46 / 100 + src->stat48 * 0x1E / 100;
    if (v > 999) {
        v = 999;
    }
    dst->stat48 = v;

    v = dst->stat4a * 0x46 / 100 + src->stat4a * 0x1E / 100;
    if (v > 999) {
        v = 999;
    }
    dst->stat4a = v;

    v = dst->stat4c * 0x46 / 100 + src->stat4c * 0x1E / 100;
    if (v > 999) {
        v = 999;
    }
    dst->stat4c = v;

    v = dst->stat4e * 0x46 / 100 + src->stat4e * 0x1E / 100;
    if (v > 999) {
        v = 999;
    }
    dst->stat4e = v;

    v = dst->stat52 + src->stat52 * 10 / 100;
    if (v > 99) {
        v = 99;
    }
    dst->stat52 = v;
    dst->stat50 = base->unk12;

    for (i = 0; i < 8; i++) {
        v = dst->exp[i] + src->exp[i] * 10 / 100;
        if (v > 99999) {
            v = 99999;
        }
        dst->exp[i] = v;
    }

    for (i = 0; i < 8; i++) {
        v = base->resist[i] + dst->resist[i] * 10 / 100;
        if (v > 1400) {
            v = 1400;
        }
        dst->resist[i] = v;
    }

    dst->unk122 = base->unk26;
    dst->species = id;
    dst->unk1e = func_02030714(id);
    dst->unk1a = base->unk3;
    dst->unk76 = base->unk2;

    dst->skills[0] = dst->skills[1] = dst->skills[2] = dst->skills[3] = -1;
    if (base->skills[0] != 0xFF) {
        dst->skills[0] = base->skills[0];
    }
    if (base->skills[1] != 0xFF) {
        dst->skills[1] = base->skills[1];
    }
    if (base->skills[2] != 0xFF) {
        dst->skills[2] = base->skills[2];
    }
    if (base->skills[3] != 0xFF) {
        dst->skills[3] = base->skills[3];
    }

    dst->unk1c = base->unk2d;
    dst->hp = dst->maxHp;
    dst->mp = dst->maxMp;
    dst->unk9c = sub_02055810(dst, dst->unk76);
    sub_02030F78(dst->unkB0, id);

    dst->name = *func_0203D720(dst->species);
}
