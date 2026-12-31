#include "types.h"
#include "ov07_oc.h"
#include "nitro_hwreg.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 padc[0x18 - 0xc];
    s32 w18;
    s32 w1c;
    s32 w20;
    u8 pad24[0x30 - 0x24];
    s32 w30;
    s32 w34;
    s32 w38;
} In02289490;

typedef struct {
    u8 pad0[0x1c];
    In02289490 *p1c;
    u8 pad1[0x5c - 0x20];
    s32 w5c;
    s32 w60;
} Obj02289490;

extern s32 g_0218EA0C;

#define FREE(f) do { \
    s32 v = o->p1c->f; \
    if (v != 0) { \
        if (v != 0) func_020807CC(); \
        func_020C6D28(g_0218EA0C, v); \
        o->p1c->f = 0; \
    } \
} while (0)

void func_ov07_02289490(Obj02289490 *o)
{
    if (o->w5c != -1) {
        func_0204D444(o->w5c);
    }
    if (o->w60 != -1) {
        func_0204D430(o->w60);
    }
    o->w5c = -1;
    o->w60 = -1;
    FREE(w0);
    FREE(w4);
    FREE(w8);
    FREE(w18);
    FREE(w1c);
    FREE(w20);
    FREE(w30);
    FREE(w34);
    FREE(w38);
    func_022901BC();
    func_0229018C();
    reg_GX_POWCNT |= 0x8000;
}
