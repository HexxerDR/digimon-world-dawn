#include "types.h"
#include "ov02_b.h"

typedef struct Effect0224BED8 {
    u8 unk0[2];
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 unk7;
    s16 unk8;
    u8 unkA;
    u8 unkB;
    s16 unkC;
    s16 unkE;
    u8 unk10[2];
    u8 unk12;
} Effect0224BED8;

typedef struct Move0224BED8 {
    u8 unk0[2];
    s16 unk2;
} Move0224BED8;

extern s32 data_ov02_0225ED04[5];
Move0224BED8 *func_02032E4C_m(u16 id);
void *func_ov02_02228C70(void);
s32 func_02055CA0(s32 species);
s32 func_02055D18(s32 species);

void func_ov02_0224BED8(UnitCore *core, Effect0224BED8 *e) {
    s32 n;
    Battle *battle;
    s32 sp;
    s32 i;
    s32 j;
    Move0224BED8 *m;

    if (func_02055CA0(core->species) >= 2) {
        battle = (Battle *)func_ov02_02228C70();
        sp = func_02055D18(core->species);
        i = 6;
        do {
            if (sp == battle->units[i].core.species) {
                core = &battle->units[i].core;
                n = 5;
                break;
            }
            i++;
        } while (i < 12);
    } else {
        n = 1;
    }
    if (data_ov02_0225ED04[2] != 0 && data_ov02_0225ED04[3] == 0 && data_ov02_0225ED04[0] <= 0) {
        e->unk2 = 0;
    }
    core->hp = core->hp + e->unk2;
    if (core->hp < 0) {
        core->hp = 0;
        core->ailment = 2;
        core->ailmentTurns = 0;
        core->unk5A = 0;
        if (!(core->flags & 1)) {
            if (core->friendship >= 5) {
                core->friendship -= 5;
            } else {
                core->friendship = 0;
            }
            core->flags |= 1;
        }
    } else if (core->maxHp < core->hp) {
        core->hp = core->maxHp;
    }
    if (core->maxMp > 0) {
        if (e->unkE != 0) {
            core->mp = core->mp + e->unkE;
        } else {
            core->mp = core->mp + e->unk4;
        }
        if (core->mp < 0) {
            core->mp = 0;
        } else if (core->maxMp < core->mp) {
            core->mp = core->maxMp;
        }
        for (i = 0; i < 7; i++) {
            if (core->moves[i].id != -1) {
                m = func_02032E4C_m(core->moves[i].id);
                if (m->unk2 <= core->mp) {
                    core->moves[i].noMp = 0;
                } else {
                    core->moves[i].noMp = 1;
                }
            }
        }
    }
    if (e->unkA != 0xFF) {
        core->ailment = 0xFF;
        core->ailmentTurns = 0;
        core->unk5A = 0;
    }
    if (e->unk6 != 0xFF && core->ailment != e->unk6) {
        core->ailment = e->unk6;
        core->ailmentTurns = e->unk7;
        if (e->unk6 == 0) {
            core->unk5A = e->unk8;
        } else if (e->unk6 == 5) {
            core->unk54 = core->unk54 + core->unk50;
        }
    }
    j = 0;
    if (n > 0) do {
        if (n == 5) {
            if (battle->units[j + 6].unk0 == -1) {
                continue;
            }
            core = &battle->units[j + 6].core;
        }
        if (e->unkB == 0xFF) {
            continue;
        }
        switch (e->unkB) {
        case 0:
        case 1:
            core->stats[0][1] = e->unkC;
            break;
        case 2:
        case 3:
            core->stats[1][1] = e->unkC;
            break;
        case 4:
        case 5:
            core->stats[2][1] = e->unkC;
            break;
        case 6:
        case 7:
            core->stats[3][1] = e->unkC;
            break;
        case 8:
        case 9:
            core->stats[7][1] = e->unkC;
            break;
        case 10:
        case 11:
            core->stats[6][1] = e->unkC;
            break;
        case 12:
        case 13:
            core->stats[11][1] = e->unkC;
            break;
        case 14:
        case 15:
            core->stats[8][1] = e->unkC;
            break;
        case 16:
        case 17:
            core->stats[13][1] = e->unkC;
            break;
        case 18:
        case 19:
            core->stats[12][1] = e->unkC;
            break;
        case 20:
        case 21:
            core->stats[10][1] = e->unkC;
            break;
        case 24:
        case 25:
            for (j = 7; j <= 10; j++) {
                core->stats[j][1] = e->unkC;
            }
            break;
        }
        core->buff = e->unkB;
        core->buffTurns = e->unk12;
        core->buffValue = e->unkC;
    } while (++j < n);
    data_ov02_0225ED04[0] = data_ov02_0225ED04[0] - data_ov02_0225ED04[1];
    data_ov02_0225ED04[3] = data_ov02_0225ED04[3] + 1;
}
