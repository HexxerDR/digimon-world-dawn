#include "types.h"
#include "ov07_oc.h"

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
} In022860CC;

typedef struct {
    u8 pad0[0x2c];
    In022860CC *p2c;
    u8 pad1[0x3c - 0x30];
    s32 w3c;
    u8 pad2[0x44 - 0x40];
    s32 w44;
    u8 pad3[0x64 - 0x48];
    s32 w64;
} Obj022860CC;

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    u16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u8 pad0e[2];
    s32 f10;
    s16 f14;
    s16 f16;
} Desc022860CC;

extern s16 g_022A436C[];

void func_ov07_022863D8(void);
s16 sub_0205f5a0(void);
s32 sub_0207a944(u16, s32, s32, s32, u16);
void func_ov07_022867E8(Obj022860CC *);
s32 sub_020774a4(s32, Desc022860CC *);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s32, s32, s32, s32, s32);
void func_0204C8AC(s32, s16, s16);

void func_ov07_022860CC(Obj022860CC *o)
{
    Desc022860CC d;
    In022860CC *p;
    s32 i;
    s32 k;

    o->p2c->h0 = sub_0205f5a0();
    o->p2c->hc = o->p2c->h0;
    o->p2c->h6 = 0;
    if (o->p2c->h0 > 6) {
        o->p2c->hc = 6;
        p = o->p2c;
        p->h6 = p->h0 - 6;
        o->w64 = sub_0207a944(0x15c, 0, 0, 0xc, 0);
        func_ov07_022867E8(o);
        d.f00 = o->p2c->h2;
        d.f02 = 6;
        d.f04 = o->p2c->h0;
        d.f06 = 0xe8;
        d.f08 = 0x28;
        d.f0a = 0x10;
        d.f0c = 0x60;
        d.f10 = o->w64;
        d.f14 = 0;
        d.f16 = -8;
        o->w3c = sub_020774a4(0, &d);
    }
    p = o->p2c;
    if (p->h8 >= p->h0) {
        p->h8 = p->h0 - 1;
    }
    p = o->p2c;
    if (p->h2 > p->h6) {
        p->h2 = p->h6;
    }
    o->w44 = func_0202A7C4(0x30, o->p2c->h8, func_ov07_022863D8);
    i = 0;
    if (o->p2c->hc > 0) {
        k = 0;
        do {
            func_0202B93C(g_022A436C[k], g_022A436C[k + 1], g_022A436C[k + 2], g_022A436C[k + 3], 0, o->w44);
            i++;
            k += 4;
        } while (i < o->p2c->hc);
    }
    if (o->p2c->h0 > 0) {
        func_0204C8AC(o->p2c->h8 + 0x31, 1, 8);
    }
}
