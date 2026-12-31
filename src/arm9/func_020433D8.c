#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u8 pad0[0x30];
    u16 h30;
    u8 pad32;
} Dst433D8;

typedef struct {
    u8 pad0[0x30];
    u16 h30;
    u8 b32;
    u8 pad33[0x31];
    u16 h64;
} Src433D8;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} Ent433D8;

typedef struct {
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
} Buf433D8;

extern s32 g_arm9_021699FC;
extern Dst433D8 *sub_02082478(s32);
extern Ent433D8 *sub_0204fbdc(u8);
extern void sub_0207ad14(u16);
extern void sub_02050a04(Buf433D8 *, u16, u16);
extern u16 sub_0207aaa8(u16, s16, s16, u16, u16);
extern void sub_0207c078(u16, s16, s32);
extern void sub_0207d298(s32, u16);
extern void sub_0207d358(u16, u16);

void func_arm9_020433D8(Src433D8 *p)
{
    Dst433D8 *t;
    Ent433D8 *e;
    Buf433D8 s;
    u32 idx;
    s16 a;
    s16 b;
    s32 w;
    s16 w2;
    s16 y;
    s16 flag;

    t = sub_02082478(g_arm9_021699FC);
    e = sub_0204fbdc(p->b32);
    if (t->h30 != 0xffff) {
        sub_0207ad14(t->h30);
        t->h30 = 0xffff;
    }
    idx = p->h30;
    if (idx > 0xfff0) {
        return;
    }
    sub_02050a04(&s, idx, p->h64);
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
    t->h30 = sub_0207aaa8(0x15b, y, w2, 0xb, 0);
    sub_0207c078(t->h30, flag, -1);
    sub_0207d298(t->h30, 0);
    sub_0207d358(t->h30, 0x80);
}
