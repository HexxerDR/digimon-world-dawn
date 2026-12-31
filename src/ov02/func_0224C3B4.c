#include "types.h"
#include "ov02_b.h"

/* 0x0224C3B4: TRUE if Rand(n1)+1 >= a and Rand(n2)+1 >= b. */
BOOL AI_RollCheck(s32 a, s32 n1, s32 b, s32 n2) {
    if (Rand(n1) + 1 < a) {
        return FALSE;
    }
    return Rand(n2) + 1 >= b;
}
// @sym AI_RollCheck
