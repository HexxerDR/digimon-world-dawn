#include "types.h"
#include "arm9_j.h"

s32 sub_02030714(s32);

s32 func_arm9_02030794(s32 p0)
{
    if (p0 >= 0 && p0 < 0x40) {
        return 5;
    }
    return sub_02030714(p0);
}
