#include "types.h"

/* Task callback registered by 0x022978F0 (ov07 twin of arm9 0x0205DBC4). */

/* one position block: angle a (s16) wrapped to 0..255, writes two halfwords of the sub_0207c2f4(K) record */
#define POSBLK(K) do { \
    if (a < 0) a += 0xff; \
    a %= 0x100; \
    pb = sub_0207c2f4(K); \
    pb->h2 = o->b57 * g_02100B08[a] / 0x100 + 0xc4; \
    pb->h6 = o->b57 * g_02100D08[a] / 0x100 + 0x3c; \
} while (0)

/* the five-block chain shared by states 1 and 0x15 */
#define POS_CHAIN(X0) do { \
    a = (X0); \
    POSBLK(p5->p24->w324[0]); \
    a += 0x33; \
    POSBLK(p5->p24->w324[1]); \
    a += 0x33; \
    POSBLK(p5->p24->w324[2]); \
    a += 0x33; \
    POSBLK(p5->p24->w324[3]); \
    a += 0x33; \
    POSBLK(p5->p24->w324[4]); \
} while (0)

typedef struct {
    u8 pad0[0x1f0];
    u8 a1f0[0x324 - 0x1f0];
    s32 w324[5];
} In02297C24;

typedef struct {
    u8 pad0[8];
    s16 h8;
} Mid02297C24;

typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
    u8 pad1e[0x24 - 0x1e];
    In02297C24 *p24;
    u8 pad28[0x2c - 0x28];
    Mid02297C24 *p2c;
    u8 pad30[0x54 - 0x30];
    s32 w54;
    u8 pad58[0x90 - 0x58];
    s16 h90;
} P02297C24;

typedef struct {
    u8 pad0[0x50];
    u8 b50;
    u8 b51;
    u8 b52;
    u8 b53;
    u8 b54;
    u8 b55;
    u8 b56;
    u8 b57;
    u8 pad58[0x5c - 0x58];
    u8 b5c;
} O02297C24;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
} PosR02297C24;

extern s32 g_022A4828[];
extern const s16 g_02100B08[];
extern const s16 g_02100D08[];

P02297C24 *sub_02082478(s32);
s32 sub_020824b8(O02297C24 *);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
PosR02297C24 *sub_0207c2f4(s32);
void sub_0207c284(s32, s32);
void sub_0207c034(s32, s16, s32);
void sub_0207d320(s32, u16);
void sub_020673dc(u16, u8 *, s32, s32, s32, s32);
void sub_0202b7fc(s32, s32);
void sub_02297bc0(P02297C24 *);
s32 sub_020801a8(s32, s32, s32, s32);
s32 sub_0202b828(s32);
u32 sub_02080abc(void);
s32 sub_0208113c(void);
void sub_0204bfa4(s32);

