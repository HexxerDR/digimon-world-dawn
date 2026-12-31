#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x38];
    s8 b38;
    u8 b39;
    u8 pad3a[2];
    s32 w3c;
} O_020E5240;

extern void sub_0204f99c(s32);
extern void sub_0204f384(s32);
extern void sub_0207ad14(s32);

void func_arm9_020E5240(O_020E5240 *o)
{
    if (o->b39 != 0xff) {
        sub_0204f99c(o->b39);
        o->b39 = 0xff;
    }
    if (o->b38 >= 0) {
        sub_0204f384(o->b38);
        o->b38 = -1;
    }
    if (o->w3c >= 0) {
        sub_0207ad14(o->w3c);
        o->w3c = -1;
    }
}
