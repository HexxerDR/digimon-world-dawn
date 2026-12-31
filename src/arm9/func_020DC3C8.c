#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    s32 w4;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 5;
    u8 b9;
    u8 ba;
    u8 padb;
    s32 wc;
    s32 w10;
    s32 w14;
    s32 w18;
} S_020DC3C8;

typedef struct {
    s32 w0;
    S_020DC3C8 *p;
} G_020DC3C8;

extern G_020DC3C8 g_arm9_021FA820;

void func_arm9_020DC3C8(void)
{
    S_020DC3C8 *p = g_arm9_021FA820.p;
    if (p == 0) return;
    p->w0 = 0;
    p->w4 = 0;
    p->f0 = 0;
    p->f1 = 0;
    p->f2 = 0;
    p->f3 = 0;
    p->b9 = 0;
    p->ba = 0;
    p->w14 = 0;
    p->w18 = 0;
}
