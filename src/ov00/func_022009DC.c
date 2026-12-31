#include "types.h"
#include "ov00_t.h"

typedef struct { u16 h0; s16 h2; s16 h4; u16 h6; u8 pad8[6]; s16 he; s16 h10; u16 h12; } Cfg;
typedef struct {
    u16 h0; u16 pad2; s32 w4; u16 h6; u16 pad6b; s32 w8; u16 ha; u16 hc; u16 he;
    u8 pad10[8]; s32 w18; u16 h1a; s32 w1c; u16 h1e;
} Dum2;
typedef struct { u16 id; s16 a; s16 b; s16 c; u16 d; u16 e; u8 f; u8 pad; } Ent14;
extern Cfg *D_0218A86C;
extern u8 D_0218A504[];
extern struct { u8 pad[0x20]; u16 *p0c; u8 pad24[0x10]; u16 *p1c; } D_022172D4;
extern Ent14 *D_0211D54C[];
extern u16 D_0220ABE4[];
extern void sub_02203ee8(u16, s32);
extern void sub_0220112c(void);
extern void sub_02204c34(s32);
extern void sub_02203fb0(s32);
extern void sub_022017b4(void);
extern s32 sub_02060a74(u16, s16, s16, u8);
extern void sub_020640d8(void);
extern s32 sub_02062370(s32);
extern void sub_02062b9c(s32, s16);
extern void sub_02066f54(s32, u16);
extern void sub_02066e84(s32, u16);

#define A16(o) (*(u16 *)(D_0218A504 + (o)))
#define A32(o) (*(s32 *)(D_0218A504 + (o)))

void func_ov00_022009DC(s32 id, u16 x, u16 y)
{
    Cfg *c;
    u16 *q;
    Ent14 *p;
    s32 i;
    s32 h;
    u16 *tp;
    sub_0220112c();
    sub_02204c34(id);
    sub_02203fb0(id);
    c = D_0218A86C;
    A16(0) = id;
    if (c->h6 == 0 && c->h2 == 100 && c->h4 == 100 && D_022172D4.p0c != 0) {
        q = D_022172D4.p0c;
        A16(0xc) = q[0];
        A16(0xe) = q[1];
    } else if (c->h12 == 0 && c->he == 100 && c->h10 == 100 && D_022172D4.p1c != 0) {
        q = D_022172D4.p1c;
        A16(0xc) = q[0];
        A16(0xe) = q[1];
    }
    q = D_022172D4.p0c;
    if (q != 0) {
        A16(0x30) = q[0];
        A16(0x36) = q[1];
    } else {
        A16(0x30) = 0;
        A16(0x36) = 0;
    }
    q = D_022172D4.p1c;
    if (q != 0) {
        A16(0x32) = q[0];
        A16(0x38) = q[1];
    } else {
        A16(0x32) = 0;
        A16(0x38) = 0;
    }
    A32(4) = 0;
    A32(8) = 0;
    A16(6) = x;
    A16(0xa) = y;
    A32(0x18) = 0;
    A32(0x24) = 0;
    A16(0x1a) = x;
    A16(0x26) = y;
    A32(0x1c) = 0;
    A32(0x28) = 0;
    A16(0x1e) = x;
    A16(0x2a) = y;
    sub_022017b4();
    tp = D_0220ABE4 + id * 16;
    for (i = 0; i < 0x10; i++) {
        if (tp[i] != 0xffff) {
            sub_02203ee8(i, tp[i]);
        }
    }
    p = D_0211D54C[id];
    i = 0;
    do {
        s32 r;
        if (p->id == 0xffff) {
            return;
        }
        r = sub_02060a74(p->id, p->a, p->b, p->f);
        sub_020640d8();
        sub_02062b9c(sub_02062370(r), p->c);
        sub_02066f54(r, p->d);
        sub_02066e84(r, p->e);
        i++;
        p++;
    } while (i < 0x10);
}
