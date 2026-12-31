#include "types.h"

// Thumb; string length of a signed-char string (strlen-like).
s32 func_ov03_02227EB0(s8 *s)
{
    s32 i = 0;
    while (s[i] != 0) {
        i++;
    }
    return i;
}
