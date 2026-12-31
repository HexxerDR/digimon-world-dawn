#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);
    s32 pad14;
    s32 pad18;
    s32 w1c;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2c;
    s32 w30;
    s16 h34;
    s32 w38;
} O020E7090;

extern void func_arm9_020E750C(void);
extern void func_arm9_020E74B4(void);
extern void sub_020e7414(O020E7090 *);
extern s32 g_arm9_021FA8D8;

void func_arm9_020E7090(s32 a, s32 b)
{
    O020E7090 *o = (O020E7090 *)sub_02082320((char *)func_arm9_020E750C, 0x110);
    o->f10 = func_arm9_020E74B4;
    o->w24 = 0;
    o->w1c = a;
    o->w20 = b;
    o->w28 = 0;
    o->w2c = 0;
    o->w30 = -1;
    o->h34 = 0;
    o->w38 = 0;
    sub_020e7414(o);
    g_arm9_021FA8D8 = sub_020824b8((u8 *)o);
}
