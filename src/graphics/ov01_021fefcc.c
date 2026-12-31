/* Overlay 1, third file, made from src\ov01\func_<ADDR>.c: 23 functions 0x021FEFCC-0x02200030. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/heap.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/ov01.h"
#include "shared/arm9_args.h"

/* One slot of the two 16-slot sprite lists. */
typedef struct {
    s16 x;
    s16 y;
    u32 flags;
    s32 slot;
    s32 sprite;
} ListSlot;
/* The pointer to the task of 021FFF2C is the second word of 02227C14. */
typedef struct {
    u32 w0;
    void *task;
} Ov01G7C14;
/* The script / map screen state at 02227BF4. */
typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    void *fc;     /* task of 021FFAF8, or 0 */
    void *file;   /* 0x10: loaded text file */
    u8 *script;   /* 0x14 */
    void *task;   /* 0x18: task of 021FF1A0, or 0 */
    s32 id;       /* 0x1c: its task id */
} Ov01G7BF4;
/* Task object of 021FF1D0. */
typedef struct {
    u8 pad0[0x1c];
    s16 *w1c;
    u8 pad20[2];
    s16 h22;
    s16 h24;
} Scr021FF1D0;
void func_ov01_021FF020(void);
void func_ov01_021FF118(void *a, u16 b);
void func_ov01_021FF184(void);
void func_ov01_021FF1A0(void);
s32 func_ov01_021FF1D0(void);
void func_ov01_021FFA8C(u16 a, u16 b, s32 c);
void func_ov01_021FFAF8(void);
void func_ov01_021FFB80(void);
u8 func_ov01_021FFB94(void);
void func_ov01_021FFC78(u16 kind, u16 palette, s16 x, s16 y, u16 seq, u32 index);
void func_ov01_021FFD5C(u16 kind, u16 palette, s16 x, s16 y, u16 seq, u32 index);
void func_ov01_021FFE40(s32 i);
void func_ov01_021FFEA0(s32 i);
void func_ov01_021FFF00(void);
void func_ov01_021FFF20(void);
void func_ov01_021FFF2C(void);
u8 func_ov01_021FFFE8(u32 idx);

/* .data 0x02207524 */
char DAT_02207524[4] = "%dd";
char DAT_02207528[0x18] = "/dat/wz/";

/* .bss. The two sprite lists, 16 slots of 0x10 bytes. */
ListSlot DAT_02227D1C[16];
ListSlot DAT_02227C1C[16];
Ov01G7C14 DAT_02227C14;
Ov01G7BF4 DAT_02227BF4;
/* 0x021FEFCC */
void func_ov01_021FEFCC(void)
{
    if (sub_0207d864(8) != 0) {
        return;
    }
    sub_0207d83c(8);
    DAT_02227BF4.id = 0xFFFFFFFF;
    DAT_02227BF4.task = 0;
    DAT_02227BF4.file = 0;
    DAT_02227BF4.fc = 0;
    DAT_02227BF4.h6 = 0;
    DAT_02227BF4.h4 = 0;
    DAT_02227BF4.h8 = 0;
    DAT_02227BF4.h2 = 0;
    DAT_02227BF4.h0 = 0;
}

/* 0x021FF020 */
void func_ov01_021FF020(void)
{
    void *v;
    DAT_02227BF4.id = 0xFFFFFFFF;
    DAT_02227BF4.task = 0;
    v = DAT_02227BF4.file;
    if (v != 0) {
        HeapFree(v);
        DAT_02227BF4.file = 0;
    }
    sub_0207d850(8);
}

/* 0x021FF07C */
void func_ov01_021FF07C(u16 param_1)
{
    char auStack_18[0xc];
    char auStack_58[0x40];
    u8 *iVar2;
    u8 *iVar3;

    func_ov01_021FEFCC();
    sub_02004934(auStack_18, DAT_02207524, param_1 / 100);
    sub_0207df58(auStack_58, DAT_02207528, auStack_18);
    iVar2 = sub_0207dbfc(auStack_58);
    iVar3 = iVar2 + *(s32 *)(iVar2 + (param_1 % 100) * 4);
    DAT_02227BF4.script = iVar3;
    DAT_02227BF4.file = iVar2;
    func_ov01_021FF118(iVar3, 0xffff);
}

