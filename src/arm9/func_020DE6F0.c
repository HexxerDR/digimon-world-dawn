#include "types.h"

typedef struct Flags020DE6F0 {
    u8 b0 : 1;
    u8 isChild : 1;
    u8 rest : 6;
    u8 unk1;
    u8 state; /* 0x2 */
} Flags020DE6F0;

typedef struct Unit020DE6F0 { /* 0xD0 bytes */
    u8 unk0[0xC0];
    u8 timer; /* 0xC0 */
    u8 unkC1[0xF];
} Unit020DE6F0;

typedef struct Sys020DE6F0 {
    u16 channel;         /* 0x000 */
    u8 unk2[0x1E];
    u8 sendBuf[0x10];    /* 0x020 */
    u8 count;            /* 0x030 */
    u8 unk31;            /* 0x031 */
    u8 sel;              /* 0x032 */
    u8 unk33;
    s32 unk34;           /* 0x034 */
    u8 unk38[0x80 - 0x38];
    Unit020DE6F0 units[4]; /* 0x080 */
    s32 unk3C0;          /* 0x3C0 */
    s32 cur;             /* 0x3C4 */
    u8 unk3C8[0x4E0 - 0x3C8];
    u8 unk4E0[0x144];    /* 0x4E0 */
    s32 unk624;          /* 0x624 */
} Sys020DE6F0;

/* The ROM enters both loops of state 5 with a branch to the test and keeps the 0xD0 products in the
   loops (fn+0x238, +0x284): the object is declared aligned. */
extern Sys020DE6F0 *g_arm9_021FA888 __attribute__((aligned(4)));
extern u8 data_0211C094[];

extern void sub_020de614(void);
extern void sub_020de618(void *p);
extern s32 sub_020db458(void);
extern void sub_020df7f8(void);
extern void sub_020df7ec(void);
extern void sub_020dbc10(void);
extern s32 sub_020db6c4(void);
extern u16 sub_02010cec(void);
extern void sub_020db918(s32 a, u16 channel, s32 c);
extern void sub_020db47c(void);
extern u16 sub_020db448(void);
extern s32 sub_0201926c(u32 bits);
extern u8 sub_020de5b8(void);
extern void sub_02013354(void (*cb)(void), void *buf, s32 size, s32 c, u16 channel, s32 e);
extern void sub_020df518(s32 i);
extern void sub_020da94c(void (*cb)(void *), void *buf, s32 c);
extern void sub_020dace0(void);
extern void sub_020db478(Unit020DE6F0 *u);
extern void sub_020dba2c(s32 a, Unit020DE6F0 *u);
extern u8 sub_020102ec(void);
extern void sub_020dbd54(void);
extern u8 *sub_020de570(s32 i);
extern void sub_020dbe10(void);
extern void sub_020dc478(void);
extern s32 sub_020dc81c(void);
extern void sub_02007528(void *p, s32 v, s32 n);

static inline Sys020DE6F0 *GetSys020DE6F0(void)
{
    return g_arm9_021FA888;
}

static inline BOOL IsChild020DE6F0(Flags020DE6F0 *o)
{
    return o->isChild == 1;
}

void func_arm9_020DE6F0(Flags020DE6F0 *o)
{
    s32 i;
    s32 v;
    s32 count;
    Unit020DE6F0 *u;

    if (o->state == 0) {
        return;
    }

    switch (sub_020db458()) {
    case 8:
    case 9:
    case 10:
        sub_020df7f8();
        sub_020df7ec();
        sub_020dbc10();
        o->state = 10;
        break;
    case 7:
        v = sub_020db6c4();
        GetSys020DE6F0()->channel = sub_02010cec();
        sub_020db918(4, GetSys020DE6F0()->channel, v);
        break;
    }

    switch (o->state) {
    case 2:
        if (sub_020db458() == 1) {
            sub_020db47c();
            sub_02007528(GetSys020DE6F0()->unk4E0, 0, 0x100);
            o->state = 3;
        }
        break;

    case 3:
        if (sub_020db458() == 5) {
            count = GetSys020DE6F0()->count;
            GetSys020DE6F0()->count = sub_0201926c(sub_020db448()) - 1;
            if (GetSys020DE6F0()->count < count) {
                sub_02007528(GetSys020DE6F0()->unk4E0, 0, 0x100);
            }
            GetSys020DE6F0()->unk31 = 0;
            GetSys020DE6F0()->sel = sub_020de5b8();
            GetSys020DE6F0()->unk34 = GetSys020DE6F0()->unk624;
            sub_02013354(sub_020de614, GetSys020DE6F0()->sendBuf, 0x60, 0x400412, GetSys020DE6F0()->channel, 1);
        }
        break;

    case 4:
        if (sub_020db458() == 1) {
            sub_020df518(-1);
            GetSys020DE6F0()->cur = -1;
            GetSys020DE6F0()->unk3C0 = 1;
            sub_020da94c(sub_020de618, data_0211C094, 0);
            o->state = 5;
        }
        break;

    case 5:
        GetSys020DE6F0()->unk31 = 0xff;
        GetSys020DE6F0()->sel = 0xff;
        for (i = 0; i < 4; i++) {
            if (GetSys020DE6F0()->units[i].timer != 0) {
                GetSys020DE6F0()->units[i].timer--;
            }
        }
        for (i = 0; i < 4; i++) {
            if (GetSys020DE6F0()->units[i].timer - 1 == 0) {
                sub_020df518(i);
                i = 0;
                GetSys020DE6F0()->unk3C0 = 1;
            }
        }
        break;

    case 6:
        if (sub_020db458() == 2) {
            sub_020dace0();
        } else if (sub_020db458() == 1) {
            u = &GetSys020DE6F0()->units[GetSys020DE6F0()->cur];
            sub_020db478(u);
            sub_020dba2c(5, u);
            o->state = 7;
        }
        break;

    case 7:
        if (sub_020db458() == 5) {
            GetSys020DE6F0()->unk31 = sub_020102ec();
            GetSys020DE6F0()->sel = 0;
            if (sub_020de570(GetSys020DE6F0()->sel)[1] == 8) {
                o->state = 8;
            }
        }
        break;

    case 11:
        if (sub_020db458() == 5) {
            sub_020dbc10();
        } else if (sub_020db458() == 2) {
            sub_020dace0();
        } else if (sub_020db458() == 1) {
            sub_020dbd54();
        } else if (sub_020db458() == 0) {
            if (GetSys020DE6F0() != 0) {
                sub_020dbe10();
                g_arm9_021FA888 = 0;
            }
            sub_020dc478();
            o->state = 0;
        }
        break;

    case 8:
        if (sub_020de570(GetSys020DE6F0()->sel)[1] == 9) {
            o->state = 9;
            break;
        }
        if (IsChild020DE6F0(o)) {
            if (sub_0201926c(sub_020db448()) - 1 == 0) {
                sub_020df7f8();
                sub_020df7ec();
                sub_020dbc10();
                o->state = 10;
            }
        }
        if (sub_020dc81c() > 0) {
            sub_020df7f8();
            sub_020df7ec();
            sub_020dbc10();
            o->state = 10;
        }
        break;

    case 9:
        if (IsChild020DE6F0(o)) {
            if (sub_0201926c(sub_020db448()) - 1 == 0) {
                sub_020dbc10();
                o->state = 11;
            }
        } else if (sub_020de570(GetSys020DE6F0()->sel)[1] == 9) {
            sub_020dbc10();
            o->state = 11;
        }
        break;
    }
}
