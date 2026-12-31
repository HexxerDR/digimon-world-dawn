#include "types.h"
#include "ov14_z.h"

u16 func_ov14_022A5594(u32 mask, u16 start)
{
    u16 cur = start;
    for (;;) {
        if (cur == 5) {
            cur = 0;
        } else {
            cur = (u16)(cur + 1);
        }
        if (mask & (1 << cur)) {
            return cur;
        }
        if (cur == start) {
            return start;
        }
    }
}
