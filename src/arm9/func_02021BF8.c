#include "types.h"
#include "arm9_lib9.h"

u16 *func_arm9_02021BF8(u16 *s, u16 c)
{
    u16 t;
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
