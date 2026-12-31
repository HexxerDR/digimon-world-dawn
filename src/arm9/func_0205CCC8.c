#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[8];
    s32 w8;
    s32 wc;
    s32 w10;
    u8 pad14[0xc];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2c[0xc];
    s32 w38;
    s32 w3c;
    s32 w40;
} G205CCC8;

typedef struct {
    u8 pad0[0x44];
    s32 w44;
    s32 w48;
} O205CCC8;

extern G205CCC8 g_arm9_02170ED8[];
extern s32 g_arm9_0218EA0C[];
extern void sub_0204d444(s32);
extern void sub_0204d430(s32);
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, s32);

static inline void FreeBlk(s32 p)
{
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], p);
}

void func_arm9_0205CCC8(O205CCC8 *o)
{
    s32 p;

    sub_0204d444(o->w44);
    sub_0204d430(o->w48);
    p = g_arm9_02170ED8->w8;
    if (p != 0) {
        FreeBlk(p);
        g_arm9_02170ED8->w8 = 0;
    }
    p = g_arm9_02170ED8->wc;
    if (p != 0) {
        FreeBlk(p);
        g_arm9_02170ED8->wc = 0;
    }
    p = g_arm9_02170ED8->w10;
    if (p != 0) {
        FreeBlk(p);
        g_arm9_02170ED8->w10 = 0;
    }
    p = g_arm9_02170ED8->w38;
    if (p != 0) {
        FreeBlk(p);
        g_arm9_02170ED8->w38 = 0;
    }
    p = g_arm9_02170ED8->w3c;
    if (p != 0) {
        FreeBlk(p);
        g_arm9_02170ED8->w3c = 0;
    }
    p = g_arm9_02170ED8->w40;
    if (p != 0) {
        FreeBlk(p);
        g_arm9_02170ED8->w40 = 0;
    }
    p = g_arm9_02170ED8->w20;
    if (p != 0) {
        FreeBlk(p);
        g_arm9_02170ED8->w20 = 0;
    }
    p = g_arm9_02170ED8->w24;
    if (p != 0) {
        FreeBlk(p);
        g_arm9_02170ED8->w24 = 0;
    }
    p = g_arm9_02170ED8->w28;
    if (p != 0) {
        FreeBlk(p);
        g_arm9_02170ED8->w28 = 0;
    }
}
