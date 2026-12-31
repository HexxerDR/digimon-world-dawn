#include "types.h"
typedef struct {
    u8 pad0[0x7a];
    u16 h7a;
} O020DA208;
extern O020DA208 *sub_0208245c(void);
extern void func_02287B08(O020DA208 *);
extern s32 func_02287D6C(void);
extern void func_02287D18(void);
extern u8 g_arm9_021F81D0[];
void func_arm9_020DA208(void)
{
    O020DA208 *o = sub_0208245c();
    switch (o->h7a) {
    case 0:
        func_02287B08(o);
        o->h7a = 1;
        break;
    case 1:
        if (func_02287D6C() != 0) o->h7a = 2;
        break;
    case 2:
        func_02287D18();
        o->h7a = 3;
        g_arm9_021F81D0[1] = 1;
        break;
    case 3:
        break;
    }
}
