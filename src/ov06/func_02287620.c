#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x20]; s32 f20; u8 pad24[0x5c]; s32 f80; } Obj02287620;
typedef struct { s32 a; s32 b; s32 c; } T02287620;
extern s32 sub_0202eafc(s16);
extern void sub_0202ea00(s32);
extern void sub_0202ea98(s32);
extern void sub_02287574(Obj02287620 *);
extern s32 sub_022878a8(Obj02287620 *, T02287620 *);
extern void sub_02286d28(Obj02287620 *);
extern void sub_0228cb8c(void);
extern void sub_0228ce1c(void);
extern s32 sub_022875dc(s32, s32);
extern s32 sub_020cec44(s32);
extern s32 sub_0228cfe8(s32);
extern u16 *sub_020ce9f4(s32);
extern s32 sub_020cec20(s32);
extern void sub_02287c0c(T02287620, s32);
extern void sub_02034470(s32, s32, s16, s32);
extern s32 sub_020cd158(s32);
extern void *sub_02032ae4(s32);
extern void sub_02288574(s32, s32, s32, void *, s32);

void func_ov06_02287620(Obj02287620 *o)
{
    T02287620 t;
    s32 r;
    s32 m;
    s32 h;
    s32 e;
    s32 p;
    if (sub_0202eafc(0xbb8) == 0) {
        return;
    }
    sub_02287574(o);
    if (sub_022878a8(o, &t) == 1) {
        sub_02286d28(o);
        sub_0228cb8c();
        sub_0228ce1c();
        o->f80 = 1;
        sub_0202ea00(0xbbd);
        e = sub_022875dc(o->f20, t.b);
        m = sub_020cec44(t.c);
        e = sub_0228cfe8(e);
        r = (s8)m;
        if (sub_020cec20(*sub_020ce9f4(t.c)) == 5) {
            r = -1;
        }
        sub_02287c0c(t, m);
        sub_02034470(o->f20, t.a, t.c, r);
        h = sub_020cd158(o->f20);
        sub_02288574(h, t.c, m, sub_02032ae4(t.a), e);
    }
    sub_0202ea98(0xbb8);
}
