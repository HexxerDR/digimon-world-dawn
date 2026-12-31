#include "types.h"
#include "ov02_b.h"

typedef struct BaseData02246D8C {
    u8 unk0[0x30];
    u16 moves[4];
    u8 unk38[5];
    u8 levels[4];
} BaseData02246D8C;

s32 func_02054934(void);
void func_02033918(s32 a);
void func_02055C90(s16 a, s32 b);
void func_0203383C(s32 a, s32 b);
void func_0203387C(s32 a, s32 b);
void func_02032F4C(s32 *a);
void func_0205F300(u16 a, s16 b);
void func_0205ECC8(u16 a, s32 b);
void func_02054050(void);
s32 *func_02032EA0(void);
BaseData02246D8C *func_02032BA4_b(s32 species);
u8 GetBattleFlags(void);
static inline s32 BFlag(u8 m) { return (GetBattleFlags() & m) != 0; }

#define LVL(o) ((BattleLevelUp *)((u8 *)g_Battle->lvl + (o)))

void func_ov02_02246D8C(void) {
    s32 off;
    s32 i;
    s32 flag;
    BattleUnit *u;
    PartyDigimon *pd;
    s32 t;
    u16 k;
    BaseData02246D8C *base;
    s32 j;
    s32 idx;
    s32 arr[10];
    BattleCounter *c1;
    BattleCounter *c2;
    u16 v;
    s32 *src;

    flag = 0;
    if (func_02054934() == 1) {
        flag = 1;
    }
    func_02033918(g_Battle->unk713C);
    for (i = 0, off = 0; i <= 5; i++, u++, off += 12) {
        idx = g_Battle->unk386C[i];
        if (idx != -1) {
            u = &g_Battle->units[idx];
            pd = GetPartyDigimon(u->unk4);
            if (u->core.hp <= 0) {
                pd->hp = 1;
            } else {
                pd->hp = u->core.hp;
            }
            pd->mp = u->core.mp;
            if (pd->level < u->core.level) {
                pd->hp = pd->maxHp = LVL(off)->hp;
                pd->mp = pd->maxMp = LVL(off)->mp;
                pd->atk = LVL(off)->atk;
                pd->def = LVL(off)->def;
                pd->spi = LVL(off)->spi;
                pd->spd = LVL(off)->spd;
                base = func_02032BA4_b(u->core.species);
                for (j = 0; j < 4; j++) {
                    u8 level = base->levels[j];
                    if (pd->level < level && level <= u->core.level) {
                        u16 move = base->moves[j];
                        for (k = 0; k < 7; k++) {
                            if (pd->moves[k] == 0xFFFF) {
                                pd->moves[k] = move;
                                break;
                            }
                        }
                    }
                }
                func_02055C90(pd->level, u->core.level);
                pd->level = u->core.level;
            }
            if (flag == 1) {
                u->core.friendship = u->core.friendship + 1;
                if (u->core.friendship > 100) {
                    u->core.friendship = 100;
                }
            }
            if (u->core.friendship > 100) {
                u->core.friendship = 100;
            }
            if (g_Battle->unk703D == 0) {
                if (u->core.hp != 0) {
                    func_0203383C(pd->unk0, 1);
                } else {
                    func_0203387C(pd->unk0, 4);
                }
            }
        }
    }
    for (i = 0; i < 10; i++) {
        arr[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        idx = g_Battle->unk386C[i];
        if (idx != -1) {
            u = &g_Battle->units[idx];
            for (t = 0; t < 5; t++) {
                if (u->unk1 & (0x10 >> t)) {
                    if (i < 3) {
                        arr[t] = u->unk4;
                    } else {
                        arr[t + 3] = u->unk4;
                    }
                    break;
                }
            }
        }
    }
    if (BFlag(8)) {
        src = func_02032EA0();
        for (i = 5; i <= 7; i++) {
            arr[i] = src[i];
        }
    }
    func_02032F4C(arr);
    c1 = g_Battle->counters;
    c2 = g_Battle->counters2;
    for (i = 0; i < 0x39; i++) {
        if (c2->id == 0xFFFF) {
            break;
        }
        if (c1->id == c2->id) {
            func_0205F300(c1->id, c1->count - c2->count);
            c1++;
            c2++;
        } else {
            func_0205F300(c2->id, -c2->count);
            c2++;
        }
    }
    for (i = 0; i < 5; i++) {
        v = g_Battle->unk713E[i];
        if (v != 0xFFFF) {
            if (v < 0x8F) {
                func_0205ECC8(v, 1);
            } else {
                func_02054050();
            }
        }
    }
}
