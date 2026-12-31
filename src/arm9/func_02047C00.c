#include "types.h"
#include "arm9_j.h"

s32 sub_02049AA4(void);

void func_arm9_02047C00(u32 *o) {
    u16 *q;
    if (sub_02049AA4() != 0) {
        q = (u16 *)(o[6] + 2);
    } else {
        u16 *b = (u16 *)o[6];
        q = b + *b;
    }
    o[6] = (u32)q;
}
