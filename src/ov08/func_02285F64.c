#include "types.h"
#include "ov08_x.h"

void func_ov08_02285F64(void)
{
    u8 f = g_02296D70.flags1;
    if (!(f & 1)) {
        return;
    }
    if ((f & 2) || (f & 4)) {
        func_021FD070(0x40);
        func_021FD070(0);
        g_02296D70.flags1 &= ~1;
    }
    g_02296D70.flags1 &= ~6;
    func_021FD194();
}
