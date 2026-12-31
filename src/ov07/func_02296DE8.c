#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x348];
    s32 w348;
} Sub02296DE8;

typedef struct {
    s16 pad0[4];
    s16 h8;
} Id02296DE8;

typedef struct {
    u8 pad0[0x24];
    Sub02296DE8 *sub;
    Id02296DE8 *id;
    u8 pad1[0x50 - 0x2c];
    s32 w50;
} Obj02296DE8;

typedef struct {
    u8 pad0[0x50];
    s32 w50;
    u8 b54;
    u8 b55;
    u8 b56;
    u8 b57;
    u8 b58;
    u8 b59;
    u8 b5a;
} Res02296DE8;

extern s16 g_022A45A8[];

void func_0229A94C(Obj02296DE8 *);
void func_02296F6C(void);
s32 sub_0207a944(u16, s32, s32, s32, u16);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
Res02296DE8 *func_02082478(s32);
void sub_02002860(s32, s32, s32, s32, s32);

void func_ov07_02296DE8(Obj02296DE8 *o)
{
    s32 i;
    s32 k;
    Res02296DE8 *r;

    func_0229A94C(o);
    o->w50 = func_0202A7C4(0x30, o->id->h8, func_02296F6C);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A45A8[k], g_022A45A8[k + 1], g_022A45A8[k + 2], g_022A45A8[k + 3], 0, o->w50);
        i = i + 1;
        k = k + 4;
    } while (i < 8);
    r = func_02082478(o->w50);
    r->w50 = 0;
    r->b54 = 0x10;
    r->b55 = 0;
    r->b56 = 1;
    r->b57 = 0;
    r->b58 = 0;
    r->b59 = 0;
    r->b5a = 1;
    sub_02002860(0x4000050, 8, 0x17, 10, 12);
    o->sub->w348 = sub_0207a944(0x179, 0xb8, 0x98, 12, 0);
}
