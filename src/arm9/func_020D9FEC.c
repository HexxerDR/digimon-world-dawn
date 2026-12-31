#include "types.h"
typedef struct {
    u8 pad0[0x7a];
    u16 h7a;
} O020D9FEC;
extern O020D9FEC *sub_0208245c(void);
extern void func_02283DE0(O020D9FEC *);
extern s32 func_02283FD4(O020D9FEC *);
extern void func_02283F84(O020D9FEC *);
extern u8 g_arm9_021F81D0[];
void func_arm9_020D9FEC(void)
{
    O020D9FEC *o = sub_0208245c();
    switch (o->h7a) {
    case 0:
        func_02283DE0(o);
        o->h7a = 1;
        break;
    case 1:
        if (func_02283FD4(o) != 0) o->h7a = 2;
        break;
    case 2:
        func_02283F84(o);
        o->h7a = 3;
        g_arm9_021F81D0[1] = 1;
        break;
    case 3:
        break;
    }
}
