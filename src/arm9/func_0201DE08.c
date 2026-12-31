#include "types.h"
#include "arm9_lib9.h"

s8 *func_arm9_0201DE08(s8 *s, s32 c0)
{
    s8 t;
    s8 c = c0;
    while ((t = *s++) != 0) {
        if (t == c) {
            return s - 1;
        }
    }
    if (c != 0) {
        return 0;
    }
    return s - 1;
}
