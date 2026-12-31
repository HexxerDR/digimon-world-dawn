#include "types.h"
#include "ov02_b.h"

typedef struct EnemyAI0224C85C {
    u8 unk0[0x2E];
    u16 moves[4];   /* 0x2E */
    u8 unk36[2];
    u8 weight[4];   /* 0x38 */
} EnemyAI0224C85C;

typedef struct MoveData0224C85C {
    u8 unk0[0x10];
    u32 rest : 30;
    u32 b30 : 1;
    u32 b31 : 1;
    u8 unk14[8];
} MoveData0224C85C;

s32 Rand_s32(s32 n);

s32 func_ov02_0224C85C(Battle *battle, s32 idx) {
    u16 acc;
    s8 list[4];
    s8 i;
    u16 sum;
    EnemyAI0224C85C *data;
    s8 *p;
    s8 k;
    s8 v;
    u16 rnd;
    s8 j;
    u16 move;
    MoveData0224C85C *md;
    BOOL ok;
    u32 bits;
    BattleUnit *u;
    s32 count;

    data = func_02032C38(battle->units[idx].unk4);
    sum = 0;
    count = 0;
    for (i = 0; i < 4; i++) {
        move = data->moves[i];
        if (move != 0xFFFF && move != -1) {
            if (data->weight[i] >= 1 && data->weight[i] <= 0x64) {
                md = (MoveData0224C85C *)GetMoveData(move);
                ok = 0;
                bits = (u8)(*((u8 *)md + 0x13) & 0x1F);
                if (md->b31 == 1) {
                    if (md->b30 == 0) {
                        for (k = 0; k < 3; k++) {
                            s32 id = (&battle->unk386C[0])[k];
                            if (id != -1) {
                                u = &battle->units[id];
                                if (u->core.hp > 0 && (u->unk1 & bits) != 0) {
                                    ok = 1;
                                    break;
                                }
                            }
                        }
                    } else {
                        for (k = 0; k < 6; k++) {
                            s32 id = (&battle->unk386C[0])[6 + k];
                            if (id != -1) {
                                u = &battle->units[id];
                                if (u->core.hp > 0 && (u->unk1 & bits) != 0) {
                                    ok = 1;
                                    break;
                                }
                            }
                        }
                    }
                } else {
                    ok = 1;
                }
                if (ok == 1) {
                    list[count] = i;
                    count = (count + 1) & 0xFF;
                    sum += data->weight[i];
                }
            }
        }
    }
    rnd = Rand_s32(sum);
    acc = 0;
    j = 0;
    if (count > 0) {
        p = list;
        do {
            v = *p;
            acc += data->weight[v];
            if (rnd < acc) {
                return v;
            }
            p++;
            j++;
        } while (j < count);
    }
    return -1;
}
