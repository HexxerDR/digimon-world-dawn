#include "types.h"
#include "ov03_h.h"

s32 func_ov03_0224C8E8(u8 *s, s32 n)
{
    s32 i = 0;
    if (n > 0) {
        do {
            if (s[i] == 0) {
                break;
            }
            i++;
        } while (i < n);
    }
    return i;
}
