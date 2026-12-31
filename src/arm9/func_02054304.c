#include "types.h"

typedef struct {
    u16 item : 15;
    u16 flag : 1;
} Cond02054304;

typedef struct {
    s16 id;                 /* 0x00 */
    Cond02054304 a0;        /* 0x02 */
    Cond02054304 a1;        /* 0x04 */
    Cond02054304 b0;        /* 0x06 */
    Cond02054304 b1;        /* 0x08 */
    u8 pad0a[8];
    s16 rate;               /* 0x12 */
    s16 h14;
    s16 h16;
} Entry02054304;

typedef struct {
    s16 count;
    u8 pad2[0xe];
    Entry02054304 entries[16];
} Table02054304;

typedef struct {
    u32 cost;
    s16 id;
    s16 rate;
    s16 h8;
    s16 ha;
    s32 open;
} Cand02054304;

typedef struct {
    s32 id;
    s16 h4;
    s16 h6;
} Info02054304;

extern u8 g_arm9_0216C5A8[];
extern Info02054304 g_arm9_0216C5D8[48];
extern Table02054304 g_arm9_0213D5AC;

extern void sub_02054854(u8 a);
extern void sub_0205488c(u8 a);
extern void sub_020548ac(u16 a);
extern u16 sub_02203808(void);
extern u16 sub_022037e8(void);
extern s32 sub_020541f8(s16 itemA, s32 flagA, s16 itemB, s32 flagB);
extern void sub_020540c0(s32 *keys, u32 count, s32 *out);
extern u32 sub_02054194(u32 id);
extern u16 sub_02082090(s32 n);
extern s32 sub_020ce924(void);
extern void sub_020548cc(s32 a, s32 b, s32 c, s32 d, s32 e);

void func_arm9_02054304(void)
{
    u8 okA;
    u8 okB;
    u8 freeA;
    u8 freeB;
    Table02054304 *table = &g_arm9_0213D5AC;
    Cand02054304 cand[16];
    s32 keys[16];
    s32 costs[16];
    s32 lineup[5];
    s32 picked[5];
    s16 i;
    s32 id;
    s16 cur;
    s16 tries;
    u32 budget;
    u8 numPicked;
    u8 count;
    u16 total;
    s16 filled;
    u8 target;

    g_arm9_0216C5A8[5] = 1;
    sub_02054854(0);
    sub_0205488c(sub_02203808());
    sub_020548ac(sub_022037e8());
    __clear(g_arm9_0216C5D8, sizeof(g_arm9_0216C5D8));

    for (i = 0; i < table->count; i++) {
        s16 id = table->entries[i].id;
        s16 h14;
        s16 h16;

        g_arm9_0216C5D8[i].id = id;
        cand[i].id = id;
        cand[i].rate = table->entries[i].rate;
        h14 = table->entries[i].h14;
        h16 = table->entries[i].h16;
        cand[i].h8 = h14;
        g_arm9_0216C5D8[i].h4 = h14;
        g_arm9_0216C5D8[i].h6 = h16;
        cand[i].ha = h16;
        cand[i].cost = 0;
        cand[i].open = 0;
        okB = 0;
        okA = 0;
        freeB = 0;
        freeA = 0;
        if (sub_020541f8(table->entries[i].a0.item, table->entries[i].a0.flag,
                         table->entries[i].a1.item, table->entries[i].a1.flag)) {
            okA = 1;
        }
        if (sub_020541f8(table->entries[i].b0.item, table->entries[i].b0.flag,
                         table->entries[i].b1.item, table->entries[i].b1.flag)) {
            okB = 1;
        }
        if (table->entries[i].a0.item == 0xc80 && table->entries[i].a1.item == 0xc80) {
            freeA = 1;
        }
        if (table->entries[i].b0.item == 0xc80 && table->entries[i].b1.item == 0xc80) {
            freeB = 1;
        }
        if (freeA && freeB) {
            cand[i].open = 1;
        }
        if (!freeA && freeB && okA) {
            cand[i].open = 1;
        }
        if (freeA && !freeB && okB) {
            cand[i].open = 1;
        }
        if (!freeA && !freeB && (okA || okB)) {
            cand[i].open = 1;
        }
    }

    for (i = 0; i < table->count; i++) {
        keys[i] = table->entries[i].id;
    }
    sub_020540c0(keys, table->count, costs);
    for (i = 0; i < table->count; i++) {
        cand[i].cost = costs[i];
    }
    count = table->count;

    for (i = 0; i < 5; i++) {
        lineup[i] = -1;
        picked[i] = -1;
    }

    budget = 0x46000;
    cur = sub_02082090(0xff) % count;
    numPicked = 0;
    for (tries = 0; tries < 0x80; tries++) {
        if (sub_02082090(100) < (u8)cand[cur].rate && budget > cand[cur].cost && cand[cur].open) {
            s16 k;
            s32 found = 0;

            for (k = 0; k < 5; k++) {
                if (picked[k] == cand[cur].id) {
                    found = 1;
                }
            }
            if (!found) {
                budget -= cand[cur].cost;
                picked[numPicked++] = cand[cur].id;
            }
        }
        if (numPicked >= 3) {
            break;
        }
        cur++;
        if (count <= cur) {
            cur = 0;
        }
    }

    target = sub_020ce924();
    total = 0;
    filled = 0;
    do {
        s16 slot;

        do {
            id = picked[sub_02082090(0x100) % 5];
        } while (id == -1 || id == 0);
        total += sub_02054194(id);
        if (total > 0x5a0) {
            break;
        }
        for (i = 0; i < 100; i++) {
            slot = sub_02082090(0xff) % 5;
            if (lineup[slot] == -1) {
                break;
            }
        }
        if (i == 100) {
            break;
        }
        lineup[slot] = id;
        filled++;
    } while (filled != target);

    sub_020548cc(lineup[0], lineup[1], lineup[2], lineup[3], lineup[4]);
}