/* 0x021FF118 */
void func_ov01_021FF118(void *a, u16 b)
{
    u8 *p;
    u32 v;
    if (DAT_02227BF4.task != 0) {
        return;
    }
    p = sub_02082320(func_ov01_021FF1A0, 0x123);
    v = sub_020824b8(p);
    DAT_02227BF4.id = v;
    DAT_02227BF4.task = p;
    *(void **)(p + 0x1C) = a;
    *(u16 *)(p + 0x20) = b;
    *(u16 *)(p + 0x22) = 0;
    *(u16 *)(p + 0x24) = 0;
    *(u32 *)(p + 0x10) = (u32)func_ov01_021FF020;
}

/* 0x021FF184 */
void func_ov01_021FF184(void)
{
    sub_020823d8(sub_02082478(DAT_02227BF4.id));
}

/* 0x021FF1A0 */
void func_ov01_021FF1A0(void)
{
    u8 *p = sub_0208245c();
    s32 r;
    if (*(u16 *)(p + 0x20) <= *(s16 *)(p + 0x22)) {
        func_ov01_021FF184();
        return;
    }
    do {
        r = func_ov01_021FF1D0();
    } while (r == 0);
}

/* 0x021FF1D0 */
s32 func_ov01_021FF1D0(void)
{
    Scr021FF1D0 *s;
    s32 t;
    u32 w;
    s32 n;

    s = sub_0208245c();

    switch (s->w1c[s->h22]) {
    case 0:
        func_ov01_021FAC48((u16)s->w1c[s->h22 + 1], (u16)s->w1c[s->h22 + 2], (u16)s->w1c[s->h22 + 3]);
        s->h22 += 4;
        return 0;

    case 1:
        func_ov01_021FAC98((u16)s->w1c[s->h22 + 1], (u16)s->w1c[s->h22 + 2], (u16)s->w1c[s->h22 + 3]);
        s->h22 += 4;
        return 0;

    case 2:
        func_ov01_021FACE8((u16)s->w1c[s->h22 + 1]);
        s->h22 += 2;
        return 0;

    case 3:
        func_ov01_021FAD2C((u16)s->w1c[s->h22 + 1]);
        s->h22 += 2;
        return 0;

    case 4:
        func_ov01_021FB6F8((u16)s->w1c[s->h22 + 1], (u16)s->w1c[s->h22 + 2], (u16)s->w1c[s->h22 + 3], (u16)s->w1c[s->h22 + 4], (u16)s->w1c[s->h22 + 5], (u16)s->w1c[s->h22 + 6]);
        s->h22 += 7;
        return 0;

    case 5:
        func_ov01_021FB938((u16)s->w1c[s->h22 + 1], (u16)s->w1c[s->h22 + 2], (u16)s->w1c[s->h22 + 3], (u16)s->w1c[s->h22 + 4], (u16)s->w1c[s->h22 + 5], (u16)s->w1c[s->h22 + 6]);
        s->h22 += 7;
        return 0;

    case 6:
        func_ov01_021FFC78((u16)s->w1c[s->h22 + 1], (u16)s->w1c[s->h22 + 2], (u16)s->w1c[s->h22 + 3], (u16)s->w1c[s->h22 + 4], (u16)s->w1c[s->h22 + 5], (u16)s->w1c[s->h22 + 6]);
        s->h22 += 7;
        return 0;

    case 7:
        func_ov01_021FFD5C((u16)s->w1c[s->h22 + 1], (u16)s->w1c[s->h22 + 2], (u16)s->w1c[s->h22 + 3], (u16)s->w1c[s->h22 + 4], (u16)s->w1c[s->h22 + 5], (u16)s->w1c[s->h22 + 6]);
        s->h22 += 7;
        return 0;

    case 8:
        t = func_ov01_021FC204(s->w1c[s->h22 + 1]);
        if (t != 0) {
            s->h22 += 2;
        }
        return 1;

    case 9:
        t = func_ov01_021FC238(s->w1c[s->h22 + 1]);
        if (t != 0) {
            s->h22 += 2;
        }
        return 1;

    case 10:
        t = func_ov01_021FFFE8(s->w1c[s->h22 + 1]);
        if (t != 0) {
            s->h22 += 2;
        }
        return 1;

    case 11:
        s->h24++;
        if (s->h24 > s->w1c[s->h22 + 1]) {
            s->h22 += 2;
            s->h24 = 0;
        }
        return 1;

    case 12:
        sub_0204c8ac(0, 0x80, s->w1c[s->h22 + 1]);
        sub_0204c1fc();
        DAT_02227BF4.h6 = s->w1c[s->h22 + 1];
        s->h22 += 2;
        return 1;

    case 13:
        func_ov01_021FFA8C(0, 0x80, s->w1c[s->h22 + 1]);
        s->h22 += 2;
        return 1;

    case 14:
        t = func_ov01_021FFB94();
        if (t != 0) {
            s->h22++;
        }
        return 1;

    case 15:
        sub_0204becc(s->w1c[s->h22 + 1]);
        s->h22 += 2;
        return 0;

    case 16:
        sub_0204bf00();
        s->h22++;
        return 0;

    case 17:
        sub_0204bfa4(s->w1c[s->h22 + 1]);
        s->h22 += 2;
        return 0;

    case 18:
        sub_0204bfc4();
        s->h22++;
        return 0;

    case 19:
        func_ov01_021FC280();
        s->h22++;
        return 0;

    case 20:
        func_ov01_021FC294();
        s->h22++;
        return 0;

    case 21:
        DAT_02227BF4.h4 = s->w1c[s->h22 + 1];
        DAT_02227BF4.h8 = s->w1c[s->h22 + 2];
        sub_0204b62c(0, DAT_02227BF4.h4, DAT_02227BF4.h8);
        s->h22 += 3;
        return 1;

    case 22:
        DAT_02227BF4.h2 = s->w1c[s->h22 + 1];
        DAT_02227BF4.h0 = s->w1c[s->h22 + 2];
        sub_0204b64c(0, DAT_02227BF4.h4, DAT_02227BF4.h8);
        s->h22 += 3;
        return 1;

    case 23:
        DAT_02227BF4.h4 -= s->w1c[s->h22 + 1];
        DAT_02227BF4.h8 -= s->w1c[s->h22 + 2];
        sub_0204b62c(0, DAT_02227BF4.h4, DAT_02227BF4.h8);
        s->h22 += 3;
        return 1;

    case 24:
        DAT_02227BF4.h2 -= s->w1c[s->h22 + 1];
        DAT_02227BF4.h0 -= s->w1c[s->h22 + 2];
        sub_0204b64c(0, DAT_02227BF4.h2, DAT_02227BF4.h0);
        s->h22 += 3;
        return 1;

    case 25:
        DAT_02227BF4.h4 = 0;
        DAT_02227BF4.h8 = 0;
        sub_0204b62c(0, 0, 0);
        s->h22++;
        return 0;

    case 26:
        DAT_02227BF4.h2 = 0;
        DAT_02227BF4.h0 = 0;
        sub_0204b62c(0, 0, 0);
        s->h22++;
        return 0;

    case 27:
        s->h24++;
        if (s->h24 > 1) {
            func_ov01_021FC280();
            s->h24 = 0;
            s->h22++;
            func_ov01_021FF184();
        }
        return 1;

    case 28:
        w = s->w1c[s->h22 + 1] | (s->w1c[s->h22 + 2] << 16);
        s->h22 += (w >> 1) + 1;
        return 0;

    case 29:
        s->h22++;
        return 0;

    case 30:
        if ((u16)s->w1c[s->h22 + 2] != 0) {
            t = (sub_0202eafc(s->w1c[s->h22 + 1]) != 0);
        } else {
            if (sub_0202eafc(s->w1c[s->h22 + 1]) != 0) {
                t = 0;
            } else {
                t = 1;
            }
        }
        if (t != 0) {
            n = 5;
        } else {
            w = s->w1c[s->h22 + 3] | (s->w1c[s->h22 + 4] << 16);
            n = (w >> 1) + 3;
        }
        s->h22 += n;
        return 0;

    default:
        return 0;
    }
}

