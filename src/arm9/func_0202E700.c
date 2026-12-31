#include "types.h"
#include "arm9_ca.h"


s32 func_arm9_0202E700(u32 mask)
{
    s32 i = 0;
    s32 *p;
    while (1) {
        p = sub_02032B4C(i);
        if (*p != 0 && (mask & func_arm9_02030C20((s32)p)) != 0) {
            return *p;
        }
        i = i + 1;
        if (i >= 0x28) break;
    }
    return 0;
}
