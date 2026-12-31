#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad1[0x4c - 0x2c];
    s32 w4c;
    s32 w50;
    u8 b54;
    u8 b55;
    u8 b56;
    u8 b57;
    u8 b58;
} Obj02289130;

extern s32 g_0218EA0C;

void sub_0228eaec(Obj02289130 *);
void sub_02061c88(void);
void sub_020604e8(void);
void sub_02060524(void);
void sub_02289490(Obj02289130 *);
void sub_022898c4(void);
void sub_0228990c(void);

#define FREE_H(f) do { \
    h = o->f; \
    if (h != 0) func_020807CC(); \
    func_020C6D28(g_0218EA0C, h); \
} while (0)

void func_ov07_02289130(Obj02289130 *o)
{
    s32 h;
    sub_020677e0();
    sub_0228eaec(o);
    func_0228CE10((void *)o);
    sub_0207ac0c();
    sub_0207ac30();
    sub_02061c68();
    sub_02061c88();
    sub_020604e8();
    sub_02060524();
    sub_02289490(o);
    sub_022898c4();
    if (o->w4c != -1) {
        func_0202B404(o->w4c);
        o->w4c = -1;
    }
    if (o->w50 != -1) {
        func_0202B404(o->w50);
        o->w50 = -1;
    }
    if (o->b54 != 0xff) {
        func_0204F99C(o->b54);
        o->b54 = 0xff;
    }
    if (o->b55 != 0xff) {
        func_0204F99C(o->b55);
        o->b55 = 0xff;
    }
    if (o->b56 != 0xff) {
        func_0204F99C(o->b56);
        o->b56 = 0xff;
    }
    if (o->b57 != 0xff) {
        func_0204F99C(o->b57);
        o->b57 = 0xff;
    }
    if (o->b58 != 0xff) {
        func_0204F99C(o->b58);
        o->b58 = 0xff;
    }
    FREE_H(w1c);
    FREE_H(w20);
    FREE_H(w24);
    FREE_H(w28);
    sub_0228990c();
    sub_0203d3dc();
}
