#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x50];
    u8 b50[4];
    s32 w54;
    u8 pad1[0x6b - 0x58];
    u8 b6b;
    u8 pad6c;
    u8 b6d;
    u8 pad2[0xa4 - 0x6e];
    u16 h[1];
} Sub0229DAE4;

typedef struct {
    u8 pad0[0x30];
    s32 w30;
    u8 pad1[0x4e - 0x34];
    s16 h4e;
    u8 pad2[0x54 - 0x50];
    Sub0229DAE4 *sub;
} Obj0229DAE4;

typedef struct {
    u8 pad0[0x2e];
    u16 h2e;
} Ent0229DAE4;

extern Obj0229DAE4 *g_022A4830[];

Obj0229DAE4 *func_02082478(s32);
s32 func_020824B8(s32);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
void func_0204C8AC(s32, s16, s16);
Ent0229DAE4 *func_02032BA4(s32);
void sub_0206bd38(s32, u16);
void sub_02030d44(s32, u8 *);
u32 func_02080ABC(void);
s32 sub_020801a8(s32, s32, s32, s32);
void sub_0206d49c(s32, u8 *);

void func_ov07_0229DAE4(s32 a, s32 b, s32 c)
{
    Obj0229DAE4 *o;
    s32 f;

    o = func_02082478((s32)g_022A4830[0]);
    func_020824B8(c);
    f = 0;
    sub_0208118c();
    sub_0208119c();
    switch (a) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (o->h4e != a) {
            o->h4e = a;
            f = 1;
        }
        break;
    }
    if (f == 1) {
        func_0204C8AC(0x31, 6, 0);
        func_0204C8AC(o->h4e + 0x31, 1, 8);
        if (o->h4e == 5) {
            sub_0206bd38(0, func_02032BA4(o->sub->w54)->h2e);
        } else {
            sub_02030d44(o->w30, o->sub->b50);
            sub_0206bd38(0, o->sub->h[o->h4e]);
        }
    }
    if ((func_02080ABC() & 0x800) == 0 && sub_020801a8(0xa0, 0x84, 0x4c, 0x10) == 0) {
        return;
    }
    sub_02030d44(o->w30, o->sub->b50);
    o->sub->b6b = 0xff;
    o->sub->b6d = 0xff;
    sub_0206d49c(0, o->sub->b50);
}
