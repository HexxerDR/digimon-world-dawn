#include "types.h"
#include "ov01_w.h"

void func_ov01_021FD9D4(u8 **pp, u32 n)
{
    u32 cnt;
    if (n == 0) {
        return;
    }
    cnt = 0;
    for (;;) {
        if (cnt == n) {
            return;
        }
        if (*(u16 *)(*pp + 2) == 0xFFFF) {
            cnt = (u16)(cnt + 1);
        }
        *pp = *pp + 4;
    }
}
