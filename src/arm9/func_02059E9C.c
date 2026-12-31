#include "types.h"

/* Places the panels of one status window (index of object a) at x, y. */

typedef union Split32 {
    s32 w;
    struct {
        u16 lo;
        s16 hi;
    } h;
} Split32;

typedef struct Pos02059E9C {
    Split32 x;
    Split32 y;
} Pos02059E9C;

typedef struct Status02059E9C {
    u8 unk0;
    s8 unk1;
    u8 unk2[2];
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8[0x54];
    u8 unk5C[0x28];
    u8 unk84[0xA4];
    u8 unk128[0xA8];
    Pos02059E9C pos[9]; /* 0x1D0 */
    s32 unk218;
    s32 unk21C;
} Status02059E9C; /* size 0x220 */

extern Status02059E9C data_0216FD60[];

u8 func_0205A3F8_b(s32 a);
void func_02058F3C_b(s32 idx, s32 x, s32 y);
void func_02053444(u8 *p, s16 x, s16 y);
void func_020527D8(u8 *p, s32 x, s32 y);

/* The same 18 writes are 0x02059888; the five offset blocks below are also in 0x02059940.
   The five arms per block, also where they are equal, are confirmed by Digimon World DS: the same
   text (there dx is declared before dy) compiles to its version of this function, 0x0207D638. */
static inline void ClearPos(Status02059E9C *st)
{
    /* The y of entries 2 and 3 is never cleared: the ROM stores the y of entry 4 three times (0x02059ECC,
       0x02059ED4, 0x02059EDC, all [r4, #0x1f4]). Kept as in the original, see bugs.md. */
    st->pos[0].x.w = st->pos[0].y.w = 0;
    st->pos[1].x.w = st->pos[1].y.w = 0;
    st->pos[2].x.w = st->pos[4].y.w = 0;
    st->pos[3].x.w = st->pos[4].y.w = 0;
    st->pos[4].x.w = st->pos[4].y.w = 0;
    st->pos[5].x.w = st->pos[5].y.w = 0;
    st->pos[6].x.w = st->pos[6].y.w = 0;
    st->pos[7].x.w = st->pos[7].y.w = 0;
    st->pos[8].x.w = st->pos[8].y.w = 0;
}

static inline void SetHpPos(Status02059E9C *st)
{
    s32 dy;
    s32 dx;

    if (st->unk4 == 1) {
        dx = 16;
        dy = -16;
    } else if (st->unk4 == 2) {
        dx = 16;
        dy = -16;
    } else if (st->unk4 == 3) {
        dx = 16;
        dy = -16;
    } else if (st->unk4 == 4) {
        dx = 16;
        dy = -16;
    } else {
        dx = 16;
        dy = -16;
    }
    st->pos[2].x.h.hi = st->pos[0].x.h.hi + dx;
    st->pos[2].y.h.hi = st->pos[0].y.h.hi + dy;
}

static inline void SetMpPos(Status02059E9C *st)
{
    s32 dy;
    s32 dx;

    if (st->unk4 == 1) {
        dx = 16;
        dy = -8;
    } else if (st->unk4 == 2) {
        dx = 0;
        dy = 0;
    } else if (st->unk4 == 3) {
        dx = 0;
        dy = 0;
    } else if (st->unk4 == 4) {
        dx = 0;
        dy = 0;
    } else {
        dx = 0;
        dy = 0;
    }
    st->pos[4].x.h.hi = st->pos[0].x.h.hi + dx;
    st->pos[4].y.h.hi = st->pos[0].y.h.hi + dy;
}

static inline void SetTypePos(Status02059E9C *st)
{
    s32 dy;
    s32 dx;

    if (st->unk4 == 1) {
        dx = 0;
        dy = -24;
    } else if (st->unk4 == 2) {
        dx = 16;
        dy = -24;
    } else if (st->unk4 == 3) {
        dx = 40;
        dy = -24;
    } else if (st->unk4 == 4) {
        dx = 64;
        dy = -24;
    } else {
        dx = 88;
        dy = -24;
    }
    st->pos[5].x.h.hi = st->pos[0].x.h.hi + dx;
    st->pos[5].y.h.hi = st->pos[0].y.h.hi + dy;
}

static inline void SetIconPos(Status02059E9C *st)
{
    s32 dy;
    s32 dx;

    if (st->unk4 == 1) {
        dx = 16;
        dy = -48;
    } else if (st->unk4 == 2) {
        dx = 32;
        dy = -48;
    } else if (st->unk4 == 3) {
        dx = 56;
        dy = -48;
    } else if (st->unk4 == 4) {
        dx = 80;
        dy = -48;
    } else {
        dx = 104;
        dy = -48;
    }
    st->pos[6].x.h.hi = st->pos[0].x.h.hi + dx;
    st->pos[6].y.h.hi = st->pos[0].y.h.hi + dy;
}

static inline void SetLevelPos(Status02059E9C *st)
{
    s32 dy;
    s32 dx;

    if (st->unk4 == 1) {
        dx = 6;
        dy = -24;
    } else if (st->unk4 == 2) {
        dx = 22;
        dy = -24;
    } else if (st->unk4 == 3) {
        dx = 46;
        dy = -24;
    } else if (st->unk4 == 4) {
        dx = 70;
        dy = -24;
    } else {
        dx = 94;
        dy = -24;
    }
    st->pos[7].x.h.hi = st->pos[0].x.h.hi + dx;
    st->pos[7].y.h.hi = st->pos[0].y.h.hi + dy;
}

void func_arm9_02059E9C(s32 a, s16 x, s16 y)
{
    Status02059E9C *st = &data_0216FD60[func_0205A3F8_b(a)];

    ClearPos(st);

    st->pos[0].x.h.hi = x;
    st->pos[0].y.h.hi = y;
    func_02058F3C_b(st->unk5, st->pos[0].x.h.hi, st->pos[0].y.h.hi);

    SetHpPos(st);
    func_02053444(st->unk84, st->pos[2].x.h.hi, st->pos[2].y.h.hi);

    if (st->unk1 <= 5) {
        SetMpPos(st);
        func_02053444(st->unk128, st->pos[4].x.h.hi, st->pos[4].y.h.hi);
    }

    SetTypePos(st);
    func_02058F3C_b(st->unk6, st->pos[5].x.h.hi, st->pos[5].y.h.hi);

    SetIconPos(st);
    func_02058F3C_b(st->unk7, st->pos[6].x.h.hi, st->pos[6].y.h.hi);

    SetLevelPos(st);
    func_020527D8(st->unk5C, st->pos[7].x.h.hi, st->pos[7].y.h.hi);
}
