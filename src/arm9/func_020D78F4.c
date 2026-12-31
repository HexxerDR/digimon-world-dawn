#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x48];
    s32 h48;
    u8 b4c;
    u8 b4d;
} O_020D78F4;

extern void sub_020cf6bc(s32);
extern void sub_0204f99c(s32);

void func_arm9_020D78F4(O_020D78F4 *o)
{
    if (o->h48 >= 0) {
        sub_020cf6bc(o->h48);
        o->h48 = -1;
    }
    if (o->b4c != 0xff) {
        sub_0204f99c(o->b4c);
        o->b4c = 0xff;
    }
    if (o->b4d != 0xff) {
        sub_0204f99c(o->b4d);
        o->b4d = 0xff;
    }
}
