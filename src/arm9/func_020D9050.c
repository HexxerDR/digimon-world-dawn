#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x1c];
    u32 flags;
    u8 pad20[0x10];
    s32 w30;
} S_020D9050;

extern s32 sub_020dc0a0(void);
extern void sub_020d0f9c(s32, s32, s16, s16);

void func_arm9_020D9050(void)
{
    S_020D9050 *o = (S_020D9050 *)sub_0208245c();
    s32 v = sub_020dc0a0();
    if (v >= 3) {
        v = 3;
    } else if (v <= 0) {
        v = 0;
    }
    sub_020d0f9c((o->flags & 1) == 0, o->w30, v, -1);
}
