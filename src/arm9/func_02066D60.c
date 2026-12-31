#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02062370(void);
void func_arm9_02061B58(s32 a, s32 b);

void func_arm9_02066D60(s32 p) {
    u8 *o = (u8 *)func_arm9_02062370();
    if (o == 0) {
        return;
    }
    o[0x28] = 1;
    func_arm9_02061B58(p, 0x20000);
}
