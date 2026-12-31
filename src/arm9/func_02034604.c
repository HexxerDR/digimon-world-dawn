#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_02135A50[];
extern u8 g_arm9_0213D300[] __attribute__((aligned(4)));

s32 func_arm9_02034604(s32 id)
{
    s32 i;
    if (id == 0) {
        return 0;
    }
    for (i = 0; i < 0x28; i++) {
        if (id == *(s32 *)(g_arm9_02135A50 + i * 0x164)) {
            return g_arm9_0213D300[i] != 0;
        }
    }
    return 0;
}