/* 0x021FFA6C */
u8 func_ov01_021FFA6C(void)
{
    return DAT_02227BF4.task == 0;
}

/* 0x021FFA8C */
void func_ov01_021FFA8C(u16 a, u16 b, s32 c)
{
    u8 *p;
    s32 t;
    if (DAT_02227BF4.fc != 0) {
        return;
    }
    p = sub_02082320(func_ov01_021FFAF8, 0x123);
    DAT_02227BF4.fc = p;
    *(s16 *)(p + 0x1C) = c;
    *(u16 *)(p + 0x20) = a;
    *(u16 *)(p + 0x22) = b;
    t = (c < 0) ? -1 : 1;
    *(s16 *)(p + 0x1E) = t;
    *(u32 *)(p + 0x10) = (u32)func_ov01_021FFB80;
}

/* 0x021FFAF8 */
void func_ov01_021FFAF8(void)
{
    u8 *p;
    s16 v;
    s16 lim;

    p = sub_0208245c();
    DAT_02227BF4.h6 = DAT_02227BF4.h6 + *(s16 *)(p + 0x1e);
    lim = *(s16 *)(p + 0x1c);
    v = DAT_02227BF4.h6;
    if ((v < lim && *(s16 *)(p + 0x1e) < 0) || (v > lim && *(s16 *)(p + 0x1e) > 0)) {
        DAT_02227BF4.h6 = lim;
        sub_0204c8ac(*(s16 *)(p + 0x20), *(s16 *)(p + 0x22), lim);
        sub_0204c1fc();
        sub_020823d8(p);
        return;
    }
    sub_0204c8ac(*(s16 *)(p + 0x20), *(s16 *)(p + 0x22), v);
    sub_0204c1fc();
}

