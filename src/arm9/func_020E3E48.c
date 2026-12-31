#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
} O_020E3E48;

extern u8 g_arm9_020E3EA0[];
extern s32 g_arm9_021FA8B8[];

void func_arm9_020E3E48(void)
{
    O_020E3E48 *o = (O_020E3E48 *)sub_02082320((char *)g_arm9_020E3EA0, 0x110);
    g_arm9_021FA8B8[2] = sub_020824b8((u8 *)o);
    sub_0202de40();
    sub_0202de5c();
    o->w1c = 0;
}
