#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x24];
    u16 h24;
    u16 h26;
    s32 w28;
} O_020E6F90;

extern s32 g_arm9_021FA8D4;
extern void sub_020cf6bc(s32);
extern void sub_0204b934(u8, u16);

void func_arm9_020E6F90(void)
{
    O_020E6F90 *o = (O_020E6F90 *)sub_0208245c();
    if (o->w28 >= 0) {
        sub_020cf6bc(o->w28);
        o->w28 = -1;
    }
    sub_0204b934(3, o->h26);
    sub_0204b934(2, o->h24);
    sub_0202de40();
    g_arm9_021FA8D4 = 0;
}
