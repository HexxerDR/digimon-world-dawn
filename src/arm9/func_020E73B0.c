#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x34];
    u16 h34;
    u16 pad36;
    s32 w38;
} O020E73B0;

extern O020E73B0 *sub_020e706c(void);
extern void sub_0204b934(u8, u16);
extern void sub_0204a8e0(s32, s32, s32, s32, s32, s32);

void func_arm9_020E73B0(void)
{
    O020E73B0 *o = sub_020e706c();
    if (o == 0) return;
    if (o->w38 != 1) return;
    sub_0204b934(0, o->h34);
    sub_0204a8e0(0, 0, 0, 0x20, 0x18, 0);
    o->w38 = 0;
}
