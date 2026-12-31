#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x38];
    s32 w38;
    s32 w3c;
} O020D1548;

extern void sub_020cccac(s32, s32);
extern void sub_020d2a70(s32, s32);
extern s32 g_arm9_021F8144[];

void func_arm9_020D1548(void)
{
    O020D1548 *o = (O020D1548 *)sub_0208245c();

    if (o->w38 >= 0) {
        sub_020cccac(1, o->w38);
        o->w38 = -1;
    }
    sub_020d2a70(1, 3);
    if (o->w3c >= 0) {
        sub_020cccac(0, o->w3c);
        o->w3c = -1;
    }
    sub_020d2a70(0, 3);
    func_arm9_0204F208(2);
    sub_0204f25c(2);
    sub_0202de40();
    sub_0202de5c();
    g_arm9_021F8144[0] = 0;
}
