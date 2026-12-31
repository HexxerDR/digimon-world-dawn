#include "types.h"
#include "arm9_cb.h"

extern s32 sub_020ccba0(s32);
extern void sub_020cca80(s32, s32, s32);
extern void func_arm9_020823D8(void);

void func_arm9_020E6FE4(void)
{
    s32 *o = (s32 *)sub_0208245c();
    switch (o[7]) {
    case 0:
        if (sub_020ccba0(1) != 1) {
            o[7] = 10;
        }
        break;
    case 10:
        if (o[8] == 0) {
            return;
        }
        sub_020cca80(1, 0, 4);
        o[7] = 20;
        break;
    case 20:
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_0208245c();
        func_arm9_020823D8();
        break;
    }
}
