#include "types.h"

#define SLOT_AT(bp, idx) (*(s8 *)((bp) + 0x3878 + (idx) * 8))

typedef struct Unit02227EC0 {
    s8 side;            /* -1 = empty slot */
    u8 pad1[3];
    s32 uid;            /* 0x04 */
    u8 pad8[0xC];
    s32 hp;             /* 0x14 */
    s32 maxHp;          /* 0x18 */
    s32 mp;             /* 0x1C */
    u8 pad20[0x40];
    u8 ailment;         /* 0x60: 0xFF = none */
    u8 pad61[0x77];
} Unit02227EC0;         /* 0xD8 */

typedef struct Battle02227EC0 {
    u8 pad0[0x2C70];
    Unit02227EC0 units[12];
} Battle02227EC0;

extern Battle02227EC0 *g_Battle;

/* what the unit panels show */
typedef struct UnitShown {
    s32 hp;
    s32 mp;
    u8 ailment;
} UnitShown;

extern UnitShown data_02256AD8[];
extern u8 data_02256AE0[];
extern u8 data_02256AC0[];
extern u8 data_0225537C[];

void *GetCurrentTaskWork(void);
void DestroyTask(void *work);
u8 GetBattleFlags(void);
s32 func_020D99EC(void);
void func_020D9A2C(void);
s32 func_020D9A74(void);
s32 func_020D9A90(void);
void func_020D9AC4(void);
s32 func_02080ABC(void);
void sub_0222F2E4(u8 *w);
void sub_0222F540(u8 *w);
void sub_0222FBAC(u8 *w);
void sub_02231964(u8 *w);
void sub_02231F9C(u8 *w);
u8 sub_022483E0(u8 *b, s32 slot);
void sub_0222E28C(s8 slot, u8 mode);
void *sub_02059750(s8 slot);
s32 sub_02248528(u8 *b, s32 slot);
void sub_022484DC(u8 *b, s32 slot);
void sub_0224C298(u8 *b, s32 slot);
s32 sub_0223B2EC(u8 *w);
s32 sub_0223DDC4(u8 *w);
s32 sub_02241980(s32 mode);
s32 sub_02241BD4(void);
void sub_02241C44(u8 *w);
void sub_02243538(u8 *w);
void sub_022444F4(u8 *w);
void sub_02247338(u8 *w);
void sub_02248278(u8 *w);
void sub_02248DDC(u8 *b, s32 slot);
void sub_0223B980(void);
void sub_0223B048(void);
void sub_0222B6C0(void);
void sub_0222BA48(void);
void sub_02243C78(u8 *w);
void sub_02243FB8(u8 *w);
void sub_0222CD9C(void);
void sub_0222CE4C(void);
void sub_0222EAEC(void);
void sub_02058908(void);
void sub_0222F3EC(u8 *w);
void sub_0222E09C(void);
void sub_02058DCC(s32 a);
void sub_022291E8(s32 a, u8 *out);
void sub_02228F10(u8 *p);
void sub_0222907C(s32 a);
void sub_0203387C(s32 a, s32 b);
void sub_020548AC(s32 a);
s16 sub_020548BC(void);
void sub_0204BECC(s32 a);
void sub_02081CDC(void);
void sub_02081C98(s32 a);
void sub_02049A58(void);
void sub_02049A88(void);
void sub_02053D9C(u8 a);
void sub_02054834(s32 a);
void sub_02054304(u16 a, s32 b);
s32 *sub_02054908(void);
void sub_0202E7A8(s32 a);
void *sub_02032B4C(s32 a);
void sub_02032F4C(s32 *a);
s32 Rand(s32 n);
s32 sub_02229A48(u8 slot);
void sub_02229C90(u8 a);
void sub_0222A8C8(s32 a);
void sub_0222AA58(void *e);
void sub_02229310(u8 *w);
void sub_02229488(u8 *w);
void sub_022295D0(u8 *w);
void sub_02081B24(s32 a);
void sub_02081B50(s32 a, s32 b, void *c, s32 d);


#define B ((u8 *)g_Battle)
#define SLOT (*(s8 *)(B + 0x3878 + w[0x20] * 8))
#define UNIT(i) (B + (i) * 0xd8 + 0x2000)

static inline BOOL IsLinkBattle(void)
{
    return (GetBattleFlags() & 0x40) != 0;
}

