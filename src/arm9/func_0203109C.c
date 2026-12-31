#include "types.h"

typedef struct EvoLine0203109C {
    s32 stage;          /* 0x00 */
    s32 id[5];          /* 0x04 */
    u8 unk18[0x3F];     /* 0x18 */
    u8 rank;            /* 0x57 */
} EvoLine0203109C;

typedef struct Mon0203109C {
    u32 unk0;
    s32 id;             /* 0x04 */
    u8 pad8[0x12];
    u8 b1a;
    u8 b1b;
    u8 b1c;             /* 0x1C: growth type */
    u8 b1d;
    u8 b1e;
    u8 pad1f[3];
    s16 skill[4];       /* 0x22 */
    u8 pad2a[0x12];
    s32 hp;             /* 0x3C */
    s32 hpMax;          /* 0x40 */
    s16 mp;             /* 0x44 */
    s16 mpMax;          /* 0x46 */
    s16 stat[4];        /* 0x48 */
    s16 h50;
    s16 h52;
    u16 equip[4];       /* 0x54 */
    u16 h5c[10];        /* 0x5C */
    u8 pad70[2];
    s16 h72;
    u8 pad74[2];
    s16 h76;
    u8 pad78[0x24];
    s32 w9c;
    u8 padA0[0x10];
    EvoLine0203109C line;   /* 0xB0 */
    s16 resist[8];      /* 0x108 */
    u8 pad118[0x4C];
} Mon0203109C;

typedef struct Base0203109C {
    u8 pad0[2];
    s8 b2;
    u8 b3;
    s32 hp;             /* 0x04 */
    s16 mp;             /* 0x08 */
    s16 stat[4];        /* 0x0A */
    s16 h12;
    s8 b14;
    s16 resist[8];      /* 0x16 */
    u8 pad26;
    u8 b27;
    u8 skill[4];        /* 0x28 */
    u8 pad2c;
    u8 b2d;
    u8 pad2e[0xE];
    u8 b3c;
} Base0203109C;

typedef struct Growth0203109C {
    s16 rate[6];        /* four stats, HP, MP */
} Growth0203109C;

extern const Growth0203109C g_arm9_020EF1B0[];

s32 sub_02030714(s32 id);
void func_arm9_0202BD2C(s32 id, u8 *dst);
Base0203109C *sub_02032BA4(s32 id);
void *sub_0204a05c(u32 size);
void func_arm9_0201A0E8(void *dst, void *src, u32 size);
u8 sub_02030918(s32 a);
s32 func_arm9_02055810(Mon0203109C *mon, s16 a);

