#include "types.h"

/* Two-instruction runtime fragment returning the default NaN pattern 0x7FFFFFFF
 * (same as 0x0202877C); the routine at 0x02027BDC follows it. */
u32 func_arm9_02027BD4(void)
{
    return 0x7FFFFFFF;
}
