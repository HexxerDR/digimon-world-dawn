#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x28];
    s8 b28;
    u8 b29;
    u8 b2a;
    u8 pad2b;
    s32 w2c;
} O020D4CF4;

extern s32 g_arm9_021F8160;

void func_arm9_020D4CF4(void)
{
    O020D4CF4 *o = (O020D4CF4 *)sub_0208245c();
    if (o->b29 != 0xff) {
        sub_0204f99c(o->b29);
        o->b29 = 0xff;
    }
    if (o->b2a != 0xff) {
        sub_0204f99c(o->b2a);
        o->b2a = 0xff;
    }
    if (o->b28 >= 0) {
        sub_0204f384(o->b28);
        o->b28 = -1;
    }
    if (o->w2c >= 0) {
        sub_020cf6bc(o->w2c);
        o->w2c = -1;
    }
    g_arm9_021F8160 = 0;
}
