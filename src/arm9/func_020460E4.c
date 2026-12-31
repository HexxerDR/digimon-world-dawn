#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(void);
void func_arm9_020338C4(u16 a);

void func_arm9_020460E4(void) {
    u16 v = func_arm9_02049800();
    func_arm9_020338C4(v);
}
