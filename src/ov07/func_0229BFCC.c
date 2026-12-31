#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x40];
    s32 w40;
    s32 w44;
} Obj0229BFCC;

extern struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wc;
    s32 w10;
    u8 pad14[0x20 - 0x14];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2c[0x38 - 0x2c];
    s32 w38;
    s32 w3c;
    s32 w40;
} g_022A4830;
extern s32 g_0218EA0C;

#define FREE(f) do { \
    s32 v = g_022A4830.f; \
    if (v != 0) { \
        if (v != 0) func_020807CC(); \
        func_020C6D28(g_0218EA0C, v); \
        g_022A4830.f = 0; \
    } \
} while (0)

void func_ov07_0229BFCC(Obj0229BFCC *o)
{
    func_0204D444(o->w40);
    func_0204D430(o->w44);
    FREE(w8);
    FREE(wc);
    FREE(w10);
    FREE(w38);
    FREE(w3c);
    FREE(w40);
    FREE(w20);
    FREE(w24);
    FREE(w28);
}
