#include "types.h"

// Thumb; checks that the first n bytes are printable ASCII (0x20-0x7F). Returns -1 on the first bad byte, else 0.
s32 func_ov03_022294F8(u8 *s, s32 n)
{
    s32 i;
    for (i = 0; i < n; i++) {
        u8 c = *s++;
        if (c < 0x20 || c > 0x7f) {
            return -1;
        }
    }
    return 0;
}
