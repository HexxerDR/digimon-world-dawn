#include "types.h"
#include "ov07_i.h"

extern s32 g_022A4828[];

void *func_02082478(s32);
void func_0206A030(s32, s32);

void func_ov07_02296690(void)
{
    u8 *r;
    if (g_022A4828[1] == 0) {
        return;
    }
    r = func_02082478(g_022A4828[0]);
    func_0206A030(0, *(s32 *)(*(u8 **)(r + 0x24) + 0x1c4));
}
