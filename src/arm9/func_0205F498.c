#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02139CF8[];

s32 sub_0205f2cc(void);

s32 func_arm9_0205F498(void) {
    u8 *base = g_arm9_02139CF8;
    s32 i = sub_0205f2cc();
    if (i == -1) {
        return 0;
    }
    return (s32)(base + i * 8);
}
