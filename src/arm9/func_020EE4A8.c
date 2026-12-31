#include "types.h"

extern void *sub_0208245c(void);
extern void func_arm9_020823D8(u8 *p);
extern u16 g_arm9_0214C324;

void func_arm9_020EE4A8(void)
{
    u8 *o;
    s32 v;
    s32 t;

    o = sub_0208245c();
    v = *(s16 *)(o + 0x1c);
    if (v > 0) {
        *(s16 *)(o + 0x1c) = v - 1;
        return;
    }
    t = *(u16 *)0x027FFFA8 & 0x8000;
    t >>= 15;
    if (t != 0) {
        if ((g_arm9_0214C324 & 4) == 0) {
            return;
        }
    }
    func_arm9_020823D8(sub_0208245c());
}
