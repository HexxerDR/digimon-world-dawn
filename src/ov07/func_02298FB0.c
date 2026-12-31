#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[8];
    s16 h08;
    s16 h0a;
} In02298FB0;

typedef struct {
    s32 *p0;
} Mid02298FB0;

typedef struct {
    u8 pad0[0x1c4];
    s32 *p1c4;
} Q02298FB0;

typedef struct {
    u8 pad0[0x24];
    Q02298FB0 *p24;
    u8 pad1[0x38 - 0x28];
    In02298FB0 *p38;
    u8 pad2[0x5c - 0x3c];
    s32 w5c;
} Obj02298FB0;

typedef struct {
    u8 pad0[4];
    u16 h4;
} Ent02298FB0;

extern s16 g_022A44C0[];

void func_ov07_02299194(void);
Ent02298FB0 *sub_0205f190(s32, s32);
void sub_0206ebf4(s32, u16);
void func_ov07_02296C54(Obj02298FB0 *);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
void func_0204C8AC(s32, s16, s16);

void func_ov07_02298FB0(Obj02298FB0 *o)
{
    s32 i;
    s32 k;
    Ent02298FB0 *e;

    o->p38->h0a = 0;
    o->p38->h08 = o->p38->h0a;
    o->w5c = func_0202A7C4(0x30, o->p38->h08, func_ov07_02299194);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A44C0[k], g_022A44C0[k + 1], g_022A44C0[k + 2], g_022A44C0[k + 3], 0, o->w5c);
        i = i + 1;
        k = k + 4;
    } while (i < 3);
    func_0204C8AC(o->p38->h08 + 0x37, 1, 8);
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
    func_ov07_02296C54(o);
}
