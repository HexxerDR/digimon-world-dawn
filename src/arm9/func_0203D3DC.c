#include "types.h"
#include "arm9_j.h"

extern u16 g_arm9_0214C324;
void func_arm9_0203D524(void);

void func_arm9_0203D3DC(void) {
    if ((g_arm9_0214C324 & 0x40) == 0) {
        return;
    }
    func_arm9_0203D524();
    g_arm9_0214C324 = g_arm9_0214C324 & ~0x40;
}
