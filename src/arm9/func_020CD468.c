#include "types.h"
#include "arm9_ha.h"

s32 func_arm9_020CD468(s32 *p)
{
    if (p == NULL || *p == 0) {
        return 0;
    }
    return p[0xb];
}
