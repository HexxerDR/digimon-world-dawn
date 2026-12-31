#include "types.h"
#include "ov08_x.h"

void func_0201A0E8(void *, void *, s32);
void func_02031DCC(void *, s32, void *);

void func_ov08_0228BBA0(u8 *p)
{
    s32 r;
    u8 buf[8];
    r = func_02285748(&g_02135A50[*(s32 *)(p + 0x7C)]);
    func_0201A0E8(g_02296E18, &g_02135A50[*(s32 *)(p + 0x7C)], 0x164);
    if (r != -1) {
        func_02031DCC(g_02296E18, r, buf);
    }
}
