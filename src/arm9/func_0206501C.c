#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02062338(void);

u8 func_arm9_0206501C(void) {
    s32 *p = (s32 *)func_arm9_02062338();
    if (p == 0) {
        return 1;
    }
    return p[0xec / 4] != 5;
}