s32 func_arm9_0203109C(Mon0203109C *mon, s32 id, s16 *skill)
{
    EvoLine0203109C *line;
    Base0203109C *base;
    Mon0203109C *next;
    const Growth0203109C *growth;
    u8 from;
    u8 to;
    s32 slot;
    s32 i;
    s32 q;

    *skill = -1;
    if (id < 0x41 || id >= 0x1f5) {
        return 0;
    }

    line = &mon->line;
    from = sub_02030714(mon->id);
    to = sub_02030714(id);
    slot = 0;
    switch (from) {
    case 0:
        if (to != 1) {
            return 0;
        }
        slot = 1;
        break;
    case 1:
        if (to != 2) {
            return 0;
        }
        slot = 2;
        break;
    case 2:
        if (to != 3 && to != 5) {
            return 0;
        }
        slot = 3;
        break;
    case 3:
    case 5:
        if (to != 4) {
            return 0;
        }
        slot = 4;
        break;
    case 4:
        return 0;
    }

    switch (line->rank) {
    case 0:
        line->rank = to;
        line->stage = 0x18;
        break;
    case 1:
        line->rank = to;
        line->stage = 0x10;
        break;
    case 2:
        line->rank = to;
        line->stage = 0;
        break;
    case 3:
    case 5:
        line->rank = to;
        line->stage = 0;
        break;
    case 4:
        break;
    }
    if (slot == 0) {
        return 0;
    }

    func_arm9_0202BD2C(id, line->unk18);
    line->id[slot] = id;
    base = sub_02032BA4(id);
    next = sub_0204a05c(sizeof(Mon0203109C));
    func_arm9_0201A0E8(next, mon, sizeof(Mon0203109C));
    next->id = id;
    next->b1a = base->b3;
    next->b1b = base->b3c;
    next->b1c = base->b2d;
    next->b1d = sub_02030918(base->b27);
    next->b1e = sub_02030714(id);
    next->skill[0] = base->skill[0];
    next->skill[1] = base->skill[1];
    next->skill[2] = base->skill[2];
    next->skill[3] = base->skill[3];
    for (i = 0; i < 4; i++) {
        if (next->skill[i] == 0xff) {
            next->skill[i] = -1;
        }
    }
    *skill = base->skill[0];
    next->equip[0] = mon->equip[0];
    next->equip[1] = mon->equip[1];
    next->equip[2] = mon->equip[2];
    next->equip[3] = mon->equip[3];
    next->h5c[0] = 0xffff;
    next->h5c[1] = 0xffff;
    next->h5c[2] = 0xffff;
    next->h5c[3] = 0xffff;
    next->h5c[4] = 0xffff;
    next->h5c[5] = 0xffff;
    next->h5c[6] = 0xffff;
    next->h5c[7] = 0xffff;
    next->h5c[8] = 0xffff;
    next->h5c[9] = 0xffff;
    next->resist[0] = base->resist[0];
    next->resist[1] = base->resist[1];
    next->resist[2] = base->resist[2];
    next->resist[3] = base->resist[3];
    next->resist[4] = base->resist[4];
    next->resist[5] = base->resist[5];
    next->resist[6] = base->resist[6];
    next->resist[7] = base->resist[7];
    next->hp = base->hp;
    next->hpMax = base->hp;
    next->mp = base->mp;
    next->mpMax = base->mp;
    next->stat[0] = base->stat[0];
    next->stat[1] = base->stat[1];
    next->stat[2] = base->stat[2];
    next->stat[3] = base->stat[3];
    next->h50 = base->h12;
    next->h52 = base->b14;
    next->h72 = 0;
    next->h76 = base->b2;

    growth = &g_arm9_020EF1B0[next->b1c];

    q = mon->stat[0] * growth->rate[0] / 100;
    if (q <= 0) {
        q = 1;
    } else if (q > 999) {
        q = 999;
    }
    next->stat[0] = q;

    q = mon->stat[1] * growth->rate[1] / 100;
    if (q <= 0) {
        q = 1;
    } else if (q > 999) {
        q = 999;
    }
    next->stat[1] = q;

    q = mon->stat[2] * growth->rate[2] / 100;
    if (q <= 0) {
        q = 1;
    } else if (q > 999) {
        q = 999;
    }
    next->stat[2] = q;

    q = mon->stat[3] * growth->rate[3] / 100;
    if (q <= 0) {
        q = 1;
    } else if (q > 999) {
        q = 999;
    }
    next->stat[3] = q;

    q = mon->hpMax * growth->rate[4] / 100;
    if (q <= 0) {
        q = 1;
    } else if (q > 9999) {
        q = 9999;
    }
    next->hpMax = (s16)q;
    next->hp = (s16)q;

    q = mon->mpMax * growth->rate[5] / 100;
    if (q <= 0) {
        q = 1;
    } else if (q > 9999) {
        q = 9999;
    }
    next->mpMax = q;
    next->mp = next->mpMax;

    if (mon->h52 > next->h52) {
        next->h52 = mon->h52;
    }
    next->w9c = func_arm9_02055810(next, next->h76);
    func_arm9_0201A0E8(mon, next, sizeof(Mon0203109C));
    return 0;
}