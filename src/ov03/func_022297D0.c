#include "types.h"

// Thumb; small bit-twiddling helper on two unsigned words.
u32 func_ov03_022297D0(u32 a, u32 b)
{
    u32 t = a & b;
    u32 w = t | ((a & ~b) + 1);
    u32 v = t | ~b;
    if (w < v) {
        return w;
    }
    return t | 1;
}
