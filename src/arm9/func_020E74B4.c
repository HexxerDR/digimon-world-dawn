#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x30];
    s32 w30;
    u16 h34;
    u16 pad36;
    s32 w38;
} O020E74B4;

extern void sub_0204b934(u8, u16);
extern void sub_020cf6bc(s32);
extern s32 g_arm9_021FA8D8;

void func_arm9_020E74B4(void)
{
    O020E74B4 *o = (O020E74B4 *)sub_0208245c();
    if (o->w38 == 1) {
        sub_0204b934(0, o->h34);
        o->w38 = 0;
    }
    if (o->w30 >= 0) {
        sub_020cf6bc(o->w30);
        o->w30 = -1;
    }
    g_arm9_021FA8D8 = 0;
}
