#include "types.h"
#include "ov02_a.h"

/* 0x02231F9C (30940 B): battle main turn state machine on t->unk1D (48 states), DRAFT in binary order.
   Common tail after the switch: flush cmd mask / 0x02251444 / 0x02251458 handshake on battle+0x6897. */

/* raw battle fields not in ov02_a.h's Battle view yet */
#define GB8(o) (*(u8 *)((u8 *)g_Battle + (o)))
#define GS8(o) (*(s8 *)((u8 *)g_Battle + (o)))
#define GB16(o) (*(u16 *)((u8 *)g_Battle + (o)))
#define GS16(o) (*(s16 *)((u8 *)g_Battle + (o)))
#define GB32(o) (*(s32 *)((u8 *)g_Battle + (o)))
#define TURN_FIGHTER (g_Battle->turns[t->turnHead].fighter)

typedef struct Mv1F9C {
    s16 id;
    u8 noMp;        /* 0x2: 1 = not enough MP */
    u8 unk3;
    u16 tgt;        /* 0x4: targets: bits 0-4 column mask, 0x40 own side, 0x80 spread, 0x700 kind */
} Mv1F9C;           /* move slot, 6 bytes at fighter+0x24 */
typedef struct Core1F9C {
    u8 unk0[0x1C];
    Mv1F9C moves[7];    /* core+0x1C = fighter+0x24 */
} Core1F9C;
#define CORE_MV(c, i) (((Core1F9C *)(c))->moves[i])
#define CORE_MOVE(c, i) (CORE_MV(c, i).id)

typedef struct MvK1F9C {
    u8 pad[0x10];
    u16 kind : 16;
    u16 rest : 16;
} MvK1F9C;
typedef struct Menu1F9C {
    u16 txt[0x23];
} Menu1F9C;

/* view of the battle block for the fields ov02_a.h's Battle does not name */
typedef struct BV1F9C {
    u8 unk0[0x3EC0];
    u8 b3EC0;               /* 0x3EC0 */
    u8 unk3EC1[2];
    u8 b3EC3;               /* 0x3EC3 */
    u8 unk3EC4[0x48A1 - 0x3EC4];
    u8 b48A1;               /* 0x48A1 */
    u8 b48A2;               /* 0x48A2 */
    u8 b48A3;               /* 0x48A3 */
    u8 unk48A4[0x5768 - 0x48A4];
    u8 b5768;               /* 0x5768: menu line count */
    u8 b5769;               /* 0x5769 */
    u8 b576A;               /* 0x576A */
    u8 unk576B;
    Menu1F9C menu[0x39];    /* 0x576C: command menu lines */
    u8 unk6702[2];
    u16 *menuPtr[0x39];     /* 0x6704 */
    u16 menuId[0x39];       /* 0x67E8 */
    u8 unk685A[2];
    s32 w685C;              /* 0x685C: list handle from 0x0205FB14 */
    s8 s6860;               /* 0x6860: command cursor */
    s8 s6861;               /* 0x6861: sub-menu cursor */
    u8 b6862[5];            /* 0x6862: target column mask per pick */
    u8 b6867;               /* 0x6867: pick index */
    u8 b6868;               /* 0x6868 */
    u8 b6869;               /* 0x6869 */
    u8 b686A;               /* 0x686A */
    u8 b686B;               /* 0x686B */
    s8 s686C;               /* 0x686C: wait frames */
    u8 unk686D[3];
    s32 w6870;              /* 0x6870 */
    u8 b6874;               /* 0x6874 */
    u8 b6875;               /* 0x6875 */
    u8 unk6876[0x688E - 0x6876];
    u8 b688E;               /* 0x688E */
    u8 b688F;               /* 0x688F */
    u8 b6890;               /* 0x6890 */
    u8 b6891;
    u8 b6892;               /* 0x6892: cursor row on screen */
    u8 b6893;               /* 0x6893: list scroll */
    u8 b6894;               /* 0x6894: arrow blink */
    u8 b6895;               /* 0x6895: arrow blink */
    u8 b6896;               /* 0x6896 */
    u8 b6897;               /* 0x6897: 0x02251444/0x02251458 handshake */
    u8 unk6898[0x703E - 0x6898];
    s8 s703E;               /* 0x703E */
    s8 s703F;               /* 0x703F */
    u8 b7040;               /* 0x7040 */
    u8 b7041;               /* 0x7041 */
    u8 unk7042[0x7110 - 0x7042];
    u8 b7110;               /* 0x7110 */
    u8 b7111;               /* 0x7111 */
} BV1F9C;
#define BV ((BV1F9C *)g_Battle)
#define MENU(j) (BV->menu[j].txt)
#define MENUPTR(j) (BV->menuPtr[j])
#define MENUID(j) (BV->menuId[j])

typedef struct Task1F9C {
    u8 unk0[0x1C];
    u8 unk1C;       /* 0x1C */
    u8 unk1D;       /* 0x1D: state */
    u8 unk1E;
    u8 unk1F;       /* 0x1F */
    u8 turnHead;    /* 0x20 */
    u8 unk21[9];
    u8 unk2A;       /* 0x2A */
} Task1F9C;

typedef union W1F9C {
    s32 v;
    struct {
        u16 lo;
        s16 hi;
    } h;
    Word4 w;
} W1F9C;

typedef struct XY1F9C {
    s16 x;
    s16 y;
} XY1F9C;

typedef struct Cmd1F9C {
    s8 unit;        /* 0x0 */
    u8 b[5];        /* 0x1: per column */
    u16 unk6;       /* 0x6 */
    u8 unk8;        /* 0x8 */
} Cmd1F9C;          /* battle+0x3EB8 */

void func_ov02_02231AF4(Word4 p, Word4 q, s32 sel, s16 y);
void func_ov02_02231DD0(Word4 p, Word4 q, s32 sel, s16 y, s16 step);
void func_0204E89C(void *a, s32 b, s32 c, s32 d);
void func_02251458(void);
void func_02251444(void);
void func_ov02_0222EE58(void);
void func_0207BB6C(s32 a, s32 b);
u32 func_02080ABC(void);
u32 func_02080AEC(void);
u32 func_02080AAC(void);
u16 func_02055D70(void *a, s32 b);
void func_ov02_0222CDF8(s32 a, u16 b);
void func_ov02_0223A9D8(u32 mask, s32 turn);
void func_0204F384(s32 a);
s32 func_ov02_022485D4(Battle *b, s32 idx);
s32 func_ov02_022485F4(Battle *b, s32 idx);
void func_ov02_0223A594(void);
s32 func_021FECB8(s32 a, s32 b);

/* scrolling list descriptor for 0x0205FB14 (built on the stack) */
typedef struct List1F9C {
    u16 **lines;    /* 0x00 */
    u16 *ids;       /* 0x04 */
    u8 b8;          /* 0x08 */
    u8 b9;          /* 0x09 */
    u16 hA;         /* 0x0A */
    u16 hC;         /* 0x0C */
    s16 hE;         /* 0x0E */
    u16 h10;        /* 0x10: visible rows */
    u16 h12;        /* 0x12: row count */
    void *p14;      /* 0x14 */
    u16 h18;        /* 0x18 */
    u16 h1A;
    u16 h1C;        /* 0x1C: first row */
    u16 h1E;
    void *p20;      /* 0x20 */
    u8 b24;         /* 0x24 */
    u8 b25[8];      /* 0x25 */
    u8 pad2D[3];
} List1F9C;

typedef struct Ofs0218A870 {
    Fx32 a;
    Fx32 b;
    Fx32 c;
} Ofs0218A870;

/* p8C = battle + 0x8C: CW's base for the BgRes block at battle+0x88C */
#define BG0(p) ((BgRes *)((u8 *)(p) + 0x800))

s32 func_0205FB14(List1F9C *l);
s32 func_02058E28(s32 id);
s32 func_0202BFE0(s32 id);
void func_ov02_02239878(u16 move);
void func_ov02_0223995C(u16 move);
void func_ov02_0222F240(void);
void func_ov02_02239F80(u16 move);
s32 func_02028D40(s32 a, s32 b);
void func_0205FC44(s32 h);
void func_ov02_02239F3C(void);
void func_0205FFA0(s32 h, s32 top);
void func_0205FFB8(s32 h);

void func_ov02_0223B0C0(void);
void func_0222CBD0(u8 a, u16 b);
void func_ov02_0222CD38(void);
s32 func_0208116C(void);
u32 func_0208118C(void);
u32 func_0208119C(void);
void func_ov02_0223A768(s32 mask, s32 b);
void func_ov02_0223A988(void);
void func_ov02_0223B220(void);
void func_0204BA04(s32 idx);
void func_ov02_0222AE50(void);
void func_ov02_0222D774(s32 a, s32 b);
void func_ov02_022291E8(s32 side, s8 *out);
void func_ov02_02228F10(s8 *row);
void func_ov02_0223A62C(s32 a);
void func_ov02_0223A738(void);
void func_0205A134(s32 a, s32 b, Word4 c, Word4 d, u16 e, s32 f);
s32 func_0205A1A8(s32 id);
void func_ov02_0222907C(s32 a);
void func_ov02_0222AC3C(void *t);
extern XY1F9C data_022546E8[];
extern u8 data_02254780[];
extern u8 data_02254798[];
extern u8 data_02254698[];
extern u8 data_022546D0[];

typedef struct Cfg1F9C {
    u16 f0;
    s32 f4;
    s32 f8;
    u8 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    s32 f2c;
} Cfg1F9C;          /* 0x30-byte fade config, 2 at 0x022549D0 */
extern Cfg1F9C data_022549D0[];
u8 func_0204F510(Cfg1F9C *c);

/* the data block that starts with g_Battle (0x02254440); ROM addresses its fields from &g_Battle */
typedef struct G1F9C {
    Battle *b;              /* 0x02254440 */
    u8 unk4[0x590 - 0x4];
    Cfg1F9C cfg[2];         /* 0x022549D0 */
} G1F9C;
#define GX ((G1F9C *)&g_Battle)
extern G1F9C data_02254440;

typedef struct Rect1F9C {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
} Rect1F9C;
typedef struct G640_1F9C {
    u8 unk0[0x28];
    Rect1F9C r;             /* 0x02254668 */
} G640_1F9C;
extern G640_1F9C data_02254640;