static inline BOOL IsLocalBattle(void)
{
    return (GetBattleFlags() & 0x40) == 0;
}

void func_ov02_02227EC0(void)
{
    u8 *w;
    u8 *ent;
    u8 *rec;
    u8 *p8;
    s32 i;
    s32 j;
    s32 slot;
    s32 v;
    s32 r;
    u16 k;

    w = GetCurrentTaskWork();
    if (IsLinkBattle()) {
        if (w[0x2d] == 0) {
            if (func_020D99EC()) {
                func_020D9A2C();
                if (w[0x1c] == 2 || w[0x1c] == 3 || w[0x1c] == 4 || w[0x1c] == 6 || w[0x1c] == 7
                    || w[0x1c] == 10 || w[0x1c] == 11 || w[0x1c] == 12) {
                    w[0x2d] = 2;
                    w[0x1c] = 0x13;
                    w[0x1d] = 0;
                } else if (w[0x1c] == 9) {
                    if (w[0x1d] == 8) {
                        w[0x2d] = 2;
                        w[0x1c] = 0x13;
                        w[0x1d] = 0;
                    }
                } else if (w[0x1c] == 0x11) {
                    if (w[0x1d] >= 4 && w[0x1d] < 0xc) {
                        w[0x2d] = 2;
                        w[0x2e] = (w[0x1d] >= 8) ? 1 : 0;
                        w[0x1d] = 0xd;
                    }
                }
            }
            if (w[0x2d] == 0) {
                sub_0222F2E4(w);
            }
        }
    }

    for (i = 0; i < 12; i++) {
        B[0x6c9a + i] = 0;
    }

    switch (w[0x1c]) {
    case 0:
        if (IsLinkBattle()) {
            if (!func_020D9A74()) {
                break;
            }
        }
        sub_0222F540(w);
        break;

    case 1:
        sub_0222FBAC(w);
        break;

    case 2:
        sub_02231964(w);
        break;

    case 3: {
        u8 ailment = sub_022483E0(B, SLOT);

        if (ailment != 0xff && (ailment == 6 || ailment == 7)) {
            B[0x7110] = 1;
            B[0x7111] = 0;
        }
        w[0x1c] = 4;
        break;
    }

    case 4: {
        u8 *b;
        u8 st;

        if (B[0x7110] != 0) {
            break;
        }
        B[0x6869] = 1;
        sub_022484DC(B, SLOT);
        b = B;
        slot = SLOT_AT(b, w[0x20]);
        st = UNIT(slot)[0xcd0];
        if (st != 0xff) {
            data_02256AE0[slot * 0xc] = st;
            sub_0222E28C(SLOT_AT(b, w[0x20]), 0);
        } else {
            data_02256AE0[slot * 0xc] = 0xff;
            sub_0222E28C(SLOT_AT(b, w[0x20]), 0);
        }
        p8 = sub_02059750(SLOT);
        p8[0x10] = data_02256AE0[SLOT * 0xc];
        data_02256AC0[1] = 1;
        r = sub_02248528(B, SLOT);
        if (r == 0) {
            if (SLOT < 6) {
                w[0x1c] = 5;
                w[0x1d] = 0;
                break;
            }
            if (IsLocalBattle()) {
                w[0x1c] = 8;
                *(s32 *)(w + 0x48) = 0x14;
            } else {
                w[0x1c] = 7;
                w[0x1d] = 0;
            }
            break;
        }
        b = B;
        p8 = b + 0x3eb8;
        *(s8 *)p8 = SLOT_AT(b, w[0x20]);
        *(u16 *)(p8 + 6) = (u16)r;
        if (IsLocalBattle()) {
            w[0x1c] = 0xb;
            break;
        }
        if (SLOT < 6) {
            w[0x2a] = 2;
            w[0x1c] = 6;
        } else {
            w[0x1c] = 7;
            w[0x1d] = 0;
        }
        break;
    }

    case 5:
        sub_02231F9C(w);
        break;

    case 6:
        if (w[0x2b] != 6) {
            break;
        }
        w[0x2a] = 0;
        w[0x2b] = 0;
        if (B[0x3ec0] == 0) {
            w[0x1c] = 0xb;
        } else {
            w[0x1c] = 0xa;
            w[0x1d] = 0;
        }
        break;

    case 7:
        if (w[0x1d] == 0) {
            if (w[0x2b] == 2) {
                w[0x2a] = 7;
                w[0x1d]++;
            }
            break;
        }
        if (w[0x1d] == 1 && w[0x2a] == 0) {
            if (!func_020D9A90()) {
                *(s8 *)(B + 0x3eb8) += 6;
                if (B[0x3ec0] == 0) {
                    w[0x1c] = 0xb;
                } else {
                    w[0x1c] = 9;
                    w[0x1d] = 0;
                }
            }
        }
        break;

    case 8:
        if (*(s32 *)(w + 0x48) > 0) {
            *(s32 *)(w + 0x48) -= 1;
            break;
        }
        sub_0224C298(B, SLOT);
        w[0x1c] = 0xb;
        break;

    case 9:
        if (sub_0223B2EC(w) != 0) {
            w[0x1c] = 0xb;
        }
        break;

    case 10:
        if (w[0x1d] == 0) {
            if (w[0x2b] == 4) {
                w[0x2a] = 8;
                w[0x1d]++;
            }
            break;
        }
        if (w[0x1d] == 1 && w[0x2a] == 0) {
            if (!func_020D9A90()) {
                w[0x2a] = 0;
                w[0x2b] = 0;
                w[0x1c] = 0xb;
            }
        }
        break;

    case 11: {
        u8 info[5];
        u8 *p8;
        u16 k;

        B[0x703c] = 0;
        sub_0222E09C();
        sub_02058DCC(0x1d);
        sub_022291E8(0, info);
        sub_02228F10(info);
        sub_0222907C(0);
        if (IsLinkBattle()) {
            sub_022291E8(1, info);
            sub_02228F10(info);
            sub_0222907C(1);
        }
        p8 = B + 0x2c70;
        for (k = 0; k < 0xc; k++) {
            data_02256AD8[k].hp = g_Battle->units[k].hp;
            data_02256AD8[k].mp = g_Battle->units[k].mp;
            data_02256AD8[k].ailment = g_Battle->units[k].ailment;
            if (*(s8 *)p8 != -1) {
                sub_0222E28C(k, 0);
                ((u8 *)sub_02059750(k))[0x10] = data_02256AD8[k].ailment;
            }
            p8 += 0xd8;
        }
        sub_02248DDC(B, SLOT);
        B[0x485e] = 3;
        w[0x1c]++;
    }
        /* fall through */
    case 12:
        sub_0223B980();
        *(u8 **)(w + 0x24) = B + 0x43fe;
        *(u16 *)(w + 0x28) = 0;
        w[0x1c]++;
        break;

    case 13: {
        u16 k;
        u8 *p8;

        if (sub_0223DDC4(w) == 0) {
            break;
        }
        p8 = B + 0x2c70;
        for (k = 0; k < 12; k++) {
            if (*(s8 *)p8 != -1) {
                    data_02256AD8[k].hp = g_Battle->units[k].hp;
                data_02256AD8[k].mp = g_Battle->units[k].mp;
                if (g_Battle->units[k].hp > 0 && g_Battle->units[k].ailment == 2) {
                    g_Battle->units[k].ailment = 0xff;
                }
                data_02256AD8[k].ailment = g_Battle->units[k].ailment;
                sub_0222E28C(k, 0);
            }
            p8 += 0xd8;
        }
        B[0x3ec0] = 0;
        if (sub_02241980(0)) {
            if (IsLocalBattle()) {
                w[0x1c] = 0x10;
                w[0x1d] = 0;
                *(s32 *)(w + 0x48) = 0x3c;
                if (B[0x703d] != 1) {
                    break;
                }
                ent = B + 0x2c70;
                for (k = 0; k < 6; k++) {
                    if (*(s32 *)(ent + 0x4) != 0) {
                        sub_0203387C(*(s32 *)(ent + 0x4), 0xf);
                    }
                    ent += 0xd8;
                }
                sub_020548AC(0x22);
            } else {
                w[0x1c] = 0x11;
                w[0x1d] = 0;
            }
        } else {
            if (sub_02241BD4()) {
                w[0x1c] = 0xe;
                w[0x1d] = 0;
            } else {
                w[0x1c] = 0xf;
                w[0x1d] = 0;
            }
            B[0x485e] = 0;
        }
        break;
    }

    case 14:
        sub_02241C44(w);
        break;

    case 15:
        if (B[0x7110] == 0) {
            sub_02243538(w);
        }
        break;

    case 16:
        sub_022444F4(w);
        break;

    case 17:
        sub_02247338(w);
        break;

    case 18:
        if (w[0x44] == 1) {
            sub_02081CDC();
            sub_02081C98(7);
            sub_02049A58();
            sub_02049A88();
        } else if (IsLocalBattle()) {
            sub_02053D9C(1);
        } else {
            sub_02053D9C((w[0x2d] == 0) ? 1 : 2);
            func_020D9AC4();
        }
        DestroyTask(GetCurrentTaskWork());
        sub_02054834(0);
        break;

    case 19:
        sub_02248278(w);
        break;

    case 20:
        if (func_02080ABC() & 1) {
            u8 info[5];
            s32 *sp4;
            u16 idx;

            sub_02054304((u16)*(s32 *)(w + 0x40), 0);
            sp4 = sub_02054908();
            for (i = 0; i < 5; i++) {
                ((s32 *)B)[i + 1] = *sp4++;
            }
            sub_0202E7A8(0);
            {
                s32 tmp[10] = {0};
                u8 *mon;
                s32 n;

                n = 0;
                do {
                    mon = sub_02032B4C(n);
                    idx = Rand(5);
                    for (;;) {
                        if (tmp[idx] == 0) {
                            break;
                        }
                        idx++;
                        if (idx >= 5) {
                            idx = 0;
                        }
                    }
                    tmp[idx] = *(s32 *)mon;
                    n++;
                    *(s16 *)(mon + 0x22) = *(s16 *)(mon + 0x24) = *(s16 *)(mon + 0x26) = *(s16 *)(mon + 0x28) = -1;
                } while (n < 4);
                sub_02032F4C(tmp);
            }
            *(u16 *)(B + 0x36a4) = 0x85;
            *(u8 *)(B + 0x36a6) = 0x63;
            for (i = 0; i < 12; i++) {
                if (sub_02229A48((u8)i)) {
                    sub_02229C90((u8)i);
                }
            }
            {
                s32 count = 0;
                s32 i;
                u8 *unit = B + 0x2c70;

                for (i = 0; i <= 5; i++) {
                    if (*(s8 *)unit != -1) {
                        B[0x386c + count] = i;
                        count++;
                    }
                    unit += 0xd8;
                }
            }
            {
                s32 i;
                u8 *unit = B + 0x3180;
                s32 count = 0;

                for (i = 6; i <= 11; i++) {
                    if (*(s8 *)unit != -1) {
                        B[0x3872 + count] = i;
                        count++;
                    }
                    unit += 0xd8;
                }
            }
            sub_020548AC(0x10);
            sub_0204BECC(sub_020548BC());
            sub_022291E8(0, info);
            sub_02228F10(info);
            sub_0222907C(0);
            sub_0222A8C8(1);
            for (i = 0; i < 200; i++) {
                sub_0222AA58(B + 0x3878 + i * 8);
            }
            sub_02229310(w);
            sub_02229488(w);
            sub_022295D0(w);
            w[0x1c] = 1;
            w[0x1d] = 0;
        } else if (func_02080ABC() & 4) {
            DestroyTask(GetCurrentTaskWork());
        } else {
            if (func_02080ABC() & 0x90) {
                *(s32 *)(w + 0x40) += 1;
            }
            if (func_02080ABC() & 0x60) {
                *(s32 *)(w + 0x40) -= 1;
            }
            if (*(s32 *)(w + 0x40) < 0) {
                *(s32 *)(w + 0x40) = 0x177;
            } else if (*(s32 *)(w + 0x40) >= 0x178) {
                *(s32 *)(w + 0x40) = 0;
            }
        }
        sub_02081B24(7);
        sub_02081B50(4, 9, data_0225537C, *(s32 *)(w + 0x40));
        break;
    }

    sub_0222B6C0();
    sub_0223B048();
    if (B[0x4000 + 0x8a1]) {
        sub_0222BA48();
    }
    if (B[0x7110] == 1) {
        sub_02243C78(w);
    } else if (B[0x7110] == 2) {
        sub_02243FB8(w);
    }
    sub_0222CD9C();
    sub_0222CE4C();
    sub_0222EAEC();
    sub_02058908();
    if (!IsLinkBattle()) {
        return;
    }
    if (w[0x2d] != 0) {
        return;
    }
    sub_0222F3EC(w);
}
