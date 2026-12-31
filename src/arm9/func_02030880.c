#include "types.h"
#include "arm9_j.h"

void func_arm9_02030880(u8 *base) {
    s32 i = 0;
    u8 *p = base + 0x288;
    do {
        i = i + 1;
        *(s32 *)(p + 4) = -1;
        p = p + 0x164;
    } while (i < 0x28);
}
