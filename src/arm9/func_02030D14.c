#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02032AE4(void);
void sub_020309B4(s32 a);
void sub_020CD744(s32 a);

void func_arm9_02030D14(s32 p) {
    u32 *q = (u32 *)func_arm9_02032AE4();
    if (q == 0) {
        return;
    }
    sub_020309B4(p);
    sub_020CD744(p);
    *q = 0;
}
