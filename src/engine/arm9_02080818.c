/* arm9 0x02080818-0x02080B0C, 12 functions: the keys. From src/arm9/func_<ADDR>.c; 02080A9C, 02080ABC and 02080AFC written
 * from the ROM. Compiler flag: -ipa file.
 * A file of its own: its variables are reached from 0x0218EA20, those of the heaps from 0x0218EA0C. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"

/* state of one key reader */
typedef struct KeyState {
    u16 a;             /* keys held */
    u16 b;             /* pressed now */
    u16 c;             /* let go now */
    u16 d;
    u16 e;
    u16 f;
    u16 g;
    u16 h;             /* keys held before */
    s32 cnt1;
    s32 cnt2;
    s32 cnt3;
    s32 s1;
    s32 state;
    u16 j;
} KeyState;

static u16 sMask_0218EA20;     /* keys left out of the second reader */
static s32 sLock_0218EA24;     /* 1 = the second reader stands still */
static KeyState D_0218EA28;    /* second reader: what the game sees */
static KeyState D_0218EA50;    /* first reader: all keys */

void func_arm9_020808B8(KeyState *s, u16 v);
void func_arm9_02080A64(void);
void func_arm9_02080A80(void);
static inline u16 PadRead_02080828(void)
{
    return (u16)(((*(volatile u16 *)0x4000130 | *(volatile u16 *)0x27fffa8) ^ 0x2fff) & 0x2fff);
}
static inline s32 PadFold_02080828(void)
{
    return (s32)((*(volatile u16 *)0x27fffa8 & 0x8000) >> 15);
}

/* 0x02080818 */
void func_arm9_02080818(void)
{
    func_arm9_02080A64();
    func_arm9_02080A80();
}

/* 0x02080828 */
void func_arm9_02080828(void)
{
    u16 r4;

    r4 = PadRead_02080828();
    if (PadFold_02080828()) {
        r4 = 0;
    }
    func_arm9_020808B8(&D_0218EA50, r4);
    if (sLock_0218EA24 != 0) {
        return;
    }
    func_arm9_020808B8(&D_0218EA28, (u16)(r4 & ~sMask_0218EA20));
}

/* 0x020808B8 */
void func_arm9_020808B8(KeyState *s, u16 v)
{
    s->h = s->a;
    s->a = v;
    s->b = (u16)(~s->h & s->a);
    s->c = (u16)(~s->a & s->h);

    if (s->a != s->h) {
        s->cnt1 = 0;
    } else if (s->cnt1 < 0x10) {
        s->cnt1++;
    }
    s->d = (u16)((s->cnt1 >= 0x10) ? s->a : s->b);

    if (s->a != s->h) {
        s->cnt2 = 0;
    } else if (s->cnt1 >= 0x10) {
        if (s->cnt2 < 0x3c) {
            s->cnt2++;
        }
    }
    s->e = (u16)((s->cnt2 >= 0x3c) ? s->a : 0);

    if (s->a != s->h) {
        s->cnt3 = 0;
    } else if (s->cnt1 >= 0x10) {
        s->cnt3++;
    }
    s->f = (u16)((s->cnt3 >= 4) ? s->a : s->b);
    if (s->cnt3 >= 4) {
        s->cnt3 = 0;
    }

    switch (s->state) {
    case 0:
        if (s->b == 0) {
            return;
        }
        s->j = s->b;
        s->s1 = 0;
        s->state = 1;
        break;
    case 1:
        s->s1++;
        if (s->s1 > 0x14) {
            s->s1 = 0;
            s->state = 0;
        } else if (s->j == s->b) {
            s->g = s->j;
            s->s1 = 0;
            s->state = 2;
        }
        break;
    case 2:
        s->g = 0;
        s->s1 = 0;
        s->state = 0;
        break;
    }
}

/* 0x02080A64 */
void func_arm9_02080A64(void)
{
    sub_02007528(&D_0218EA50, 0, 0x28);
}

/* 0x02080A80 */
void func_arm9_02080A80(void)
{
    sub_02007528(&D_0218EA28, 0, 0x28);
}

/* 0x02080A9C: no C in src, written from the ROM */
void func_arm9_02080A9C(s32 lock)
{
    sLock_0218EA24 = lock;
}

/* 0x02080AAC */
u16 func_arm9_02080AAC(void)
{
    return D_0218EA28.a;
}

/* 0x02080ABC: no C in src, written from the ROM */
u16 func_arm9_02080ABC(void)
{
    return D_0218EA28.b;
}

/* 0x02080ACC */
u16 func_arm9_02080ACC(void)
{
    return D_0218EA28.c;
}

/* 0x02080ADC */
u16 func_arm9_02080ADC(void)
{
    return D_0218EA28.d;
}

/* 0x02080AEC */
u16 func_arm9_02080AEC(void)
{
    return D_0218EA28.f;
}

/* 0x02080AFC: no C in src, written from the ROM */
u16 func_arm9_02080AFC(void)
{
    return D_0218EA28.g;
}
