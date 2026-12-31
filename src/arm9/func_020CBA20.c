#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0xd7];
    u8 bd7;
    u8 bd8;
} O020CBA20;

extern void sub_0207d820(void);
extern s32 sub_022a4ca0_r(void);

void func_arm9_020CBA20(O020CBA20 *o)
{
    if (o->bd7 == 0) {
        sub_0202a610(3);
        o->bd7++;
        func_arm9_0204BECC(0x1f);
        sub_0207d820();
    } else if (o->bd7 == 1) {
        if (sub_022a4ca0_r() != 0) {
            o->bd7++;
        }
    } else if (o->bd7 == 2) {
        sub_0202a610(6);
        o->bd7 = 0;
        o->bd8 = 0;
    }
}
