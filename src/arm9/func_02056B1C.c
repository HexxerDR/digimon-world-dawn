#include "types.h"
#include "arm9_j.h"

extern u8 g_0216C5A8[];
extern u8 data_02054FA4[];

void func_arm9_02056B1C(void)
{
    if (g_0216C5A8[0] != 0) {
        return;
    }
    func_arm9_02049B28(data_02054FA4);
    g_0216C5A8[0] = 1;
}
