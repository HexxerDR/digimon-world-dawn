#include "types.h"
typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);
    u8 pad14[8];
    s32 w1c;
    s16 h20;
    s16 h22;
} O020D2EE8;
extern u8 *sub_02082320(char *, s32);
extern s32 sub_020824b8(u8 *);
extern void sub_020d3594(void);
extern void sub_020d33fc(void);
extern void sub_020d2f94(O020D2EE8 *);
extern s32 g_arm9_021F8148;
void func_arm9_020D2EE8(s32 a, s16 b, s16 c)
{
    O020D2EE8 *o = (O020D2EE8 *)sub_02082320((char *)sub_020d3594, 0x110);
    o->f10 = sub_020d33fc;
    if (a >= 9) a = 9;
    else if (a <= 0) a = 0;
    o->w1c = a;
    o->h20 = b;
    o->h22 = c;
    sub_020d2f94(o);
    g_arm9_021F8148 = sub_020824b8((u8 *)o);
}
