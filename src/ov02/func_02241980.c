#include "types.h"
#include "ov02_b.h"

typedef struct BattleView02241980 {
    u8 unk0[0x2C70];
    BattleUnit units[12];       /* 0x2C70 */
    u8 unk3690[0x3EC6 - 0x3690];
    s8 unk3EC6;
    u8 unk3EC7;
    u16 unk3EC8;
    u8 unk3ECA[0x3F0D - 0x3ECA];
    u8 unk3F0D;
    u8 unk3F0E[0x703D - 0x3F0E];
    u8 unk703D;
    u8 unk703E[0x74C8 - 0x703E];
    u8 unk74C8;
    u8 unk74C9;
    u16 unk74CA;
    u16 unk74CC;
} BattleView02241980;

u32 func_0205487C(void);
u16 func_02034134(s32 a);
u16 func_02034164(s32 a);

static inline BOOL Chk02241980(void) {
    return (func_0205487C() & 0x40) != 0;
}

BOOL func_ov02_02241980(s32 mode) {
    BattleView02241980 *b = (BattleView02241980 *)g_Battle;
    s32 idx;
    s32 i;
    BattleUnit *q;
    u8 cnt;
    BattleUnit *p;
    s32 j;
    u8 cnt2;

    idx = b->unk3EC6;
    if (idx <= 5) {
        if (b->unk3EC8 == 0xFFFF && b->unk3F0D == 7) {
            if (mode == 0) {
                b->unk703D = 2;
            }
            return 1;
        }
    }
    if (idx >= 6 && b->unk3EC8 == 0xFFFF) {
        b->units[idx].unk0 = -1;
        b = (BattleView02241980 *)g_Battle;
        i = 6;
        p = &b->units[6];
        do {
            if (p->unk0 != -1) {
                break;
            }
            i++;
            p++;
        } while (i <= 11);
        if (i == 12) {
            if (mode == 0) {
                b->unk703D = 0;
            }
            return 1;
        }
    }
    cnt = 0;
    p = &b->units[0];
    i = 0;
    do {
        if (p->unk0 != -1 && p->core.hp > 0) {
            cnt++;
        }
        i++;
        p++;
    } while (i <= 5);
    if (cnt == 0) {
        if (mode == 0) {
            b->unk703D = 1;
            if (Chk02241980()) {
                ((BattleView02241980 *)g_Battle)->unk74CA = func_02034134(0);
                ((BattleView02241980 *)g_Battle)->unk74CC = func_02034164(1);
                ((BattleView02241980 *)g_Battle)->unk74C8 = 1;
            }
        }
        return 1;
    }
    q = &b->units[6];
    cnt2 = 0;
    j = 6;
    do {
        if (q->unk0 != -1 && q->core.hp > 0) {
            cnt2++;
        }
        j++;
        q++;
    } while (j <= 11);
    if (cnt2 == 0) {
    if (mode == 0) {
        b->unk703D = 0;
        if (Chk02241980()) {
            ((BattleView02241980 *)g_Battle)->unk74CA = func_02034134(1);
            ((BattleView02241980 *)g_Battle)->unk74CC = func_02034164(0);
            ((BattleView02241980 *)g_Battle)->unk74C8 = 0;
        }
    }
    return 1;
    }
    return 0;
}
