#include "types.h"

typedef struct BigSt {
    u32 f00;
    u32 f04;
    u8 pad08[0x12];
    u8 f1a;
    u8 f1b;
    u8 f1c;
    u8 f1d;
    u8 f1e;
    u8 pad1f[3];
    s16 f22[4];
    u8 pad2a[0x12];
    u32 f3c;
    u32 f40;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4a;
    s16 f4c;
    s16 f4e;
    s16 f50;
    s16 f52;
    u16 f54[7];
    u16 f62[7];
    u8 pad70[2];
    s16 f72;
    u8 pad74[2];
    s16 f76;
    u8 pad78[0x24];
    u32 f9c;
    u8 pad_a0[0x10];
    u8 fb0[0x58];
    s16 f108[8];
    u8 tail[0x4c];
} BigSt;

typedef struct Growth02031DCC {
    s16 stat[4];        /* percent added to the four stats */
    s16 hp;
    s16 mp;
} Growth02031DCC;

typedef struct Species02031DCC {
    u8 unk0[2];
    s8 unk2;
    u8 unk3;
    s32 hp;             /* 0x04 */
    s16 stat[6];        /* 0x08 */
    s8 unk14;
    u8 unk15;
    s16 unk16[8];       /* 0x16 */
    u8 unk26;
    u8 unk27;
    u8 skill[4];        /* 0x28 */
    u8 unk2C;
    u8 unk2D;           /* growth type */
    u8 unk2E[0xE];
    u8 unk3C;
} Species02031DCC;

extern const Growth02031DCC data_020EF204[];
extern const s8 data_020EF194[][5];

s32 func_02030714(s32 species);
s32 func_020307FC(s32 stage);
void func_0205F204(s32 a, s32 b);
void func_02030F78(u8 *p, s32 species);
Species02031DCC *func_02032BA4(s32 species);
void *func_0204A05C(u32 size);
void func_0201A0E8(void *dst, const void *src, u32 size);
u8 func_02030918(u32 mask);
s32 func_02055810(BigSt *mon, s32 a);

/* Scales a stat by a percentage and keeps it in 1..max. */
static inline s16 ScaleStat(s32 value, s32 percent, s32 max)
{
    s32 n = value * percent / 100;

    if (n < 1) {
        n = 1;
    } else if (n > max) {
        n = max;
    }
    return n;
}

/* Changes the monster into another species; *firstSkill gets the new species' first skill. */
s32 func_arm9_02031DCC(BigSt *mon, s32 species, s16 *firstSkill)
{
    s32 oldLevel;
    s32 newLevel;
    Species02031DCC *info;
    BigSt *work;
    s32 newStage;
    s32 oldStage;
    const Growth02031DCC *growth;
    s32 from;
    s32 bonus;
    s32 level;
    s32 i;

    oldStage = (u8)func_02030714(mon->f04);
    newStage = (u8)func_02030714(species);
    oldLevel = func_020307FC(oldStage);
    newLevel = func_020307FC(newStage);
    *firstSkill = -1;
    if (species < 0x41 || species >= 0x1f5) {
        return 0;
    }

    func_0205F204(mon->f00, 2);
    func_0205F204(mon->f00, 1);
    func_0205F204(mon->f00, 0);
    func_02030F78(mon->fb0, species);
    info = func_02032BA4(species);
    work = func_0204A05C(sizeof(BigSt));
    func_0201A0E8(work, mon, sizeof(BigSt));
    work->f04 = species;
    work->f1a = info->unk3;
    work->f1b = info->unk3C;
    work->f1c = info->unk2D;
    work->f1d = func_02030918(info->unk27);
    work->f1e = func_02030714(species);
    work->f22[0] = info->skill[0];
    work->f22[1] = info->skill[1];
    work->f22[2] = info->skill[2];
    work->f22[3] = info->skill[3];
    for (i = 0; i < 4; i++) {
        if (work->f22[i] == 0xff) {
            work->f22[i] = -1;
        }
    }
    *firstSkill = info->skill[0];
    for (i = 0; i < 4; i++) {
        work->f54[i] = mon->f54[i];
    }
    for (i = 4; i < 7; i++) {
        work->f54[i] = 0xffff;
    }
    for (i = 0; i < 7; i++) {
        work->f62[i] = 0xffff;
    }
    for (i = 0; i < 8; i++) {
        work->f108[i] = info->unk16[i];
    }
    work->f3c = info->hp;
    work->f40 = info->hp;
    work->f44 = info->stat[0];
    work->f46 = info->stat[0];
    work->f48 = info->stat[1];
    work->f4a = info->stat[2];
    work->f4c = info->stat[3];
    work->f4e = info->stat[4];
    work->f50 = info->stat[5];
    work->f52 = info->unk14;
    work->f72 = 0;
    work->f76 = info->unk2;

    growth = &data_020EF204[work->f1c];
    from = func_020307FC(oldStage);
    bonus = data_020EF194[from][func_020307FC(newStage)];
    work->f48 = ScaleStat(mon->f48, growth->stat[0] - (oldLevel - newLevel - 1) * 10, 999);
    work->f4a = ScaleStat(mon->f4a, growth->stat[1] - (oldLevel - newLevel - 1) * 10, 999);
    work->f4c = ScaleStat(mon->f4c, growth->stat[2] - (oldLevel - newLevel - 1) * 10, 999);
    work->f4e = ScaleStat(mon->f4e, growth->stat[3] - (oldLevel - newLevel - 1) * 10, 999);
    work->f3c = work->f40 = ScaleStat(mon->f40, growth->hp - (oldLevel - newLevel - 1) * 10, 9999);
    work->f46 = ScaleStat(mon->f46, growth->mp - (oldLevel - newLevel - 1) * 10, 9999);
    work->f44 = work->f46;

    level = mon->f52;
    if (level < work->f52) {
        work->f52 = work->f52 + bonus;
    } else {
        work->f52 = level + bonus;
    }
    if (work->f52 < 1) {
        work->f52 = 1;
    } else if (work->f52 > 99) {
        work->f52 = 99;
    }

    work->f9c = func_02055810(work, work->f76);
    func_0201A0E8(mon, work, sizeof(BigSt));
    return 0;
}