/* 0x021FFB80 */
void func_ov01_021FFB80(void)
{
    DAT_02227BF4.fc = 0;
}

/* 0x021FFB94 */
u8 func_ov01_021FFB94(void)
{
    return DAT_02227BF4.fc == 0;
}

/* 0x021FFBB4 */
void func_ov01_021FFBB4(void)
{
    __builtin__clear(DAT_02227D1C, sizeof(DAT_02227D1C));
    __builtin__clear(DAT_02227C1C, sizeof(DAT_02227C1C));
    DAT_02227C14.task = 0;
    DAT_02227C14.w0 = 0;
}

/* 0x021FFC28 */
void func_ov01_021FFC28(void)
{
    u8 *p;
    func_ov01_021FFBB4();
    p = sub_02082320(func_ov01_021FFF2C, 0x123);
    DAT_02227C14.task = p;
    *(u32 *)(p + 0x10) = (u32)func_ov01_021FFF20;
}

/* 0x021FFC60 */
void func_ov01_021FFC60(void)
{
    sub_020823d8(DAT_02227C14.task);
}

/* 0x021FFC78 */
void func_ov01_021FFC78(u16 kind, u16 palette, s16 x, s16 y, u16 seq, u32 index)
{
    ListSlot *slot;

    if (index >= 16) {
        return;
    }
    if (DAT_02227D1C[index].flags & 1) {
        func_ov01_021FFE40(index);
    }
    slot = &DAT_02227D1C[index];
    slot->sprite = sub_0207a944(kind, x, y, palette, 0);
    slot->flags |= 1;
    slot->slot = index;
    slot->x = x;
    slot->y = y;
    sub_0207c134(slot->sprite, seq);
    sub_0207c37c(slot->sprite, slot->x + (DAT_02207540 ? 0 : DAT_02207544 * 8),
                 slot->y + (DAT_02207540 ? 0 : DAT_02207542 * 8));
}

