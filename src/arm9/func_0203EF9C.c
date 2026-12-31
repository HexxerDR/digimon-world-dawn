#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(void);
void sub_0204bfc4(s32 a);
void sub_0204bfa4(s32 a);

void func_arm9_0203EF9C(void) {
    s32 v = func_arm9_02049800();
    if (v < 0) {
        sub_0204bfc4(-v);
    } else {
        sub_0204bfa4(v);
    }
}
