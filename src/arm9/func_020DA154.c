#include "types.h"
typedef struct {
    u8 pad0[0x7a];
    u16 h7a;
} O020DA154;
extern O020DA154 *sub_0208245c(void);
extern void func_022864A4(O020DA154 *);
extern s32 func_022866FC(void);
extern void func_022866AC(void);
extern u8 g_arm9_021F81D0[];
void func_arm9_020DA154(void)
{
    O020DA154 *o = sub_0208245c();
    switch (o->h7a) {
    case 0:
        func_022864A4(o);
        o->h7a = 1;
        break;
    case 1:
        if (func_022866FC() != 0) o->h7a = 2;
        break;
    case 2:
        func_022866AC();
        o->h7a = 3;
        g_arm9_021F81D0[1] = 1;
        break;
    case 3:
        break;
    }
}
