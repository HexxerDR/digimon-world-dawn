#include "types.h"
#include "ov08_x.h"
u32 func_02030C20(void *);
void func_02030B7C(void *, s32);
extern u8 g_021357C8[];
void func_ov08_0228BAA4(void)
{
    u16 i;
    for (i = 0; i < 0x28; i++) {
        s32 off = i * 0x164;
        if (*(s32 *)(g_021357C8 + off + 0x28C) != -1) {
            if (func_02030C20((u8 *)g_02135A50 + off) & 0x1E) {
                func_02030B7C((u8 *)g_02135A50 + off, 0x100);
            }
            if ((u16)*(u32 *)(g_021357C8 + off + 0x28C) < 0x41) {
                func_02030B7C((u8 *)g_02135A50 + off, 0x100);
            }
        }
    }
}
