#include "types.h"
#include "arm9_lib9.h"

s32 func_arm9_0201A1C0(const u8 *a, const u8 *b, u32 n)
{
    for (; n != 0; n--) {
        if (*a++ != *b++) {
            return (a[-1] < b[-1]) ? -1 : 1;
        }
    }
    return 0;
}
