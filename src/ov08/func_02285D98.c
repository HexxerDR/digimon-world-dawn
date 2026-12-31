#include "types.h"
#include "ov08_x.h"

void func_ov08_02285D98(void)
{
    u8 f = g_02296D70.flags1;
    if (!(f & 1)) {
        return;
    }
    if (f & 2) {
        return;
    }
    if (f & 4) {
        return;
    }
    g_02296D70.flags1 = f & ~6;
    func_021FD070(0x40);
    func_021FD070(0);
}
