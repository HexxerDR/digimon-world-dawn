#include "types.h"
#include "arm9_j.h"
extern u8 g_arm9_0213D300[];
u32 sub_0201926C(u16 a);
u32 func_arm9_02034698(s32 idx) {
    if (idx < 0 || idx >= 0x28) {
        return 0;
    }
    return sub_0201926C(g_arm9_0213D300[idx]);
}
