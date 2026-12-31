#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x1c];
    u32 w1c;
    u8 pad20[0x10];
    s32 w30;
} O_020D8ECC;

extern s32 g_arm9_021F8188[];
extern O_020D8ECC *sub_020d8db8(void);
extern void sub_020d0f7c(s32, s32);
extern void sub_020823e8(s32);

void func_arm9_020D8ECC(void)
{
    O_020D8ECC *o = sub_020d8db8();
    if (o == 0) {
        return;
    }
    if (o->w30 >= 0) {
        sub_020d0f7c((o->w1c & 1) == 0, o->w30);
        o->w30 = -1;
    }
    sub_020823e8(g_arm9_021F8188[1]);
    g_arm9_021F8188[1] = 0;
}
