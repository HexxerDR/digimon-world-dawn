#include "types.h"
#include "ov02_a.h"

typedef struct SlotStat {
    s32 hp;
    s32 mp;
    u8 status;
    u8 unk9[3];
} SlotStat;
extern SlotStat data_02256AD8[];

typedef struct ItemSrc {
    u8 unk0[4];
    u16 id;
    s16 count;
} ItemSrc;
extern ItemSrc data_02139CF8[];

typedef struct Blob8 { u8 b[8]; } Blob8;

static inline s32 BFlag(u8 m) { return (GetBattleFlags() & m) != 0; }
static inline s32 BNot(u8 m) { return (GetBattleFlags() & m) == 0; }

void func_0202A610(s32 a);
void func_02053D9C_a(s32 a);
void func_0201A154(void *dst, s32 val, s32 size);
void func_02054FA4(void);
void func_02058B74(void);
s32 func_020D9AB4(void);
void func_02054864(s32 a);
s32 *func_02054908(void);
void func_ov02_02229310(void);
void func_ov02_02229488(void);
void func_ov02_022295D0(BattleTask *task);
s32 func_ov02_02229A48(u8 a);
void func_ov02_02229C90(u8 a);
void func_ov02_0222E28C(s8 idx, u8 mode);
void func_020548BC(void);
void func_0204BECC_v(void);
void func_ov02_022291E8(s32 a, Blob8 *out);
void func_ov02_02228F10(Blob8 *p);
void func_ov02_0222907C(s32 a);
void func_ov02_0222A8C8(s32 a);
void func_ov02_0222AA58(TurnEntry *entry);

/* 0x0222F540: battle task state machine step for the setup states (clears the battle state, builds formation) */
typedef enum { LC_HOST, LC_CHILD } LC0222F540;

void func_ov02_0222F540(BattleTask *task) {
    s32 i;
    s32 j;
    s32 n;
    s32 m;
    BattleFighter *f;
    BattlePair *pp;
    ItemSrc *src;
    ItemSlot *ip;
    s32 lc;
    LC0222F540 v;
    s32 *srcw;
    Blob8 buf;
    u16 k;

    switch (task->unk1D) {
    case 0: {
        func_0202A610(2);
        func_0201A154(g_Battle, 0, 0x74D4);
        func_02054FA4();
        f = g_Battle->fighters;
        for (i = 0; i < 12; i++, f++) {
            f->slot = -1;
        }
        ip = g_Battle->items;
        for (i = 0; i < 0x39; i++, ip++) {
            ip->id = 0xFFFF;
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 6; j++) {
                g_Battle->formation[i][j] = -1;
            }
        }
        func_02058B74();
        for (i = 0; i < 6; i++) {
            for (j = 0; j < 3; j++) {
                g_Battle->unk47E6[i][j] = 0;
            }
            g_Battle->unk47F8[i].a = -1;
        }
        for (i = 0; i < 10; i++) {
            g_Battle->pairs[i].a = -1;
        }
        g_Battle->unk485E = 3;
        g_Battle->unk486E = 0;
        g_Battle->unk48A0[1] = 0;
        g_Battle->unk48A0[3] = 0;
        for (i = 0; i < 12; i++) {
            g_Battle->unk6876[i] = 0;
            g_Battle->unk6882[i] = 0xFF;
        }
        if (BFlag(0x40)) {
            lc = func_020D9AB4();
            if (lc == 1) {
                v = LC_HOST;
            } else {
                v = LC_CHILD;
            }
            g_Battle->linkChild = v;
        }
        if (func_02054844() == 0) {
            func_02054864(4);
        }
        func_0203D354(0);
        if (task->unk44 == 1) {
            task->unk1C = 0x14;
        } else {
            g_Battle->unk5755 = 0;
            if (BNot(0x40)) {
                srcw = func_02054908();
                for (i = 0; i < 5; i++) {
                    g_Battle->unk4[i] = *srcw++;
                }
                for (i = 0; i < 5; i++) {
                    if (g_Battle->unk4[i] != -1 && func_02055CA0(g_Battle->unk4[i]) >= 2) {
                        g_Battle->unk5755 = 1;
                        break;
                    }
                }
            }
            for (i = 0; i < 12; i++) {
                if (func_ov02_02229A48(i) == 1) {
                    func_ov02_02229C90(i);
                }
            }
            if (BNot(0x40)) {
                f = &g_Battle->fighters[6];
                for (i = 6; i <= 11; i++, f++) {
                    if (f->slot != -1) {
                        func_ov02_0222E28C(i, 0);
                        func_ov02_0222E28C(i, 0);
                    }
                }
            }
            n = 0;
            f = g_Battle->fighters;
            for (i = 0; i <= 5; i++, f++) {
                if (f->slot != -1) {
                    g_Battle->formation[0][n] = i;
                    n++;
                }
            }
            g_Battle->unk5754 = n;
            n = 0;
            f = &g_Battle->fighters[6];
            for (i = 6; i <= 11; i++, f++) {
                if (f->slot != -1) {
                    g_Battle->formation[1][n] = i;
                    n++;
                }
            }
            if (BNot(0x40) && BNot(0x10)) {
                m = 0;
                src = data_02139CF8;
                for (i = 0; i < 0x39; i++, src++) {
                    if (src->id != 0x83 && src->id != 0x84 && src->count > 0) {
                        g_Battle->items[m].id = src->id;
                        g_Battle->itemsSaved[m].id = g_Battle->items[m].id;
                        g_Battle->items[m].count = src->count;
                        g_Battle->itemsSaved[m].count = g_Battle->items[m].count;
                        m++;
                    }
                }
            }
            func_020548BC();
            func_0204BECC_v();
            func_ov02_022291E8(0, &buf);
            func_ov02_02228F10(&buf);
            func_ov02_0222907C(0);
            if (BFlag(0x40)) {
                func_ov02_022291E8(1, &buf);
                func_ov02_02228F10(&buf);
                func_ov02_0222907C(1);
            }
            func_ov02_0222A8C8(1);
            for (i = 0; i < 200; i++) {
                func_ov02_0222AA58(&g_Battle->turns[i]);
            }
            f = g_Battle->fighters;
            for (k = 0; k < 12; k++, f++) {
                data_02256AD8[k].hp = g_Battle->fighters[k].core.hp;
                data_02256AD8[k].mp = g_Battle->fighters[k].core.mp;
                data_02256AD8[k].status = g_Battle->fighters[k].core.unk60[0];
                if (f->slot != -1) {
                    func_ov02_0222E28C(k, 0);
                }
            }
        }
        task->unk1D++;
        func_02053D9C_a(0);
        return;
    }
    case 1:
        func_ov02_02229310();
        task->unk1D++;
        return;
    case 2:
        func_ov02_02229488();
        task->unk1D++;
        return;
    case 3:
        func_ov02_022295D0(task);
        task->unk1C = 1;
        task->unk1D = 0;
    default:
        return;
    }
}
