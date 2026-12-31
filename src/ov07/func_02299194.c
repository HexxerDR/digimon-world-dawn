#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[8];
    s16 h08;
} In02299194;

typedef struct {
    u8 pad0[0x1c4];
    s32 *p1c4;
} Q02299194;

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    u8 pad1[0x24 - 0x1e];
    Q02299194 *p24;
    u8 pad2[0x38 - 0x28];
    In02299194 *p38;
} Obj02299194;

typedef struct {
    u8 pad0[4];
    u16 h4;
} Ent02299194;

extern s32 g_022A4828[];

Obj02299194 *func_02082478(s32);
s32 func_020824B8(s32);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
void sub_0204c8ac(s32, s16, s16);
Ent02299194 *sub_0205f190(s32, s32);
void sub_0206ebf4(s32, u16);
u32 func_02080ABC(void);
s32 sub_020801a8(s32, s32, s32, s32);
void sub_0204bfa4(s32);
void sub_020677e0(void);
void sub_02299174(Obj02299194 *);

void func_ov07_02299194(s32 a, s32 b, s32 c)
{
    s32 changed;
    Obj02299194 *o;
    Ent02299194 *e;

    o = func_02082478(g_022A4828[0]);
    changed = 0;
    func_020824B8(c);
    sub_0208118c();
    sub_0208119c();
    switch (a) {
    case 0:
        if (o->p38->h08 != a) {
            o->p38->h08 = a;
            changed = 1;
        }
        break;
    case 1:
        if (o->p38->h08 != a) {
            o->p38->h08 = a;
            changed = 1;
        }
        break;
    case 2:
        if (o->p38->h08 != a) {
            o->p38->h08 = a;
            changed = 1;
        }
        break;
    }
    if (changed == 1) {
        sub_0204c8ac(0x37, 4, 0);
        sub_0204c8ac(o->p38->h08 + 0x37, 1, 8);
        switch (o->p38->h08) {
        case 0:
            e = sub_0205f190(*o->p24->p1c4, 0);
            if (e != 0) {
                sub_0206ebf4(0, e->h4);
            } else {
                sub_0206ebf4(0, 0xffff);
            }
            break;
        case 1:
            e = sub_0205f190(*o->p24->p1c4, 1);
            if (e != 0) {
                sub_0206ebf4(0, e->h4);
            } else {
                sub_0206ebf4(0, 0xffff);
            }
            break;
        case 2:
            e = sub_0205f190(*o->p24->p1c4, 2);
            if (e != 0) {
                sub_0206ebf4(0, e->h4);
            } else {
                sub_0206ebf4(0, 0xffff);
            }
            break;
        }
    }
    if ((func_02080ABC() & 1) || sub_020801a8(0x38, 0xa8, 0x38, 0x10) != 0) {
        sub_0204bfa4(1);
        o->h1c = 0x4dd;
        sub_020677e0();
        sub_02299174(o);
        return;
    }
    if ((func_02080ABC() & 2) || sub_020801a8(0, 0xa8, 0x38, 0x10) != 0) {
        sub_0204bfa4(3);
        o->h1c = 0x2418;
    }
}
