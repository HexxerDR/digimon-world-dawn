#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u8 pad0[0x30];
    u16 h30;
    u8 pad32;
} Dst43294;

typedef struct {
    u8 pad0[0x30];
    u16 h30;
    u8 b32;
    u8 pad33[0x31];
    u16 h64;
} Src43294;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} Ent43294;

typedef struct {
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
} Buf43294;

extern s32 g_arm9_021699F0;
extern Dst43294 *sub_02082478(s32);
extern Ent43294 *sub_0204fbdc(u8);
extern void sub_0207ac54(u16);
extern void sub_0205093c(Buf43294 *, u16, u16);
extern u16 sub_0207a944(u16, s16, s16, u16, u16);
extern void sub_0207c034(u16, s16, s32);
extern void sub_0207d260(s32, u16);
extern void sub_0207d320(u16, u16);

void func_arm9_02043294(Src43294 *p)
{
    Dst43294 *t;
    Ent43294 *e;
    Buf43294 s;
    u32 idx;
    s16 a;
    s16 b;
    s32 w;
    s16 w2;
    s16 y;
    s16 flag;

    t = sub_02082478(g_arm9_021699F0);
    e = sub_0204fbdc(p->b32);
    if (t->h30 != 0xffff) {
        sub_0207ac54(t->h30);
        t->h30 = 0xffff;
    }
    idx = p->h30;
    if (idx > 0xfff0) {
        return;
    }
    sub_0205093c(&s, idx, p->h64);
    a = s.h6 << 3;
    b = s.h4 << 3;
    w = e->h10;
    if (s.ha < a) {
        flag = 0;
    } else {
        w += 6;
        flag = 1;
    }
    w2 = w << 3;
    if (s.h8 - b < 0x40) {
        y = e->he * 8 + 0x29;
    } else if (s.h8 - b > 0x77) {
        y = e->he * 8 + 0x6f;
    } else {
        y = s.h8 - 8;
    }
    t->h30 = sub_0207a944(0x15b, y, w2, 0xb, 0);
    sub_0207c034(t->h30, flag, -1);
    sub_0207d260(t->h30, 0);
    sub_0207d320(t->h30, 0x80);
}