s32 func_ov02_0223AC8C(void);
void func_ov02_0223ADE8(void);
s32 func_0202A7C4(s32 a, s32 b, void (*f)(void));
void func_0202B93C(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_0202B7FC(s32 a, s32 b);
void func_0204FF5C(u8 id, s8 b, Rect1F9C r, s32 c, s32 d);
void func_0202B404(s32 a);
void func_0204F99C(u8 id);
void func_ov02_02239C28(u16 id, u8 m);
void func_ov02_02239D0C(u16 value);
void func_ov02_0223A320(u16 id);
void func_0204C8AC(s32 a, s32 b, s32 c);
void func_0204C1FC(void);
void func_ov02_0222E09C(void);
extern u8 data_022544B0[];
extern u8 data_02254608[];
extern XY1F9C data_02254620[];

extern u8 data_02254670[];
extern u8 data_02254768[];
extern u8 data_02254480[];
extern u8 data_022545F0[];
extern s16 data_0225446C[];
extern Ofs0218A870 data_ov02_0218A870;

void func_0203D840(void *a, u16 *out);
void *func_0203D528(s16 a);
void func_ov02_0222E15C(s32 a, Word4 p, Word4 q, u16 c, u16 d);
s32 func_ov02_0222AD84(s32 a, s32 b, s32 c, s32 d);
void func_02059074(s32 id, s32 b);

extern u8 data_022547A0[];
extern u8 data_0216C5AA;
extern const XY1F9C data_022544C8[];

typedef enum { Z1F9C_0 } Z1F9C;
static inline BattleFighter *F1F9C(s32 i) {
    return &g_Battle->fighters[i];
}

static inline FighterCore *C1F9C(BattleFighter *x) {
    return &x->core;
}

void func_ov02_02231F9C(Task1F9C *t) {
    s32 act2;
    u8 mv18;
    BattleFighter *f;
    BgRes *bg2;
    FighterCore *core;
    u8 bd;
    u8 rc;
    s32 touch;
    u8 aa;
    s32 prev;
    u8 cnt;
    s8 n8;
    u8 *p8C;
    s32 i;
    s32 j;
    s32 k;
    u8 fa;
    u8 res;
    BgLayerParam prm;
    Cfg1F9C c;
    List1F9C l;
    W1F9C s1e8, s1e4;
    s8 ids[5];
    s8 row[5];
    W1F9C s1d4, s1d0, s1cc, s1c8, s1c4, s1c0;
    W1F9C s1bc, s1b8, s1b4, s1b0, s1ac, s1a8, s1a4, s1a0;
    W1F9C s19c, s198, s194, s190, s18c, s188, s184, s180;
    W1F9C s17c, s178, s174, s170, s16c, s168, s164, s160;
    W1F9C s15c, s158, s154, s150, s14c, s148, s144, s140;
    W1F9C s13c, s138, s134, s130, s12c, s128, s124, s120;
    W1F9C s11c, s118, s114, s110, s10c, s108, s104, s100;
    W1F9C sfc, sf8, sf4, sf0, sec, se8, se4, se0;
    W1F9C sdc, sd8, sd4, sd0, scc, sc8, sc4, sc0;
    W1F9C sbc, sb8, sb4, sb0, sac, sa8, sa4, sa0;
    W1F9C s9c, s98, s94, s90, s8c, s88, s84, s80;
    W1F9C s7c, s78, s74, s70, s6c, s68, s64, s60;
    W1F9C s5c, s58, s54, s50, s4c, s48, s44, s40;
    W1F9C s3c, s38, s34, s30, s2c, s28, s24, s20;
    W1F9C s1c, s18, s14;

    bg2 = &g_Battle->bg[2];
    f = F1F9C(TURN_FIGHTER);
    core = C1F9C(f);
    p8C = (u8 *)g_Battle + 0x8C;

    switch (t->unk1D) {
    case 0: {
        s1e8.v = 0;
        s1e8.h.hi = -8;
        s1e4.v = 0;
        func_ov02_02231AF4(s1e8.w, s1e4.w, 0, 0);
        BV->b688E = 0;
        for (i = 0; i < 3; i++) {
            if (g_Battle->formation[0][i] != -1) {
                BV->b688E |= g_Battle->fighters[g_Battle->formation[0][i]].posMask;
            }
        }
        BV->b3EC0 = 0;
        if (g_Battle->unk5754 >= 4) {
            func_0204E89C(func_0205ADF0(3), 0, -1, 0xD);
        }
        BV->s6860 = 0;
        BV->s6861 = BV->b6894 = BV->b6895 = BV->b6892 = BV->b6893 = 0;
        g_Battle->unk686A = 2;
        BV->b6896 = 0;
        BV->b6874 = 0;
        func_02251458();
        BV->b6897 = 0;
        BV->s686C = 2;
        func_02049D94(1, 2, 0, 3);
        func_ov02_0222EE58();
        t->unk1D++;
        break;
    }
    case 1:
        if (BV->s686C > 0) {
            BV->s686C = BV->s686C - 1;
            break;
        }
        func_0207BB6C(0x1F, 0xE);
        BV->s686C = 0xD;
        t->unk1D++;
        /* fallthrough */
    case 2: {

        if (BV->s686C > 0) {
            BV->s686C = BV->s686C - 1;
            break;
        }
        prev = BV->s6860;
        act2 = 0;
        if (!(func_02080ABC() & 3)) {
            s32 hi;
            touch = func_02055D70(data_022547A0, 9);
            hi = touch >> 8;
            if (hi != 0xFF) {
                if (hi < 5) {
                    s32 old = BV->s6860;
                    BV->s6860 = hi;
                    if (old == BV->s6860) {
                        act2 = 1;
                    }
                }
                BV->b6897 = 1;
            } else if ((touch & 0xFF) != 0xFF) {
                if ((touch & 0xFF) < 5) {
                    BV->s6860 = touch & 0xFF;
                    if (BV->s6860 != prev) {
                        BV->s6861 = BV->b6893 = BV->b6892 = act2;
                    }
                }
                BV->b6897 = 1;
            }
        }
        if (act2 != 1) {
            if (func_02080ABC() & 0x201) {
                act2 = 1;
            } else if (func_02080ABC() & 2) {
                act2 = 2;
            } else if ((touch >> 8) == 0xFF && (touch & 0xFF) == 0xFF) {
                if (func_02080AEC() & 0x80) {
                    BV->s6860 = BV->s6860 + 1;
                }
                if (func_02080AEC() & 0x40) {
                    BV->s6860 = BV->s6860 - 1;
                }
            }
        }
        for (;;) {
            if (act2 != 1) {
                break;
            }
            if ((data_0216C5AA & 1) && BV->s6860 == 0) {
                act2 = 0;
                func_ov02_0222CDF8(4, act2);
            } else if ((data_0216C5AA & 2) && BV->s6860 == 1) {
                act2 = 0;
                func_ov02_0222CDF8(4, act2);
            } else if ((data_0216C5AA & 4) && BV->s6860 == 2) {
                act2 = 0;
                func_ov02_0222CDF8(4, act2);
            } else if ((data_0216C5AA & 8) && BV->s6860 == 3) {
                act2 = 0;
                func_ov02_0222CDF8(4, act2);
            } else if ((data_0216C5AA & 0x10) && BV->s6860 == 4) {
                act2 = 0;
                func_ov02_0222CDF8(4, act2);
            } else {
                if (BV->s6860 == 0) {
                    BV->b6867 = 0;
                    core = &F1F9C(TURN_FIGHTER)->core;
                    for (j = BV->b5768 = 0; j < 7; j++) {
                        if (CORE_MV(core, j).id != -1) {
                            MoveData *md;
                            func_0203D840(func_0203D77C(CORE_MV(core, j).id), MENU(j) + 1);
                            md = GetMoveData((u16)CORE_MV(core, j).id);
                            if (md != NULL) {
                                if (*(s16 *)((u8 *)md + 2) <= core->mp) {
                                    CORE_MV(core, j).noMp = 0;
                                } else {
                                    CORE_MV(core, j).noMp = 1;
                                }
                            }
                            if (CORE_MV(core, j).noMp == 0) {
                                MENU(j)[0] = 0xFFE9;
                                for (k = 1; MENU(j)[k] != 0xFFFF; k++) {
                                }
                                MENU(j)[k] = 0xFFE9;
                                MENU(j)[k + 1] = 0xFFFF;
                            } else {
                                MENU(j)[0] = 0xFFEB;
                                for (k = 1; MENU(j)[k] != 0xFFFF; k++) {
                                }
                                MENU(j)[k] = 0xFFEB;
                                MENU(j)[k + 1] = 0xFFFF;
                            }
                            MENUPTR(j) = MENU(j);
                            MENUID(j) = j;
                            BV->b5768++;
                        }
                    }
                    {
                        Z1F9C x, y, z;
                        k = BV->b6892;
                        z = Z1F9C_0;
                        x = data_022544C8[k].x;
                        y = data_022544C8[k].y;
                        func_02058B9C(0x1A, x, y, 0xF, z, z);
                        func_02059074(0, 0);
                        func_02058B9C(0x40, 0x6C, 0x100, 0xF, 0, 0x27);
                        func_02058EB8(0x27);
                        func_02058B9C(0x42, 0xC8, 0x100, 0xF, 0, 0x28);
                        func_02058EB8(0x28);
                        sf0.v = 0;
                        sf0.h.hi = -8;
                        s14.v = 0;
                        func_02058F78(0, 0x27, s14.w, sf0.w, 9, 3);
                        func_02058F78(0, 0x28, s14.w, sf0.w, 9, 3);
                    }
                    func_02059024(0x27, 1);
                    func_02059024(0x28, 1);
                    BV->s686C = 1;
                    func_02049D94(2, 0, 1, 3);
                    func_ov02_0222CDF8(1, 0);
                    BV->w6870 = 0x1F;
                    BV->b6875 = 0xC;
                    t->unk1F = 3;
                    t->unk1D = 0x2E;
                } else if (BV->s6860 == 1) {
                    BV->b6890 = 0x1F;
                    for (j = 0; j < 3; j++) {
                        k = g_Battle->formation[0][j];
                        if (k != -1) {
                            BattleFighter *u = &g_Battle->fighters[k];
                            if (u->slot != -1) {
                                BV->b6890 &= ~u->posMask;
                            }
                        }
                    }
                    for (j = 0; j < 5; j++) {
                        if (BV->b6890 & (0x10 >> j)) {
                            BV->b688F = 0x10 >> j;
                            break;
                        }
                    }
                    {
                        s18.v = 0;
                        s18.h.hi = -8;
                        sf4.v = 0;
                        func_ov02_0222E15C(1, s18.w, sf4.w, 0x11, 0x22);
                        func_02058F78(1, 0x1D, s18.w, sf4.w, 0x10, 0x22);
                    }
                    {
                        s1c.v = 0;
                        s1c.h.hi = 8;
                        sf8.v = 0;
                        func_ov02_02231DD0(s1c.w, sf8.w, 1, 0x18, -2);
                    }
                    func_02049D94(2, 0, 1, 3);
                    func_ov02_0222AD84(2, 0x38, 0x10, 8);
                    func_ov02_0222CDF8(1, 0);
                    BV->s686C = 0x28;
                    BV->b48A2 = 1;
                    BV->w6870 = 0x20;
                    BV->b6875 = 0xC;
                    t->unk1F = 0xA;
                    t->unk1D = 0x2E;
                } else if (BV->s6860 == 2) {
                    BV1F9C *b2;
                    ItemSlot *it;
                    BV->b6867 = 0;
                    b2 = BV;
                    b2->b5769 = 0;
                    it = ((Battle *)b2)->items;
                    BV->b576A = BV->b5769;
                    if (((Battle *)b2)->items[0].id != 0xFFFF) {
                        for (j = 0; j < 0x39; j++, it++) {
                            if (it->id == 0xFFFF) {
                                break;
                            }
                            func_0203D840(func_0203D528((s16)it->id), MENU(j));
                            for (k = 0; k < 0x20; k++) {
                                if (MENU(j)[k] == 0xFFFF) {
                                    break;
                                }
                            }
                            BV->b5769++;
                            BV->b576A++;
                            MENUPTR(j) = MENU(j);
                            MENUID(j) = j;
                        }
                        {
                            s20.v = 0;
                            s20.h.hi = -8;
                            sfc.v = 0;
                            func_ov02_0222E15C(1, s20.w, sfc.w, 0x11, 0);
                            func_02058F78(1, 0x1D, s20.w, sfc.w, 0x10, 0);
                        }
                        BV->s686C = 0x11;
                        func_ov02_0222CDF8(1, 0);
                        func_02049D94(2, 0, 1, 3);
                        BV->w6870 = 0x21;
                        BV->b6875 = 0xC;
                        t->unk1F = 0x22;
                        t->unk1D = 0x2E;
                    } else {
                        func_ov02_0222CDF8(4, 0);
                    }
                } else if (BV->s6860 == 4) {
                    {
                        s24.v = 0;
                        s24.h.hi = 8;
                        s100.v = 0;
                        func_ov02_02231DD0(s24.w, s100.w, 4, 0xC, 2);
                    }
                    {
                        s28.v = 0;
                        s28.h.hi = -8;
                        s104.v = 0;
                        func_ov02_0222E15C(1, s28.w, s104.w, 0x11, 0xC);
                        func_02058F78(1, 0x1D, s28.w, s104.w, 0x10, 0xC);
                    }
                    BV->w6870 = 0x23;
                    BV->b6875 = 0xC;
                    t->unk1F = 0x27;
                    t->unk1D = 0x2E;
                    func_ov02_0222CDF8(1, 0);
                    BV->s686C = 9;
                } else if (BV->s6860 == 3) {
                    {
                        s2c.v = 0;
                        s2c.h.hi = 8;
                        s108.v = 0;
                        func_ov02_02231DD0(s2c.w, s108.w, 3, 0xC, 2);
                    }
                    {
                        s30.v = 0;
                        s30.h.hi = -8;
                        s10c.v = 0;
                        func_ov02_0222E15C(1, s30.w, s10c.w, 0x11, 0x22);
                        func_02058F78(1, 0x1D, s30.w, s10c.w, 0x10, 0x22);
                    }
                    BV->w6870 = 0x22;
                    BV->b6875 = 0xC;
                    t->unk1F = 0x28;
                    t->unk1D = 0x2E;
                    g_Battle->unk686A = 2;
                    func_ov02_0223A9D8(0, t->turnHead);
                    BV->b6862[0] = 0;
                    BV->b6867 = 0;
                    func_ov02_0222CDF8(1, 0);
                    BV->s686C = 0x28;
                }
                BV->b6894 = BV->b6895 = 0;
                goto tail;
            }
        }
        if (BV->s6860 != prev) {
            func_ov02_0222CDF8(0, 0);
            if (BV->s6860 < 0) {
                BV->s6860 = 4;
            } else if (BV->s6860 >= 5) {
                BV->s6860 = 0;
            }
            BV->s6861 = BV->b6893 = BV->b6892 = 0;
            s34.v = 0;
            s34.h.hi = -0x10;
            s110.v = 0;
            func_02058F78(0, BV->s6860 + 0x1F, s34.w, s110.w, 1, 0);
            s34.h.lo = 0;
            s34.h.hi = 0x10;
            func_02058F78(0, prev + 0x1F, s34.w, s110.w, 1, 0);
        }
        break;
    }
    case 3: {
        s32 act;

        s32 cur;
        u8 tgm;
        s32 n3;
        if (BV->s686C > 0) {
            BV->s686C = BV->s686C - 1;
            if (BV->s686C == 0) {
                FighterCore *c;
                func_0204B62C(1, 0, 0);
                func_0204A8E0(1, 0, 0, 0x40, 0x20, 0);
                {
                    u8 *res = func_0204F2C8(2);
                    l.lines = BV->menuPtr;
                    l.ids = BV->menuId;
                    l.b8 = 1;
                    l.b9 = 0xB;
                    l.hA = 0x96;
                    l.hC = *(u16 *)(res + 2);
                    l.hE = -1;
                    l.h10 = BV->b5768 >= 3 ? 3 : BV->b5768;
                    l.h12 = BV->b5768;
                    l.p14 = data_02254480;
                    l.h18 = 0;
                    l.h1C = BV->b6893;
                    l.p20 = g_Battle->unk5254;
                    l.b24 = 0xFF;
                    for (n3 = 0; n3 < 8; n3++) {
                        l.b25[n3] = 0;
                    }
                    BV->w685C = func_0205FB14(&l);
                }
                func_02058EB8(0);
                if (BV->b5768 > 3) {
                    func_02058B9C(0x1C, 0x90, 0x87, 0xF, 0, 0x29);
                    func_02058B9C(0x1E, 0x90, 0xBA, 0xF, 0, 0x2A);
                }
                if (BV->b6893 != 0) {
                    func_02058EB8(0x29);
                }
                {
                    n8 = BV->b5768 - 3;
                    if (n8 < 0) {
                        n8 = 0;
                    }
                    if (BV->b6893 < n8) {
                        func_02058EB8(0x2A);
                    }
                }
                c = &F1F9C(TURN_FIGHTER)->core;
                func_ov02_02239878(CORE_MV(c, BV->s6861).id);
                func_ov02_0223995C(CORE_MV(c, BV->s6861).id);
                func_ov02_0222F240();
                func_ov02_02239F80(CORE_MV(c, BV->s6861).id);
            }
            break;
        }
        act = 0;
        res = act;
        if (!(func_02080ABC() & 3)) {
            touch = func_02055D70(data_022547A0, 9);
            cnt = touch & 0xFF;
            if (cnt != 0xFF) {
                if ((s32)cnt < 5) {
                    if (BV->s6860 != cnt) {
                        act = 2;
                        func_ov02_0222CDF8(0, 0);
                        s1e8.h.hi = 0x10;
                        s114.v = 0;
                        s1e8.h.lo = res;
                        func_02058F78(0, BV->s6860 + 0x1F, s1e8.w, s114.w, 1, 0);
                        s1e8.h.hi = -0x10;
                        s1e8.h.lo = res;
                        func_02058F78(0, cnt + 0x1F, s1e8.w, s114.w, 1, 0);
                        BV->s6860 = cnt;
                        BV->s6861 = BV->b6893 = BV->b6892 = res;
                    }
                }
                BV->b6897 = 1;
            }
        }
        cur = BV->s6861;
        if (!(func_02080AAC() & 0xC0)) {
            touch = func_02055D70(data_022545F0, 3);
            if (act == 0) {
                if ((touch >> 8) != 0xFF) {
                    s32 hi = touch >> 8;
                    s32 idx = hi + BV->b6893;
                    if (CORE_MV(core, idx).noMp == 0) {
                        BV->s6861 = idx;
                        act = 1;
                        BV->b6892 = hi;
                    } else {
                        func_ov02_0222CDF8(4, 0);
                    }
                    BV->b6897 = 1;
                } else if ((touch & 0xFF) != 0xFF) {
                    s32 idx = (touch & 0xFF) + BV->b6893;
                    if (idx < BV->b5768) {
                        BV->s6861 = idx;
                        BV->b6892 = touch;
                    }
                    BV->b6897 = 1;
                } else {
                    if (BV->b6893 >= 1 && func_02058E28(0x29) == 1 && func_0202BFE0(0x29) == 1) {
                        BV->b6893 = BV->b6893 - 1;
                        BV->s6861 = BV->s6861 - 1;
                    }
                    if (BV->b6893 < BV->b5768 - 3 && func_02058E28(0x2A) == 1 &&
                        func_0202BFE0(0x2A) == 1) {
                        BV->b6893 = BV->b6893 + 1;
                        BV->s6861 = BV->s6861 + 1;
                    }
                }
            }
        }
        if (act == 0) {
            if (func_02080ABC() & 0x201) {
                if (CORE_MV(core, BV->s6861).noMp == 0) {
                    act = 1;
                } else {
                    func_ov02_0222CDF8(4, 0);
                }
            } else if (func_02080ABC() & 2) {
                act = 2;
            } else if ((touch >> 8) == 0xFF && (touch & 0xFF) == 0xFF) {
                if (func_02080AEC() & 0x40) {
                    if (BV->s6861 == 0) {
                        BV->s6861 = BV->b5768;
                    }
                    res = 0x40;
                    BV->s6861 = BV->s6861 - 1;
                } else if (func_02080AEC() & 0x80) {
                    res = 0x80;
                    BV->s6861 = BV->s6861 + 1;
                    if (BV->b5768 <= BV->s6861) {
                        BV->s6861 = 0;
                    }
                }
            }
        }
        for (;;) {
            if (act != 1) {
                break;
            }
            if (BV->s6861 != cur) {
                act = 0;
                continue;
            }
            func_ov02_0222CDF8(1, 0);
            {
                u16 tg = CORE_MV(core, BV->s6861).tgt;
                BV->b6868 = (tg & 0x700) >> 8;
                tgm = tg & 0x1F;
            }
            BV->b6867 = 0;
            for (n3 = 0; n3 < 5; n3++) {
                BV->b6862[n3] = 0;
            }
            cnt = 0;
            if (CORE_MV(core, BV->s6861).tgt & 0x40) {
                BV->b6869 = 0;
                if (CORE_MV(core, BV->s6861).tgt & 0x80) {
                    u8 best;
                    g_Battle->unk686A = 1;
                    for (n3 = 0; n3 < 3; n3++) {
                        k = g_Battle->formation[0][n3];
                        if (k != -1) {
                            BattleFighter *u = &g_Battle->fighters[k];
                            if (u->slot != -1 && (u->posMask & tgm)) {
                                cnt++;
                            }
                        }
                    }
                    best = tgm;
                    for (;;) {
                        if (tgm & 0x10) {
                            break;
                        }
                        tgm <<= 1;
                    }
                    for (;;) {
                        aa = 0;
                        for (j = 0; j < 3; j++) {
                            k = g_Battle->formation[0][j];
                            if (k != -1) {
                                BattleFighter *u = &g_Battle->fighters[k];
                                if (u->slot != -1 && (u->posMask & tgm)) {
                                    aa++;
                                }
                            }
                        }
                        if (cnt < aa) {
                            cnt = aa;
                            best = tgm;
                        }
                        if (tgm & 1) {
                            break;
                        }
                        tgm >>= 1;
                    }
                    BV->b6862[BV->b6867] = best;
                    BV->b686B = 0;
                } else {
                    MoveData *md;
                    g_Battle->unk686A = cnt;
                    md = GetMoveData((u16)CORE_MV(core, BV->s6861).id);
                    {
                        u16 kind = ((MvK1F9C *)md)->kind;
                        if (kind == 0) {
                            BV->b6862[BV->b6867] = tgm;
                        } else if (kind == 1) {
                            BV->b6862[BV->b6867] = f->posMask;
                        } else if (kind == 2) {
                            touch = f->posMask;
                            if (!(touch & 0x10)) {
                                touch = (u8)(touch | (touch << 1));
                            }
                            if (!(touch & 1)) {
                                touch = (u8)(touch | (touch >> 1));
                            }
                            BV->b6862[BV->b6867] = touch;
                        }
                    }
                }
            } else {
                BV->b6869 = 1;
                if (CORE_MV(core, BV->s6861).tgt & 0x80) {
                    const Battle *gb; /* only read here */
                    s32 d;
                    s32 jj;
                    u8 a3;
                    const BattleFighter *u;
                    g_Battle->unk686A = 1;
                    gb = g_Battle;
                    touch = cnt;
                    for (d = 0; d < 5; d++) {
                        if (d & 1) {
                            for (k = 0; k < d; k++) {
                                if (tgm & 0x10) {
                                    break;
                                }
                                tgm <<= 1;
                            }
                        } else {
                            for (k = 0; k < d; k++) {
                                if (tgm & 1) {
                                    break;
                                }
                                tgm >>= 1;
                            }
                        }
                        a3 = 0;
                        for (jj = 6, u = &gb->fighters[6]; jj < 12; jj++, u++) {
                            if (u->slot != -1 && (u->posMask & tgm) && u->core.hp > 0) {
                                a3++;
                            }
                        }
                        if (cnt < a3) {
                            cnt = a3;
                            touch = tgm;
                        }
                    }
                    BV->b6862[BV->b6867] = touch;
                    BV->b686B = 0;
                } else {
                    BV->b6862[BV->b6867] = tgm;
                    g_Battle->unk686A = cnt;
                }
                {
                    u8 n = 0;
                    s16 sum = 0;
                    s16 r;
                    BV1F9C *b = BV;
                    for (j = 0; j < 5; j++) {
                        if (b->b6862[b->b6867] & (0x10 >> j)) {
                            n++;
                            sum += data_0225446C[j];
                        }
                    }
                    r = func_02028D40(sum, n);
                    ((Battle *)b)->unk4868.v = 0;
                    g_Battle->unk4864.v = g_Battle->unk4868.v;
                    g_Battle->unk4864.h.hi = (s16)r - data_ov02_0218A870.a.h.hi;
                    g_Battle->unk4864.v = g_Battle->unk4864.v / 5;
                    g_Battle->unk4868.h.hi = 0x3C - data_ov02_0218A870.c.h.hi;
                    g_Battle->unk4868.v = g_Battle->unk4868.v / 5;
                    g_Battle->unk486C = 5;
                    g_Battle->unk485E = 2;
                }
                {
                    BG0(p8C)->unk218 = func_0204A32C(0, -1, BG0(p8C)->out[1]);
                    prm.layer = 0;
                    prm.pal = BG0(p8C)->unk218;
                    prm.unk4 = 0xF;
                    prm.x0 = prm.y0 = prm.unkA = prm.unkC = 0;
                    prm.x1 = prm.w = 0x40;
                    prm.y1 = prm.h = 0x20;
                    prm.data = &BG0(p8C)->out[2]->unkC;
                    func_0204A3A4(&prm);
                }
                func_ov02_0222AD84(1, 0x38, 0x10, 8);
                g_Battle->unk486E = 1;
            }
            {
                s38.v = 0;
                s38.h.hi = 8;
                s118.v = 0;
                func_ov02_02231DD0(s38.w, s118.w, 0, 6, 2);
            }
            func_02058DCC(0);
            {
                s11c.v = 0;
                s11c.h.hi = 8;
                s3c.v = 0;
                func_02058F78(1, 0x27, s3c.w, s11c.w, 9, 0);
                func_02058F78(1, 0x28, s3c.w, s11c.w, 9, 0);
            }
            if (BV->b5768 > 3) {
                func_02058DCC(0x29);
                func_02058DCC(0x2A);
            }
            func_0205FC44(BV->w685C);
            func_0204A8E0(1, 0, 0, 0x20, 0x20, 0);
            func_ov02_02239F3C();
            {
                s40.v = 0;
                s40.h.hi = -8;
                s120.v = 0;
                func_ov02_0222E15C(1, s40.w, s120.w, 0x11, 0);
                func_02058F78(1, 0x1D, s40.w, s120.w, 0x10, 0);
            }
            BV->s686C = 0x11;
            t->unk1D = 4;
            goto c3_blink;
        }
        if (act == 2) {
            func_ov02_0222CDF8(3, 0);
            func_02058DCC(0);
            {
                s124.v = 0;
                s124.h.hi = 8;
                s44.v = 0;
                func_02058F78(1, 0x27, s44.w, s124.w, 9, 0);
                func_02058F78(1, 0x28, s44.w, s124.w, 9, 0);
            }
            if (BV->b5768 > 3) {
                func_02058DCC(0x29);
                func_02058DCC(0x2A);
            }
            func_0205FC44(BV->w685C);
            func_0204A8E0(1, 0, 0, 0x40, 0x20, 0);
            func_ov02_0223A594();
            func_ov02_02239F3C();
            func_ov02_0222EE58();
            BV->s686C = 9;
            t->unk1D = 6;
            goto c3_blink;
        }
        if (BV->s6861 != cur) {
            FighterCore *c;
            func_ov02_0222CDF8(0, 0);
            for (j = 0; j < 3; j++) {
                func_02051BC4((Obj28 *)((u8 *)g_Battle->objs4E94 + (j + 0x18) * 0x28));
            }
            if (res == 0x40) {
                if (cur < BV->s6861) {
                    if (BV->b5768 < 3) {
                        BV->b6892 = BV->b5768 - 1;
                    } else {
                        s32 s;
                        BV->b6892 = 2;
                        s = BV->b5768 - 3;
                        if (s > 0) {
                            BV->b6893 = s;
                        }
                    }
                } else if (BV->b6892 == 0) {
                    BV->b6893 = BV->b6893 - 1;
                } else if (BV->b6892 != 0) {
                    BV->b6892 = BV->b6892 - 1;
                }
            } else if (res == 0x80) {
                if (BV->s6861 < cur) {
                    BV->b6892 = BV->b6893 = 0;
                } else if (BV->b6892 == 2) {
                    BV->b6893 = BV->b6893 + 1;
                } else if (BV->b6892 < 2) {
                    BV->b6892 = BV->b6892 + 1;
                }
            }
            k = BV->b6892;
            func_02058F3C(0, data_022544C8[k].x, data_022544C8[k].y);
            BV->b6894 = 0;
            func_0205FFA0(BV->w685C, BV->b6893);
            func_0205FFB8(BV->w685C);
            if (BV->b6893 != 0) {
                func_02058EB8(0x29);
            } else {
                func_02058F10(0x29);
            }
            {
                n8 = BV->b5768 - 3;
                if (n8 < 0) {
                    n8 = 0;
                }
                if (BV->b6893 < n8) {
                    func_02058EB8(0x2A);
                } else {
                    func_02058F10(0x2A);
                }
            }
            c = &F1F9C(TURN_FIGHTER)->core;
            func_ov02_02239878(CORE_MV(c, BV->s6861).id);
            func_ov02_0223995C(CORE_MV(c, BV->s6861).id);
            func_ov02_02239F80(CORE_MV(c, BV->s6861).id);
        }
        func_02058EB8(0);
    c3_blink: {
            if (BV->b6894 & 0x80) {
                BV->b6894 = BV->b6894 - 1;
                s48.v = -0x4000;
                if ((BV->b6894 & ~0x80) == 0) {
                    BV->b6894 = BV->b6894 & ~0x80;
                }
            } else {
                BV->b6894 = BV->b6894 + 1;
                s48.v = 0x4000;
                if (BV->b6894 > 0xF) {
                    BV->b6894 = BV->b6894 | 0x80;
                }
            }
            s128.v = 0;
            func_02058F78(0, 0, s48.w, s128.w, 1, 0);
            if (BV->b6895 & 0x80) {
                BV->b6895 = BV->b6895 - 1;
                s12c.v = 0x4000;
                if ((BV->b6895 & ~0x80) == 0) {
                    BV->b6895 = BV->b6895 & ~0x80;
                }
            } else {
                BV->b6895 = BV->b6895 + 1;
                s12c.v = -0x4000;
                if (BV->b6895 > 0xF) {
                    BV->b6895 = BV->b6895 | 0x80;
                }
            }
            s4c.v = 0;
            func_02058F78(0, 0x29, s4c.w, s12c.w, 1, 0);
            s12c.v *= -1;
            func_02058F78(0, 0x2A, s4c.w, s12c.w, 1, 0);
        }
        break;
    }
    case 4:
        if (BV->s686C > 0) {
            BV->s686C = BV->s686C - 1;
            if (BV->s686C == 0) {
                {
                    s50.v = 0;
                    s130.v = 0;
                    s50.h.hi = -8;
                    func_02058B9C(0x10, 0x100, 0x18, 0xD, 0, 0x24);
                    func_02058EB8(0x24);
                    func_02058F78(0, 0x24, s50.w, s130.w, 8, 0);
                    func_02058B9C(0x12, 0x100, 0x30, 0xD, 0, 0x25);
                    func_02058EB8(0x25);
                    func_02058F78(0, 0x25, s50.w, s130.w, 8, 2);
                }
                BV->s686C = 8;
                if (BV->b6869 == 0) {
                    func_02049D94(0, 1, 2, 3);
                    func_021FECB8(3, 0);
                    func_ov02_0222AD84(1, 0x32, 0xA, 0xC);
                    BV->b48A1 = 1;
                    BV->b48A2 = 0;
                    BV->b48A3 = 1;
                    BV->s686C = 8;
                } else {
                    func_ov02_0223B0C0();
                }
                t->unk1D = 5;
            }
        }
        break;
    case 5: {
        u8 m;
        s32 moved;
        s32 act;
        s32 touch;
        if (BV->b6868 >= 2 && g_Battle->unk4E8D == 0) {
            func_0222CBD0(0x13 - BV->b6868 + BV->b6867, 0);
            func_02059024(0x2B, 1);
        }
        moved = 0;
        m = BV->b6862[BV->b6867];
        if (BV->s686C == 0 && BV->b686A == 1) {
            if (BV->b6869 == 0) {
                s32 sel;
                touch = func_02055D70(data_02254670, 5);
                sel = touch & 0xFF;
                if (sel != 0xFF) {
                    if (!(m & (0x10 >> sel))) {
                        for (i = 0; i < 5; i++) {
                            if (m & (0x10 >> i)) {
                                fa = i;
                                break;
                            }
                        }
                        do {
                            if (sel < fa) {
                                m <<= 1;
                            } else if (fa < sel) {
                                m >>= 1;
                            }
                        } while (!(m & (0x10L >> sel)));
                        moved = 1;
                    }
                    BV->b6897 = 1;
                }
                if (func_02080AEC() & 0x20) {
                    if (!(m & 0x10)) {
                        m <<= 1;
                        moved = 1;
                    }
                } else if (func_02080AEC() & 0x10) {
                    if (!(m & 1)) {
                        m >>= 1;
                        moved = 1;
                    }
                }
            } else if ((func_02080AEC() & 0x20) ||
                       (func_0208116C() != 0 && func_0208118C() < 0x80 && func_0208119C() > 0x30)) {
                if (func_02080AEC() & 0x20) {
                    BV->b686B = 0;
                }
                if (!(m & 0x10)) {
                    if (!(BV->b686B & 3)) {
                        m <<= 1;
                        moved = 1;
                    }
                }
                BV->b686B++;
            } else if ((func_02080AEC() & 0x10) ||
                       (func_0208116C() != 0 && func_0208118C() > 0x80 && func_0208119C() > 0x30)) {
                if (func_02080AEC() & 0x10) {
                    BV->b686B = 0;
                }
                if (!(m & 1)) {
                    if (!(BV->b686B & 3)) {
                        m >>= 1;
                        moved = 1;
                    }
                }
                BV->b686B++;
            }
        }
        act = 0;
        if (BV->s686C == 0) {
            touch = func_02055D70(data_02254768, 3);
            if ((touch >> 8) != 0xFF) {
                if ((touch >> 8) < 2) {
                    if ((touch >> 8) == 0) {
                        act = 1;
                    } else {
                        act = 2;
                    }
                }
                BV->b6897 = 1;
            }
            if ((touch & 0xFF) != 0xFF) {
                BV->b6897 = 1;
            }
            if (func_02080ABC() & 0x201) {
                act = 1;
            } else if (func_02080ABC() & 2) {
                act = 2;
            }
        }
        if (BV->s686C > 0) {
            BV->s686C = BV->s686C - 1;
            act = 0;
            if (BV->s686C == 0) {
                if (BV->b6869 == 0) {
                    func_ov02_0223A768(BV->b6862[BV->b6867], act);
                }
                if (BV->b686A == 0) {
                    g_Battle->unk485E = 3;
                }
            }
        }
        if (act == 1) {
            s32 n;
            moved = 0;
            prev = BV->b6869;
            cnt = BV->b6862[BV->b6867];
            j = 0;
            n = prev == 0 ? 3 : 6;
            for (; j < n; j++) {
                k = prev == 0 ? g_Battle->formation[0][j] : g_Battle->formation[1][j];
                if (k != -1) {
                    BattleFighter *u = &g_Battle->fighters[k];
                    if (u->slot != -1 && (u->posMask & cnt)) {
                        if (prev == 1) {
                            if (u->core.hp > 0 || u->core.maxHp < 0) {
                                moved = 1;
                                break;
                            }
                        } else {
                            moved = 1;
                            break;
                        }
                    }
                }
            }
            if (moved != 1) {
                break;
            }
            BV->b6867++;
            if (BV->b6868 <= BV->b6867) {
                t->unk1F = 9;
                if (BV->b6869 == 0) {
                    func_ov02_0223A988();
                } else {
                    func_ov02_0223B220();
                }
            } else {
                t->unk1F = 5;
                s54.v = 0;
                s54.h.hi = 0x10;
                BV->b6862[BV->b6867] = cnt;
                s134.v = 0;
                func_02058F78(0, 0x24, s54.w, s134.w, 1, 0xC);
                BV->s686C = 0xC;
            }
            func_ov02_0222CDF8(1, 0);
            func_ov02_0222CD38();
            {
                Sprite *s = func_02058E64(0x24);
                func_02058F3C(0x24, *(s16 *)((u8 *)s + 0x16) - 0x10, s->y);
            }
            BV->w6870 = 0x24;
            BV->b6875 = 0xC;
            t->unk1D = 0x2E;
        } else if (act == 2 && moved == 0) {
            func_ov02_0222CDF8(3, 0);
            if (BV->b6869 != 1) {
                func_ov02_0223A988();
            }
            {
                Sprite *s = func_02058E64(0x25);
                func_02058F3C(0x25, *(s16 *)((u8 *)s + 0x16) - 0x10, s->y);
            }
            if (BV->b6868 >= 2) {
                func_ov02_0222CD38();
            }
            if (BV->s6860 == 0) {
                t->unk1F = 7;
            } else if (BV->s6860 == 2) {
                t->unk1F = 0x24;
            }
            if (BV->b6869 == 1) {
                func_ov02_0223B220();
            }
            BV->w6870 = 0x25;
            BV->b6875 = 0xC;
            t->unk1D = 0x2E;
        } else if (moved == 1) {
            BV1F9C *b;
            func_ov02_0222CDF8(0xD, 0);
            BV->b6862[BV->b6867] = m;
            b = BV;
            if (b->b6869 == 1) {
                u8 cnt = 0;
                s16 sum = 0;
                s32 r;
                for (j = 0; j < 5; j++) {
                    if (b->b6862[b->b6867] & (0x10 >> j)) {
                        cnt++;
                        sum += data_0225446C[j];
                    }
                }
                r = func_02028D40(sum, cnt);
                ((Battle *)b)->unk4868.v = 0;
                g_Battle->unk4864.v = g_Battle->unk4868.v;
                g_Battle->unk4864.h.hi = (s16)r - data_ov02_0218A870.a.h.hi;
                g_Battle->unk4864.v = g_Battle->unk4864.v / 5;
                g_Battle->unk486C = 5;
                g_Battle->unk485E = 2;
            } else if (BV->b6869 == 0) {
                func_ov02_0223A988();
                func_ov02_0223A768(BV->b6862[BV->b6867], 0);
            }
        } else if (!(func_02080AAC() & 0x30)) {
            if (func_02080AAC() & 0x40) {
                g_Battle->unk4864.v = g_Battle->unk4868.v = 0;
                g_Battle->unk4868.h.hi = -2;
                g_Battle->unk486C = 1;
                g_Battle->unk485E = 2;
            } else if (func_02080AAC() & 0x80) {
                g_Battle->unk4864.v = g_Battle->unk4868.v = 0;
                g_Battle->unk4868.h.hi = 2;
                g_Battle->unk486C = 1;
                g_Battle->unk485E = 2;
            }
        } else if (BV->b686A == 0 && BV->b6869 == 1) {
            if (func_02080AAC() & 0x20) {
                g_Battle->unk4864.v = g_Battle->unk4868.v = 0;
                g_Battle->unk4864.h.hi = -2;
                g_Battle->unk486C = 1;
                g_Battle->unk485E = 2;
            } else if (func_02080AAC() & 0x10) {
                g_Battle->unk4864.v = g_Battle->unk4868.v = 0;
                g_Battle->unk4864.h.hi = 2;
                g_Battle->unk486C = 1;
                g_Battle->unk485E = 2;
            }
        }
        break;
    }
    case 6:
        BV->s686C = BV->s686C - 1;
        if (BV->s686C <= 0) {
            BV->s686C = 0x29;
            t->unk1D = 2;
        }
        break;
    case 7:
        {
            s58.v = 0;
            s58.h.hi = 8;
            s138.v = 0;
            func_02058F78(1, 0x24, s58.w, s138.w, 8, 0);
            func_02058F78(1, 0x25, s58.w, s138.w, 0xA, 2);
        }
        g_Battle->unk485E = 0;
        g_Battle->unk486E = 0;
        if (BV->b6869 == 0) {
            func_02049D94(2, 0, 1, 3);
            func_021FECB8(2, 0);
            func_ov02_0223A988();
            BV->b48A1 = 2;
            BV->b48A2 = 0;
            BV->b48A3 = 8;
        } else {
            func_0204BA04(0);
            func_0204A8E0(0, 0, 0, 0x40, 0x20, 0);
        }
        func_ov02_0223A9D8(0, t->turnHead);
        func_ov02_0222AE50();
        g_Battle->unk686A = 2;
        BV->s686C = 0xA;
        t->unk1D = 8;
        break;
    case 8:
        if (BV->s686C > 0) {
            BV->s686C = BV->s686C - 1;
            if (BV->s686C == 0) {
                {
                    s5c.v = 0;
                    s5c.h.hi = -8;
                    s13c.v = 0;
                    func_ov02_02231AF4(s5c.w, s13c.w, 0, 0);
                }
                {
                Z1F9C x, y, z;
                k = BV->b6892;
                z = Z1F9C_0;
                x = data_022544C8[k].x;
                y = data_022544C8[k].y;
                func_02058B9C(0x1A, x, y, 0xF, z, z);
                }
                BV->b6894 = BV->b6895 = 0;
                func_ov02_0222D774(-0x88, 0xA0);
                {
                    s60.v = 0;
                    s60.h.hi = 8;
                    s140.v = 0;
                    func_ov02_0222E15C(0, s60.w, s140.w, 0x11, 0);
                    func_02058B9C(0x26, -0x88, 0xC0, 0xF, 0, 0x1D);
                    func_02058EB8(0x1D);
                    func_02058F78(0, 0x1D, s60.w, s140.w, 0x11, 0);
                }
                func_02058B9C(0x40, 0x6C, 0x100, 0xF, 0, 0x27);
                func_02058EB8(0x27);
                func_02058B9C(0x42, 0xC8, 0x100, 0xF, 0, 0x28);
                func_02058EB8(0x28);
                {
                    s144.v = 0;
                    s144.h.hi = -8;
                    s64.v = 0;
                    func_02058F78(0, 0x27, s64.w, s144.w, 9, 0);
                    func_02058F78(0, 0x28, s64.w, s144.w, 9, 0);
                }
                func_02059024(0x27, 1);
                func_02059024(0x28, 1);
                BV->s686C = 0x11;
                t->unk1D = 3;
            }
        }
        break;
    case 9:
        if (BV->b6869 == 0) {
            func_ov02_0223A988();
        } else {
            func_0204BA04(0);
            func_0204A8E0(0, 0, 0, 0x40, 0x20, 0);
        }
        g_Battle->unk686A = 2;
        func_ov02_0223A9D8(0, t->turnHead);
        func_ov02_0222AE50();
        {
            s68.v = 0;
            s68.h.hi = 8;
            s148.v = 0;
            func_02058F78(1, 0x24, s68.w, s148.w, 9, 0);
            func_02058F78(1, 0x25, s68.w, s148.w, 8, 2);
        }
        BV->s686C = 0xA;
        t->unk1D = 0x2F;
        break;
    case 10:
        if (BV->s686C > 0) {
            BV->s686C = BV->s686C - 1;
            if (BV->s686C == 0) {
                if (BV->b48A2 != 4) {
                    BV->b48A1 = 1;
                    BV->b48A2 = 1;
                    BV->b48A3 = 1;
                    func_02049D94(0, 1, 2, 3);
                    func_021FECB8(3, 0);
                    func_02058B9C(0x12, 0x100, 0x48, 0xD, 0, 0x25);
                    func_02058EB8(0x25);
                    s6c.v = 0;
                    s6c.h.hi = -8;
                    s14c.v = 0;
                    func_02058F78(0, 0x25, s6c.w, s14c.w, 8, 0);
                    if (g_Battle->unk5754 >= 4) {
                        func_02058B9C(0xA, 0x100, 0x60, 0xD, 0, 0x26);
                        func_02058EB8(0x26);
                        func_02058F78(0, 0x26, s6c.w, s14c.w, 8, 2);
                    }
                    BV->s686C = 8;
                } else {
                    BV->s686C = 1;
                }
                t->unk1D = 0xB;
            }
        }
        break;
    case 11: {
        s32 touch;
        s32 hi;
        s32 act;
        u8 m;
        s32 h1;
        if (BV->s686C > 0) {
            BV->s686C = BV->s686C - 1;
            if (BV->s686C > 0) {
                break;
            }
            {
                func_ov02_022291E8(0, row);
                func_ov02_02228F10(row);
            }
            func_ov02_0223A62C(g_Battle->formation[0][0]);
        }
        j = 0;
        act = j;
        m = BV->b688F;
        h1 = func_02055D70(data_02254780, 3) >> 8;
        if (h1 != 0xFF) {
            if (h1 < 2) {
                if (h1 == 0) {
                    act = 2;
                } else if (g_Battle->unk5754 >= 4) {
                    act = 3;
                }
            }
            BV->b6897 = 1;
        }
        touch = func_02055D70(data_02254670, 5);
        hi = touch >> 8;
        if (hi != 0xFF) {
            if (BV->b6890 & (0x10 >> hi)) {
                BV->b688F = 0x10 >> hi;
                act = 1;
            }
            BV->b6897 = 1;
        } else if ((touch & 0xFF) != 0xFF) {
            s32 lo = touch & 0xFF;
            if ((BV->b6890 & (0x10 >> lo)) && (0x10 >> lo) != m) {
                m = 0x10 >> lo;
                j = 1;
            }
            BV->b6897 = 1;
        }
        if (func_02080ABC() & 0x201) {
            act = 1;
        } else if (func_02080ABC() & 2) {
            act = 2;
        } else if ((func_02080ABC() & 0x400) && g_Battle->unk5754 >= 4) {
            act = 3;
        } else if (hi == 0xFF && (touch & 0xFF) == 0xFF) {
            if (func_02080AEC() & 0x20) {
                if (!(m & 0x10)) {
                    s32 one = 1;
                    do {
                        m <<= 1;
                        if (BV->b6890 & m) {
                            j = 1;
                            break;
                        }
                    } while (!(m & 0x10) && one);
                }
            } else if (func_02080AEC() & 0x10) {
                while (!(m & 1)) {
                    m >>= 1;
                    if (BV->b6890 & m) {
                        j = 1;
                        break;
                    }
                }
            }
        }
        if (act == 1) {
            func_ov02_0222CDF8(1, 0);
            s70.v = 0;
            s1e4.h.hi = -3;
            s1e4.h.lo = 0;
            func_0205A134(0, f->slot, s70.w, s1e4.w, 0x10, 0);
            BV->b6896 = 0x1E;
            t->unk1D = 0xC;
            func_ov02_0223A738();
        } else if (act == 2) {
            func_ov02_0222CDF8(3, 0);
            {
                Sprite *s = func_02058E64(0x25);
                func_02058F3C(0x25, *(s16 *)((u8 *)s + 0x16) - 0x10, s->y);
            }
            BV->w6870 = 0x25;
            BV->b6875 = 0xC;
            t->unk1F = 0x1D;
            t->unk1D = 0x2E;
        } else if (act == 3) {
            func_ov02_0222CDF8(1, 0);
            BV->s703E = f->slot;
            BV->s703F = g_Battle->formation[0][3];
            {
                Sprite *s = func_02058E64(0x26);
                func_02058F3C(0x26, *(s16 *)((u8 *)s + 0x16) - 0x10, s->y);
            }
            {
                W1F9C p, q;
                s74.v = 0;
                s74.h.hi = 8;
                s150.v = 0;
                func_02058F78(1, 0x26, s74.w, s150.w, 0xA, 0xC);
                func_02058F78(1, 0x25, s74.w, s150.w, 8, 0xA);
            }
            BV->s686C = 9;
            BV->w6870 = 0x26;
            BV->b6875 = 0xC;
            t->unk1F = 0x10;
            t->unk1D = 0x2E;
            func_ov02_0223A738();
        } else if (j == 1) {
            func_ov02_0222CDF8(0, 0);
            BV->b688F = m;
        }
        func_0201A0E8(bg2->colors, bg2->out[0]->unkC, 0x20);
        if (act != 3) {
            for (i = 0; i < 5; i++) {
                if (m & (0x10 >> i)) {
                    u16 c = (bg2->colors + 3)[i].a;
                    u16 gg = (c & 0x3E0) >> 5;
                    u16 bb = (c & 0x7C00) >> 10;
                    (bg2->colors + 3)[i].a = (bb << 10) | (gg << 5) | 0x1E;
                    break;
                }
            }
        }
        func_0204CBA0(0xB0, 0x10, bg2->colors);
        if (BV->b6896 & 0x80) {
            BV->b6896 = BV->b6896 - 2;
            if ((BV->b6896 & ~0x80) == 0) {
                BV->b6896 = BV->b6896 & ~0x80;
            }
        } else {
            BV->b6896 = BV->b6896 + 2;
            if (BV->b6896 >= 0x20) {
                BV->b6896 = 0x9C;
            }
        }
        break;
    }
    case 12:
        if (func_0205A1A8(f->slot) == 1) {

            s32 d;
            for (i = 0; i < 5; i++) {
                if (f->posMask & (0x10 >> i)) {
                    aa = i;
                    break;
                }
            }
            for (i = 0; i < 5; i++) {
                if (BV->b688F & (0x10 >> i)) {
                    bd = i;
                    break;
                }
            }
            s1e8.h.hi = bd < aa ? -4 : 4;
            s1e8.h.lo = 0;
            s154.v = 0;
            d = data_022546E8[bd].x - data_022546E8[aa].x;
            if (d < 0) {
                d = -d;
            }
            func_0205A134(0, f->slot, s1e8.w, s154.w, d / 4, 0);
            t->unk1D = 0xD;
        }
        break;
    case 13:
        if (func_0205A1A8(f->slot) == 1) {
            s1e4.h.hi = 3;
            s1e4.h.lo = 0;
            s78.v = 0;
            func_0205A134(0, f->slot, s78.w, s1e4.w, 0x10, 0);
            t->unk1D = 0xE;
        }
        break;
    case 14:
        if (func_0205A1A8(f->slot) == 1) {
            f->posMask = BV->b688F;
            {
                func_ov02_022291E8(0, row);
                func_ov02_02228F10(row);
            }
            func_ov02_0222907C(0);
            func_ov02_0223A62C(g_Battle->formation[0][0]);
            BV->b6890 = 0x1F;
            for (j = 0; j <= 2; j++) {
                k = g_Battle->formation[0][j];
                if (k != -1) {
                    BattleFighter *u = &g_Battle->fighters[k];
                    if (u->slot != -1) {
                        BV->b6890 &= ~u->posMask;
                    }
                }
            }
            for (j = 0; j < 5; j++) {
                if (BV->b6890 & (0x10 >> j)) {
                    BV->b688F = 0x10 >> j;
                    break;
                }
            }
            for (k = 0; k < 5; k++) {
                ids[k] = g_Battle->turns[t->turnHead + k].fighter;
            }
            func_ov02_0222AC3C(t);
            for (k = 0; k < 5; k++) {
                if (ids[k] != g_Battle->turns[t->turnHead + k].fighter) {
                    break;
                }
            }
            if (k < 5) {
                BV->b7110 = 1;
                BV->b7111 = 0;
            }
            t->unk1D = 0xF;
        }
        break;
    case 15:
        if (BV->b7110 == 0) {
            t->unk1D = 0xB;
        }
        break;
    case 16:
        if (BV->s686C > 0) {
            BV->s686C = BV->s686C - 1;
            break;
        }
        BV->b48A1 = 2;
        BV->b48A2 = 4;
        BV->b48A3 = 8;
        BV->s686C = 9;
        func_02058B9C(0x12, 0x100, 0x30, 0xD, 0, 0x25);
        func_02058EB8(0x25);
        {
            s7c.v = 0;
            s7c.h.hi = -8;
            s158.v = 0;
            func_02058F78(0, 0x25, s7c.w, s158.w, 8, 0);
        }
        t->unk1D = 0x11;
        /* fallthrough */
    case 17:
        if (BV->s686C > 0) {
            BV->s686C = BV->s686C - 1;
            break;
        }
        BV->b48A1 = 1;
        BV->b48A2 = 2;
        BV->b48A3 = 8;
        for (i = 0; i < 5; i++) {
            if (f->posMask & (0x10 >> i)) {
                BV->b7040 = i;
                break;
            }
        }
        func_ov02_0222AD84(1, 0x32, 0xA, 0xC);
        BV->s686C = 9;
        t->unk1D = 0x12;
        break;
    case 18: {
        s32 tries;
        s32 act;

        s32 touch;

        s32 id;
        if (BV->s686C > 0) {
            BattleFighter *u;
            BV->s686C = BV->s686C - 1;
            if (BV->s686C != 0) {
                break;
            }
            u = &g_Battle->fighters[BV->s703E];
            func_ov02_0223A988();
            func_ov02_0223A768(0, u->posMask);
            for (k = 3; k < 6; k++) {
                id = g_Battle->formation[0][k];
                if (id != -1 && g_Battle->fighters[id].core.hp > 0) {
                    BV->s703F = id;
                    break;
                }
            }
            BV->b7041 = k < 6 ? 1 : 0;
            func_ov02_0223A62C(g_Battle->formation[0][0]);
            break;
        }
        rc = 0;
        act = rc;
        mv18 = BV->b7040;
        if (BV->b7041 == 1) {
            if ((func_02055D70(data_02254798, 1) >> 8) != 0xFF) {
                act = 2;
            }
            BV->b6897 = 1;
        }
        touch = func_02055D70(data_02254698, 5);
        i = touch >> 8;
        if (i != 0xFF) {
            for (k = 0; k < 3; k++) {
                id = g_Battle->formation[0][k];
                if (id != -1) {
                    BattleFighter *u = &g_Battle->fighters[id];
                    if (u->slot != -1 && (u->posMask & (0x10 >> i))) {
                        BV->s703E = id;
                        BV->b7040 = mv18 = i;
                        act = 1;
                        break;
                    }
                }
            }
            BV->b6897 = 1;
        } else if ((i = touch & 0xFF) != 0xFF) {
            for (j = 0; j < 3; j++) {
                id = g_Battle->formation[0][j];
                if (id != -1) {
                    BattleFighter *u = &g_Battle->fighters[id];
                    if (u->slot != -1 && (u->posMask & (0x10 >> i))) {
                        if (BV->s703E != id) {
                            BV->s703E = id;
                            BV->b7040 = mv18 = i;
                            rc = 1;
                        }
                        break;
                    }
                }
            }
            BV->b6897 = 1;
        }
        if (func_02080ABC() & 0x201) {
            if (BV->b7041 == 1) {
                act = 1;
            }
        } else if (func_02080ABC() & 2) {
            act = 2;
        } else if ((func_02080AEC() & 0x20) || (func_02080AEC() & 0x10)) {
            for (tries = 0; tries < 5; tries++) {
                s32 n;
                if (func_02080AEC() & 0x20) {
                    if (mv18 == 0) {
                        mv18 = 5;
                    }
                    mv18 = mv18 - 1;
                } else if (func_02080AEC() & 0x10) {
                    mv18 = mv18 + 1;
                    if (mv18 >= 5) {
                        mv18 = 0;
                    }
                }
                for (j = 0; j < 5; j++) {
                    for (n = 0; n < 3; n++) {
                        id = g_Battle->formation[0][n];
                        if (id != -1) {
                            BattleFighter *u = &g_Battle->fighters[id];
                            if (u->slot != -1 && (u->posMask & (0x10 >> mv18))) {
                                BV->b7040 = mv18;
                                rc = 1;
                                BV->s703E = id;
                                break;
                            }
                        }
                    }
                    if (rc == 1) {
                        break;
                    }
                }
                if (rc == 1) {
                    break;
                }
            }
        }
        if (act == 1) {
            func_ov02_0222CDF8(1, 0);
            func_ov02_0223A988();
            func_ov02_0223A768(0, g_Battle->fighters[BV->s703E].posMask);
            for (k = 3; k < 6; k++) {
                id = g_Battle->formation[0][k];
                if (id != -1 && (g_Battle->fighters[id].posMask & 4)) {
                    BV->s703F = id;
                    break;
                }
            }
            t->unk1D = 0x13;
        } else if (act == 2) {
            func_ov02_0222CDF8(3, 0);
            for (i = 0; i < 5; i++) {
                if (BV->b6890 & (0x10 >> i)) {
                    BV->b688F = 0x10 >> i;
                    break;
                }
            }
            {
                Sprite *s = func_02058E64(0x25);
                func_02058F3C(0x25, *(s16 *)((u8 *)s + 0x16) - 0x10, s->y);
            }
            func_ov02_0223A988();
            {
                s80.v = 0;
                s80.h.hi = 8;
                s15c.v = 0;
                func_02058F78(1, 0x25, s80.w, s15c.w, 0xA, 0xC);
            }
            BV->w6870 = 0x25;
            BV->b6875 = 0xC;
            t->unk1F = 0x1F;
            t->unk1D = 0x2E;
            func_ov02_0223A738();
            BV->s686C = 9;
        } else if (rc == 1) {
            func_ov02_0222CDF8(0, 0);
            func_ov02_0223A988();
            func_ov02_0223A768(0, g_Battle->fighters[BV->s703E].posMask);
        }
        break;
    }
    case 19:
        func_ov02_0223A988();
        func_ov02_0223A768(g_Battle->fighters[BV->s703F].posMask, g_Battle->fighters[BV->s703E].posMask);
        t->unk1D = 0x14;
        /* fallthrough */
    case 20: {

        s32 touch;
        s32 hi;
        s32 id;
        for (k = 3; k < 6; k++) {
            id = g_Battle->formation[0][k];
            if (id == BV->s703F) {
                rc = k;
                break;
            }
        }
        cnt = 0;
        act2 = cnt;
        if ((func_02055D70(data_02254798, 1) >> 8) != 0xFF) {
            act2 = 2;
            BV->b6897 = 1;
        }
        touch = func_02055D70(data_022546D0, 3);
        hi = touch >> 8;
        if (hi != 0xFF) {
            id = g_Battle->formation[0][hi + 3];
            if (id != -1) {
                BattleFighter *u = &g_Battle->fighters[id];
                if (u->slot != -1 && u->core.hp > 0) {
                    BV->s703F = id;
                    act2 = 1;
                }
            }
            BV->b6897 = 1;
        } else if ((touch & 0xFF) != 0xFF) {
            s32 lo = touch & 0xFF;
            id = g_Battle->formation[0][lo + 3];
            if (id != -1) {
                BattleFighter *u = &g_Battle->fighters[id];
                if (u->slot != -1 && u->core.hp > 0 && BV->s703F != id) {
                    BV->s703F = id;
                    rc = lo + 2;
                    cnt = 1;
                }
            }
            BV->b6897 = 1;
        }
        if (func_02080ABC() & 0x201) {
            act2 = 1;
        } else if (func_02080ABC() & 2) {
            act2 = 2;
        } else if (hi == 0xFF && (touch & 0xFF) == 0xFF) {
            if (func_02080AEC() & 0x20) {
                for (k = 3; k < 6; k++) {
                    rc = rc - 1;
                    if (rc < 3) {
                        rc = 5;
                    }
                    id = g_Battle->formation[0][rc];
                    if (id != -1) {
                        BattleFighter *u = &g_Battle->fighters[id];
                        if (u->slot != -1 && u->core.hp > 0) {
                            BV->s703F = id;
                            cnt = 1;
                            break;
                        }
                    }
                }
            } else if (func_02080AEC() & 0x10) {
                for (k = 3; k < 6; k++) {
                    rc = rc + 1;
                    if (rc >= 6) {
                        rc = 3;
                    }
                    id = g_Battle->formation[0][rc];
                    if (id != -1) {
                        BattleFighter *u = &g_Battle->fighters[id];
                        if (u->slot != -1 && u->core.hp > 0) {
                            BV->s703F = id;
                            cnt = 1;
                            break;
                        }
                    }
                }
            }
        }
        if (act2 == 1) {
            if (g_Battle->fighters[BV->s703F].core.hp <= 0 && g_Battle->fighters[BV->s703E].core.hp <= 0) {
                func_ov02_0222CDF8(4, 0);
                act2 = 0;
            }
        }
        if (act2 == 1) {
            func_ov02_0222CDF8(1, 0);
            {
                s84.v = 0;
                s84.h.hi = 8;
                s160.v = 0;
                func_02058F78(1, 0x25, s84.w, s160.w, 8, 0);
            }
            func_ov02_0223A988();
            func_ov02_0223A768(g_Battle->fighters[BV->s703F].posMask, g_Battle->fighters[BV->s703E].posMask);
            {
                s164.v = 0;
                s164.h.hi = 4;
                s88.v = 0;
                func_0205A134(0, BV->s703E, s88.w, s164.w, 0x10, 0);
                s164.h.hi = -4;
                func_0205A134(0, BV->s703F, s88.w, s164.w, 0x10, 0);
            }
            t->unk1D = 0x15;
            func_ov02_0223A738();
        } else if (act2 == 2) {
            func_ov02_0222CDF8(3, 0);
            {
                Sprite *s = func_02058E64(0x25);
                func_02058F3C(0x25, *(s16 *)((u8 *)s + 0x16) - 0x10, s->y);
            }
            func_ov02_0223A988();
            func_ov02_0223A768(0, g_Battle->fighters[BV->s703E].posMask);
            {
                s8c.v = 0;
                s8c.h.hi = 0x10;
                s168.v = 0;
                func_02058F78(0, 0x25, s8c.w, s168.w, 1, 0xC);
            }
            BV->w6870 = 0x25;
            BV->b6875 = 0xC;
            t->unk1F = 0x12;
            t->unk1D = 0x2E;
        } else if (cnt == 1) {
            func_ov02_0222CDF8(0, 0);
            func_ov02_0223A988();
            func_ov02_0223A768(g_Battle->fighters[BV->s703F].posMask, g_Battle->fighters[BV->s703E].posMask);
        }
        break;
    }
    case 21:
        if (func_0205A1A8(BV->s703E) == 1) {
            s32 d;
            s8 e = BV->s703E;
            for (i = 0; i < 5; i++) {
                if (g_Battle->fighters[e].posMask & (0x10 >> i)) {
                    aa = i;
                    break;
                }
            }
            for (j = 0; j < 5; j++) {
                if (GX->b->fighters[((BV1F9C *)GX->b)->s703F].posMask & (0x10 >> j)) {
                    bd = j;
                    break;
                }
            }
            if (aa != bd) {
                s1e8.h.hi = bd < aa ? -4 : 4;
                s1e8.h.lo = 0;
                s16c.v = 0;
                d = data_022546E8[bd].x - data_022546E8[aa].x;
                if (d < 0) {
                    d = -d;
                }
                func_0205A134(0, e, s1e8.w, s16c.w, d / 4, 0);
                s1e8.h.hi *= -1;
                d = data_022546E8[bd].x - data_022546E8[aa].x;
                if (d < 0) {
                    d = -d;
                }
                func_0205A134(0, BV->s703F, s1e8.w, s16c.w, d / 4, 0);
            }
            t->unk1D = 0x16;
        }
        break;
    case 22:
        if (func_0205A1A8(BV->s703E) == 1) {
            FadeSlot *fs = g_Battle->fades;
            Cfg1F9C *src = data_02254440.cfg;
            for (j = 0; j < 2; j++) {
                u16 *h;
                c.f0 = src->f0;
                c.f4 = src->f4;
                c.f8 = src->f8;
                c.fc = src->fc;
                c.f10 = src->f10;
                c.f14 = src->f14;
                c.f18 = src->f18;
                c.f1c = src->f1c;
                c.f20 = src->f20;
                c.f22 = src->f22;
                c.f24 = src->f24;
                c.f26 = src->f26;
                c.f28 = src->f28;
                c.f2c = src->f2c;
                fs->id = func_0204F510(&c);
                h = (u16 *)func_0204FBDC(fs->id);
                fs++;
                *h &= ~0xC000;
                src++;
            }
            {
                func_ov02_022291E8(0, row);
                for (k = 0; k < 5; k++) {
                    if (row[k] == BV->s703E) {
                        row[k] = BV->s703F;
                        break;
                    }
                }
                func_ov02_02228F10(row);
            }
            func_ov02_0223A62C(BV->s703F);
            t->unk1D = 0x17;
        }
        break;
    case 23: {
        s32 n;
        FadeSlot *fs = (FadeSlot *)(p8C + 0x6C00);
        for (n = 0; n < 2; n++) {
            GfxObj *o;
            fs->mode = 1;
            fs->count = 0xA;
            o = func_0204FBDC(fs->id);
            func_0205045C(o->unk20, o->x, o->y, 0, 0);
            func_0204FF40(fs++->id);
        }
        t->unk1D = 0x18;
        break;
    }
    case 24:
        if (func_ov02_0223AC8C() != 0) {
            g_Battle->unk6C88 = func_0202A7C4(0, 1, func_ov02_0223ADE8);
            func_0202B93C(GX->cfg[0].f4 << 3, GX->cfg[0].f8 << 3, GX->cfg[0].f18 << 3, GX->cfg[0].f1c << 3, 0,
                          g_Battle->unk6C88);
            func_0202B93C(GX->cfg[1].f4 << 3, GX->cfg[1].f8 << 3, GX->cfg[1].f18 << 3, GX->cfg[1].f1c << 3, 0,
                          g_Battle->unk6C88);
            g_Battle->unk6C93 = 1;
            func_0202B7FC(g_Battle->unk6C93, g_Battle->unk6C88);
            func_0204FF5C(g_Battle->fades[1].id, 0, data_02254640.r, 0, 0);
            func_0204FF40(g_Battle->fades[1].id);
            t->unk1D = 0x19;
            g_Battle->unk6C92 = 0;
        }
        break;
    case 25:
        if (g_Battle->unk6C92 != 0) {
            FadeSlot *fs;
            func_0202B404(g_Battle->unk6C88);
            fs = g_Battle->fades;
            for (j = 0; j < 2; j++) {
                GfxObj *o;
                fs->mode = 2;
                fs->count = 0xA;
                o = func_0204FBDC(fs->id);
                func_0205045C(o->unk20, o->x, o->y, 0, 100);
                func_0204FF40(fs++->id);
            }
            t->unk1D = 0x1A;
            if (g_Battle->unk6C92 == 1) {
                func_ov02_0222CDF8(1, 0);
            }
            if (g_Battle->unk6C92 == 2) {
                func_ov02_0222CDF8(3, 0);
            }
        }
        break;
    case 26: {
        if (func_ov02_0223AC8C() != 0) {
            u8 v;
            func_0204F99C(g_Battle->fades[0].id);
            func_0204F99C(g_Battle->fades[1].id);
            v = g_Battle->unk6C92;
            if (v == 1) {
                res = 1;
            }
            if (v == 2) {
                res = 2;
            }
            func_ov02_0223A738();
            if (res == 1) {
                s8 kk;
                for (k = 0; k < 3; k++) {
                    if (BV->s703E == g_Battle->formation[0][k]) {
                        kk = k;
                        break;
                    }
                }
                for (k = 3; k < 6; k++) {
                    if (BV->s703F == g_Battle->formation[0][k]) {
                        s8 tmp = g_Battle->formation[0][k];
                        u8 pm;
                        g_Battle->formation[0][k] = g_Battle->formation[0][kk];
                        g_Battle->formation[0][kk] = tmp;
                        pm = g_Battle->fighters[tmp].posMask;
                        g_Battle->fighters[tmp].posMask = g_Battle->fighters[BV->s703E].posMask;
                        g_Battle->fighters[BV->s703E].posMask = pm;
                        break;
                    }
                }
                t->unk1D = 0x21;
            } else if (res == 2) {

                s32 d;
                s8 e = BV->s703E;
                for (i = 0; i < 5; i++) {
                    if (g_Battle->fighters[e].posMask & (0x10 >> i)) {
                        aa = i;
                        break;
                    }
                }
                for (j = 0; j < 5; j++) {
                    if (GX->b->fighters[((BV1F9C *)GX->b)->s703F].posMask & (0x10 >> j)) {
                        bd = j;
                        break;
                    }
                }
                if (aa != bd) {
                    s1e8.h.hi = bd < aa ? -4 : 4;
                    s170.v = 0;
                    s1e8.h.lo = 0;
                    s1e8.h.hi *= -1;
                    d = data_022546E8[bd].x - data_022546E8[aa].x;
                    if (d < 0) {
                        d = -d;
                    }
                    func_0205A134(0, e, s1e8.w, s170.w, d / 4, 0xC);
                    s1e8.h.hi *= -1;
                    d = data_022546E8[bd].x - data_022546E8[aa].x;
                    if (d < 0) {
                        d = -d;
                    }
                    func_0205A134(0, BV->s703F, s1e8.w, s170.w, d / 4, 0xC);
                }
                t->unk1D = 0x1B;
            }
        }
        break;
    }
    case 27:
        if (func_0205A1A8(BV->s703E) == 1) {
            s174.v = 0;
            s174.h.hi = -4;
            s90.v = 0;
            func_0205A134(0, BV->s703E, s90.w, s174.w, 0x10, 0);
            s174.h.hi = 4;
            func_0205A134(0, BV->s703F, s90.w, s174.w, 0x10, 0);
            t->unk1D = 0x1C;
        }
        break;
    case 28:
        if (func_0205A1A8(BV->s703E) == 1) {
            func_ov02_0223A988();
            BV->s686C = 1;
            t->unk1D = 0x1F;
        }
        break;
    case 29: {
        BV->b48A1 = 2;
        s94.v = 0;
        BV->b48A2 = 1;
        s94.h.hi = 8;
        s178.v = 0;
        func_02058F78(1, 0x25, s94.w, s178.w, 0xA, 0);
        if (g_Battle->unk5754 >= 4) {
            func_02058F78(1, 0x26, s94.w, s178.w, 8, 2);
        }
        BV->s686C = 0xB;
        func_ov02_0223A738();
        t->unk1D = 0x1E;
        break;
    }
    case 30:
        if (BV->s686C-- > 0) {
            break;
        }
        func_ov02_0222AE50();
        {
            s98.v = 0;
            s98.h.hi = -8;
            s17c.v = 0;
            func_ov02_02231AF4(s98.w, s17c.w, 1, 0);
        }
        func_02049D94(1, 2, 0, 3);
        func_021FECB8(2, 0);
        func_ov02_0222D774(-0x88, 0xA0);
        {
            s9c.v = 0;
            s9c.h.hi = 8;
            s180.v = 0;
            func_ov02_0222E15C(0, s9c.w, s180.w, 0x11, 0);
            func_02058B9C(0x26, -0x88, 0xC0, 0xF, 0, 0x1D);
            func_02058EB8(0x1D);
            func_02058F78(0, 0x1D, s9c.w, s180.w, 0x11, 0);
        }
        {
            s184.v = 0;
            s184.h.hi = -8;
            sa0.v = 0;
            func_02058F78(0, 0x27, sa0.w, s184.w, 9, 0);
        }
        BV->s686C = 0x29;
        t->unk1D = 2;
        break;
    case 31:
        if (BV->s686C > 0) {
            BV->s686C = BV->s686C - 1;
            break;
        }
        BV->b48A1 = 2;
        BV->b48A2 = 2;
        {
            sa4.v = 0;
            s188.v = 0;
            sa4.h.hi = -8;
            func_02058B9C(0x12, 0x100, 0x48, 0xD, 0, 0x25);
            func_02058EB8(0x25);
            func_02058F78(0, 0x25, sa4.w, s188.w, 8, 0);
            func_02058B9C(0xA, 0x100, 0x60, 0xD, 0, 0x26);
            func_02058EB8(0x26);
            func_02058F78(0, 0x26, sa4.w, s188.w, 8, 2);
        }
        func_ov02_0222AD84(2, 0x38, 0x10, 8);
        BV->s686C = 9;
        t->unk1D = 0x20;
        break;
    case 32:
        if (BV->s686C > 0) {
            BV->s686C = BV->s686C - 1;
            break;
        }
        BV->b48A1 = 1;
        BV->b48A2 = 4;
        BV->b48A3 = 0;
        BV->s686C = 7;
        t->unk1D = 0xA;
        break;
    case 33: {
        BV->b48A1 = 2;
        sa8.v = 0;
        BV->b48A2 = 3;
        sa8.h.hi = 8;
        s18c.v = 0;
        func_02058F78(1, 0x24, sa8.w, s18c.w, 0xA, 0);
        func_02058F78(1, 0x25, sa8.w, s18c.w, 8, 2);
        func_ov02_0222F240();
        func_ov02_0222EE58();
        func_ov02_0223A988();
        BV->s686C = 0x10;
        t->unk1D = 0x2F;
        break;
    }
    case 34:
        if (BV->s686C < 0) {
            break;
        }
        if (BV->s686C == 0) {
            Z1F9C x, y, z;
            k = BV->b6892;
            z = Z1F9C_0;
            x = (data_022544C8 + 3)[k].x;
            y = (data_022544C8 + 3)[k].y;
            func_02058B9C(0x1A, x, y, 0xF, z, z);
            func_02058B9C(0x44, 0, 0x107, 0xF, 0, 0x27);
            func_02058EB8(0x27);
            func_02058B9C(0x42, 0xC8, 0x107, 0xF, 0, 0x28);
            func_02058EB8(0x28);
            {
                s190.v = 0;
                s190.h.hi = -8;
                sac.v = 0;
                func_02058F78(0, 0x27, sac.w, s190.w, 9, 0);
                func_02058F78(0, 0x28, sac.w, s190.w, 9, 0);
            }
            func_02059024(0x27, 1);
            func_02059024(0x28, 1);
            BV->s686C = 9;
            t->unk1D = 0x23;
        } else {
            BV->s686C = BV->s686C - 1;
        }
        break;
    case 35: {

        s32 cur;
        s32 sel;
        if (BV->s686C >= 0) {
            if (BV->s686C == 0) {
                func_0204B62C(1, 0, 0);
                func_02049D94(2, 0, 1, 3);
                func_0204A8E0(1, 0, 0, 0x40, 0x20, 0);
                {
                    u8 *res = func_0204F2C8(2);
                    l.lines = BV->menuPtr;
                    l.ids = BV->menuId;
                    l.b8 = 1;
                    l.b9 = 0x13;
                    l.hA = 0x96;
                    l.hC = *(u16 *)(res + 2);
                    l.hE = -1;
                    l.h10 = BV->b576A >= 3 ? 3 : BV->b576A;
                    l.h12 = BV->b576A;
                    l.p14 = data_022544B0;
                    l.h18 = 0x80;
                    l.h1C = BV->b6893;
                    l.p20 = g_Battle->unk5254;
                    l.b24 = 0xFF;
                    for (j = 0; j < 8; j++) {
                        l.b25[j] = 0;
                    }
                    BV->w685C = func_0205FB14(&l);
                }
                func_02058EB8(0);
                if (BV->b576A > 3) {
                    func_02058B9C(0x1C, 0x58, 0x8F, 0xF, 0, 0x29);
                    func_02058B9C(0x1E, 0x58, 0xC2, 0xF, 0, 0x2A);
                }
                if (BV->b6893 != 0) {
                    func_02058EB8(0x29);
                } else {
                    func_02058F10(0x29);
                }
                {
                    n8 = BV->b576A - 3;
                    if (n8 < 0) {
                        n8 = 0;
                    }
                    if (BV->b6893 < n8) {
                        func_02058EB8(0x2A);
                    } else {
                        func_02058F10(0x2A);
                    }
                }
                for (i = 0; i < 3; i++) {
                    func_02058B9C(0x201, data_02254620[i].x, data_02254620[i].y, 3, 0, i + 0x2C);
                    if (i + BV->b6893 < BV->b5769) {
                        func_02058EB8(i + 0x2C);
                    }
                }
                {
                    ItemSlot *it = &g_Battle->items[BV->s6861];
                    func_ov02_02239C28(it->id, f->posMask);
                    func_ov02_02239D0C(it->count);
                    func_ov02_0222F240();
                    func_ov02_0223A320(it->id);
                }
            }
            BV->s686C = BV->s686C - 1;
            break;
        }
        act2 = 0;
        if (!(func_02080ABC() & 3)) {
            touch = func_02055D70(data_022547A0, 9);
            sel = touch & 0xFF;
            if (sel != 0xFF) {
                if (sel < 5 && BV->s6860 != sel) {
                    act2 = 2;
                    func_ov02_0222CDF8(0, 0);
                    s1e8.h.hi = 0x10;
                    s194.v = 0;
                    s1e8.h.lo = 0;
                    func_02058F78(0, BV->s6860 + 0x1F, s1e8.w, s194.w, 1, 0);
                    s1e8.h.lo = 0;
                    s1e8.h.hi = -0x10;
                    func_02058F78(0, sel + 0x1F, s1e8.w, s194.w, 1, 0);
                    BV->s6860 = sel;
                    BV->s6861 = BV->b6893 = BV->b6892 = 0;
                }
                BV->b6897 = 1;
            }
        }
        cur = BV->s6861;
        if (!(func_02080AAC() & 0xC3)) {
            touch = func_02055D70(data_02254608, 3);
            if (act2 == 0) {
                if ((touch >> 8) != 0xFF) {
                    s32 hi = touch >> 8;
                    s32 idx = BV->b6893 + hi;
                    if (g_Battle->items[idx].id != 0xFFFF) {
                        BV->s6861 = idx;
                        BV->b6892 = hi;
                        if (cur == BV->s6861) {
                            act2 = 1;
                        }
                    }
                    BV->b6897 = 1;
                } else if ((touch & 0xFF) != 0xFF) {
                    s32 idx = BV->b6893 + (touch & 0xFF);
                    if (g_Battle->items[idx].id != 0xFFFF) {
                        BV->s6861 = idx;
                        BV->b6892 = touch;
                    }
                    BV->b6897 = 1;
                } else {
                    if (BV->b6893 >= 1 && func_02058E28(0x29) == 1 && func_0202BFE0(0x29) == 1) {
                        BV->b6893 = BV->b6893 - 1;
                        BV->s6861 = BV->s6861 - 1;
                    }
                    if (BV->b6893 < BV->b576A - 3 && func_02058E28(0x2A) == 1 && func_0202BFE0(0x2A) == 1) {
                        BV->b6893 = BV->b6893 + 1;
                        if (BV->b576A - 3 <= BV->b6893) {
                            BV->b6893 = BV->b576A - 3;
                        }
                        BV->s6861 = BV->s6861 + 1;
                    }
                }
            }
        }
        if (act2 == 0) {
            if (func_02080ABC() & 0x201) {
                act2 = 1;
            } else if (func_02080ABC() & 2) {
                act2 = 2;
            } else if ((touch >> 8) == 0xFF && (touch & 0xFF) == 0xFF) {
                res = 0;
                if (func_02080AEC() & 0x40) {
                    res = 0x40;
                    BV->s6861 = BV->s6861 - 1;
                } else if (func_02080AEC() & 0x80) {
                    res = 0x80;
                    BV->s6861 = BV->s6861 + 1;
                }
            }
        }
        for (;;) {
            if (act2 != 1) {
                break;
            }
            if (BV->s6861 != cur) {
                act2 = 0;
                continue;
            }
            func_ov02_0222CDF8(1, 0);
            {
                MoveData *md = func_02032D88(g_Battle->items[BV->s6861].id);
                for (j = 0; j < 5; j++) {
                    BV->b6862[j] = 0;
                }
                BV->b6862[0] = *((u8 *)md + 0x13) & 0x1F;
            }
            g_Battle->unk686A = 1;
            BV->b6869 = 0;
            t->unk1D = 4;
            BV->b6868 = 1;
            {
                sb0.v = 0;
                sb0.h.hi = 8;
                s198.v = 0;
                func_ov02_02231DD0(sb0.w, s198.w, 2, 6, 2);
            }
            func_02058DCC(0);
            {
                s19c.v = 0;
                s19c.h.hi = 8;
                sb4.v = 0;
                func_02058F78(1, 0x27, sb4.w, s19c.w, 9, 0);
                func_02058F78(1, 0x28, sb4.w, s19c.w, 9, 0);
            }
            if (BV->b576A > 3) {
                func_02058DCC(0x29);
                func_02058DCC(0x2A);
            }
            for (k = 2; k >= 0; k--) {
                func_02058DCC(k + 0x2C);
            }
            func_0205FC44(BV->w685C);
            func_0204A8E0(1, 0, 0, 0x20, 0x20, 0);
            BV->s686C = 9;
            goto c35_blink;
        }
        if (act2 == 2) {
            func_ov02_0222CDF8(3, 0);
            func_02058DCC(0);
            {
                s1a0.v = 0;
                s1a0.h.hi = 8;
                sb8.v = 0;
                func_02058F78(1, 0x27, sb8.w, s1a0.w, 9, 0);
                func_02058F78(1, 0x28, sb8.w, s1a0.w, 9, 0);
            }
            if (BV->b576A > 3) {
                func_02058DCC(0x29);
                func_02058DCC(0x2A);
            }
            for (k = 2; k >= 0; k--) {
                func_02058DCC(k + 0x2C);
            }
            func_0205FC44(BV->w685C);
            func_0204A8E0(1, 0, 0, 0x40, 0x20, 0);
            func_ov02_0223A594();
            func_ov02_02239F3C();
            func_ov02_0222EE58();
            BV->s686C = 9;
            t->unk1D = 0x26;
            goto c35_blink;
        }
        if (BV->s6861 != cur) {
            for (j = 0; j < 3; j++) {
                func_02051BC4((Obj28 *)((u8 *)g_Battle->objs4E94 + (j + 0x18) * 0x28));
            }
            if (BV->s6861 < 0 || BV->b5769 <= BV->s6861) {
                BV->s6861 = cur;
            }
            if (BV->s6861 != cur) {
                func_ov02_0222CDF8(0, 0);
                if (res == 0x40) {
                    if (BV->b6892 == 0) {
                        if (BV->b6893 >= 1) {
                            BV->b6893 = BV->b6893 - 1;
                        }
                    } else if (BV->b6892 >= 1) {
                        BV->b6892 = BV->b6892 - 1;
                    }
                } else if (res == 0x80) {
                    if (BV->b6892 >= 2) {
                        BV->b6893 = BV->b6893 + 1;
                        if (BV->b576A - 3 <= BV->b6893) {
                            BV->b6893 = BV->b576A - 3;
                        }
                    } else if (BV->b6892 < 2) {
                        BV->b6892 = BV->b6892 + 1;
                    }
                }
                k = BV->b6892;
                func_02058F3C(0, (data_022544C8 + 3)[k].x, (data_022544C8 + 3)[k].y);
                BV->b6894 = 0;
                func_0205FFA0(BV->w685C, BV->b6893);
                func_0205FFB8(BV->w685C);
                if (BV->b6893 != 0) {
                    func_02058EB8(0x29);
                } else {
                    func_02058F10(0x29);
                }
                {
                    n8 = BV->b576A - 3;
                    if (n8 < 0) {
                        n8 = 0;
                    }
                    if (BV->b6893 < n8) {
                        func_02058EB8(0x2A);
                    } else {
                        func_02058F10(0x2A);
                    }
                }
                for (k = 0; k < 3; k++) {
                    if (k + BV->b6893 < BV->b5769) {
                        func_02058EB8(k + 0x2C);
                    } else {
                        func_02058F10(k + 0x2C);
                    }
                }
                {
                    ItemSlot *it = &g_Battle->items[BV->s6861];
                    func_ov02_02239C28(it->id, f->posMask);
                    func_ov02_02239D0C(it->count);
                    func_ov02_0223A320(it->id);
                }
            }
        }
        func_02058EB8(0);
    c35_blink: {
            if (BV->b6894 & 0x80) {
                BV->b6894 = BV->b6894 - 1;
                sbc.v = -0x4000;
                if ((BV->b6894 & ~0x80) == 0) {
                    BV->b6894 = BV->b6894 & ~0x80;
                }
            } else {
                BV->b6894 = BV->b6894 + 1;
                sbc.v = 0x4000;
                if (BV->b6894 > 0xF) {
                    BV->b6894 = BV->b6894 | 0x80;
                }
            }
            s1a4.v = 0;
            func_02058F78(0, 0, sbc.w, s1a4.w, 1, 0);
            if (BV->b6895 & 0x80) {
                BV->b6895 = BV->b6895 - 1;
                s1a8.v = 0x4000;
                if ((BV->b6895 & ~0x80) == 0) {
                    BV->b6895 = BV->b6895 & ~0x80;
                }
            } else {
                BV->b6895 = BV->b6895 + 1;
                s1a8.v = -0x4000;
                if (BV->b6895 > 0xF) {
                    BV->b6895 = BV->b6895 | 0x80;
                }
            }
            sc0.v = 0;
            func_02058F78(0, 0x29, sc0.w, s1a8.w, 1, 0);
            s1a8.v *= -1;
            func_02058F78(0, 0x2A, sc0.w, s1a8.w, 1, 0);
        }
        break;
    }
    case 36:
        {
            sc4.v = 0;
            sc4.h.hi = 8;
            s1ac.v = 0;
            func_02058F78(1, 0x24, sc4.w, s1ac.w, 8, 0);
            func_02058F78(1, 0x25, sc4.w, s1ac.w, 0xA, 2);
        }
        g_Battle->unk485E = 0;
        g_Battle->unk486E = 0;
        func_021FECB8(2, 0);
        func_ov02_0223A988();
        BV->b48A1 = 2;
        BV->b48A2 = 0;
        BV->b48A3 = 8;
        func_ov02_0223A9D8(0, t->turnHead);
        func_ov02_0222AE50();
        g_Battle->unk686A = 2;
        BV->s686C = 0xD;
        t->unk1D = 0x25;
        break;
    case 37:
        if (BV->s686C > 0) {
            BV->s686C = BV->s686C - 1;
            break;
        }
        {
            sc8.v = 0;
            sc8.h.hi = -8;
            s1b0.v = 0;
            func_ov02_02231AF4(sc8.w, s1b0.w, 2, 2);
        }
        {
            Z1F9C x, y, z;
            k = BV->b6892;
            z = Z1F9C_0;
            x = (data_022544C8 + 3)[k].x;
            y = (data_022544C8 + 3)[k].y;
            func_02058B9C(0x1A, x, y, 0xF, z, z);
        }
        BV->b6894 = BV->b6895 = 0;
        func_02058B9C(0x44, 0, 0x107, 0xF, 0, 0x27);
        func_02058EB8(0x27);
        func_02058B9C(0x42, 0xC8, 0x107, 0xF, 0, 0x28);
        func_02058EB8(0x28);
        {
            s1b4.v = 0;
            s1b4.h.hi = -8;
            scc.v = 0;
            func_02058F78(0, 0x27, scc.w, s1b4.w, 9, 8);
            func_02058F78(0, 0x28, scc.w, s1b4.w, 9, 8);
        }
        func_02059024(0x27, 1);
        func_02059024(0x28, 1);
        BV->s686C = 0x13;
        t->unk1D = 0x23;
        break;
    case 38:
        if (BV->s686C < 0) {
            break;
        }
        if (BV->s686C == 0) {
            func_ov02_0222D774(-0x88, 0xA0);
            {
                sd0.v = 0;
                sd0.h.hi = 8;
                s1b8.v = 0;
                func_ov02_0222E15C(0, sd0.w, s1b8.w, 0x11, 0);
                func_02058B9C(0x26, -0x88, 0xC0, 0xF, 0, 0x1D);
                func_02058EB8(0x1D);
                func_02058F78(0, 0x1D, sd0.w, s1b8.w, 0x11, 0);
            }
            BV->s686C = 0x11;
            t->unk1D = 6;
        } else {
            BV->s686C = BV->s686C - 1;
        }
        break;
    case 39:
        if (BV->s686C <= 0) {
            t->unk1D = 0x2F;
        } else {
            BV->s686C = BV->s686C - 1;
        }
        break;
    case 40:
        g_Battle->unk485E = 0;
        g_Battle->unk486E = 0;
        g_Battle->unk686A = 1;
        BV->b6869 = 0;
        if (BV->s686C > 0) {
            BV->s686C = BV->s686C - 1;
            if (BV->s686C == 0) {
                u8 m;
                {
                    sd4.v = 0;
                    s1bc.v = 0;
                    sd4.h.hi = -8;
                    func_02058B9C(0x10, 0x100, 0x18, 0xD, 0, 0x24);
                    func_02058EB8(0x24);
                    func_02058F78(0, 0x24, sd4.w, s1bc.w, 8, 0);
                    func_02058B9C(0x12, 0x100, 0x30, 0xD, 0, 0x25);
                    func_02058EB8(0x25);
                    func_02058F78(0, 0x25, sd4.w, s1bc.w, 8, 2);
                }
                BV->s686C = 8;
                func_02049D94(0, 1, 2, 3);
                func_021FECB8(3, 0);
                func_ov02_0222AD84(1, 0x32, 0xA, 0xC);
                BV->b48A1 = 1;
                BV->b48A2 = 0;
                BV->b48A3 = 1;
                BV->s686C = 8;
                t->unk1D = 0x29;
                BV->b6862[0] = m = g_Battle->fighters[f->slot].posMask;
                if (m == 1) {
                    BV->b6862[1] = 3;
                } else if (m == 2) {
                    BV->b6862[1] = 7;
                } else if (m == 4) {
                    BV->b6862[1] = 0xE;
                } else if (m == 8) {
                    BV->b6862[1] = 0x1C;
                } else if (m == 0x10) {
                    BV->b6862[1] = 0x18;
                }
                BV->s686C = 0xA;
            }
        }
        break;
    case 41: {
        u8 m;
        m = BV->b6862[0];
        prev = 0;
        if (BV->s686C == 0) {
            s32 touch = func_02055D70(data_02254670, 5);
            s32 sel = touch & 0xFF;
            cnt = prev;
            if (sel != 0xFF) {
                if (!(m & (0x10 >> sel))) {

                    for (k = 0; k < 5; k++) {
                        if (m & (0x10 >> k)) {
                            fa = k;
                            break;
                        }
                    }
                    do {
                        if (sel < fa) {
                            m <<= 1;
                        } else if (fa < sel) {
                            m >>= 1;
                        }
                    } while (!(m & (0x10L >> sel)));
                    prev = 1;
                    if (!(BV->b6862[1] & (0x10 >> sel))) {
                        prev = 0;
                    }
                }
                BV->b6897 = 1;
                cnt++;
            }
            if (cnt == 0) {
                if (func_02080AEC() & 0x20) {
                    if (!(m & 0x10)) {
                        m <<= 1;
                        prev = 1;
                        if (!(BV->b6862[1] & m)) {
                            m >>= 1;
                            prev = 0;
                        }
                    }
                    cnt++;
                } else if (func_02080AEC() & 0x10) {
                    if (!(m & 1)) {
                        m >>= 1;
                        prev = 1;
                        if (!(BV->b6862[1] & m)) {
                            m <<= 1;
                            prev = 0;
                        }
                    }
                    cnt++;
                }
            }
            fa = 0;
            if (cnt == 0) {
                touch = func_02055D70(data_02254768, 3);
                if ((touch >> 8) != 0xFF) {
                    if ((touch >> 8) < 2) {
                        fa = (touch >> 8) == 0 ? 1 : 2;
                    }
                    BV->b6897 = 1;
                }
                if ((touch & 0xFF) != 0xFF) {
                    BV->b6897 = 1;
                }
                if (func_02080ABC() & 0x201) {
                    fa = 1;
                } else if (func_02080ABC() & 2) {
                    fa = 2;
                }
            }
        }
        if (BV->s686C > 0) {
            BV->s686C = BV->s686C - 1;
            fa = 0;
            if (BV->s686C == 0) {
                func_ov02_0223A768(BV->b6862[0], fa);
            }
        }
        if (fa == 1) {
            rc = 0;
            aa = BV->b6862[0] & BV->b6862[1];
            for (k = 0; k < 3; k++) {
                s32 id = g_Battle->formation[0][k];
                if (id != -1) {
                    BattleFighter *u = &g_Battle->fighters[id];
                    if (u->slot != -1 && (u->posMask & aa) && u->core.hp != 0) {
                        rc = 1;
                        break;
                    }
                }
            }
            if (rc != 1) {
                break;
            }
            BV->b3EC3 = aa;
            t->unk1F = 0x2C;
            func_ov02_0223A988();
            func_ov02_0222CDF8(1, 0);
            func_ov02_0222CD38();
            {
                Sprite *s = func_02058E64(0x24);
                func_02058F3C(0x24, *(s16 *)((u8 *)s + 0x16) - 0x10, s->y);
            }
            BV->w6870 = 0x24;
            BV->b6875 = 0xC;
            t->unk1D = 0x2E;
        } else if (fa == 2) {
            func_ov02_0222CDF8(3, 0);
            func_ov02_0223A988();
            {
                Sprite *s = func_02058E64(0x25);
                func_02058F3C(0x25, *(s16 *)((u8 *)s + 0x16) - 0x10, s->y);
            }
            g_Battle->unk686A = 2;
            func_ov02_0223A9D8(0, t->turnHead);
            t->unk1F = 0x2A;
            BV->w6870 = 0x25;
            BV->b6875 = 0xC;
            t->unk1D = 0x2E;
        } else if (prev == 1) {
            func_ov02_0222CDF8(0xD, 0);
            BV->b6862[0] = m;
            func_ov02_0223A988();
            func_ov02_0223A768(BV->b6862[0], 0);
        }
        break;
    }
    case 42: {
        BV->b48A1 = 2;
        sd8.v = 0;
        BV->b48A2 = 0;
        BV->b48A3 = 8;
        sd8.h.hi = 8;
        s1c0.v = 0;
        func_02058F78(1, 0x24, sd8.w, s1c0.w, 8, 0);
        func_02058F78(1, 0x25, sd8.w, s1c0.w, 0xA, 2);
        BV->s686C = 0xB;
        t->unk1D = 0x2B;
        break;
    }
    case 43:
        if (BV->s686C-- > 0) {
            break;
        }
        func_ov02_0222AE50();
        {
            sdc.v = 0;
            sdc.h.hi = -8;
            s1c4.v = 0;
            func_ov02_02231AF4(sdc.w, s1c4.w, 3, 0);
        }
        func_02049D94(1, 2, 0, 3);
        func_021FECB8(2, 0);
        func_ov02_0222D774(-0x88, 0xA0);
        {
            se0.v = 0;
            se0.h.hi = 8;
            s1c8.v = 0;
            func_ov02_0222E15C(0, se0.w, s1c8.w, 0x11, 0);
            func_02058B9C(0x26, -0x88, 0xC0, 0xF, 0, 0x1D);
            func_02058EB8(0x1D);
            func_02058F78(0, 0x1D, se0.w, s1c8.w, 0x11, 0);
        }
        {
            s1cc.v = 0;
            s1cc.h.hi = -8;
            se4.v = 0;
            func_02058F78(0, 0x27, se4.w, s1cc.w, 9, 0);
        }
        BV->s686C = 0x29;
        t->unk1D = 2;
        break;
    case 44: {
        BV->b48A1 = 2;
        se8.v = 0;
        BV->b48A2 = 0;
        BV->b48A3 = 8;
        se8.h.hi = 8;
        s1d0.v = 0;
        func_02058F78(1, 0x24, se8.w, s1d0.w, 8, 0);
        func_02058F78(1, 0x25, se8.w, s1d0.w, 0xA, 2);
        BV->s686C = 0xB;
        t->unk1D = 0x2D;
        break;
    }
    case 45:
        if (BV->s686C-- > 0) {
            break;
        }
        if (BV->b6869 == 0) {
            func_ov02_0223A988();
        } else {
            func_0204BA04(0);
            func_0204A8E0(0, 0, 0, 0x40, 0x20, 0);
        }
        g_Battle->unk686A = 2;
        func_ov02_0223A9D8(0, t->turnHead);
        func_ov02_0222AE50();
        {
            sec.v = 0;
            sec.h.hi = 8;
            s1d4.v = 0;
            func_02058F78(1, 0x24, sec.w, s1d4.w, 9, 0);
            func_02058F78(1, 0x25, sec.w, s1d4.w, 8, 2);
        }
        func_ov02_0222E09C();
        BV->s686C = 0xA;
        t->unk1D = 0x2F;
        break;
    case 46:
        if (BV->b6875 != 0) {
            BV->b6875--;
            if (BV->b6875 % 3 == 0) {
                BV->b6874++;
                ((void (*)(s32, s16, s16))func_02058FFC)(BV->w6870, 0xE, 0);
                if (BV->b6874 & 1) {
                    func_0204C8AC(0x9E0, 0x10, 0xF);
                } else {
                    func_0204C8AC(0x9E0, 0x10, 0);
                }
                func_0204C1FC();
            }
            if (BV->b6875 == 0) {
                ((void (*)(s32, s16, s16))func_02058FFC)(BV->w6870, 0xD, 0);
                t->unk1D = t->unk1F;
            }
        }
        break;
    case 47: {
        Cmd1F9C *cmd;
        s32 r;
        s32 v;
        BV->s686C = BV->s686C - 1;
        if (BV->s686C > 0) {
            break;
        }
        if (g_Battle->unk5754 >= 4) {
            func_0204F384(0);
        }
        cmd = (Cmd1F9C *)g_Battle->unk3EB8;
        switch (BV->s6860) {
        case 0:
        case 2:
            cmd->unit = TURN_FIGHTER;
            r = func_ov02_022485D4(g_Battle, TURN_FIGHTER);
            if (r == 0xFFFE) {
                cmd->unit = TURN_FIGHTER;
                cmd->unk6 = r;
            } else if ((r = func_ov02_022485F4(g_Battle, TURN_FIGHTER)) == 0) {
                if (BV->s6860 == 0) {
                    v = CORE_MOVE(core, BV->s6861);
                } else {
                    v = g_Battle->items[BV->s6861].id | 0x8000;
                }
                cmd->unk6 = v;
                for (i = 0; i < 5; i++) {
                    if ((cmd->b[i] = BV->b6862[i]) != 0) {
                        if (g_Battle->unk6869 == 0) {
                            cmd->b[i] = cmd->b[i] | 0x40;
                        }
                    }
                }
            } else {
                cmd->unit = TURN_FIGHTER;
                cmd->unk6 = r;
            }
            func_ov02_0223A594();
            break;
        case 4: {
            BOOL ok;
            cmd->unit = TURN_FIGHTER;
            ok = !(GetBattleFlags() & 0x40);
            if (ok) {
                cmd->unk6 = 0xFFFF;
            } else {
                cmd->unk6 = 0xFFF9;
            }
            break;
        }
        case 3:
            cmd->unit = TURN_FIGHTER;
            cmd->unk6 = 0xFFF7;
            break;
        }
        for (i = 0x1E; i <= 0x25; i++) {
            func_02058DCC(i);
        }
        g_Battle->unk486E = 0;
        g_Battle->unk686A = 2;
        if (BV->s6860 != 1) {
            BOOL ok = !(GetBattleFlags() & 0x40);
            if (ok) {
                t->unk1C = 0xB;
            } else {
                Battle *b = g_Battle;
                u8 mask = 0;
                for (i = 0; i < 3; i++) {
                    if (g_Battle->formation[0][i] != -1) {
                        mask |= g_Battle->fighters[g_Battle->formation[0][i]].posMask;
                    }
                }
                if (mask != b->unk688E[0]) {
                    cmd->unk8 = ~b->unk688E[0] & mask;
                }
                t->unk2A = 2;
                t->unk1C = 6;
            }
        } else {
            t->unk1C = 0xF;
            t->unk1D = 0;
            func_02049D94(1, 2, 0, 3);
            func_021FECB8(2, 0);
        }
        func_ov02_0222EE58();
        break;
    }
    }

tail:
    if (t->unk1D == 4 || t->unk1D == 5 || t->unk1D == 0x28 || t->unk1D == 0x29) {
        func_ov02_0223A9D8(BV->b6862[BV->b6867], t->turnHead);
    }
    if (BV->b6897 == 1) {
        func_02251444();
        BV->b6897 = 2;
    } else if (BV->b6897 == 2) {
        func_02251458();
        BV->b6897 = 0;
    }
}
