#include "types.h"

typedef struct {
    u16 f0 : 5;
    u16 f5 : 1;
    u16 f6 : 1;
    u16 f7 : 9;
} Flg020DE010;

typedef struct {
    s32 w0;
    Flg020DE010 fl;
    u8 pad6[0x122e];
    s32 w1234;
} Obj020DE010;

extern Obj020DE010 *g_arm9_021FA884;
extern s32 sub_020a8aa4(s32);
extern void sub_0209d10c(s32);

void func_arm9_020DE010(s32 a)
{
    if (g_arm9_021FA884->fl.f5 == 1) return;
    g_arm9_021FA884->w1234++;
    if (g_arm9_021FA884->w1234 <= 1) {
        if (sub_020a8aa4(a) != 0) return;
    }
    sub_0209d10c(a);
}

