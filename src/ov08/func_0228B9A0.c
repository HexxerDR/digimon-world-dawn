#include "types.h"
#include "ov08_x.h"

s32 func_02284188(void *, void *);
s32 func_02285148(void *, void *);
void func_02030B7C(void *, s32);
extern u8 g_021357C8[];

void func_ov08_0228B9A0(u8 *p)
{
    u16 i;
    for (i = 0; i < 0x28; i++) {
        u16 n = 0;
        if (func_02284188(&g_02135A50[*(s32 *)(p + 0x7C)], &g_02135A50[i]) != 0) {
            n++;
        }
        if (func_02285148(&g_02135A50[*(s32 *)(p + 0x7C)], &g_02135A50[i]) != -1) {
            n++;
        }
        if (*(s32 *)(p + 0x7C) == i) {
            n = 0;
        }
        if ((u16)*(u32 *)(g_021357C8 + *(s32 *)(p + 0x7C) * 0x164 + 0x28C) < 0x41) {
            n = 0;
        }
        if (n == 0) {
            func_02030B7C(&g_02135A50[i], 0x100);
        }
    }
}