void func_ov07_02297C24(s32 a0, s32 a1, O02297C24 *o)
{
    s32 t4;
    P02297C24 *p5;
    PosR02297C24 *pb;
    s32 st;
    s32 i;
    s16 a;
    s32 v;
    s32 old;

    (void)a1;
    p5 = sub_02082478(g_022A4828[0]);
    t4 = sub_020824b8(o);
    sub_0208118c();
    sub_0208119c();

    st = o->b50;
    switch (st) {
    case 0:
        goto L_a8;
    case 1:
        goto L_cc;
    case 2:
        goto L_3dc;
    case 0xa:
        goto L_7ec;
    case 0x14:
        goto L_4d0;
    case 0x15:
        goto L_4f4;
    case 0x16:
        goto L_7dc;
    default:
        return;
    }

L_a8:
    o->b56 = 0x22;
    o->b57 = 0xff;
    o->b50 = o->b50 + 1;
    return;

L_cc:
    i = 0;
    do {
        sub_0207c284(p5->p24->w324[i], 0x10);
        i++;
    } while (i < 5);
    v = o->b56 + 4;
    if ((s16)v < 0xff) {
        o->b56 = (u8)v;
    } else {
        o->b56 = 0xff;
        o->b50 = o->b50 + 1;
    }
    o->b57 = o->b57 - 4;
    if (o->b57 <= 0x22) {
        o->b57 = 0x22;
    }
    POS_CHAIN((s16)(o->b56 - 0x40));
    return;

L_3dc:
    switch (p5->p2c->h8) {
    case 0:
        sub_0207c034(p5->p24->w324[0], 1, -1);
        break;
    case 1:
        sub_0207c034(p5->p24->w324[1], 7, -1);
        break;
    case 2:
        sub_0207c034(p5->p24->w324[2], 0xd, -1);
        break;
    case 3:
        sub_0207c034(p5->p24->w324[3], 0xa, -1);
        break;
    case 4:
        sub_0207c034(p5->p24->w324[4], 4, -1);
        break;
    }
    sub_020673dc((u16)(p5->p2c->h8 + 6), p5->p24->a1f0, 2, 0, 2, 0);
    sub_0202b7fc(p5->p2c->h8, p5->w54);
    p5->h90 = 0;
    o->b50 = 0xa;
    return;

L_4d0:
    o->b56 = 0xff;
    o->b57 = 0x22;
    o->b50 = o->b50 + 1;
    return;

L_4f4:
    o->b56 = o->b56 - 8;
    if (o->b56 > 0x22) {
        goto L_520;
    }
    o->b56 = 0x22;
    o->b50 = o->b50 + 1;

L_520:
    v = o->b57 + 8;
    if ((s16)v >= 0xff) {
        o->b57 = 0xff;
    } else {
        o->b57 = (u8)v;
    }
    POS_CHAIN((s16)(o->b56 - 0x40));
    return;

L_7dc:
    sub_02297bc0(p5);
    return;

L_7ec:
    if (p5->h90 == 0) {
        p5->h90 = 1;
        o->b5c = 1;
    }
    switch (a0) {
    case 0:
        if (p5->p2c->h8 == a0) break;
        sub_0204bfa4(0);
        p5->p2c->h8 = a0;
        o->b5c = 1;
        break;
    case 1:
        if (p5->p2c->h8 == a0) break;
        sub_0204bfa4(0);
        p5->p2c->h8 = a0;
        o->b5c = 1;
        break;
    case 2:
        if (p5->p2c->h8 == a0) break;
        sub_0204bfa4(0);
        p5->p2c->h8 = a0;
        o->b5c = 1;
        break;
    case 3:
        if (p5->p2c->h8 == a0) break;
        sub_0204bfa4(0);
        p5->p2c->h8 = a0;
        o->b5c = 1;
        break;
    case 4:
        if (p5->p2c->h8 == a0) break;
        sub_0204bfa4(0);
        p5->p2c->h8 = a0;
        o->b5c = 1;
        break;
    }
    if (o->b5c != 1) {
        goto L_c3c;
    }
    o->b5c = 0;
    sub_020673dc((u16)(p5->p2c->h8 + 6), p5->p24->a1f0, 2, 0, 2, 0);
    sub_0207c034(p5->p24->w324[0], 0, -1);
    sub_0207c034(p5->p24->w324[1], 6, -1);
    sub_0207c034(p5->p24->w324[2], 0xc, -1);
    sub_0207c034(p5->p24->w324[3], 9, -1);
    sub_0207c034(p5->p24->w324[4], 3, -1);
    switch (p5->p2c->h8) {
    case 0:
        sub_0207c034(p5->p24->w324[0], 1, -1);
        old = o->b51;
        if (o->b52 < old) o->b52 = o->b52 + 1;
        if (o->b53 < old) o->b53 = o->b53 + 1;
        if (o->b54 < old) o->b54 = o->b54 + 1;
        if (o->b55 < old) o->b55 = o->b55 + 1;
        o->b51 = 0;
        break;
    case 1:
        sub_0207c034(p5->p24->w324[1], 7, -1);
        old = o->b52;
        if (o->b51 < old) o->b51 = o->b51 + 1;
        if (o->b53 < old) o->b53 = o->b53 + 1;
        if (o->b54 < old) o->b54 = o->b54 + 1;
        if (o->b55 < old) o->b55 = o->b55 + 1;
        o->b52 = 0;
        break;
    case 2:
        sub_0207c034(p5->p24->w324[2], 0xd, -1);
        old = o->b53;
        if (o->b51 < old) o->b51 = o->b51 + 1;
        if (o->b52 < old) o->b52 = o->b52 + 1;
        if (o->b54 < old) o->b54 = o->b54 + 1;
        if (o->b55 < old) o->b55 = o->b55 + 1;
        o->b53 = 0;
        break;
    case 3:
        sub_0207c034(p5->p24->w324[3], 0xa, -1);
        old = o->b54;
        if (o->b51 < old) o->b51 = o->b51 + 1;
        if (o->b52 < old) o->b52 = o->b52 + 1;
        if (o->b53 < old) o->b53 = o->b53 + 1;
        if (o->b55 < old) o->b55 = o->b55 + 1;
        o->b54 = 0;
        break;
    case 4:
        sub_0207c034(p5->p24->w324[4], 4, -1);
        old = o->b55;
        if (o->b51 < old) o->b51 = o->b51 + 1;
        if (o->b52 < old) o->b52 = o->b52 + 1;
        if (o->b53 < old) o->b53 = o->b53 + 1;
        if (o->b54 < old) o->b54 = o->b54 + 1;
        o->b55 = 0;
        break;
    }
    sub_0207d320(p5->p24->w324[0], (u16)(o->b51 + 0x40));
    sub_0207d320(p5->p24->w324[1], (u16)(o->b52 + 0x40));
    sub_0207d320(p5->p24->w324[2], (u16)(o->b53 + 0x40));
    sub_0207d320(p5->p24->w324[3], (u16)(o->b54 + 0x40));
    sub_0207d320(p5->p24->w324[4], (u16)(o->b55 + 0x40));

L_c3c:
    if (sub_02080abc() & 1) {
        if (sub_0208113c() == 0) {
            goto L_c80;
        }
    }
    if (sub_0202b828(t4) != 0) {
        goto L_c80;
    }
    if (sub_020801a8(0x38, 0xa8, 0x38, 0x10) == 0) {
        goto L_c98;
    }

L_c80:
    sub_0204bfa4(1);
    p5->h1c = 0x456;
    return;

L_c98:
    if (sub_02080abc() & 2) {
        goto L_cc4;
    }
    if (sub_020801a8(0, 0xa8, 0x38, 0x10) == 0) {
        return;
    }

L_cc4:
    sub_0204bfa4(3);
    p5->h1c = 0x2396;
}