/* 0x021FFD5C */
void func_ov01_021FFD5C(u16 kind, u16 palette, s16 x, s16 y, u16 seq, u32 index)
{
    ListSlot *slot;

    if (index >= 16) {
        return;
    }
    if (DAT_02227C1C[index].flags & 1) {
        func_ov01_021FFEA0(index);
    }
    slot = &DAT_02227C1C[index];
    slot->sprite = sub_0207aaa8(kind, x, y, palette, 0);
    slot->flags |= 1;
    slot->slot = index;
    slot->x = x;
    slot->y = y;
    sub_0207c174(slot->sprite, seq);
    sub_0207c3c8(slot->sprite, slot->x + (DAT_02207540 ? 0 : DAT_02207544 * 8),
                 slot->y + (DAT_02207540 ? 0 : DAT_02207542 * 8));
}

/* 0x021FFE40 */
void func_ov01_021FFE40(s32 i)
{
    if ((DAT_02227D1C[i].flags & 1) == 0) {
        return;
    }
    sub_0207ac54(DAT_02227D1C[i].sprite);
    __builtin__clear(&DAT_02227D1C[i], sizeof(ListSlot));
}

/* 0x021FFEA0 */
void func_ov01_021FFEA0(s32 i)
{
    if ((DAT_02227C1C[i].flags & 1) == 0) {
        return;
    }
    sub_0207ad14(DAT_02227C1C[i].sprite);
    __builtin__clear(&DAT_02227C1C[i], sizeof(ListSlot));
}

/* 0x021FFF00 */
void func_ov01_021FFF00(void)
{
    s32 i;
    for (i = 0; i < 0x10; i++) {
        func_ov01_021FFE40(i);
    }
}

/* 0x021FFF20 */
void func_ov01_021FFF20(void)
{
    func_ov01_021FFF00();
}

/* 0x021FFF2C */
void func_ov01_021FFF2C(void)
{
    s32 cVar1;
    s32 ix;
    s32 iy;
    u8 *pcVar2;
    s16 *psVar3;
    s16 *psVar4;
    s32 iVar7;
    ListSlot *psVar8;

    iVar7 = 0;
    psVar8 = DAT_02227D1C;
    pcVar2 = &DAT_02207540;
    psVar3 = &DAT_02207542;
    psVar4 = &DAT_02207544;
    do {
        if ((psVar8->flags & 1) != 0) {
            if ((psVar8->flags & 0x10000000) != 0) {
                func_ov01_021FFE40(psVar8->slot);
            } else if (sub_0207d390(psVar8->sprite) != 0) {
                func_ov01_021FFE40(psVar8->slot);
            } else {
                cVar1 = DAT_02207540;
                ix = (cVar1 != 0) ? 0 : (DAT_02207542 << 3);
                iy = (cVar1 != 0) ? 0 : (DAT_02207544 << 3);
                sub_0207c37c(psVar8->sprite, psVar8->x + iy, psVar8->y + ix);
            }
        }
        iVar7 = iVar7 + 1;
        psVar8 = psVar8 + 1;
    } while (iVar7 < 0x10);
}

/* 0x021FFFE8 */
u8 func_ov01_021FFFE8(u32 idx)
{
    ListSlot *b;

    if (idx >= 0x10) {
        return 1;
    }
    b = DAT_02227D1C + idx;
    if ((b->flags & 1) == 0) {
        return 1;
    }
    return sub_0207d390(b->sprite) != 0;
}
