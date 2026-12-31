/* arm9 0x020D5C40-0x020D6114, 5 functions: the scene that runs one of six jobs over the connection
 *. Split from arm9_020d5aa4 because of the .bss order. */
#include "types.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_h.h"
#include "shared/arm9_game_i.h"
#include "shared/arm9_lib.h"

/* A task that only draws: 020D5BB8 with 020D5BC8 as its end */
typedef struct {
    u8 unk0[0x10];
    void (*destroy)(void); /* 0x10 */
} Task020D5BB8;

typedef struct {
    u8 unk0[0x10];
    void (*destroy)(void); /* 0x10 */
    u8 unk14[8];
    s32 state;           /* 0x1c */
    Task020D5BB8 *draw;  /* 0x20 */
    s32 job;             /* 0x24: row of the two tables */
    s32 side;            /* 0x28 */
} Work020D5C40;

/* The three steps of one job: what starts them and what tells that they are over */
typedef struct {
    void (*before)(void);
    void (*main)(void);
    void (*after)(void);
} Starts020D5E5C;

typedef struct {
    s32 (*before)(void);
    s32 (*main)(void);
    s32 (*after)(void);
} Polls020D5E5C;

void func_arm9_020D5C40(s32 a, s32 b);
s32 func_arm9_020D5CD8(void);
void func_arm9_020D5CF4(Work020D5C40 *o);
void func_arm9_020D5DF4(void);
void func_arm9_020D5E5C(void);

s32 g_arm9_021F817C;

Starts020D5E5C g_arm9_0212EC40[6] = {
    { 0, sub_020e0ae0, 0 },
    { sub_020e3bc8, sub_020e3814, sub_020e3e48 },
    { 0, sub_020e1630, 0 },
    { sub_020e23ec, sub_020e2078, 0 },
    { sub_020e1d0c, sub_020e1998, sub_020e1f80 },
    { sub_020d9758, sub_020d90f8, 0 },
};

Polls020D5E5C g_arm9_0212EC88[6] = {
    { 0, sub_020e0b20, 0 },
    { sub_020e3cb0, sub_020e3854, sub_020e3e84 },
    { 0, sub_020e1670, 0 },
    { sub_020e24f4, sub_020e20b8, 0 },
    { sub_020e1de8, sub_020e19d8, sub_020e1fd8 },
    { sub_020d9854, sub_020d9140, 0 },
};

/* 0x020D5C40 */
void func_arm9_020D5C40(s32 a, s32 b)
{
    Work020D5C40 *o;
    if (b != 0 && a != 0 && a != 1) {
        sub_02006fdc();
    }
    sub_020dbefc((sub_020cc8c4() != 0 ? 1 : 0) + 0x10);
    o = sub_02082320(func_arm9_020D5E5C, 0x11b);
    o->destroy = func_arm9_020D5DF4;
    o->draw = 0;
    o->state = 0;
    o->draw = 0;
    o->job = a;
    o->side = b;
    sub_0202a610(10);
    func_arm9_020D5CF4(o);
    g_arm9_021F817C = sub_020824b8(o);
}

/* 0x020D5CD8 */
s32 func_arm9_020D5CD8(void)
{
    return g_arm9_021F817C == 0;
}

/* 0x020D5CF4 */
void func_arm9_020D5CF4(Work020D5C40 *o)
{
    Task020D5BB8 *draw;
    o->state = 0;
    sub_020d9a40();
    sub_02049a70();
    sub_02049acc();
    draw = sub_02082320(sub_020d5bb8, 0x12f);
    o->draw = draw;
    draw->destroy = sub_020d5bc8;
    if (o->side == 0) {
        sub_020d5aa4(0);
    } else {
        sub_020d5aa4(1);
    }
    sub_0204becc(0x1c);
    sub_020d9ad8(0);
    if (o->job == 4) {
        sub_020d9b48();
    }
    if (o->job == 1) {
        sub_020d9c34();
    }
    if (o->side == 0) {
        sub_0202ea98(0xc48);
        sub_0202ea98(0xc49);
    } else if (o->side == 1) {
        sub_0202ea98(0xc48);
        sub_0202ea00(0xc49);
    } else if (o->side == 2) {
        sub_0202ea00(0xc48);
        sub_0202ea00(0xc49);
    }
    if (o->job != 0) return;
    sub_0203e534();
}

/* 0x020D5DF4 */
void func_arm9_020D5DF4(void)
{
    Work020D5C40 *o = sub_0208245c();
    sub_020d9be0();
    sub_020d9cd0();
    if (o->draw != 0) {
        sub_020823d8(o->draw);
        o->draw = 0;
    }
    sub_02049a58();
    sub_02049ab4();
    sub_0204bf00();
    sub_0202ea98(0xc48);
    sub_0202ea98(0xc49);
    sub_0203e548();
    g_arm9_021F817C = 0;
}

/* 0x020D5E5C */
void func_arm9_020D5E5C(void)
{
    Work020D5C40 *o;
    s32 r;

    o = sub_0208245c();
    r = sub_020d5b58();
    switch (o->state) {
    case 0:
        if (g_arm9_0212EC40[o->job].before == 0) {
            o->state = 5;
            return;
        }
        g_arm9_0212EC40[o->job].before();
        o->state = 2;
        return;
    case 2:
        if (g_arm9_0212EC88[o->job].before() != 0) {
            if (sub_020d9a54() != 0) {
                o->state = 0x270f;
            } else {
                o->state = 5;
            }
        }
        return;
    case 5:
        sub_020d5b40(o->job, o->side, 0);
        o->state = 10;
        return;
    case 10:
        if (r == 1) {
            g_arm9_0212EC40[o->job].main();
            o->state = 0x14;
            return;
        }
        if (r == 3) {
            sub_020d5b70(1);
            o->state = 100;
            return;
        }
        if (r == 2) {
            sub_020d9a2c();
            o->state = 100;
        }
        return;
    case 0x14:
        if (g_arm9_0212EC88[o->job].main() == 1) {
            if (sub_020d9a54() != 0) {
                sub_020d5b70(1);
            } else {
                sub_020d5b70(2);
            }
            o->state = 100;
        }
        return;
    case 100:
        if (r == 2) {
            sub_020d5b88();
            o->state = 0x6e;
        }
        return;
    case 0x6e:
        if (sub_020d5ba0() != 0) {
            if (sub_020d9a54() != 0) {
                o->state = 0x270f;
                return;
            }
            if (g_arm9_0212EC40[o->job].after == 0) {
                o->state = 0x270f;
                return;
            }
            if (o->draw != 0) {
                sub_020823d8(o->draw);
                o->draw = 0;
            }
            sub_02049a58();
            sub_02049ab4();
            g_arm9_0212EC40[o->job].after();
            o->state = 0x78;
        }
        return;
    case 0x78:
        if (g_arm9_0212EC88[o->job].after() != 0) {
            o->state = 0x270f;
        }
        return;
    case 0x270f:
        sub_020823e8(g_arm9_021F817C);
        return;
    }
}
