#include "types.h"
#include "ov13_m.h"

u8 *sub_02032ae4(void);

s32 func_ov13_022AA464(void)
{
    s32 n = 0;
    u8 *p = sub_02032ae4();
    if (p != NULL) {
        s32 i = 0;
        u16 *a = (u16 *)p;
        do {
            u16 v = a[i + 0x2a];
            i++;
            if (v != 0xFFFF) {
                n++;
            }
        } while (i < 4);
    }
    return n;
}
