#include "types.h"
#include "ov02_b.h"

typedef struct BattleView0224B6D4 {
    u8 unk0[0x2C70];
    BattleUnit units[12];
    u8 unk3690[0x713C - 0x3690];
    s16 total;      /* 0x713C */
    u16 items[3];   /* 0x713E */
} BattleView0224B6D4;

typedef struct DropEntry0224B6D4 {
    s16 weight;
    s16 val;
} DropEntry0224B6D4;

extern u32 data_ov02_0216C5C4[5];
void func_0205428C(u32 id, u16 *a, s32 *b);
u32 func_02056C2C(u8 a);
u32 func_02056C54(u8 a);
DropEntry0224B6D4 *func_020CE888(u16 a);
s32 func_0205551C(s32 a, s32 b);

void func_ov02_0224B6D4(BattleView0224B6D4 *b) {
    u32 i;
    u32 j;
    u32 id;
    s32 u;
    s32 rate;
    s32 maxv;
    u32 v;
    u16 sum;
    u16 a;
    s32 amount;
    DropEntry0224B6D4 *tbl;
    u16 rnd;
    u32 e;
    s32 found;
    s16 val;
    u8 n;
    BattleUnit *p;
    u32 k;

    n = 0;
    for (i = 0; i < 3; i++) {
        b->items[i] = 0xFFFF;
    }
    found = 0;
    for (j = 0; j < 5; j++) {
        id = data_ov02_0216C5C4[j];
        if ((u16)id >= 0x1F6 && id != -1) {
            found++;
            func_0205428C(id, &a, &amount);
            if (a != 0xFFFF) {
                b->items[0] = a;
            }
            b->total += (s16)amount;
        }
    }
    if (found != 0) {
        return;
    }
    for (k = 0; k < 5; k++) {
        id = func_02056C2C(k);
        if (id != 0xFFFF) {
            tbl = func_020CE888(id);
            v = func_02056C54(k);
            if (v != 0xFFFF && BattleRand(0xD2) >= 0xC9) {
                b->items[n] = v;
                n++;
            } else {
                rnd = BattleRand(200);
                sum = 0;
                e = 0;
                do {
                    val = tbl[e].val;
                    if (val >= 0) {
                        if (n < 3) {
                            sum += tbl[e].weight;
                            if (rnd < sum) {
                                b->items[n] = val;
                                n++;
                                break;
                            }
                        }
                    } else {
                        sum += tbl[e].weight;
                        if (rnd < sum) {
                            b->total += (s16)-val;
                            break;
                        }
                    }
                    e++;
                } while (e < 8);
            }
        }
    }
    maxv = 0;
    rate = 100;
    u = 0;
    p = &b->units[0];
    do {
        if (p->unk0 != -1) {
            s16 r = func_0205551C(0, p->unk4);
            if (maxv < r) {
                maxv = r;
            }
        }
        u++;
        p++;
    } while (u <= 5);
    rate += maxv;
    if (rate > 100) {
        b->total = b->total * rate / 100;
    }
}
