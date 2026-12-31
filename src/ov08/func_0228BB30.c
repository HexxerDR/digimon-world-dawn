#include "types.h"
#include "ov08_x.h"

s32 func_0228569C(void *, u16);
void func_0201A0E8(void *, void *, s32);
void func_02031A14(void *, s32, void *);

void func_ov08_0228BB30(u8 *p, s32 a, s32 b, s32 c)
{
    s32 r;
    u8 buf[8];
    r = func_0228569C(&g_02135A50[*(s32 *)(p + 0x7C)], *(u16 *)(p + 0xC6));
    func_0201A0E8(g_02296E18, &g_02135A50[*(s32 *)(p + 0x7C)], 0x164);
    if (r != -1) {
        func_02031A14(g_02296E18, r, buf);
    }
}
