#include "types.h"
#include "arm9_j.h"
u8 *func_arm9_02058E64(void);
s32 func_arm9_02058E28(void)
{
    u32 *p;
    p = (u32 *)func_arm9_02058E64();
    if (p != 0) {
        if ((*p & 0x10000) != 0 || (*p & 0x20000) != 0) {
            return 0;
        }
        return 1;
    }
    return 0;
}
