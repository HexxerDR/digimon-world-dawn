#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x20];
    u32 w20;
    u8 pad24[0x34];
    u32 w58;
} O020E478C;

extern void func_02286090(void);
extern void sub_020604e8(void);
extern u32 g_arm9_0212F9E4;
extern s32 g_arm9_021FA8C8;

void func_arm9_020E478C(void)
{
    O020E478C *o = (O020E478C *)sub_0208245c();
    u32 v;

    func_02286090();
    func_arm9_0204F208(2);
    func_arm9_0204F208(0);
    func_arm9_0204F208(4);
    func_arm9_0204F208(5);
    func_arm9_0204F208(1);
    sub_0204f25c(2);
    sub_0204f25c(0);
    sub_0204f25c(4);
    sub_0204f25c(5);
    sub_020604e8();
    v = o->w58;
    o->w20 = v;
    g_arm9_0212F9E4 = v;
    g_arm9_021FA8C8 = 0;
}


