#include "types.h"
#include "ov02_a.h"

typedef struct XYPair {
    s16 x;
    s16 y;
} XYPair;

extern XYPair data_022545A0[];
extern u16 data_0225454C[];
extern s16 data_02254462[];
extern u8 data_0225ECFC[];

void func_021FC7D0_u16(u16 id, s16 x, s16 y, u16 a, s32 b, s32 c, s32 d, s32 e, s32 f);
u16 func_02030700(s32 species);
void func_02059074(s32 id, s32 b);
void func_02033A08(s32 uid, s32 b);
void func_022516C8(s32 a, s32 b);
void func_ov02_0222D55C(s8 unit);
void func_ov02_0222D58C(u8 a, s32 b);
void func_ov02_0222AD84(s32 a, s32 b, s32 c, s32 d);
void func_0205B368(s32 a, s32 b);

static inline BOOL IsSpecies022295D0(const BattleFighter *f, s32 species)
{
    return f->core.species == species;
}

/* 0x022295D0: set up the enemy-select screen: enemy icons, cursor start column, queued-action count */
void func_ov02_022295D0(BattleTask *task) {
    s32 i;
    s32 k;
    u8 flag;
    u16 col;
    BattleFighter *f;
    s32 cnt;
    s32 id;
    BOOL bf;
    TurnEntry *e;
    s32 j;

    flag = g_Battle->unk5755 == 0;
    cnt = 0;
    f = &g_Battle->fighters[6];
    for (i = 6; i < 12; i++, f++) {
        if (f->slot != -1) {
            for (k = 0; k < 5; k++) {
                if (f->posMask == (0x10 >> k)) {
                    col = k;
                    break;
                }
            }
            if (IsSpecies022295D0(f, 0x205)) {
                flag = 0;
            }
            id = func_020306DC(f->core.species);
            if (id != 0xFFFF) {
                func_021FC7D0_u16(id, -1, -1, cnt, cnt, col, g_Battle->unk5755, flag, 0);
                func_021FD994(cnt, 0, -1, 0);
                if (g_Battle->unk5755 != 1 || f->uid == func_02055D18(f->uid)) {
                    func_02058B9C(func_02030700(f->core.species), data_022545A0[col].x - 8, data_022545A0[col].y,
                                  i - 6, 0, i + 0x8A);
                    if ((i - 6) & 1) {
                        func_02059074(i + 0x8A, 1);
                    }
                    func_02033A08(f->core.species, 1);
                } else {
                    func_021FD8F4(cnt, 0x10, 0);
                }
                cnt = (u8)(cnt + 1);
            }
        }
    }
    f = &g_Battle->fighters[6];
    for (i = 0; i < 6; i++, f++) {
        if (f->slot != -1 &&
            (g_Battle->unk5755 == 0 || (g_Battle->unk5755 == 1 && f->uid == func_02055D18(f->uid)))) {
            for (k = 0; k < 5; k++) {
                if (f->posMask & (0x10 >> k)) {
                    break;
                }
            }
            break;
        }
    }
    func_022516C8(data_02254462[k], 0x3C);
    if (g_Battle->unk5755 == 1) {
        cnt = 1;
    }
    g_Battle->unk5757 = cnt;
    task->turnHead = 0;
    e = &g_Battle->turns[0];
    for (i = 0; i < 200; i++, e++) {
        if (!(e->fighter > 2 && e->fighter < 6)) {
            func_ov02_0222D55C(e->fighter);
            break;
        }
        task->turnHead++;
    }
    for (j = 0; j < 5; j++, e++) {
        if (!(e->fighter > 2 && e->fighter < 6)) {
            func_ov02_0222D58C(j, e->fighter);
            data_0225ECFC[j] = e->fighter;
        } else {
            j--;
        }
    }
    func_02058B9C(0x3C, -0x68, 0x80, 0xF, 0, 0x80);
    func_ov02_0222AD84(2, 0x38, 0x1F, 6);
    func_02058B9C(0x18B, 0x78, 0x30, 5, 0, 0x9B);
    func_02058B9C(0x18C, 0xBC, 0x30, 5, 0, 0x9C);
    func_02058B9C(0x18D, 0x78, 0x40, 5, 0, 0x9D);
    func_02058B9C(0x91, 0xBA, 0x40, 5, 0, 0x9E);
    for (i = 0; i < 8; i++) {
        func_02058B9C(data_0225454C[i], 0xE0, 0x40, 6, 0, i + 0x9F);
    }
    func_02058B9C(0x201, 0x78, 0x10, 4, 0, 0xA7);
    bf = (GetBattleFlags() & 0x40) != 0;
    if (bf) {
        func_0205B368(7, 0xF);
    }
}
